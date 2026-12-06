# Json-Performance: Jsonifier (Fused vs Two-Stage) vs Glaze vs simdjson (AVX512)
Just a bit of performance profiling of some JSON libraries (compiled and run on Linux 7.0.0-1020-azure using the GCC 16.2.0 compiler).  

Latest results: (Dec 06, 2026)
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
*Generated with BenchmarkSuite commit: [e9bab72](https://github.com/nihilai-collective/benchmarksuite/commit/e9bab72)*

----
### Bool Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Bool%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Bool%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2871.29 | 0.109876 | 32.8397ms | 905 | 80 | 8.72642 | 300.587 | 0.0457647 | 0.789903 | 1(Win) | true |
| Glaze | 2371.48 | 0.0536491 | 39.3138ms | 905 | 640 | 24.3985 | 363.939 | 0.0879353 | 0.971379 | 2(Loss) | true |
| simdjson (reflection) | 1246.85 | 0.0241767 | 72.603ms | 905 | 640 | 17.9242 | 692.203 | 0.108015 | 1.9134 | 3(Loss) | true |
| simdjson (ondemand) | 512.69 | 0.0428043 | 166.29ms | 905 | 80 | 41.5386 | 1683.42 | 0.108293 | 4.74994 | 4(Loss) | true |

----
### Bool Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Bool%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Bool%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2492.28 | 0.252674 | 37.8125ms | 905 | 40 | 30.6256 | 346.3 | 0.144175 | 0.928398 | 1(Win) | true |
| Glaze | 2439.55 | 0.074167 | 38.3277ms | 905 | 320 | 22.0317 | 353.784 | 0.0732607 | 0.939655 | 2(Loss) | true |
| simdjson (reflection) | 1322.06 | 0.037323 | 68.3989ms | 905 | 320 | 18.9975 | 652.825 | 0.0239402 | 1.8005 | 3(Loss) | true |
| simdjson (ondemand) | 538.707 | 0.0619023 | 163.818ms | 905 | 40 | 39.3429 | 1602.12 | 0.210058 | 4.52398 | 4(Loss) | true |

----
### Bool Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Bool%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Bool%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2527.55 | 0.162984 | 36.5916ms | 905 | 30 | 9.29195 | 341.467 | 0.00976086 | 0.908582 | 1(Win) | true |
| simdjson (reflection) | 262.1 | 0.0808262 | 333.438ms | 905 | 40 | 283.353 | 3292.93 | 0.0932949 | 9.37635 | 2(Loss) | true |
| Glaze | 209.245 | 0.0304725 | 437.819ms | 905 | 80 | 126.385 | 4124.71 | 0.128355 | 11.7598 | 3(Loss) | true |

----
### Bool Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Bool%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Bool%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 4102.46 | 0.02166 | 28.5161ms | 905 | 2560 | 5.31573 | 210.38 | 0.150912 | 0.530019 | 1(Win) | true |
| simdjson (reflection) | 2579.62 | 0.123352 | 40.5559ms | 905 | 160 | 27.2522 | 334.575 | 0.201342 | 0.888791 | 2(Loss) | true |
| Glaze | 1114.95 | 0.0608341 | 85.6322ms | 905 | 320 | 70.963 | 774.094 | 0.0734191 | 2.14536 | 3(Loss) | true |

----
### Double Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Double%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Double%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1354.26 | 0.0387546 | 131.285ms | 1811 | 160 | 39.0841 | 1275.31 | 0.000980162 | 1.79234 | 1(Win) | true |
| Glaze | 1099.12 | 0.0647938 | 160.769ms | 1811 | 40 | 41.4641 | 1571.35 | 0.151905 | 2.21552 | 2(Loss) | true |
| simdjson (ondemand) | 382.594 | 0.0424308 | 457.034ms | 1811 | 80 | 293.504 | 4514.2 | 0.310274 | 6.43226 | 3(Loss) | true |
| simdjson (reflection) | 366.061 | 0.148077 | 475.12ms | 1811 | 2560 | 124952 | 4718.08 | 0.0404116 | 6.72702 | 4(Loss) | true |

----
### Double Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Double%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Double%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1439.17 | 0.071239 | 122.899ms | 1811 | 30 | 21.9264 | 1200.07 | 0.00277755 | 1.68207 | 1(Win) | true |
| Glaze | 1144.06 | 0.0627603 | 156.675ms | 1811 | 30 | 26.9299 | 1509.63 | 0.0176612 | 2.12895 | 2(Loss) | true |
| simdjson (ondemand) | 389.23 | 0.22762 | 452.338ms | 1811 | 1280 | 130573 | 4437.23 | 0.419351 | 6.32388 | 3(Loss) | true |
| simdjson (reflection) | 370.812 | 0.311281 | 471.271ms | 1811 | 640 | 134528 | 4657.63 | 0.0355473 | 6.63939 | 4(Loss) | true |

----
### Double Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Double%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Double%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 466.551 | 0.133309 | 410.744ms | 1997 | 4890 | 144806 | 4082.06 | 0.0397605 | 5.27347 | 1(Win) | true |
| simdjson (reflection) | 330.854 | 0.100793 | 578.596ms | 1997 | 4890 | 164609 | 5756.28 | 0.154847 | 7.44843 | 2(Loss) | true |
| Glaze | 291.257 | 0.0397248 | 596.648ms | 1798 | 80 | 437.563 | 5887.26 | 0.171475 | 8.46472 | 3(Loss) | true |

----
### Double Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Double%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Double%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1289.11 | 0.183298 | 160.191ms | 1997 | 4890 | 35859.1 | 1477.37 | 0.0399805 | 1.88721 | 1(Win) | true |
| simdjson (reflection) | 768.011 | 0.0502221 | 257.21ms | 1997 | 30 | 46.5299 | 2479.77 | 0.0161332 | 3.19185 | 2(Loss) | true |
| Glaze | 588.946 | 0.17072 | 300.022ms | 1798 | 4890 | 120811 | 2911.48 | 0.317373 | 4.16656 | 3(Loss) | true |

----
### Int64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Int64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Int64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1745.01 | 0.107818 | 71.5112ms | 1313 | 40 | 23.9429 | 717.575 | 0.112775 | 1.36335 | 1(Win) | true |
| simdjson (reflection) | 1033.08 | 0.0810835 | 124.372ms | 1313 | 40 | 38.6353 | 1212.08 | 0.0199422 | 2.34638 | 2(Loss) | true |
| Glaze | 952.233 | 0.0342951 | 134.215ms | 1313 | 160 | 32.5407 | 1314.99 | 0.0570023 | 2.54842 | 3(Loss) | true |
| simdjson (ondemand) | 352.844 | 0.0843379 | 360.636ms | 1313 | 40 | 358.318 | 3548.8 | 0.0874298 | 6.96521 | 4(Loss) | true |

----
### Int64 Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Int64%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Int64%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2014.79 | 0.0432225 | 65.1112ms | 1313 | 320 | 23.0908 | 621.491 | 0.0115663 | 1.17816 | 1(Win) | true |
| simdjson (reflection) | 1126.13 | 0.0818698 | 114.47ms | 1313 | 40 | 33.1481 | 1111.92 | 0.203515 | 2.14747 | 2(Loss) | true |
| Glaze | 1037.7 | 0.0493058 | 123.807ms | 1313 | 80 | 28.3188 | 1206.69 | 0.0962454 | 2.33332 | 3(Loss) | true |
| simdjson (ondemand) | 360.91 | 0.0181568 | 368.524ms | 1313 | 80 | 31.7467 | 3469.49 | 0.0147695 | 6.80928 | 4(Loss) | true |

----
### Int64 Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Int64%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Int64%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1614.82 | 0.101364 | 78.7758ms | 1313 | 40 | 24.7122 | 775.425 | 0.0955551 | 1.48357 | 1(Win) | true |
| simdjson (reflection) | 385.11 | 0.236721 | 330.79ms | 1313 | 1280 | 75830.1 | 3251.47 | 0.124714 | 6.37879 | 2(Loss) | true |
| Glaze | 329.121 | 0.0424477 | 386.289ms | 1313 | 160 | 417.298 | 3804.6 | 0.155316 | 7.47299 | 3(Loss) | true |

----
### Int64 Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Int64%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Int64%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3016.25 | 0.0479987 | 49.6715ms | 1313 | 640 | 25.4117 | 415.142 | 0.00414032 | 0.769714 | 1(Win) | true |
| simdjson (reflection) | 2450.18 | 0.0755864 | 60.379ms | 1313 | 320 | 47.7495 | 511.053 | 0.129189 | 0.958878 | 2(Loss) | true |
| Glaze | 1342.43 | 0.123759 | 101.196ms | 1313 | 30 | 39.9782 | 932.767 | 0.039325 | 1.79528 | 3(Loss) | true |

----
### String Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/String%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/String%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1676.39 | 0.13744 | 245.424ms | 4215 | 40 | 434.438 | 2397.85 | 0.0118175 | 1.46004 | 1(Win) | true |
| Glaze | 1043.12 | 0.0954021 | 390.388ms | 4215 | 80 | 1081.26 | 3853.56 | 0.370035 | 2.35821 | 2(Loss) | true |
| simdjson (reflection) | 1039.14 | 0.0676613 | 395.649ms | 4215 | 80 | 548.049 | 3868.34 | 0.290301 | 2.36704 | 3(Loss) | true |
| simdjson (ondemand) | 761.297 | 0.108704 | 530.748ms | 4215 | 4890 | 161097 | 5280.12 | 0.120201 | 3.2364 | 4(Loss) | true |

----
### String Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/String%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/String%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2193.58 | 0.1956 | 218.981ms | 4215 | 30 | 385.431 | 1832.5 | 0.0490891 | 1.11235 | 1(Win) | true |
| Glaze | 1275.92 | 0.195221 | 358.422ms | 4215 | 30 | 1134.81 | 3150.47 | 0.0561078 | 1.92492 | 2(Loss) | true |
| simdjson (reflection) | 1245.33 | 0.092147 | 359.255ms | 4215 | 40 | 353.874 | 3227.85 | 0.328954 | 1.9723 | 3(Loss) | true |
| simdjson (ondemand) | 865.679 | 0.126491 | 507.309ms | 4215 | 40 | 1379.95 | 4643.45 | 0.119381 | 2.84558 | 4(Loss) | true |

----
### String Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/String%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/String%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1662.45 | 0.0675208 | 246.207ms | 4215 | 30 | 79.9644 | 2417.97 | 0.00137859 | 1.47281 | 1(Win) | true |
| simdjson (reflection) | 1578.42 | 0.221063 | 257.462ms | 4215 | 2560 | 81137.8 | 2546.69 | 0.0287681 | 1.5527 | 2(Loss) | true |
| Glaze | 989.311 | 0.0549957 | 416.276ms | 4215 | 30 | 149.799 | 4063.17 | 0.0147646 | 2.48729 | 3(Loss) | true |

----
### String Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/String%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/String%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 4392.5 | 0.0753705 | 99.1941ms | 4215 | 160 | 76.1193 | 915.138 | 0.290096 | 0.547797 | 1(Win) | true |
| simdjson (reflection) | 4172.34 | 0.206622 | 103.374ms | 4215 | 40 | 158.507 | 963.425 | 0.00432466 | 0.577954 | 2(Loss) | true |
| Glaze | 2925.57 | 0.12288 | 153.297ms | 4215 | 30 | 85.5172 | 1374 | 0.289531 | 0.831056 | 3(Loss) | true |

----
### Uint64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Uint64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Uint64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1707.68 | 0.0991902 | 70.7579ms | 1213 | 80 | 36.1188 | 677.413 | 0.12348 | 1.3987 | 1(Win) | true |
| simdjson (reflection) | 1043.11 | 0.0957022 | 113.152ms | 1213 | 30 | 33.7931 | 1109 | 0.15006 | 2.32468 | 2(Loss) | true |
| Glaze | 973.257 | 0.123414 | 123.347ms | 1213 | 160 | 344.28 | 1188.59 | 0.0468209 | 2.48002 | 3(Loss) | true |
| simdjson (ondemand) | 324.117 | 0.0618157 | 359.14ms | 1213 | 80 | 389.408 | 3569.1 | 0.0420451 | 7.5855 | 4(Loss) | true |

----
### Uint64 Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Uint64%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Uint64%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1948.86 | 0.05929 | 63.9435ms | 1213 | 160 | 19.8173 | 593.581 | 0.11884 | 1.21548 | 1(Win) | true |
| simdjson (reflection) | 1179.8 | 0.0377641 | 101.001ms | 1213 | 320 | 43.8745 | 980.509 | 0.137176 | 2.04497 | 2(Loss) | true |
| Glaze | 1005.66 | 0.0759805 | 117.425ms | 1213 | 320 | 244.441 | 1150.3 | 0.112616 | 2.38848 | 3(Loss) | true |
| simdjson (ondemand) | 335.022 | 0.028349 | 351.595ms | 1213 | 40 | 38.3276 | 3452.93 | 0.0499826 | 7.33741 | 4(Loss) | true |

----
### Uint64 Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Uint64%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Uint64%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1694.59 | 0.0343078 | 71.8916ms | 1213 | 320 | 17.552 | 682.647 | 0.135227 | 1.40684 | 1(Win) | true |
| simdjson (reflection) | 346.275 | 0.126107 | 338.855ms | 1213 | 4890 | 86789 | 3340.71 | 0.00843717 | 7.09523 | 2(Loss) | true |
| Glaze | 301.824 | 0.0794958 | 401.164ms | 1213 | 40 | 371.333 | 3832.72 | 0.0250102 | 8.14872 | 3(Loss) | true |

----
### Uint64 Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Uint64%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Uint64%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3435.46 | 0.236578 | 42.9903ms | 1213 | 40 | 25.384 | 336.725 | 0.0321623 | 0.664901 | 1(Win) | true |
| simdjson (reflection) | 2338.28 | 0.114048 | 58.2403ms | 1213 | 80 | 25.4677 | 494.725 | 0.0101056 | 1.00435 | 2(Loss) | true |
| Glaze | 1396.92 | 0.0816865 | 92.3408ms | 1213 | 80 | 36.6074 | 828.112 | 0.0740181 | 1.71654 | 3(Loss) | true |

----
### Apache Builds Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1818.18 | 0.058262 | 5105.52ms | 94653 | 2560 | 2.14193e+06 | 49647.4 | 0.0274463 | 1.36099 | 1(Win) | true |
| Jsonifier (two-stage) | 1709.24 | 0.0757931 | 5332.66ms | 94653 | 1280 | 2.05083e+06 | 52811.7 | 0.0303188 | 1.44776 | 2(Loss) | true |
| simdjson (reflection) | 1483.29 | 0.0806498 | 6179ms | 94653 | 1280 | 3.08341e+06 | 60856.6 | 0.146963 | 1.66843 | 3(Loss) | true |
| simdjson (ondemand) | 1370.07 | 0.0562682 | 6720.1ms | 94653 | 2560 | 3.51844e+06 | 65885.8 | 0.107345 | 1.80637 | 4(Loss) | true |
| Glaze | 1300.92 | 0.158691 | 6982.63ms | 94653 | 160 | 1.93996e+06 | 69388.1 | 0.171295 | 1.90242 | 5(Loss) | true |

----
### Apache Builds Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2537.92 | 0.150201 | 4724.71ms | 94653 | 320 | 913283 | 35567.7 | 0.0321585 | 0.97483 | 1(Win) | true |
| Jsonifier (two-stage) | 2357.27 | 0.099651 | 4972.49ms | 94653 | 1280 | 1.8639e+06 | 38293.5 | 0.0255065 | 1.04958 | 2(Loss) | true |
| simdjson (reflection) | 1864.35 | 0.093185 | 5994.78ms | 94653 | 640 | 1.30282e+06 | 48417.9 | 0.327354 | 1.32727 | 3(Loss) | true |
| simdjson (ondemand) | 1788.74 | 0.0479938 | 6242.78ms | 94653 | 4890 | 2.86851e+06 | 50464.7 | 0.252008 | 1.3834 | 4(Loss) | true |
| Glaze | 1683.68 | 0.0443488 | 6500.25ms | 94653 | 4890 | 2.76453e+06 | 53613.6 | 0.165041 | 1.46972 | 5(Loss) | true |

----
### Apache Builds Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 26185.4 | 0.135693 | 350.115ms | 94653 | 4890 | 106997 | 3447.26 | 0.327059 | 0.0938206 | 1(Win) | true |
| simdjson (reflection) | 15080.4 | 0.162491 | 601.553ms | 94653 | 2560 | 242183 | 5985.8 | 0.234081 | 0.163472 | 2(Loss) | true |
| Glaze | 6401.98 | 0.0794426 | 1418.07ms | 94653 | 4890 | 613559 | 14100 | 0.146041 | 0.386022 | 3(Loss) | true |

----
### Apache Builds Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 26609.1 | 0.0439602 | 345.388ms | 94653 | 40 | 88.9583 | 3392.38 | 0.00712433 | 0.092294 | 1(Win) | true |
| simdjson (reflection) | 15769.1 | 0.0280407 | 584.065ms | 94653 | 40 | 103.061 | 5724.38 | 0.16521 | 0.156289 | 2(Loss) | true |
| Glaze | 7137.88 | 0.13233 | 1269.81ms | 94653 | 1280 | 358476 | 12646.4 | 0.16534 | 0.346135 | 3(Loss) | true |

----
### Apache Builds Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2106.07 | 0.0871104 | 5766.7ms | 124597 | 640 | 1.54593e+06 | 56420.2 | 0.0233876 | 1.17503 | 1(Win) | true |
| Jsonifier (two-stage) | 1911.28 | 0.0501001 | 6245.19ms | 124597 | 2560 | 2.48362e+06 | 62170.4 | 0.0148166 | 1.29483 | 2(Loss) | true |
| simdjson (reflection) | 1887.99 | 0.162079 | 6437.33ms | 124597 | 160 | 1.66489e+06 | 62937.1 | 0.0651912 | 1.31076 | 3(Loss) | true |
| Glaze | 1754.48 | 0.0550541 | 6840.28ms | 124597 | 4890 | 6.7984e+06 | 67726.7 | 0.00465546 | 1.41061 | 4(Loss) | true |
| simdjson (ondemand) | 1748.77 | 0.0856114 | 6899.79ms | 124597 | 640 | 2.16568e+06 | 67947.9 | 0.00512138 | 1.41521 | 5(Loss) | true |

----
### Apache Builds Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2868.18 | 0.182614 | 5323.09ms | 124597 | 160 | 915773 | 41428.6 | 0.0184922 | 0.862675 | 1(Win) | true |
| Jsonifier (two-stage) | 2501.61 | 0.0639206 | 5947.37ms | 124597 | 2560 | 2.35992e+06 | 47499.3 | 0.183285 | 0.989142 | 2(Loss) | true |
| simdjson (reflection) | 2365.97 | 0.0641342 | 6208.01ms | 124597 | 2560 | 2.65592e+06 | 50222.4 | 0.206676 | 1.04589 | 3(Loss) | true |
| simdjson (ondemand) | 2267.7 | 0.0730846 | 6388.32ms | 124597 | 2560 | 3.75438e+06 | 52399 | 0.24901 | 1.09124 | 4(Loss) | true |
| Glaze | 2226.47 | 0.174548 | 6475.8ms | 124597 | 320 | 2.77692e+06 | 53369.3 | 0.0130124 | 1.11145 | 5(Loss) | true |

----
### Apache Builds Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 36304.8 | 0.456681 | 358.402ms | 136037 | 320 | 85224.3 | 3573.5 | 0.282101 | 0.067706 | 1(Win) | true |
| Glaze | 6286.76 | 0.210174 | 2070.57ms | 136076 | 320 | 602306 | 20642.1 | 0.0616078 | 0.393334 | 2(Loss) | true |
| simdjson (reflection) | 641.58 | 0.100664 | 5168.54ms | 136037 | 320 | 1.32591e+07 | 202212 | 0.00778484 | 3.85804 | 3(Loss) | true |

----
### Apache Builds Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 36773.6 | 0.0313981 | 356.326ms | 136037 | 80 | 98.1606 | 3527.94 | 0.174272 | 0.0668257 | 1(Win) | true |
| Glaze | 6815.3 | 0.146499 | 1925.59ms | 136076 | 640 | 498015 | 19041.3 | 0.00402102 | 0.362786 | 2(Loss) | true |
| simdjson (reflection) | 637.217 | 0.157182 | 5197.67ms | 136037 | 320 | 3.27713e+07 | 203596 | 0.0766149 | 3.88463 | 3(Loss) | true |

----
### Canada Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 882.464 | 0.241583 | 7676.07ms | 2251027 | 160 | 5.52613e+09 | 2.43267e+06 | 0.414272 | 2.80553 | 1(Win) | true |
| Glaze | 806.56 | 0.067426 | 8284.05ms | 2251027 | 30 | 9.66195e+07 | 2.66161e+06 | 0.071806 | 3.06957 | 2(Loss) | true |
| Jsonifier (two-stage) | 784.499 | 0.0601634 | 8545.93ms | 2251027 | 30 | 8.13135e+07 | 2.73646e+06 | 0.0751624 | 3.15588 | 3(Loss) | true |
| simdjson (reflection) | 741.157 | 0.234768 | 9045.22ms | 2251027 | 160 | 7.3984e+09 | 2.89648e+06 | 0.253479 | 3.34044 | 4(Loss) | true |
| simdjson (ondemand) | 729.759 | 0.0883413 | 9147.65ms | 2251027 | 160 | 1.08056e+09 | 2.94172e+06 | 0.00547757 | 3.39261 | 5(Loss) | true |

----
### Canada Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1038.3 | 0.140922 | 7557.49ms | 2251027 | 80 | 6.79153e+08 | 2.06757e+06 | 0.156573 | 2.38446 | 1(Win) | true |
| Glaze | 949.098 | 0.0488953 | 8346.76ms | 2251027 | 80 | 9.78508e+07 | 2.26188e+06 | 0.0125188 | 2.60856 | 2(Loss) | true |
| Jsonifier (two-stage) | 904.031 | 0.0790938 | 8533.36ms | 2251027 | 160 | 5.64416e+08 | 2.37464e+06 | 0.0333737 | 2.7386 | 3(Loss) | true |
| simdjson (ondemand) | 860.021 | 0.0288166 | 8996.98ms | 2251027 | 160 | 8.27847e+07 | 2.49616e+06 | 0.0539691 | 2.8787 | 4(Loss) | true |
| simdjson (reflection) | 858.984 | 0.0254847 | 8893.14ms | 2251027 | 160 | 6.49036e+07 | 2.49917e+06 | 0.0359153 | 2.88222 | 5(Loss) | true |

----
### Canada Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1911.42 | 0.0353119 | 6646.1ms | 2090326 | 160 | 2.1701e+07 | 1.04294e+06 | 0.078345 | 1.29524 | 1(Win) | true |
| Glaze | 1391.97 | 0.0571032 | 9069.8ms | 2090234 | 80 | 5.34982e+07 | 1.43207e+06 | 0.0971794 | 1.7786 | 2(Loss) | true |
| simdjson (reflection) | 1261.23 | 0.041066 | 9996.25ms | 2090326 | 30 | 1.26394e+07 | 1.5806e+06 | 0.0789984 | 1.96297 | 3(Loss) | true |

----
### Canada Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1909.75 | 0.0571132 | 6637.44ms | 2090326 | 80 | 2.84341e+07 | 1.04385e+06 | 0.0160342 | 1.29636 | 1(Win) | true |
| Glaze | 1427.43 | 0.0536195 | 8947.39ms | 2090234 | 30 | 1.68208e+07 | 1.3965e+06 | 0.052132 | 1.73441 | 2(Loss) | true |
| simdjson (reflection) | 1259.98 | 0.0675598 | 10051.9ms | 2090326 | 160 | 1.8281e+08 | 1.58216e+06 | 0.058835 | 1.9649 | 3(Loss) | true |

----
### Canada Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1814.69 | 0.0281601 | 8831.26ms | 5373214 | 160 | 1.0117e+08 | 2.82378e+06 | 0.0752732 | 1.3643 | 1(Win) | true |
| Jsonifier (two-stage) | 1762.64 | 0.171294 | 9043.25ms | 5373214 | 40 | 9.91945e+08 | 2.90718e+06 | 0.131448 | 1.40459 | 2(Loss) | true |
| simdjson (reflection) | 1669.48 | 0.183056 | 9526.26ms | 5373214 | 160 | 5.05123e+09 | 3.0694e+06 | 0.275525 | 1.48297 | 3(Loss) | true |
| simdjson (ondemand) | 1645.98 | 0.170768 | 9714.58ms | 5373214 | 160 | 4.52226e+09 | 3.11323e+06 | 0.30328 | 1.50415 | 4(Loss) | true |
| Glaze | 1599.81 | 0.0822033 | 10039.5ms | 5373214 | 40 | 2.77312e+08 | 3.20306e+06 | 0.227647 | 1.54755 | 5(Loss) | true |

----
### Canada Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2070.17 | 0.0565869 | 8909.61ms | 5373214 | 30 | 5.88583e+07 | 2.4753e+06 | 0.0424075 | 1.19593 | 1(Win) | true |
| Jsonifier (two-stage) | 2010.42 | 0.0299348 | 8998.44ms | 5373214 | 40 | 2.32867e+07 | 2.54887e+06 | 0.000783021 | 1.23147 | 2(Loss) | true |
| simdjson (ondemand) | 1924.03 | 0.0253 | 9704.97ms | 5373214 | 40 | 1.81613e+07 | 2.66332e+06 | 2.12636 | 1.28677 | 3(Loss) | true |
| simdjson (reflection) | 1917.81 | 0.0206854 | 9380.14ms | 5373214 | 80 | 2.44384e+07 | 2.67195e+06 | 0.000286775 | 1.29094 | 4(Loss) | true |
| Glaze | 1826.93 | 0.0409002 | 10072.2ms | 5373214 | 30 | 3.94818e+07 | 2.80487e+06 | 0.0772357 | 1.35516 | 5(Loss) | true |

----
### Canada Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 5913.07 | 0.101923 | 6908.91ms | 6661989 | 40 | 4.79721e+07 | 1.07446e+06 | 0.00705187 | 0.418691 | 1(Win) | true |
| Glaze DID NOT CONVERGE | 3335.98 | 0.0627671 | 6022.48ms | 6661897 | 40 | 5.71574e+07 | 1.90447e+06 | 2.59749 | 0.742126 | -(Loss) | false |
| simdjson (reflection) | 459.248 | 0.288486 | 9738.6ms | 6661989 | 40 | 6.37124e+10 | 1.38343e+07 | 0.684625 | 5.39087 | 3(Loss) | true |

----
### Canada Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 5932.12 | 0.033997 | 6818.82ms | 6661989 | 160 | 2.12124e+07 | 1.07101e+06 | 0.196954 | 0.417335 | 1(Win) | true |
| Glaze | 3587.04 | 0.026414 | 5548.34ms | 6661897 | 80 | 1.75098e+07 | 1.77118e+06 | 0.14221 | 0.690188 | 2(Loss) | true |
| simdjson (reflection) | 456.05 | 0.110058 | 9807.59ms | 6661989 | 30 | 7.05257e+09 | 1.39313e+07 | 0.149248 | 5.42873 | 3(Loss) | true |

----
### CitmCatalog Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2571.51 | 0.0427586 | 9572.83ms | 500299 | 2560 | 1.61128e+07 | 185542 | 0.228603 | 0.9626 | 1(Win) | true |
| Jsonifier (two-stage) | 2141.96 | 0.228132 | 5863.4ms | 500299 | 40 | 1.03293e+07 | 222750 | 0.155565 | 1.15568 | 2(Loss) | true |
| Glaze | 1636.3 | 0.163582 | 7440.89ms | 500299 | 1280 | 2.91213e+08 | 291586 | 0.22282 | 1.51286 | 3(Loss) | true |
| simdjson (ondemand) | 1601.78 | 0.213863 | 7697.94ms | 500299 | 30 | 1.21744e+07 | 297871 | 0.0322407 | 1.54549 | 4(Loss) | true |
| simdjson (reflection) | 1557.38 | 0.206167 | 7832.17ms | 500299 | 30 | 1.19683e+07 | 306363 | 0.223874 | 1.5895 | 5(Loss) | true |

----
### CitmCatalog Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3252.39 | 0.0537294 | 9175.06ms | 500299 | 2560 | 1.59044e+07 | 146699 | 0.16187 | 0.76106 | 1(Win) | true |
| Jsonifier (two-stage) | 2483.28 | 0.175119 | 5756.97ms | 500299 | 80 | 9.05657e+06 | 192134 | 0.00435225 | 0.996794 | 2(Loss) | true |
| Glaze | 1918.46 | 0.13173 | 7299.16ms | 500299 | 160 | 1.71728e+07 | 248701 | 0.0535141 | 1.29036 | 3(Loss) | true |
| simdjson (reflection) | 1888.96 | 0.114859 | 7314.69ms | 500299 | 320 | 2.69334e+07 | 252584 | 0.00425212 | 1.31051 | 4(Loss) | true |
| simdjson (ondemand) | 1877.52 | 0.135359 | 7300.12ms | 500299 | 320 | 3.78627e+07 | 254123 | 0.437263 | 1.31849 | 5(Loss) | true |

----
### CitmCatalog Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 11168.3 | 0.0617155 | 4309.76ms | 500299 | 4890 | 3.39925e+06 | 42721.1 | 0.0942302 | 0.22154 | 1(Win) | true |
| simdjson (reflection) | 9947.49 | 0.0556664 | 4816.71ms | 500299 | 4890 | 3.486e+06 | 47964.1 | 0.00872794 | 0.24874 | 2(Loss) | true |
| Glaze | 4126.88 | 0.221934 | 6092.03ms | 500299 | 80 | 5.26689e+06 | 115613 | 0.0458646 | 0.599751 | 3(Loss) | true |

----
### CitmCatalog Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 11227.3 | 0.132819 | 4310.71ms | 500299 | 640 | 2.03899e+06 | 42496.8 | 0.0753276 | 0.220358 | 1(Win) | true |
| simdjson (reflection) | 9933.51 | 0.341837 | 4906.82ms | 500299 | 80 | 2.15666e+06 | 48031.6 | 0.0292341 | 0.249083 | 2(Loss) | true |
| Glaze | 4458.86 | 0.237957 | 5531.59ms | 500299 | 80 | 5.18677e+06 | 107005 | 0.465887 | 0.555084 | 3(Loss) | true |

----
### CitmCatalog Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 4079.64 | 0.0520025 | 6915.25ms | 1151920 | 1280 | 2.50992e+07 | 269278 | 0.197401 | 0.606778 | 1(Win) | true |
| Jsonifier (two-stage) | 3980.46 | 0.182841 | 7045.27ms | 1151920 | 80 | 2.0371e+07 | 275987 | 0.0735408 | 0.621883 | 2(Loss) | true |
| simdjson (reflection) | 3286 | 0.160231 | 8671.85ms | 1151920 | 40 | 1.14779e+07 | 334314 | 0.198093 | 0.753355 | 3(Loss) | true |
| simdjson (ondemand) | 3245.81 | 0.0634785 | 8766.29ms | 1151920 | 320 | 1.47707e+07 | 338454 | 0.0222828 | 0.762673 | 4(Loss) | true |
| Glaze | 2498.08 | 0.220117 | 5566.42ms | 1151920 | 640 | 5.99683e+08 | 439761 | 0.758618 | 0.990994 | 5(Loss) | true |

----
### CitmCatalog Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 4831.83 | 0.273122 | 6621.61ms | 1151920 | 80 | 3.08478e+07 | 227358 | 0.00959297 | 0.512313 | 1(Win) | true |
| Jsonifier | 4715.61 | 0.141839 | 6839.88ms | 1151920 | 320 | 3.49389e+07 | 232962 | 0.190815 | 0.524958 | 2(Loss) | true |
| simdjson (reflection) | 3803.4 | 0.089578 | 8343.68ms | 1151920 | 160 | 1.07108e+07 | 288835 | 0.208552 | 0.650876 | 3(Loss) | true |
| simdjson (ondemand) | 3665.4 | 0.264832 | 8230.34ms | 1151920 | 30 | 1.89001e+07 | 299710 | 0.387032 | 0.675377 | 4(Loss) | true |
| Glaze | 2945.92 | 0.0711259 | 5322.65ms | 1151920 | 320 | 2.25117e+07 | 372908 | 0.0604434 | 0.840334 | 5(Loss) | true |

----
### CitmCatalog Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 27489.5 | 0.161394 | 5100.1ms | 1439562 | 320 | 2.07898e+06 | 49941.7 | 0.160124 | 0.0900141 | 1(Win) | true |
| Glaze | 5554.26 | 0.188011 | 6509.51ms | 1439584 | 40 | 8.6387e+06 | 247178 | 0.171068 | 0.445689 | 2(Loss) | true |
| simdjson (reflection) | 601.853 | 0.253304 | 6986.71ms | 1439562 | 80 | 2.67087e+09 | 2.28108e+06 | 0.625906 | 4.11357 | 3(Loss) | true |

----
### CitmCatalog Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 27302.8 | 0.100614 | 5094.45ms | 1439562 | 1280 | 3.27619e+06 | 50283.2 | 0.011785 | 0.0906208 | 1(Win) | true |
| Glaze | 6460.16 | 0.0747676 | 5448.5ms | 1439584 | 320 | 8.07913e+06 | 212517 | 0.0265658 | 0.383185 | 2(Loss) | true |
| simdjson (reflection) | 606.948 | 0.21282 | 7031.57ms | 1439562 | 80 | 1.85383e+09 | 2.26193e+06 | 1.03527 | 4.07905 | 3(Loss) | true |

----
### Discord Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2484.51 | 0.153161 | 2165.69ms | 56369 | 2560 | 2.81149e+06 | 21637.2 | 0.184242 | 0.995285 | 1(Win) | true |
| Jsonifier (two-stage) | 2061.82 | 0.0610078 | 2651.44ms | 56369 | 4890 | 1.23725e+06 | 26072.9 | 0.315702 | 1.19955 | 2(Loss) | true |
| simdjson (reflection) | 1731.69 | 0.166875 | 3185.04ms | 56369 | 320 | 858760 | 31043.4 | 0.0134104 | 1.42853 | 3(Loss) | true |
| Glaze | 1602.1 | 0.0959126 | 3337.97ms | 56369 | 1280 | 1.32576e+06 | 33554.6 | 0.0605398 | 1.54417 | 4(Loss) | true |
| simdjson (ondemand) | 1486.62 | 0.0806279 | 3669.13ms | 56369 | 2560 | 2.17615e+06 | 36160.9 | 0.152897 | 1.6642 | 5(Loss) | true |

----
### Discord Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3342.25 | 0.0860396 | 1923.78ms | 56369 | 2560 | 490276 | 16084.3 | 0.195935 | 0.739529 | 1(Win) | true |
| Jsonifier (two-stage) | 2677.05 | 0.1074 | 2327.86ms | 56369 | 1280 | 595371 | 20080.9 | 0.114829 | 0.923622 | 2(Loss) | true |
| simdjson (reflection) STATISTICAL TIE | 1913.75 | 0.179432 | 3123.69ms | 56369 | 320 | 812941 | 28090.2 | 0.023568 | 1.29246 | 3(Tie) | true |
| Glaze STATISTICAL TIE | 1907.27 | 0.135461 | 2968.36ms | 56369 | 640 | 932958 | 28185.7 | 0.0179423 | 1.2969 | 3(Tie) | true |
| simdjson (ondemand) | 1809.33 | 0.0516113 | 3365.09ms | 56369 | 4890 | 1.14986e+06 | 29711.4 | 0.185528 | 1.36713 | 5(Loss) | true |

----
### Discord Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 16793 | 0.0970128 | 324.43ms | 56369 | 30 | 289.338 | 3201.2 | 0.0531333 | 0.146258 | 1(Win) | true |
| simdjson (reflection) | 14330.3 | 0.077937 | 378.414ms | 56369 | 30 | 256.437 | 3751.33 | 0.01688 | 0.171641 | 2(Loss) | true |
| Glaze | 5234.57 | 0.342405 | 1027.06ms | 56369 | 320 | 395684 | 10269.7 | 0.00919046 | 0.47174 | 3(Loss) | true |

----
### Discord Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 17302.4 | 0.0925543 | 316.862ms | 56369 | 40 | 330.767 | 3106.95 | 0.115466 | 0.141901 | 1(Win) | true |
| simdjson (reflection) | 14632.1 | 0.049088 | 370.712ms | 56369 | 40 | 130.1 | 3673.95 | 0.0349184 | 0.168052 | 2(Loss) | true |
| Glaze | 6009.04 | 0.110352 | 901.434ms | 56369 | 2560 | 249501 | 8946.14 | 0.00708618 | 0.410826 | 3(Loss) | true |

----
### Discord Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2890 | 0.0888767 | 2776.89ms | 83958 | 2560 | 1.55219e+06 | 27705.4 | 0.0634529 | 0.85584 | 1(Win) | true |
| Jsonifier (two-stage) | 2637.87 | 0.269563 | 3063.41ms | 83958 | 320 | 2.14233e+06 | 30353.5 | 0.033842 | 0.937721 | 2(Loss) | true |
| simdjson (reflection) | 2505.07 | 0.112404 | 3211.4ms | 83958 | 640 | 826088 | 31962.6 | 0.0816305 | 0.987517 | 3(Loss) | true |
| simdjson (ondemand) | 2105.33 | 0.0550115 | 3835.63ms | 83958 | 4890 | 2.14042e+06 | 38031.3 | 0.111116 | 1.17517 | 4(Loss) | true |
| Glaze | 2010.51 | 0.0535025 | 3998.21ms | 83958 | 4890 | 2.22008e+06 | 39825 | 0.051775 | 1.23058 | 5(Loss) | true |

----
### Discord Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3669.14 | 0.0998159 | 2591.07ms | 83958 | 1280 | 607304 | 21822.2 | 0.123403 | 0.673966 | 1(Win) | true |
| Jsonifier (two-stage) | 3248.33 | 0.087068 | 2786.47ms | 83958 | 2560 | 1.17913e+06 | 24649.2 | 0.174457 | 0.761337 | 2(Loss) | true |
| simdjson (reflection) | 2798.18 | 0.0486017 | 3196.87ms | 83958 | 4890 | 945768 | 28614.5 | 0.184969 | 0.883996 | 3(Loss) | true |
| simdjson (ondemand) | 2562.92 | 0.0844098 | 3492.61ms | 83958 | 1280 | 890124 | 31241.2 | 0.0157369 | 0.965214 | 4(Loss) | true |
| Glaze | 2390.49 | 0.0530911 | 3690.33ms | 83958 | 4890 | 1.54634e+06 | 33494.7 | 0.136846 | 1.03489 | 5(Loss) | true |

----
### Discord Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 23217.6 | 0.0813294 | 390.155ms | 94370 | 40 | 397.549 | 3876.3 | 0.0318072 | 0.105864 | 1(Win) | true |
| Glaze | 5267.47 | 0.127852 | 1745.96ms | 94370 | 1280 | 610790 | 17085.7 | 0.0370879 | 0.469313 | 2(Loss) | true |
| simdjson (reflection) | 544.987 | 0.325999 | 8303.77ms | 94370 | 30 | 8.6946e+06 | 165138 | 0.205204 | 4.54172 | 3(Loss) | true |

----
### Discord Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 23806.9 | 0.137979 | 379.653ms | 94370 | 4890 | 133044 | 3780.34 | 0.0580863 | 0.103258 | 1(Win) | true |
| Glaze | 5682.8 | 0.0656366 | 1586.32ms | 94370 | 4890 | 528378 | 15837 | 0.207729 | 0.434929 | 2(Loss) | true |
| simdjson (reflection) | 569.463 | 0.0684717 | 8101.14ms | 94370 | 1280 | 1.49889e+07 | 158041 | 0.00159475 | 4.34667 | 3(Loss) | true |

----
### Github Events Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2152.62 | 0.096304 | 2420.1ms | 53331 | 2560 | 1.32542e+06 | 23627.2 | 0.314496 | 1.14882 | 1(Win) | true |
| simdjson (reflection) | 1885.06 | 0.0634709 | 2727.45ms | 53331 | 4890 | 1.43406e+06 | 26980.7 | 0.108731 | 1.31205 | 2(Loss) | true |
| Jsonifier (two-stage) | 1808.43 | 0.119969 | 2760.76ms | 53331 | 1280 | 1.45715e+06 | 28124.1 | 0.0628541 | 1.36757 | 3(Loss) | true |
| Glaze | 1542.15 | 0.105921 | 3354.9ms | 53331 | 2560 | 3.12402e+06 | 32980.2 | 0.134802 | 1.60406 | 4(Loss) | true |
| simdjson (ondemand) | 1341.15 | 0.207557 | 3822.78ms | 53331 | 320 | 1.98257e+06 | 37922.8 | 0.149973 | 1.84475 | 5(Loss) | true |

----
### Github Events Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2943.17 | 0.0860862 | 2114.3ms | 53331 | 2560 | 566546 | 17280.8 | 0.0332646 | 0.83994 | 1(Win) | true |
| Jsonifier (two-stage) | 2391.14 | 0.408086 | 2524.62ms | 53331 | 160 | 1.20552e+06 | 21270.4 | 0.0866945 | 1.03414 | 2(Loss) | true |
| simdjson (reflection) | 2019.22 | 0.0842145 | 3019.01ms | 53331 | 4890 | 2.20026e+06 | 25188.1 | 0.178132 | 1.22469 | 3(Loss) | true |
| Glaze | 1875.18 | 0.0895967 | 3256.16ms | 53331 | 4890 | 2.8878e+06 | 27123 | 1.06278 | 1.31901 | 4(Loss) | true |
| simdjson (ondemand) | 1487.96 | 0.344692 | 3934.27ms | 53331 | 80 | 1.11053e+06 | 34181.3 | 0.17199 | 1.66265 | 5(Loss) | true |

----
### Github Events Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 15343.1 | 0.110964 | 369.289ms | 58581 | 30 | 489.752 | 3641.2 | 0.00183093 | 0.160146 | 1(Win) | true |
| simdjson (reflection) | 11371.1 | 0.0585856 | 498.259ms | 58581 | 30 | 248.547 | 4913.07 | 0.0346136 | 0.216616 | 2(Loss) | true |
| Glaze | 6663.85 | 0.148029 | 837.12ms | 58581 | 40 | 6160.5 | 8383.62 | 0.198901 | 0.370352 | 3(Loss) | true |

----
### Github Events Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 15329.2 | 0.129234 | 367.236ms | 58581 | 4890 | 108478 | 3644.5 | 0.0566656 | 0.160363 | 1(Win) | true |
| simdjson (reflection) | 11449.1 | 0.0360003 | 496.321ms | 58581 | 80 | 246.873 | 4879.61 | 0.17772 | 0.215149 | 2(Loss) | true |
| Glaze | 7762.54 | 0.170913 | 743.634ms | 58581 | 1280 | 193672 | 7197.02 | 0.137115 | 0.317807 | 3(Loss) | true |

----
### Github Events Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2271.79 | 0.227878 | 2806.49ms | 65103 | 640 | 2.48227e+06 | 27329.6 | 0.469447 | 1.08875 | 1(Win) | true |
| simdjson (reflection) | 2248.19 | 0.308064 | 2686.35ms | 65103 | 160 | 1.15807e+06 | 27616.4 | 0.00887075 | 1.10016 | 2(Loss) | true |
| Jsonifier (two-stage) | 1997.46 | 0.063425 | 3137.34ms | 65103 | 4890 | 1.90054e+06 | 31083.1 | 0.101932 | 1.23823 | 3(Loss) | true |
| Glaze | 1853.44 | 0.0866854 | 3379.71ms | 65103 | 2560 | 2.15862e+06 | 33498.3 | 0.133187 | 1.33476 | 4(Loss) | true |
| simdjson (ondemand) | 1591.56 | 0.0856939 | 3911.01ms | 65103 | 2560 | 2.86085e+06 | 39010.1 | 0.103415 | 1.55455 | 5(Loss) | true |

----
### Github Events Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2903.18 | 0.342984 | 2639.04ms | 65103 | 160 | 860835 | 21385.9 | 0.038124 | 0.851743 | 1(Win) | true |
| simdjson (reflection) | 2512.86 | 0.197324 | 2979.45ms | 65103 | 4890 | 1.16235e+07 | 24707.8 | 0.00999015 | 0.984165 | 2(Loss) | true |
| Jsonifier (two-stage) | 2461.41 | 0.225834 | 2917.93ms | 65103 | 320 | 1.0384e+06 | 25224.2 | 0.219482 | 1.00475 | 3(Loss) | true |
| Glaze | 2005.6 | 0.249788 | 3122.71ms | 65103 | 320 | 1.9134e+06 | 30956.9 | 0.198035 | 1.23343 | 4(Loss) | true |
| simdjson (ondemand) | 1773.65 | 0.062773 | 3958.77ms | 65103 | 4890 | 2.36114e+06 | 35005.3 | 0.166638 | 1.39485 | 5(Loss) | true |

----
### Github Events Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 17966.2 | 0.11148 | 417.257ms | 78778 | 30 | 651.954 | 4181.67 | 0.00797067 | 0.136878 | 1(Win) | true |
| Glaze | 5434.46 | 0.154163 | 1402.46ms | 78778 | 2560 | 1.16279e+06 | 13824.5 | 0.0932952 | 0.454715 | 2(Loss) | true |
| simdjson (reflection) | 679.352 | 0.172366 | 5680.29ms | 78778 | 160 | 5.81361e+06 | 110589 | 0.152361 | 3.643 | 3(Loss) | true |

----
### Github Events Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 18604.9 | 0.0956929 | 411.512ms | 78778 | 30 | 447.955 | 4038.1 | 0.0247703 | 0.132157 | 1(Win) | true |
| Glaze | 6034.26 | 0.309972 | 1258.83ms | 78778 | 320 | 476601 | 12450.3 | 0.205645 | 0.409382 | 2(Loss) | true |
| simdjson (reflection) | 704.06 | 0.108238 | 5493.07ms | 78778 | 640 | 8.53751e+06 | 106708 | 0.131125 | 3.51532 | 3(Loss) | true |

----
### Google Maps Response Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2012.49 | 0.112351 | 563.531ms | 11812 | 4890 | 193395 | 5597.45 | 0.154711 | 1.22453 | 1(Win) | true |
| Jsonifier (two-stage) | 1921.25 | 0.0725371 | 594.012ms | 11812 | 40 | 723.538 | 5863.27 | 0.190957 | 1.28315 | 2(Loss) | true |
| Glaze | 1716.59 | 0.0984177 | 711.141ms | 11812 | 4890 | 203971 | 6562.3 | 0.0494 | 1.43662 | 3(Loss) | true |
| simdjson (reflection) | 1542.06 | 0.104608 | 736.226ms | 11812 | 4890 | 285550 | 7305.05 | 0.00289878 | 1.59985 | 4(Loss) | true |
| simdjson (ondemand) | 1230.65 | 0.0934022 | 919.971ms | 11812 | 4890 | 357439 | 9153.55 | 0.214193 | 2.00607 | 5(Loss) | true |

----
### Google Maps Response Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2218.09 | 0.0619122 | 550.333ms | 11812 | 30 | 296.593 | 5078.6 | 0.507956 | 1.11069 | 1(Win) | true |
| Jsonifier (two-stage) | 2042.66 | 0.169087 | 587.752ms | 11812 | 2560 | 222595 | 5514.77 | 0.34559 | 1.20631 | 2(Loss) | true |
| Glaze | 1871.81 | 0.272149 | 641.8ms | 11812 | 640 | 171679 | 6018.13 | 0.207955 | 1.31709 | 3(Loss) | true |
| simdjson (reflection) | 1543.04 | 0.127512 | 788.136ms | 11812 | 2560 | 221839 | 7300.41 | 0.130382 | 1.59864 | 4(Loss) | true |
| simdjson (ondemand) | 1338.19 | 0.0905066 | 896.527ms | 11812 | 40 | 2321.84 | 8417.95 | 0.155181 | 1.8445 | 5(Loss) | true |

----
### Google Maps Response Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 15842.1 | 0.0720113 | 74.5475ms | 11812 | 160 | 41.9512 | 711.069 | 0.120563 | 0.150342 | 1(Win) | true |
| simdjson (reflection) | 11937.2 | 0.0636669 | 97.7342ms | 11812 | 160 | 57.7553 | 943.675 | 0.0661866 | 0.201898 | 2(Loss) | true |
| Glaze | 3785.09 | 0.0867627 | 302.935ms | 11812 | 30 | 200.024 | 2976.1 | 0.0805775 | 0.648372 | 3(Loss) | true |

----
### Google Maps Response Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 16896.6 | 0.0758655 | 69.6371ms | 11812 | 640 | 163.726 | 666.691 | 0.103951 | 0.140695 | 1(Win) | true |
| simdjson (reflection) | 12042.6 | 0.0274826 | 98.302ms | 11812 | 640 | 42.2965 | 935.416 | 0.0100213 | 0.19981 | 2(Loss) | true |
| Glaze | 4158.48 | 0.156827 | 274.492ms | 11812 | 40 | 721.907 | 2708.88 | 0.0298491 | 0.589576 | 3(Loss) | true |

----
### Google Maps Response Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3299.49 | 0.0686085 | 742.49ms | 25388 | 40 | 1013.87 | 7338.07 | 0.258142 | 0.747569 | 1(Win) | true |
| Jsonifier (two-stage) | 3177.26 | 0.0975281 | 765.489ms | 25388 | 4890 | 270097 | 7620.36 | 0.0895083 | 0.776515 | 2(Loss) | true |
| simdjson (reflection) | 2965.33 | 0.144174 | 823.871ms | 25388 | 30 | 4157.24 | 8165 | 0.215904 | 0.832187 | 3(Loss) | true |
| Glaze | 2546.65 | 0.122736 | 955.739ms | 25388 | 4890 | 665840 | 9507.33 | 0.085643 | 0.969561 | 4(Loss) | true |
| simdjson (ondemand) | 2457.43 | 0.0898911 | 994.635ms | 25388 | 30 | 2353.15 | 9852.53 | 0.0680491 | 1.00488 | 5(Loss) | true |

----
### Google Maps Response Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3543.13 | 0.337223 | 723.867ms | 25388 | 320 | 169929 | 6833.48 | 0.0833451 | 0.696038 | 1(Win) | true |
| Jsonifier (two-stage) | 3403.22 | 0.0972189 | 752.579ms | 25388 | 4890 | 233930 | 7114.39 | 0.0698309 | 0.724651 | 2(Loss) | true |
| simdjson (reflection) | 3117.93 | 0.0492191 | 823.61ms | 25388 | 30 | 438.24 | 7765.37 | 0.0338998 | 0.791256 | 3(Loss) | true |
| Glaze | 2628.68 | 0.0573413 | 967.525ms | 25388 | 40 | 1115.77 | 9210.65 | 0.27411 | 0.939201 | 4(Loss) | true |
| simdjson (ondemand) | 2613.08 | 0.126172 | 967.943ms | 25388 | 2560 | 349877 | 9265.63 | 0.176652 | 0.944825 | 5(Loss) | true |

----
### Google Maps Response Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 32614.3 | 0.247162 | 93.895ms | 31235 | 4890 | 24919.4 | 913.341 | 0.167023 | 0.0737867 | 1(Win) | true |
| Glaze | 5736.74 | 0.082892 | 529.496ms | 31235 | 30 | 555.776 | 5192.5 | 0.115418 | 0.429457 | 2(Loss) | true |
| simdjson (reflection) | 597.354 | 0.181314 | 5086.47ms | 31235 | 160 | 1.30798e+06 | 49866.6 | 0.0699628 | 4.14253 | 3(Loss) | true |

----
### Google Maps Response Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 34680.5 | 0.0608175 | 89.0617ms | 31235 | 640 | 174.643 | 858.928 | 0.0994231 | 0.0692132 | 1(Win) | true |
| Glaze | 6277.97 | 0.0432153 | 480.743ms | 31235 | 40 | 168.182 | 4744.85 | 0.098801 | 0.392304 | 2(Loss) | true |
| simdjson (reflection) | 592.607 | 0.220754 | 5223.56ms | 31235 | 320 | 3.94018e+06 | 50266.1 | 0.121358 | 4.17564 | 3(Loss) | true |

----
### Instruments Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2785.77 | 0.152945 | 3726.86ms | 108313 | 320 | 1.02918e+06 | 37079.6 | 0.384861 | 0.888111 | 1(Win) | true |
| Jsonifier (two-stage) | 2272.41 | 0.0873652 | 4560.09ms | 108313 | 1280 | 2.0187e+06 | 45456.2 | 0.0247035 | 1.08886 | 2(Loss) | true |
| Glaze | 1672.61 | 0.0982419 | 6113ms | 108313 | 640 | 2.35585e+06 | 61757.1 | 0.0817986 | 1.47952 | 3(Loss) | true |
| simdjson (reflection) | 1647.02 | 0.119344 | 6199.5ms | 108313 | 640 | 3.58547e+06 | 62716.5 | 0.133344 | 1.50253 | 4(Loss) | true |
| simdjson (ondemand) | 1268.21 | 0.0822717 | 8258.31ms | 108313 | 1280 | 5.74761e+06 | 81449.5 | 0.28924 | 1.95159 | 5(Loss) | true |

----
### Instruments Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3121.18 | 0.0798296 | 3557.29ms | 108313 | 2560 | 1.78686e+06 | 33094.9 | 0.0519082 | 0.792606 | 1(Win) | true |
| Jsonifier (two-stage) | 2508.8 | 0.097008 | 4213.63ms | 108313 | 1280 | 2.042e+06 | 41173.3 | 0.0329281 | 0.986192 | 2(Loss) | true |
| Glaze | 1863.41 | 0.0531445 | 5718.58ms | 108313 | 2560 | 2.22179e+06 | 55433.5 | 0.0676254 | 1.32803 | 3(Loss) | true |
| simdjson (reflection) | 1764.92 | 0.0514842 | 6104.93ms | 108313 | 2560 | 2.32433e+06 | 58526.9 | 0.261122 | 1.40217 | 4(Loss) | true |
| simdjson (ondemand) | 1339.24 | 0.245626 | 8097.82ms | 108313 | 80 | 2.87135e+06 | 77129.9 | 0.0945237 | 1.84805 | 5(Loss) | true |

----
### Instruments Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 23557.9 | 0.0399832 | 460.836ms | 108313 | 80 | 245.886 | 4384.75 | 0.0592613 | 0.104499 | 1(Win) | true |
| simdjson (reflection) | 14305.6 | 0.0261768 | 729.548ms | 108313 | 80 | 285.807 | 7220.62 | 0.0522535 | 0.172405 | 2(Loss) | true |
| Glaze | 2695.2 | 0.113652 | 3880.34ms | 108313 | 640 | 1.21427e+06 | 38325.7 | 0.0586851 | 0.917984 | 3(Loss) | true |

----
### Instruments Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 23127.7 | 0.0368152 | 455.659ms | 108313 | 80 | 216.294 | 4466.31 | 0.0534272 | 0.106411 | 1(Win) | true |
| simdjson (reflection) | 14422.6 | 0.0380476 | 725.388ms | 108313 | 40 | 297.023 | 7162.05 | 0.260612 | 0.171043 | 2(Loss) | true |
| Glaze | 2794.49 | 0.0940697 | 3800.04ms | 108313 | 1280 | 1.54763e+06 | 36963.9 | 0.0837348 | 0.885349 | 3(Loss) | true |

----
### Instruments Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3599.5 | 0.19933 | 5023.63ms | 183677 | 160 | 1.50553e+06 | 48664.6 | 0.00384021 | 0.687457 | 1(Win) | true |
| Jsonifier (two-stage) | 3509.47 | 0.209289 | 4995.12ms | 183677 | 1280 | 1.39678e+07 | 49912.9 | 0.00786275 | 0.705092 | 2(Loss) | true |
| simdjson (reflection) | 2678.91 | 0.0452851 | 6591.31ms | 183677 | 4890 | 4.28759e+06 | 65387.9 | 0.309402 | 0.923822 | 3(Loss) | true |
| Glaze | 2224.55 | 0.315705 | 7689.93ms | 183677 | 30 | 1.854e+06 | 78743.3 | 0.116868 | 1.11257 | 4(Loss) | true |
| simdjson (ondemand) | 2031.23 | 0.183175 | 8961.82ms | 183677 | 320 | 7.98496e+06 | 86237.4 | 0.00143864 | 1.21851 | 5(Loss) | true |

----
### Instruments Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 3796.36 | 0.267941 | 4845.03ms | 183677 | 80 | 1.22276e+06 | 46141 | 0.109436 | 0.651771 | 1(Win) | true |
| Jsonifier | 3760.37 | 0.144804 | 4845.63ms | 183677 | 640 | 2.91198e+06 | 46582.7 | 0.0262237 | 0.658014 | 2(Loss) | true |
| simdjson (reflection) | 2724.07 | 0.0788074 | 6764.09ms | 183677 | 1280 | 3.28714e+06 | 64303.9 | 0.0814084 | 0.908498 | 3(Loss) | true |
| Glaze | 2457.72 | 0.116816 | 7379.57ms | 183677 | 320 | 2.21819e+06 | 71272.7 | 0.0991237 | 1.007 | 4(Loss) | true |
| simdjson (ondemand) | 2046.73 | 0.222614 | 8518.33ms | 183677 | 160 | 5.80783e+06 | 85584.3 | 0.111037 | 1.20927 | 5(Loss) | true |

----
### Instruments Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 39222.9 | 0.0738865 | 560.635ms | 213963 | 40 | 591.003 | 5202.35 | 0.0747015 | 0.0628199 | 1(Win) | true |
| Glaze | 3774.11 | 0.15173 | 5505.92ms | 213963 | 320 | 2.15349e+06 | 54066 | 0.0851189 | 0.655662 | 2(Loss) | true |
| simdjson (reflection) | 542.215 | 0.188437 | 9670.82ms | 213963 | 40 | 2.01152e+07 | 376328 | 0.0952183 | 4.56565 | 3(Loss) | true |

----
### Instruments Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 39906.5 | 0.0384791 | 521.316ms | 213963 | 40 | 154.846 | 5113.23 | 0.0683336 | 0.0617235 | 1(Win) | true |
| Glaze | 4107.06 | 0.0836936 | 4977.77ms | 213963 | 4890 | 8.4549e+06 | 49683 | 0.0128222 | 0.602507 | 2(Loss) | true |
| simdjson (reflection) | 522.469 | 0.18634 | 9826.1ms | 213963 | 160 | 8.47404e+07 | 390552 | 0.200233 | 4.7382 | 3(Loss) | true |

----
### Marine IK Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 807.893 | 0.0852535 | 6491.45ms | 1834197 | 30 | 1.02219e+08 | 2.16517e+06 | 0.696909 | 3.06446 | 1(Win) | true |
| Jsonifier (two-stage) | 797.498 | 0.0807133 | 6957.57ms | 1834197 | 30 | 9.40253e+07 | 2.19339e+06 | 0.632625 | 3.10432 | 2(Loss) | true |
| simdjson (reflection) | 687.428 | 0.0866123 | 7905.12ms | 1834197 | 30 | 1.4572e+08 | 2.54459e+06 | 0.100013 | 3.60149 | 3(Loss) | true |
| Glaze | 667.021 | 0.071988 | 8265.78ms | 1834197 | 40 | 1.42559e+08 | 2.62245e+06 | 0.128332 | 3.71169 | 4(Loss) | true |
| simdjson (ondemand) | 571.029 | 0.145132 | 9618.73ms | 1834197 | 160 | 3.16244e+09 | 3.06329e+06 | 0.563481 | 4.33547 | 5(Loss) | true |

----
### Marine IK Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 977.007 | 0.0985707 | 6308.12ms | 1834197 | 30 | 9.34359e+07 | 1.79039e+06 | 0.378811 | 2.53403 | 1(Win) | true |
| Jsonifier (two-stage) | 872.621 | 0.108084 | 6978.79ms | 1834197 | 160 | 7.5108e+08 | 2.00457e+06 | 0.996577 | 2.83713 | 2(Loss) | true |
| simdjson (reflection) | 768.833 | 0.0978109 | 7728.49ms | 1834197 | 80 | 3.9618e+08 | 2.27517e+06 | 0.0402654 | 3.22005 | 3(Loss) | true |
| Glaze | 731.831 | 0.132399 | 8420.98ms | 1834197 | 40 | 4.00588e+08 | 2.3902e+06 | 0.0809927 | 3.38297 | 4(Loss) | true |
| simdjson (ondemand) | 633.915 | 0.052166 | 9283.14ms | 1834197 | 80 | 1.65766e+08 | 2.7594e+06 | 0.135155 | 3.90546 | 5(Loss) | true |

----
### Marine IK Reverse Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1588.3 | 0.0436226 | 7355.23ms | 1922245 | 320 | 8.11201e+07 | 1.15419e+06 | 0.132255 | 1.55874 | 1(Win) | true |
| simdjson (reflection) | 1099.71 | 0.0412507 | 5228.62ms | 1922245 | 40 | 1.8914e+07 | 1.66698e+06 | 0.180206 | 2.25129 | 2(Loss) | true |
| Glaze | 957.894 | 0.0501534 | 5726.13ms | 1833577 | 30 | 2.5147e+07 | 1.8255e+06 | 0.0439358 | 2.5846 | 3(Loss) | true |

----
### Marine IK Reverse Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1448.09 | 0.0688466 | 7944.66ms | 1922245 | 320 | 2.43075e+08 | 1.26594e+06 | 0.0834474 | 1.70966 | 1(Win) | true |
| simdjson (reflection) | 1097.2 | 0.0331093 | 5235.5ms | 1922245 | 160 | 4.89627e+07 | 1.67079e+06 | 0.015971 | 2.25642 | 2(Loss) | true |
| Glaze | 957.249 | 0.0540737 | 5688.33ms | 1833577 | 80 | 7.80567e+07 | 1.82673e+06 | 0.0118053 | 2.58633 | 3(Loss) | true |

----
### Marine IK Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 2729.86 | 0.165922 | 8016.83ms | 7351818 | 30 | 5.44799e+08 | 2.56835e+06 | 0.574842 | 0.906852 | 1(Win) | true |
| Jsonifier | 2691.37 | 0.105204 | 8240.42ms | 7351818 | 160 | 1.20179e+09 | 2.60508e+06 | 0.179536 | 0.919875 | 2(Loss) | true |
| simdjson (reflection) | 2381.99 | 0.0886218 | 9067.79ms | 7351818 | 30 | 2.04132e+08 | 2.94343e+06 | 0.660573 | 1.03933 | 3(Loss) | true |
| simdjson (ondemand) | 2054.3 | 0.113273 | 5128.26ms | 7351818 | 30 | 4.48373e+08 | 3.41296e+06 | 0.142546 | 1.20507 | 4(Loss) | true |
| Glaze | 2007.17 | 0.191609 | 5257.03ms | 7351818 | 80 | 3.5838e+09 | 3.4931e+06 | 1.40289 | 1.23345 | 5(Loss) | true |

----
### Marine IK Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 3007.21 | 0.128797 | 8039.02ms | 7351818 | 40 | 3.60689e+08 | 2.33148e+06 | 0.306586 | 0.82324 | 1(Win) | true |
| Jsonifier | 2937.71 | 0.13528 | 8105.31ms | 7351818 | 40 | 4.16966e+08 | 2.38664e+06 | 0.350659 | 0.842738 | 2(Loss) | true |
| simdjson (reflection) | 2699.52 | 0.0965329 | 8838.25ms | 7351818 | 40 | 2.51436e+08 | 2.59722e+06 | 0.22233 | 0.917092 | 3(Loss) | true |
| simdjson (ondemand) | 2200.74 | 0.207601 | 5148.27ms | 7351818 | 80 | 3.49948e+09 | 3.18586e+06 | 1.50311 | 1.12492 | 4(Loss) | true |
| Glaze | 2094.53 | 0.0745546 | 5303.02ms | 7351818 | 80 | 4.98262e+08 | 3.34741e+06 | 0.192466 | 1.182 | 5(Loss) | true |

----
### Marine IK Reverse Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 7671.27 | 0.111029 | 7887.92ms | 10018896 | 80 | 1.5299e+08 | 1.24552e+06 | 0.1837 | 0.322727 | 1(Win) | true |
| Glaze | 3541.58 | 0.101968 | 8364.51ms | 9930228 | 160 | 1.18953e+09 | 2.67401e+06 | 0.303656 | 0.699038 | 2(Loss) | true |
| simdjson (reflection) | 236.9 | 0.201926 | 12102.7ms | 10018896 | 30 | 1.98984e+11 | 4.03325e+07 | 0.302802 | 10.4508 | 3(Loss) | true |

----
### Marine IK Reverse Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 7606.67 | 0.0850589 | 7965.49ms | 10018896 | 320 | 3.65292e+08 | 1.2561e+06 | 0.0784806 | 0.325451 | 1(Win) | true |
| Glaze | 3949.91 | 0.107251 | 7481.2ms | 9930228 | 40 | 2.64487e+08 | 2.39757e+06 | 0.0722657 | 0.62679 | 2(Loss) | true |
| simdjson (reflection) | 274.233 | 2.19382 | 10560.3ms | 10018896 | 30 | 1.75276e+13 | 3.48418e+07 | 0.0233781 | 9.02806 | 3(Loss) | true |

----
### Marine IK Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 910.532 | 0.0777464 | 6006.64ms | 1834197 | 40 | 8.92323e+07 | 1.9211e+06 | 0.136678 | 2.71902 | 1(Win) | true |
| Jsonifier (two-stage) | 813.827 | 0.145835 | 6704.26ms | 1834197 | 30 | 2.94761e+08 | 2.14938e+06 | 0.0319915 | 3.04212 | 2(Loss) | true |
| simdjson (reflection) | 695.508 | 0.0632085 | 7847.06ms | 1834197 | 80 | 2.02176e+08 | 2.51503e+06 | 0.360948 | 3.55963 | 3(Loss) | true |
| Glaze | 673.758 | 0.100715 | 8140.85ms | 1834197 | 40 | 2.73482e+08 | 2.59622e+06 | 1.14815 | 3.67457 | 4(Loss) | true |
| simdjson (ondemand) | 574.27 | 0.221188 | 9550.04ms | 1834197 | 160 | 7.26278e+09 | 3.046e+06 | 0.270189 | 4.31114 | 5(Loss) | true |

----
### Marine IK Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1022.26 | 0.105776 | 6037.01ms | 1834197 | 80 | 2.62075e+08 | 1.71113e+06 | 0.175595 | 2.42184 | 1(Win) | true |
| Jsonifier (two-stage) | 859.529 | 0.132563 | 7004.05ms | 1834197 | 30 | 2.1834e+08 | 2.0351e+06 | 2.22988 | 2.88037 | 2(Loss) | true |
| simdjson (reflection) | 785.429 | 0.0619556 | 7556.84ms | 1834197 | 80 | 1.5231e+08 | 2.2271e+06 | 0.0771721 | 3.15213 | 3(Loss) | true |
| Glaze | 726.14 | 0.39895 | 8237.29ms | 1834197 | 30 | 2.77083e+09 | 2.40894e+06 | 0.012159 | 3.40944 | 4(Loss) | true |
| simdjson (ondemand) | 634.891 | 0.0397383 | 9301.37ms | 1834197 | 80 | 9.58963e+07 | 2.75516e+06 | 0.463357 | 3.89938 | 5(Loss) | true |

----
### Marine IK Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1588.71 | 0.0556159 | 7307.08ms | 1922245 | 160 | 6.58937e+07 | 1.15389e+06 | 0.0121103 | 1.55833 | 1(Win) | true |
| simdjson (reflection) | 1047.7 | 0.0543377 | 5461.49ms | 1922245 | 80 | 7.23159e+07 | 1.74973e+06 | 0.141138 | 2.36303 | 2(Loss) | true |
| Glaze | 935.957 | 0.0817854 | 5974.52ms | 1833577 | 30 | 7.00421e+07 | 1.86829e+06 | 0.170543 | 2.64514 | 3(Loss) | true |

----
### Marine IK Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1595.48 | 0.0426404 | 7392.29ms | 1922245 | 40 | 9.60146e+06 | 1.14899e+06 | 0.140476 | 1.55169 | 1(Win) | true |
| simdjson (reflection) | 1090.79 | 0.0303453 | 5252.37ms | 1922245 | 80 | 2.0807e+07 | 1.68062e+06 | 0.080971 | 2.26969 | 2(Loss) | true |
| Glaze | 960.994 | 0.0525105 | 5824.74ms | 1833577 | 160 | 1.46073e+08 | 1.81961e+06 | 1.88292 | 2.57622 | 3(Loss) | true |

----
### Marine IK Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) STATISTICAL TIE | 2796.73 | 0.102843 | 7744.73ms | 7351818 | 80 | 5.31776e+08 | 2.50694e+06 | 1.18277 | 0.885161 | 1(Tie) | true |
| Jsonifier STATISTICAL TIE | 2776 | 0.369531 | 7889.69ms | 7351818 | 160 | 1.39371e+10 | 2.52566e+06 | 0.583281 | 0.891836 | 1(Tie) | true |
| simdjson (reflection) | 2416.84 | 0.205261 | 8971.52ms | 7351818 | 160 | 5.67317e+09 | 2.901e+06 | 1.10231 | 1.02436 | 3(Loss) | true |
| Glaze | 2035.56 | 0.106846 | 5189.89ms | 7351818 | 80 | 1.08351e+09 | 3.44439e+06 | 0.259067 | 1.21622 | 4(Loss) | true |
| simdjson (ondemand) | 1991.13 | 0.309906 | 5235.59ms | 7351818 | 40 | 4.76333e+09 | 3.52124e+06 | 1.44572 | 1.24332 | 5(Loss) | true |

----
### Marine IK Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 3121.69 | 0.0978636 | 7763.81ms | 7351818 | 40 | 1.93247e+08 | 2.24598e+06 | 0.138844 | 0.793076 | 1(Win) | true |
| Jsonifier | 3086.97 | 0.0717393 | 7938.55ms | 7351818 | 40 | 1.06194e+08 | 2.27124e+06 | 0.490189 | 0.802 | 2(Loss) | true |
| simdjson (reflection) | 2726.31 | 0.0635606 | 8733.65ms | 7351818 | 80 | 2.1375e+08 | 2.5717e+06 | 0.0454483 | 0.908082 | 3(Loss) | true |
| simdjson (ondemand) | 2256.98 | 0.113941 | 5038.28ms | 7351818 | 40 | 5.01139e+08 | 3.10647e+06 | 0.327132 | 1.09689 | 4(Loss) | true |
| Glaze | 2188.38 | 0.0753353 | 5232.09ms | 7351818 | 40 | 2.33024e+08 | 3.20385e+06 | 0.294357 | 1.13129 | 5(Loss) | true |

----
### Marine IK Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 7592.12 | 0.0479749 | 7999.93ms | 10018896 | 320 | 1.16652e+08 | 1.25851e+06 | 0.0976635 | 0.326077 | 1(Win) | true |
| Glaze | 3041.52 | 0.100947 | 9723.31ms | 9930228 | 80 | 7.90349e+08 | 3.11365e+06 | 0.248828 | 0.81392 | 2(Loss) | true |
| simdjson (reflection) | 388.889 | 0.286011 | 7375.96ms | 10018896 | 30 | 1.48141e+11 | 2.45694e+07 | 0.279089 | 6.36627 | 3(Loss) | true |

----
### Marine IK Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 7557.58 | 0.0544353 | 8077.27ms | 10018896 | 80 | 3.78901e+07 | 1.26426e+06 | 0.101108 | 0.327579 | 1(Win) | true |
| Glaze | 3954.65 | 0.106895 | 7468.12ms | 9930228 | 40 | 2.62104e+08 | 2.3947e+06 | 0.164674 | 0.626034 | 2(Loss) | true |
| simdjson (reflection) | 302.009 | 2.5168 | 9465.5ms | 10018896 | 30 | 1.90204e+13 | 3.16374e+07 | 0.216367 | 8.19774 | 3(Loss) | true |

----
### Random Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1499.43 | 0.0868379 | 7530.23ms | 461466 | 1280 | 8.31485e+07 | 293503 | 0.0628604 | 1.65094 | 1(Win) | true |
| Jsonifier (two-stage) | 1405.59 | 0.232503 | 8145.94ms | 461466 | 40 | 2.11974e+07 | 313099 | 0.0902951 | 1.76118 | 2(Loss) | true |
| simdjson (ondemand) | 1117.27 | 0.0991755 | 5100.81ms | 461466 | 320 | 4.88344e+07 | 393898 | 0.214138 | 2.21574 | 3(Loss) | true |
| simdjson (reflection) | 1099.28 | 0.126462 | 5100.92ms | 461466 | 80 | 2.05056e+07 | 400341 | 0.0895789 | 2.252 | 4(Loss) | true |
| Glaze | 1065.25 | 0.0502056 | 5294.35ms | 461466 | 640 | 2.75336e+07 | 413133 | 0.253273 | 2.32395 | 5(Loss) | true |

----
### Random Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2073.68 | 0.0888454 | 7136.3ms | 461466 | 640 | 2.27534e+07 | 212226 | 0.00237444 | 1.19376 | 1(Win) | true |
| Jsonifier (two-stage) | 1910.64 | 0.154606 | 7651.98ms | 461466 | 80 | 1.01453e+07 | 230336 | 0.0243563 | 1.29563 | 2(Loss) | true |
| simdjson (reflection) | 1526.39 | 0.0999308 | 8861.92ms | 461466 | 160 | 1.32822e+07 | 288320 | 0.0766728 | 1.62183 | 3(Loss) | true |
| simdjson (ondemand) | 1462.53 | 0.0585028 | 9093.15ms | 461466 | 1280 | 3.96673e+07 | 300908 | 0.0522286 | 1.69266 | 4(Loss) | true |
| Glaze | 1295.66 | 0.0794001 | 5140.1ms | 461466 | 640 | 4.655e+07 | 339664 | 0.100905 | 1.91066 | 5(Loss) | true |

----
### Random Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 17795.1 | 0.0941169 | 2486.89ms | 461466 | 2560 | 1.38692e+06 | 24730.8 | 0.0650754 | 0.138953 | 1(Win) | true |
| simdjson (reflection) | 10728 | 0.293511 | 4277.58ms | 461466 | 320 | 4.63916e+06 | 41022.3 | 0.203749 | 0.230621 | 2(Loss) | true |
| Glaze | 3787.94 | 0.0519133 | 5981.06ms | 461466 | 2560 | 9.31259e+06 | 116182 | 0.260916 | 0.653396 | 3(Loss) | true |

----
### Random Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 17749.1 | 0.120874 | 2576.5ms | 461466 | 2560 | 2.29949e+06 | 24795 | 0.257763 | 0.139252 | 1(Win) | true |
| simdjson (reflection) | 10427.8 | 0.426875 | 4286.52ms | 461466 | 80 | 2.59651e+06 | 42203.5 | 0.270158 | 0.237216 | 2(Loss) | true |
| Glaze | 3894.79 | 0.233698 | 5824.77ms | 461466 | 80 | 5.57843e+06 | 112994 | 1.08114 | 0.635516 | 3(Loss) | true |

----
### Random Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1948.95 | 0.127651 | 8776.24ms | 728486 | 160 | 3.3129e+07 | 356468 | 0.10186 | 1.27019 | 1(Win) | true |
| simdjson (reflection) | 1742.71 | 0.159971 | 5294.61ms | 728486 | 80 | 3.25359e+07 | 398653 | 0.665615 | 1.42054 | 2(Loss) | true |
| Jsonifier (two-stage) | 1622.46 | 0.156114 | 5106.01ms | 728486 | 40 | 1.78745e+07 | 428200 | 0.313391 | 1.52581 | 3(Loss) | true |
| simdjson (ondemand) | 1598.03 | 0.166497 | 5510.06ms | 728486 | 30 | 1.57183e+07 | 434747 | 0.302713 | 1.54915 | 4(Loss) | true |
| Glaze | 1400.31 | 0.0797694 | 6451.23ms | 728486 | 160 | 2.50602e+07 | 496131 | 0.27474 | 1.76791 | 5(Loss) | true |

----
### Random Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2792.2 | 0.200864 | 8490.52ms | 728486 | 40 | 9.99107e+06 | 248814 | 0.13435 | 0.88657 | 1(Win) | true |
| Jsonifier (two-stage) | 2373.46 | 0.204169 | 9204.18ms | 728486 | 40 | 1.42863e+07 | 292711 | 0.655402 | 1.043 | 2(Loss) | true |
| simdjson (reflection) | 2108 | 0.18379 | 9833.23ms | 728486 | 40 | 1.46759e+07 | 329572 | 0.0451746 | 1.17435 | 3(Loss) | true |
| simdjson (ondemand) | 2082.85 | 0.0976641 | 5043.53ms | 728486 | 320 | 3.39583e+07 | 333552 | 0.115037 | 1.18854 | 4(Loss) | true |
| Glaze | 1536.96 | 0.150134 | 6500.49ms | 728486 | 40 | 1.84221e+07 | 452022 | 1.24301 | 1.61071 | 5(Loss) | true |

----
### Random Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 26203.2 | 0.0724423 | 3026.73ms | 837491 | 4890 | 2.38422e+06 | 30480.8 | 0.453096 | 0.0943924 | 1(Win) | true |
| Glaze | 3733.58 | 0.0565344 | 5465.63ms | 837491 | 1280 | 1.87217e+07 | 213922 | 0.0992999 | 0.662997 | 2(Loss) | true |
| simdjson (reflection) | 561.48 | 0.103137 | 9034.76ms | 837491 | 160 | 3.44379e+08 | 1.42248e+06 | 0.04124 | 4.40928 | 3(Loss) | true |

----
### Random Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 26544.1 | 0.116469 | 3021.87ms | 837491 | 1280 | 1.57201e+06 | 30089.3 | 0.00695796 | 0.0931745 | 1(Win) | true |
| Glaze | 4193.27 | 0.178828 | 9857.29ms | 837491 | 80 | 9.28148e+06 | 190470 | 0.102326 | 0.590331 | 2(Loss) | true |
| simdjson (reflection) | 545.975 | 0.096023 | 9200.84ms | 837491 | 40 | 7.89269e+07 | 1.46288e+06 | 0.207175 | 4.5345 | 3(Loss) | true |

----
### Twitter Partial Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Partial%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Partial%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 9644.1 | 0.0819442 | 4643.73ms | 466906 | 2560 | 3.66448e+06 | 46170.8 | 0.339176 | 0.256536 | 1(Win) | true |
| Jsonifier (two-stage) | 9597.85 | 0.188323 | 4629.48ms | 466906 | 2560 | 1.95416e+07 | 46393.3 | 0.185966 | 0.257779 | 2(Loss) | true |
| simdjson (ondemand) | 7843.03 | 0.0618957 | 5723.65ms | 466906 | 2560 | 3.1612e+06 | 56773.5 | 0.295465 | 0.31547 | 3(Loss) | true |
| simdjson (reflection) | 7691.92 | 0.170672 | 5780.43ms | 466906 | 2560 | 2.49892e+07 | 57888.8 | 0.0440481 | 0.321672 | 4(Loss) | true |
| Glaze | 3043.05 | 0.116243 | 7456.86ms | 466906 | 320 | 9.25822e+06 | 146326 | 0.0381807 | 0.813442 | 5(Loss) | true |

----
### Twitter Partial Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Partial%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Partial%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 9782.75 | 0.226561 | 4643.88ms | 466906 | 640 | 6.80592e+06 | 45516.5 | 0.170069 | 0.252922 | 1(Win) | true |
| Jsonifier (two-stage) | 9572.2 | 0.309394 | 4588.85ms | 466906 | 160 | 3.3142e+06 | 46517.7 | 0.332981 | 0.258485 | 2(Loss) | true |
| simdjson (ondemand) | 7973.34 | 0.139982 | 5737.39ms | 466906 | 1280 | 7.82226e+06 | 55845.6 | 0.559001 | 0.310338 | 3(Loss) | true |
| simdjson (reflection) | 7862.2 | 0.221921 | 5795.75ms | 466906 | 160 | 2.52749e+06 | 56635.1 | 0.035555 | 0.314697 | 4(Loss) | true |
| Glaze | 3246.27 | 0.119827 | 7252.69ms | 466906 | 640 | 1.72894e+07 | 137165 | 0.0266999 | 0.762518 | 5(Loss) | true |

----
### Twitter Partial Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Partial%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Partial%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 10089.5 | 0.144213 | 6030.24ms | 631514 | 640 | 4.74257e+06 | 59691.3 | 0.0916718 | 0.245224 | 1(Win) | true |
| Jsonifier | 10014.8 | 0.279663 | 6044.94ms | 631514 | 160 | 4.52553e+06 | 60136.7 | 0.179851 | 0.247071 | 2(Loss) | true |
| simdjson (ondemand) STATISTICAL TIE | 8764.93 | 0.0620382 | 6899.49ms | 631514 | 2560 | 4.65188e+06 | 68712.3 | 0.243478 | 0.282309 | 3(Tie) | true |
| simdjson (reflection) STATISTICAL TIE | 8755.02 | 0.145288 | 6963.98ms | 631514 | 320 | 3.19638e+06 | 68790.1 | 0.0239963 | 0.282617 | 3(Tie) | true |
| Glaze | 3714.75 | 0.0464066 | 8282.13ms | 631514 | 2560 | 1.44913e+07 | 162126 | 0.145028 | 0.666368 | 5(Loss) | true |

----
### Twitter Partial Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Partial%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Partial%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 10272 | 0.117027 | 5979.79ms | 631514 | 640 | 3.01307e+06 | 58631.1 | 0.0388774 | 0.240893 | 1(Win) | true |
| Jsonifier | 10200.5 | 0.13735 | 6025.5ms | 631514 | 640 | 4.20881e+06 | 59042.1 | 0.488845 | 0.242584 | 2(Loss) | true |
| simdjson (ondemand) | 8638.56 | 0.0599115 | 7011.89ms | 631514 | 2560 | 4.46626e+06 | 69717.5 | 0.114251 | 0.286472 | 3(Loss) | true |
| simdjson (reflection) | 8601.25 | 0.105603 | 7076.83ms | 631514 | 1280 | 6.99856e+06 | 70019.9 | 0.180453 | 0.287644 | 4(Loss) | true |
| Glaze | 3710.39 | 0.0403833 | 8290.89ms | 631514 | 2560 | 1.09994e+07 | 162317 | 0.11501 | 0.667137 | 5(Loss) | true |

----
### Twitter Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1883.98 | 0.0990301 | 5868.04ms | 466906 | 320 | 1.75304e+07 | 236349 | 0.194873 | 1.31395 | 1(Win) | true |
| simdjson (reflection) STATISTICAL TIE | 1658.4 | 0.46809 | 6967.66ms | 466906 | 30 | 4.7387e+07 | 268497 | 0.277949 | 1.49268 | 2(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 1650.33 | 0.092829 | 6738.47ms | 466906 | 320 | 2.00739e+07 | 269810 | 0.157579 | 1.49986 | 2(Tie) | true |
| Glaze | 1558.25 | 0.14169 | 7400.08ms | 466906 | 80 | 1.31146e+07 | 285754 | 0.134048 | 1.58863 | 4(Loss) | true |
| simdjson (ondemand) | 972.067 | 0.0845287 | 5825.03ms | 466906 | 320 | 4.7976e+07 | 458071 | 0.0982076 | 2.54675 | 5(Loss) | true |

----
### Twitter Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2410.04 | 0.256846 | 5391.12ms | 466906 | 40 | 9.00769e+06 | 184759 | 0.123855 | 1.02705 | 1(Win) | true |
| Jsonifier (two-stage) | 2022.7 | 0.291462 | 6526.4ms | 466906 | 80 | 3.29343e+07 | 220139 | 0.251157 | 1.22377 | 2(Loss) | true |
| simdjson (reflection) | 1947.28 | 0.0636941 | 6470.77ms | 466906 | 1280 | 2.71527e+07 | 228666 | 0.025706 | 1.27122 | 3(Loss) | true |
| Glaze | 1932.17 | 0.0572149 | 6524.54ms | 466906 | 1280 | 2.22534e+07 | 230454 | 0.183186 | 1.28117 | 4(Loss) | true |
| simdjson (ondemand) | 1095.84 | 0.120413 | 5559.91ms | 466906 | 160 | 3.83029e+07 | 406333 | 0.15603 | 2.25908 | 5(Loss) | true |

----
### Twitter Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 12894 | 0.111283 | 3524.16ms | 475954 | 1280 | 1.96435e+06 | 35202.8 | 0.133339 | 0.191832 | 1(Win) | true |
| simdjson (reflection) | 10069.1 | 0.13184 | 4540.44ms | 475954 | 1280 | 4.5212e+06 | 45079 | 0.0736998 | 0.245707 | 2(Loss) | true |
| Glaze | 6142.16 | 0.233999 | 7478.57ms | 475954 | 160 | 4.7845e+06 | 73899.9 | 0.125553 | 0.402895 | 3(Loss) | true |

----
### Twitter Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 12807.9 | 0.254406 | 3603.08ms | 475954 | 160 | 1.30062e+06 | 35439.5 | 0.00340381 | 0.193096 | 1(Win) | true |
| simdjson (reflection) | 10067.1 | 0.0698953 | 4524.65ms | 475954 | 4890 | 4.85655e+06 | 45088 | 0.0427971 | 0.245758 | 2(Loss) | true |
| Glaze | 7100.49 | 0.130807 | 6456.08ms | 475954 | 640 | 4.475e+06 | 63925.9 | 0.000168653 | 0.348502 | 3(Loss) | true |

----
### Twitter Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2376.57 | 0.0933869 | 6494.12ms | 631514 | 320 | 1.79221e+07 | 253416 | 0.130366 | 1.0416 | 1(Win) | true |
| simdjson (reflection) | 2272.07 | 0.22884 | 6883.83ms | 631514 | 30 | 1.10385e+07 | 265071 | 0.411497 | 1.08953 | 2(Loss) | true |
| Jsonifier (two-stage) | 2112.09 | 0.249278 | 7310.01ms | 631514 | 30 | 1.51576e+07 | 285149 | 0.131198 | 1.17204 | 3(Loss) | true |
| Glaze | 1764.85 | 0.136451 | 8566.14ms | 631514 | 160 | 3.46918e+07 | 341253 | 0.293503 | 1.40269 | 4(Loss) | true |
| simdjson (ondemand) | 1320.49 | 0.132428 | 5865.27ms | 631514 | 640 | 2.33474e+08 | 456088 | 0.296881 | 1.87476 | 5(Loss) | true |

----
### Twitter Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2806.83 | 0.0622409 | 6189.41ms | 631514 | 640 | 1.14148e+07 | 214569 | 0.127295 | 0.881922 | 1(Win) | true |
| simdjson (reflection) | 2543.84 | 0.093056 | 6798.85ms | 631514 | 1280 | 6.21274e+07 | 236751 | 0.455942 | 0.973114 | 2(Loss) | true |
| Jsonifier (two-stage) | 2523.9 | 0.11614 | 6661.8ms | 631514 | 160 | 1.22887e+07 | 238623 | 0.441706 | 0.980791 | 3(Loss) | true |
| Glaze | 2239.97 | 0.138723 | 7855.22ms | 631514 | 80 | 1.11294e+07 | 268869 | 0.069558 | 1.10514 | 4(Loss) | true |
| simdjson (ondemand) | 1473.84 | 0.177317 | 5444.79ms | 631514 | 80 | 4.20006e+07 | 408631 | 0.408356 | 1.67969 | 5(Loss) | true |

----
### Twitter Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 17169.1 | 0.197668 | 3934.52ms | 716365 | 640 | 3.95936e+06 | 39791.1 | 0.0388821 | 0.144101 | 1(Win) | true |
| Glaze | 4667.48 | 0.0769212 | 7686.27ms | 716365 | 640 | 8.1129e+06 | 146370 | 0.0468499 | 0.5303 | 2(Loss) | true |
| simdjson (reflection) | 598.196 | 0.0629017 | 7148.58ms | 716365 | 80 | 4.12854e+07 | 1.14207e+06 | 0.616128 | 4.13865 | 3(Loss) | true |

----
### Twitter Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 17552.7 | 0.103521 | 3970.25ms | 716365 | 1280 | 2.07803e+06 | 38921.7 | 0.0202931 | 0.140933 | 1(Win) | true |
| Glaze | 5101.57 | 0.295909 | 6731.61ms | 716365 | 30 | 4.71086e+06 | 133916 | 0.132445 | 0.485189 | 2(Loss) | true |
| simdjson (reflection) | 606.962 | 0.114212 | 7150.12ms | 716365 | 80 | 1.32209e+08 | 1.12557e+06 | 0.974256 | 4.07891 | 3(Loss) | true |

----
### Apache Builds Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2707.78 | 0.044124 | 95.6405ms | 2632 | 640 | 107.072 | 926.986 | 0.137901 | 0.888784 | 1(Win) | true |
| Jsonifier (two-stage) | 2485.1 | 0.0841094 | 104.828ms | 2632 | 40 | 28.8692 | 1010.05 | 0.00824974 | 0.969054 | 2(Loss) | true |
| simdjson (reflection) | 1948.89 | 0.127184 | 132.219ms | 2632 | 40 | 107.331 | 1287.95 | 0.133465 | 1.24269 | 3(Loss) | true |
| simdjson (ondemand) | 1812.35 | 0.123273 | 142.292ms | 2632 | 160 | 466.383 | 1384.98 | 0.0808426 | 1.34014 | 4(Loss) | true |
| Glaze | 1622.54 | 0.393869 | 157.674ms | 2632 | 30 | 1113.79 | 1547 | 0.278732 | 1.50081 | 5(Loss) | true |

----
### Apache Builds Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3087.8 | 0.133115 | 91.7634ms | 2632 | 30 | 35.1276 | 812.9 | 0.00410071 | 0.777026 | 1(Win) | true |
| Jsonifier (two-stage) | 2843.95 | 0.0689894 | 97.591ms | 2632 | 80 | 29.6608 | 882.6 | 0.00283262 | 0.844833 | 2(Loss) | true |
| simdjson (ondemand) | 2175.61 | 0.122292 | 125.602ms | 2632 | 160 | 318.512 | 1153.73 | 0.00162519 | 1.11227 | 3(Loss) | true |
| simdjson (reflection) | 2165.27 | 0.0476684 | 126.296ms | 2632 | 320 | 97.7147 | 1159.24 | 0.107945 | 1.11698 | 4(Loss) | true |
| Glaze | 1841.24 | 0.112012 | 146.362ms | 2632 | 40 | 93.2692 | 1363.25 | 0.0893272 | 1.31943 | 5(Loss) | true |

----
### Apache Builds Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 13951.8 | 0.0520838 | 20.5081ms | 2632 | 1280 | 11.239 | 179.91 | 0.00130272 | 0.150985 | 1(Win) | true |
| simdjson (reflection) | 9007.97 | 0.219407 | 30.4101ms | 2632 | 40 | 14.9513 | 278.65 | 0.101784 | 0.249601 | 2(Loss) | true |
| Glaze | 4341.81 | 0.0786064 | 61.1726ms | 2632 | 320 | 66.0838 | 578.116 | 0.0957689 | 0.543739 | 3(Loss) | true |

----
### Apache Builds Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 15597.3 | 0.0675624 | 18.6892ms | 2632 | 1280 | 15.1319 | 160.93 | 0.0873066 | 0.132589 | 1(Win) | true |
| simdjson (reflection) | 9857.97 | 0.0772641 | 28.2481ms | 2632 | 640 | 24.7703 | 254.623 | 0.0620172 | 0.224659 | 2(Loss) | true |
| Glaze | 4813.58 | 0.0585251 | 55.1085ms | 2632 | 320 | 29.8037 | 521.456 | 0.124496 | 0.487371 | 3(Loss) | true |

----
### Apache Builds Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2883.57 | 0.0651937 | 111.996ms | 3370 | 160 | 84.4755 | 1114.55 | 0.0763222 | 0.837882 | 1(Win) | true |
| Jsonifier (two-stage) | 2569.59 | 0.0593584 | 127.704ms | 3370 | 80 | 44.0948 | 1250.74 | 0.145125 | 0.94161 | 2(Loss) | true |
| simdjson (reflection) | 2442.78 | 0.0996913 | 136.052ms | 3370 | 30 | 51.6092 | 1315.67 | 0.126518 | 0.992641 | 3(Loss) | true |
| simdjson (ondemand) | 2231.09 | 0.260147 | 146.772ms | 3370 | 30 | 421.293 | 1440.5 | 0.0462588 | 1.08859 | 4(Loss) | true |
| Glaze | 2162.92 | 0.0806914 | 152.466ms | 3370 | 30 | 43.1276 | 1485.9 | 0.110043 | 1.12279 | 5(Loss) | true |

----
### Apache Builds Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3322.01 | 0.103824 | 105.319ms | 3370 | 40 | 40.3564 | 967.45 | 0.00172277 | 0.724607 | 1(Win) | true |
| Jsonifier (two-stage) | 2898.88 | 0.0548363 | 120.591ms | 3370 | 80 | 29.5682 | 1108.66 | 0.160971 | 0.83388 | 2(Loss) | true |
| simdjson (reflection) | 2692.53 | 0.229198 | 129.566ms | 3370 | 4890 | 36599 | 1193.63 | 0.354646 | 0.898822 | 3(Loss) | true |
| simdjson (ondemand) | 2640.72 | 0.227011 | 130.553ms | 3370 | 40 | 305.331 | 1217.05 | 0.100069 | 0.916706 | 4(Loss) | true |
| Glaze | 2563.33 | 0.0343611 | 138.17ms | 3370 | 320 | 59.3931 | 1253.79 | 0.233245 | 0.94538 | 5(Loss) | true |

----
### Apache Builds Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 14667.7 | 0.244939 | 26.139ms | 3643 | 160 | 53.8552 | 236.863 | 0.00527704 | 0.149756 | 1(Win) | true |
| Glaze | 4382.58 | 0.109782 | 84.0162ms | 3682 | 40 | 30.9481 | 801.225 | 0.0800216 | 0.546687 | 2(Loss) | true |
| simdjson (reflection) | 571.885 | 0.216724 | 602.987ms | 3643 | 1280 | 221883 | 6075.06 | 0.122277 | 4.31012 | 3(Loss) | true |

----
### Apache Builds Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 15801.5 | 0.0798167 | 24.6029ms | 3643 | 1280 | 39.4204 | 219.868 | 0.223002 | 0.137914 | 1(Win) | true |
| Glaze | 4792.95 | 0.0375452 | 76.5025ms | 3682 | 640 | 48.4229 | 732.623 | 0.0108758 | 0.498053 | 2(Loss) | true |
| simdjson (reflection) | 595.598 | 0.426551 | 592.758ms | 3643 | 320 | 198108 | 5833.19 | 0.143244 | 4.13836 | 3(Loss) | true |

----
### Canada Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 960.836 | 0.341061 | 471.031ms | 4630 | 320 | 78609.7 | 4595.49 | 0.0658688 | 2.56208 | 1(Win) | true |
| Jsonifier (two-stage) | 823.122 | 0.0537538 | 545.284ms | 4630 | 40 | 332.592 | 5364.35 | 0.311275 | 2.99266 | 2(Loss) | true |
| Glaze | 771.717 | 0.184183 | 576.346ms | 4630 | 2560 | 284305 | 5721.67 | 0.0942209 | 3.19371 | 3(Loss) | true |
| simdjson (ondemand) STATISTICAL TIE | 710.804 | 0.0664853 | 638.178ms | 4630 | 30 | 511.724 | 6212 | 0.1607 | 3.46852 | 4(Tie) | true |
| simdjson (reflection) STATISTICAL TIE | 710.21 | 0.105352 | 624.757ms | 4630 | 4890 | 209790 | 6217.19 | 0.0599058 | 3.47103 | 4(Tie) | true |

----
### Canada Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1092.49 | 0.199254 | 473.813ms | 4630 | 2560 | 166029 | 4041.71 | 0.107986 | 2.2511 | 1(Win) | true |
| Jsonifier (two-stage) | 988.843 | 0.0530753 | 540.856ms | 4630 | 30 | 168.506 | 4465.33 | 0.00970345 | 2.48934 | 2(Loss) | true |
| Glaze | 872.304 | 0.526149 | 584.416ms | 4630 | 320 | 226983 | 5061.89 | 0.272005 | 2.82366 | 3(Loss) | true |
| simdjson (reflection) | 787.124 | 0.229698 | 651.325ms | 4630 | 640 | 106260 | 5609.68 | 0.196699 | 3.13029 | 4(Loss) | true |
| simdjson (ondemand) | 773.304 | 0.112165 | 652.522ms | 4630 | 30 | 1230.55 | 5709.93 | 0.250977 | 3.18605 | 5(Loss) | true |

----
### Canada Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1840.47 | 0.0693979 | 241.113ms | 4630 | 40 | 110.881 | 2399.12 | 0.0905759 | 1.33002 | 1(Win) | true |
| Glaze | 1431.21 | 0.0632492 | 312.921ms | 4630 | 80 | 304.619 | 3085.16 | 0.000405163 | 1.71468 | 2(Loss) | true |
| simdjson (reflection) | 1291.95 | 0.2674 | 346.907ms | 4630 | 1280 | 106906 | 3417.71 | 0.0304573 | 1.9012 | 3(Loss) | true |

----
### Canada Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1873.2 | 0.0811935 | 240.338ms | 4630 | 30 | 109.89 | 2357.2 | 0.0254604 | 1.30598 | 1(Win) | true |
| Glaze | 1504.09 | 0.0602503 | 294.679ms | 4630 | 80 | 250.277 | 2935.66 | 0.307754 | 1.63032 | 2(Loss) | true |
| simdjson (reflection) | 1285.5 | 0.145354 | 342.864ms | 4630 | 4890 | 121893 | 3434.85 | 0.295443 | 1.9108 | 3(Loss) | true |

----
### Canada Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1915.93 | 0.145625 | 573.898ms | 11579 | 4890 | 344483 | 5763.58 | 0.0016325 | 1.28618 | 1(Win) | true |
| Jsonifier (two-stage) | 1893.61 | 0.0442766 | 587.687ms | 11579 | 40 | 266.667 | 5831.5 | 0.0520434 | 1.3014 | 2(Loss) | true |
| simdjson (reflection) | 1668.64 | 0.0884378 | 671.309ms | 11579 | 40 | 1370.1 | 6617.73 | 0.0820441 | 1.47772 | 3(Loss) | true |
| simdjson (ondemand) | 1631.39 | 0.17448 | 687.141ms | 11579 | 1280 | 178535 | 6768.82 | 0.175768 | 1.51153 | 4(Loss) | true |
| Glaze | 1462.62 | 0.0512781 | 790.444ms | 11579 | 40 | 599.515 | 7549.85 | 0.174753 | 1.68671 | 5(Loss) | true |

----
### Canada Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2213.17 | 0.0524904 | 579.424ms | 11579 | 30 | 205.776 | 4989.5 | 0.20619 | 1.11269 | 1(Win) | true |
| Jsonifier (two-stage) | 2189.27 | 0.0677608 | 586.748ms | 11579 | 30 | 350.447 | 5043.97 | 0.0132189 | 1.12466 | 2(Loss) | true |
| simdjson (reflection) | 1838.82 | 0.0935597 | 684.732ms | 11579 | 30 | 947.03 | 6005.27 | 0.00222022 | 1.34036 | 3(Loss) | true |
| simdjson (ondemand) | 1796.75 | 0.167429 | 702.714ms | 11579 | 2560 | 271060 | 6145.86 | 0.0369333 | 1.37184 | 4(Loss) | true |
| Glaze | 1627.93 | 0.0339084 | 739.388ms | 11579 | 40 | 211.615 | 6783.23 | 0.0781956 | 1.51455 | 5(Loss) | true |

----
### Canada Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 5707.85 | 0.0828254 | 252.3ms | 14795 | 30 | 125.757 | 2471.97 | 0.125249 | 0.42919 | 1(Win) | true |
| Glaze | 3234.3 | 0.15983 | 438.214ms | 14795 | 2560 | 124458 | 4362.49 | 0.0482773 | 0.760799 | 2(Loss) | true |
| simdjson (reflection) | 473.378 | 0.440438 | 2900.06ms | 14795 | 160 | 2.75743e+06 | 29806.2 | 0.745626 | 5.22546 | 3(Loss) | true |

----
### Canada Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 5876.25 | 0.0472077 | 238.123ms | 14795 | 40 | 51.3942 | 2401.12 | 0.132055 | 0.416617 | 1(Win) | true |
| Glaze | 3744.29 | 0.0588066 | 381.523ms | 14795 | 30 | 147.321 | 3768.3 | 0.12488 | 0.656598 | 2(Loss) | true |
| simdjson (reflection) | 496.643 | 0.179363 | 2877.93ms | 14795 | 320 | 830919 | 28410 | 0.264676 | 4.98055 | 3(Loss) | true |

----
### CitmCatalog Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2018.37 | 0.0311553 | 155.989ms | 3223 | 320 | 72.0335 | 1522.86 | 0.148553 | 1.20564 | 1(Win) | true |
| Jsonifier (two-stage) | 1665.98 | 0.100609 | 187.873ms | 3223 | 40 | 137.82 | 1844.97 | 0.0230302 | 1.46316 | 2(Loss) | true |
| Glaze | 1403.5 | 0.0867984 | 224.39ms | 3223 | 40 | 144.538 | 2190.03 | 0.0414587 | 1.74305 | 3(Loss) | true |
| simdjson (ondemand) | 1306.32 | 0.0622179 | 235.34ms | 3223 | 80 | 171.452 | 2352.94 | 0.218822 | 1.87305 | 4(Loss) | true |
| simdjson (reflection) | 1258.75 | 0.108593 | 254.944ms | 3223 | 160 | 1125.04 | 2441.86 | 0.359087 | 1.94519 | 5(Loss) | true |

----
### CitmCatalog Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2474.18 | 0.0829052 | 144.9ms | 3223 | 160 | 169.723 | 1242.31 | 0.0951757 | 0.980042 | 1(Win) | true |
| Jsonifier (two-stage) | 2050.46 | 0.0743346 | 171.26ms | 3223 | 40 | 49.666 | 1499.03 | 0.0105635 | 1.18641 | 2(Loss) | true |
| Glaze | 1608.06 | 0.298559 | 208.505ms | 3223 | 1280 | 41685.7 | 1911.43 | 0.0538991 | 1.51901 | 3(Loss) | true |
| simdjson (ondemand) | 1517.39 | 0.0949514 | 223.899ms | 3223 | 80 | 295.952 | 2025.65 | 0.0172754 | 1.61003 | 4(Loss) | true |
| simdjson (reflection) | 1493.24 | 0.229925 | 233.904ms | 3223 | 30 | 671.972 | 2058.4 | 0.324439 | 1.6362 | 5(Loss) | true |

----
### CitmCatalog Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 8251.9 | 0.0675018 | 39.8856ms | 3223 | 640 | 40.4598 | 372.483 | 0.0197196 | 0.27937 | 1(Win) | true |
| simdjson (reflection) | 8006.23 | 0.154469 | 41.7736ms | 3223 | 160 | 56.269 | 383.913 | 0.0227968 | 0.288208 | 2(Loss) | true |
| Glaze | 2549.62 | 0.178747 | 125.722ms | 3223 | 40 | 185.741 | 1205.55 | 0.120422 | 0.950434 | 3(Loss) | true |

----
### CitmCatalog Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 9697.05 | 0.0373835 | 34.4084ms | 3223 | 2560 | 35.9453 | 316.972 | 0.458057 | 0.234385 | 1(Win) | true |
| simdjson (reflection) | 8734.29 | 0.0872514 | 37.8557ms | 3223 | 640 | 60.3379 | 351.911 | 0.232755 | 0.261728 | 2(Loss) | true |
| Glaze | 2761.47 | 0.149648 | 117.126ms | 3223 | 80 | 221.958 | 1113.06 | 0.0303126 | 0.875035 | 3(Loss) | true |

----
### CitmCatalog Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 2719.71 | 0.0812585 | 208.873ms | 5839 | 80 | 221.442 | 2047.46 | 0.0530863 | 0.898731 | 1(Win) | true |
| Jsonifier | 2632.1 | 0.0310808 | 215.928ms | 5839 | 320 | 138.358 | 2115.61 | 0.246843 | 0.929076 | 2(Loss) | true |
| simdjson (ondemand) | 2361.6 | 0.0705546 | 240.391ms | 5839 | 30 | 83.0299 | 2357.93 | 0.104721 | 1.03674 | 3(Loss) | true |
| simdjson (reflection) | 2271.25 | 0.180795 | 255.07ms | 5839 | 30 | 589.444 | 2451.73 | 0.0571351 | 1.07861 | 4(Loss) | true |
| Glaze | 1850.21 | 0.0573031 | 303.111ms | 5839 | 80 | 237.948 | 3009.66 | 0.0701414 | 1.32609 | 5(Loss) | true |

----
### CitmCatalog Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 3201.44 | 0.104453 | 192.447ms | 5839 | 40 | 132.035 | 1739.38 | 0.012934 | 0.761517 | 1(Win) | true |
| Jsonifier | 3059.87 | 0.0808093 | 212.399ms | 5839 | 80 | 173.015 | 1819.85 | 0.104295 | 0.797866 | 2(Loss) | true |
| simdjson (ondemand) | 2584.01 | 0.053252 | 235.171ms | 5839 | 80 | 105.354 | 2154.99 | 0.124866 | 0.946211 | 3(Loss) | true |
| simdjson (reflection) | 2387.18 | 0.277039 | 256.445ms | 5839 | 2560 | 106913 | 2332.68 | 0.150805 | 1.02508 | 4(Loss) | true |
| Glaze | 2086.62 | 0.0734941 | 280.766ms | 5839 | 30 | 115.402 | 2668.67 | 0.00124908 | 1.17433 | 5(Loss) | true |

----
### CitmCatalog Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 14158.1 | 0.143689 | 49.4322ms | 6938 | 80 | 36.0745 | 467.337 | 0.088344 | 0.164873 | 1(Win) | true |
| Glaze | 3930.64 | 0.268307 | 175.524ms | 6960 | 80 | 1642.27 | 1688.67 | 0.3467 | 0.620415 | 2(Loss) | true |
| simdjson (reflection) | 551.191 | 0.0980797 | 1212.19ms | 6938 | 2560 | 354865 | 12004.2 | 0.138263 | 4.4816 | 3(Loss) | true |

----
### CitmCatalog Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 16223.1 | 0.26622 | 43.1711ms | 6938 | 40 | 47.1564 | 407.85 | 0.102057 | 0.142851 | 1(Win) | true |
| Glaze | 4474.64 | 0.148601 | 150.03ms | 6960 | 80 | 388.718 | 1483.38 | 0.0219047 | 0.543195 | 2(Loss) | true |
| simdjson (reflection) | 548.786 | 0.151156 | 1212.65ms | 6938 | 1280 | 425131 | 12056.8 | 0.198205 | 4.50148 | 3(Loss) | true |

----
### Discord Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2129.65 | 0.0537869 | 213.934ms | 4857 | 160 | 218.975 | 2175.01 | 0.0744805 | 1.14788 | 1(Win) | true |
| Jsonifier (two-stage) | 1900.44 | 0.169317 | 252.161ms | 4857 | 30 | 510.92 | 2437.33 | 0.0273448 | 1.28918 | 2(Loss) | true |
| simdjson (reflection) | 1679.46 | 0.0889489 | 284.573ms | 4857 | 80 | 481.468 | 2758.03 | 0.301839 | 1.46038 | 3(Loss) | true |
| Glaze | 1619.38 | 0.102085 | 289.411ms | 4857 | 40 | 341.054 | 2860.35 | 0.00990457 | 1.5141 | 4(Loss) | true |
| simdjson (ondemand) | 1284.69 | 0.278014 | 362.261ms | 4857 | 1280 | 128613 | 3605.55 | 0.167041 | 1.9128 | 5(Loss) | true |

----
### Discord Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2804.76 | 0.0972992 | 188.041ms | 4857 | 40 | 103.281 | 1651.47 | 0.367507 | 0.868391 | 1(Win) | true |
| Jsonifier (two-stage) | 2310.18 | 0.159492 | 227.934ms | 4857 | 30 | 306.792 | 2005.03 | 0.234961 | 1.05545 | 2(Loss) | true |
| Glaze | 2054.42 | 0.0506874 | 250.887ms | 4857 | 80 | 104.484 | 2254.65 | 0.0776777 | 1.19051 | 3(Loss) | true |
| simdjson (reflection) | 1817.21 | 0.0892696 | 277.541ms | 4857 | 80 | 414.214 | 2548.96 | 0.0152 | 1.34809 | 4(Loss) | true |
| simdjson (ondemand) | 1522.53 | 0.0905793 | 323.111ms | 4857 | 40 | 303.754 | 3042.3 | 0.177813 | 1.61114 | 5(Loss) | true |

----
### Discord Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 11872.3 | 0.0931459 | 41.6116ms | 4857 | 320 | 42.2617 | 390.153 | 0.140366 | 0.193796 | 1(Win) | true |
| simdjson (reflection) | 8560.51 | 0.035288 | 57.5552ms | 4857 | 1280 | 46.666 | 541.089 | 0.327668 | 0.274975 | 2(Loss) | true |
| Glaze | 3729.6 | 0.0677601 | 127.609ms | 4857 | 640 | 453.251 | 1241.95 | 0.113231 | 0.649416 | 3(Loss) | true |

----
### Discord Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 13718 | 0.0511821 | 36.1382ms | 4857 | 1280 | 38.2297 | 337.659 | 0.223238 | 0.16583 | 1(Win) | true |
| simdjson (reflection) | 9726.97 | 0.0601516 | 50.3937ms | 4857 | 640 | 52.5117 | 476.202 | 0.0403747 | 0.240204 | 2(Loss) | true |
| Glaze | 4177.85 | 0.0986309 | 114.408ms | 4857 | 320 | 382.655 | 1108.7 | 0.109199 | 0.578254 | 3(Loss) | true |

----
### Discord Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2377.09 | 0.0972039 | 262.897ms | 6701 | 30 | 204.869 | 2688.4 | 0.200022 | 1.03104 | 1(Win) | true |
| Jsonifier (two-stage) | 2234.28 | 0.126344 | 286.224ms | 6701 | 30 | 391.771 | 2860.23 | 0.140045 | 1.09738 | 2(Loss) | true |
| simdjson (reflection) | 2171.25 | 0.14328 | 294.95ms | 6701 | 4890 | 86964.8 | 2943.27 | 0.0362444 | 1.12966 | 3(Loss) | true |
| Glaze | 1845.39 | 0.298103 | 348.555ms | 6701 | 1280 | 136410 | 3463 | 0.0929057 | 1.33112 | 4(Loss) | true |
| simdjson (ondemand) | 1705.41 | 0.162118 | 372.41ms | 6701 | 30 | 1107.15 | 3747.23 | 0.131826 | 1.44115 | 5(Loss) | true |

----
### Discord Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2951.46 | 0.0500645 | 242.277ms | 6701 | 160 | 188.012 | 2165.22 | 0.474478 | 0.828275 | 1(Win) | true |
| Jsonifier (two-stage) | 2723.77 | 0.165252 | 256.727ms | 6701 | 4890 | 73508.5 | 2346.22 | 0.119802 | 0.898301 | 2(Loss) | true |
| simdjson (reflection) | 2402.37 | 0.0785789 | 291.205ms | 6701 | 80 | 349.544 | 2660.11 | 0.353202 | 1.02014 | 3(Loss) | true |
| Glaze | 2357.22 | 0.145546 | 298.015ms | 6701 | 4890 | 76135.8 | 2711.06 | 0.00414116 | 1.03977 | 4(Loss) | true |
| simdjson (ondemand) | 2028.35 | 0.182425 | 335.766ms | 6701 | 2560 | 84567.7 | 3150.63 | 0.353007 | 1.21007 | 5(Loss) | true |

----
### Discord Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 14798.1 | 0.0621867 | 50.1217ms | 7376 | 640 | 55.9252 | 475.353 | 0.400068 | 0.15823 | 1(Win) | true |
| Glaze | 4136.12 | 0.092589 | 173.703ms | 7376 | 80 | 198.365 | 1700.7 | 0.212694 | 0.589183 | 2(Loss) | true |
| simdjson (reflection) | 535.55 | 0.0851289 | 1297.24ms | 7376 | 4890 | 611370 | 13134.7 | 0.100742 | 4.61312 | 3(Loss) | true |

----
### Discord Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 17653.2 | 0.0640124 | 42.451ms | 7376 | 640 | 41.6393 | 398.472 | 0.00548942 | 0.131272 | 1(Win) | true |
| Glaze | 4571.1 | 0.0467255 | 156.144ms | 7376 | 160 | 82.7231 | 1538.86 | 0.0203031 | 0.532249 | 2(Loss) | true |
| simdjson (reflection) | 555.988 | 0.687271 | 1278.92ms | 7376 | 80 | 604863 | 12651.9 | 0.0227187 | 4.44353 | 3(Loss) | true |

----
### Github Events Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2339.09 | 0.259711 | 71.8614ms | 1691 | 4890 | 15677.8 | 689.441 | 0.193564 | 1.01566 | 1(Win) | true |
| Jsonifier (two-stage) | 1888.3 | 0.136149 | 89.7371ms | 1691 | 160 | 216.32 | 854.031 | 0.266359 | 1.2675 | 2(Loss) | true |
| simdjson (reflection) | 1835.27 | 0.110516 | 90.3865ms | 1691 | 160 | 150.888 | 878.706 | 0.213124 | 1.30688 | 3(Loss) | true |
| Glaze | 1610.07 | 0.0978363 | 102.14ms | 1691 | 80 | 76.8226 | 1001.61 | 0.237799 | 1.49656 | 4(Loss) | true |
| simdjson (ondemand) | 1272.62 | 0.264487 | 132.114ms | 1691 | 30 | 336.993 | 1267.2 | 0.00526067 | 1.90394 | 5(Loss) | true |

----
### Github Events Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3188.62 | 0.0565803 | 59.123ms | 1691 | 320 | 26.2037 | 505.756 | 0.134881 | 0.734709 | 1(Win) | true |
| Jsonifier (two-stage) | 2516.57 | 0.131926 | 72.1907ms | 1691 | 320 | 228.707 | 640.819 | 0.256822 | 0.939721 | 2(Loss) | true |
| simdjson (reflection) | 2088.54 | 0.288718 | 85.3193ms | 1691 | 40 | 198.797 | 772.15 | 0.00215852 | 1.14352 | 3(Loss) | true |
| Glaze | 1797.39 | 0.0550037 | 98.1364ms | 1691 | 160 | 38.9679 | 897.225 | 0.0432074 | 1.33577 | 4(Loss) | true |
| simdjson (ondemand) | 1451.52 | 0.228111 | 119.139ms | 1691 | 2560 | 16442.6 | 1111.01 | 0.0529219 | 1.66405 | 5(Loss) | true |

----
### Github Events Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 13665.9 | 0.192537 | 16.5154ms | 1996 | 320 | 23.0156 | 139.291 | 0.317339 | 0.146635 | 1(Win) | true |
| simdjson (reflection) | 9636.89 | 0.102934 | 22.5325ms | 1996 | 1280 | 52.9141 | 197.526 | 0.226119 | 0.222034 | 2(Loss) | true |
| Glaze | 5975.74 | 0.137963 | 34.7307ms | 1996 | 320 | 61.8037 | 318.544 | 0.189958 | 0.379085 | 3(Loss) | true |

----
### Github Events Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 15459.8 | 0.126264 | 14.9427ms | 1996 | 1280 | 30.9374 | 123.128 | 0.406457 | 0.125696 | 1(Win) | true |
| simdjson (reflection) | 12154.4 | 0.350191 | 18.166ms | 1996 | 80 | 24.0631 | 156.613 | 0.24804 | 0.168969 | 2(Loss) | true |
| Glaze | 6627.69 | 0.095781 | 31.5974ms | 1996 | 320 | 24.2162 | 287.209 | 0.00544058 | 0.338496 | 3(Loss) | true |

----
### Github Events Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| simdjson (reflection) | 2374.74 | 0.536762 | 90.35ms | 2158 | 320 | 6924.44 | 866.634 | 0.288001 | 1.01016 | 1(Win) | true |
| Jsonifier | 2124.09 | 0.344941 | 109.688ms | 2158 | 4890 | 54620.3 | 968.897 | 0.736572 | 1.13301 | 2(Loss) | true |
| Glaze | 2105.81 | 0.239039 | 101.106ms | 2158 | 4890 | 26687.9 | 977.311 | 0.202702 | 1.14193 | 3(Loss) | true |
| Jsonifier (two-stage) | 2075.7 | 0.159673 | 102.327ms | 2158 | 80 | 200.506 | 991.487 | 0.00126075 | 1.16064 | 4(Loss) | true |
| simdjson (ondemand) | 1583.01 | 0.14822 | 135.303ms | 2158 | 80 | 297.058 | 1300.08 | 0.300997 | 1.531 | 5(Loss) | true |

----
### Github Events Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2890.69 | 0.123851 | 78.0638ms | 2158 | 80 | 62.2 | 711.95 | 0.165313 | 0.823314 | 1(Win) | true |
| Jsonifier (two-stage) | 2670.01 | 0.108947 | 85.7045ms | 2158 | 160 | 112.831 | 770.794 | 0.367582 | 0.892516 | 2(Loss) | true |
| simdjson (reflection) | 2603.7 | 0.231731 | 88.3452ms | 2158 | 40 | 134.199 | 790.425 | 0.239897 | 0.918918 | 3(Loss) | true |
| Glaze | 2477.86 | 0.216048 | 91.4786ms | 2158 | 30 | 96.5989 | 830.567 | 0.0763114 | 0.967825 | 4(Loss) | true |
| simdjson (ondemand) | 1740.61 | 0.120232 | 126.26ms | 2158 | 160 | 323.339 | 1182.36 | 0.102654 | 1.38942 | 5(Loss) | true |

----
### Github Events Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 17806.6 | 0.146741 | 17.7991ms | 2866 | 640 | 32.4695 | 153.495 | 0.362682 | 0.114746 | 1(Win) | true |
| Glaze | 4711.15 | 0.0916706 | 60.5999ms | 2866 | 320 | 90.5127 | 580.163 | 0.07858 | 0.500909 | 2(Loss) | true |
| simdjson (reflection) | 603.309 | 0.121873 | 453.157ms | 2866 | 4890 | 149071 | 4530.4 | 0.0807293 | 4.08017 | 3(Loss) | true |

----
### Github Events Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 20201.4 | 0.11078 | 16.0639ms | 2866 | 1280 | 28.7556 | 135.299 | 0.206566 | 0.098386 | 1(Win) | true |
| Glaze | 5712.38 | 0.0875466 | 50.6121ms | 2866 | 160 | 28.0748 | 478.475 | 0.00522466 | 0.410448 | 2(Loss) | true |
| simdjson (reflection) | 595.42 | 0.11903 | 469.396ms | 2866 | 40 | 1194.2 | 4590.43 | 0.380681 | 4.13425 | 3(Loss) | true |

----
### Google Maps Response Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2010.16 | 0.124397 | 207.88ms | 4390 | 30 | 201.375 | 2082.73 | 0.0367971 | 1.21471 | 1(Win) | true |
| Jsonifier (two-stage) | 1926.39 | 0.093695 | 220.113ms | 4390 | 40 | 165.856 | 2173.3 | 0.0582492 | 1.26933 | 2(Loss) | true |
| Glaze | 1687.47 | 0.0647283 | 246.949ms | 4390 | 320 | 825.266 | 2481.01 | 0.237995 | 1.45146 | 3(Loss) | true |
| simdjson (reflection) | 1492.3 | 0.331258 | 285.094ms | 4390 | 1280 | 110550 | 2805.48 | 0.347428 | 1.64363 | 4(Loss) | true |
| simdjson (ondemand) | 1239.17 | 0.074124 | 337.888ms | 4390 | 80 | 501.739 | 3378.59 | 0.0595309 | 1.98189 | 5(Loss) | true |

----
### Google Maps Response Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2252.95 | 0.0927643 | 206.409ms | 4390 | 80 | 237.726 | 1858.29 | 0.012779 | 1.08306 | 1(Win) | true |
| Jsonifier (two-stage) | 2079 | 0.138282 | 223.836ms | 4390 | 40 | 310.179 | 2013.78 | 0.119736 | 1.17546 | 2(Loss) | true |
| Glaze | 1857.68 | 0.173112 | 242.781ms | 4390 | 4890 | 74430.3 | 2253.69 | 0.122856 | 1.31686 | 3(Loss) | true |
| simdjson (reflection) | 1584.34 | 0.0736574 | 286.28ms | 4390 | 40 | 151.538 | 2642.5 | 0.232822 | 1.54693 | 4(Loss) | true |
| simdjson (ondemand) | 1398.22 | 0.146207 | 317.656ms | 4390 | 40 | 766.603 | 2994.25 | 0.149956 | 1.75498 | 5(Loss) | true |

----
### Google Maps Response Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 14420.5 | 0.0930124 | 31.6397ms | 4390 | 160 | 11.6673 | 290.325 | 0.0948112 | 0.15614 | 1(Win) | true |
| simdjson (reflection) | 10682.6 | 0.0551826 | 42.3561ms | 4390 | 320 | 14.9667 | 391.909 | 0.272755 | 0.216156 | 2(Loss) | true |
| Glaze | 3460.6 | 0.111024 | 124.087ms | 4390 | 40 | 72.1641 | 1209.8 | 0.0275452 | 0.699579 | 3(Loss) | true |

----
### Google Maps Response Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 15010.6 | 0.19442 | 30.5228ms | 4390 | 80 | 23.5239 | 278.913 | 0.183412 | 0.149584 | 1(Win) | true |
| simdjson (reflection) | 11210.8 | 0.0479405 | 40.0103ms | 4390 | 640 | 20.5134 | 373.445 | 0.00460263 | 0.204912 | 2(Loss) | true |
| Glaze | 3798.57 | 0.0316106 | 112.922ms | 4390 | 640 | 77.6845 | 1102.16 | 0.0457698 | 0.636 | 3(Loss) | true |

----
### Google Maps Response Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3304.55 | 0.12949 | 271.888ms | 9378 | 30 | 368.461 | 2706.43 | 0.0861401 | 0.741615 | 1(Win) | true |
| Jsonifier (two-stage) | 3189.32 | 0.0709024 | 289.975ms | 9378 | 40 | 158.128 | 2804.22 | 0.0472725 | 0.769205 | 2(Loss) | true |
| simdjson (reflection) | 2832.03 | 0.0703054 | 317.383ms | 9378 | 40 | 197.179 | 3158 | 0.0147751 | 0.867008 | 3(Loss) | true |
| Glaze | 2693.22 | 0.251783 | 346.702ms | 9378 | 1280 | 89482.9 | 3320.77 | 0.108338 | 0.912176 | 4(Loss) | true |
| simdjson (ondemand) | 2460.3 | 0.0648941 | 372.862ms | 9378 | 160 | 890.375 | 3635.14 | 0.0658936 | 0.998714 | 5(Loss) | true |

----
### Google Maps Response Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3582.22 | 0.0730921 | 266.538ms | 9378 | 80 | 266.408 | 2496.65 | 0.050042 | 0.68409 | 1(Win) | true |
| Jsonifier (two-stage) | 3352.91 | 0.0834935 | 289.099ms | 9378 | 30 | 148.8 | 2667.4 | 0.147242 | 0.731165 | 2(Loss) | true |
| simdjson (reflection) | 3037.48 | 0.0994999 | 313.021ms | 9378 | 30 | 257.49 | 2944.4 | 0.0804432 | 0.807692 | 3(Loss) | true |
| Glaze | 2788.04 | 0.0551801 | 334.756ms | 9378 | 40 | 125.328 | 3207.82 | 0.270643 | 0.880724 | 4(Loss) | true |
| simdjson (ondemand) | 2664.36 | 0.14043 | 358.946ms | 9378 | 30 | 666.616 | 3356.73 | 0.0198566 | 0.922009 | 5(Loss) | true |

----
### Google Maps Response Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 29053.9 | 0.120538 | 40.4988ms | 11521 | 320 | 66.4918 | 378.169 | 0.10731 | 0.079494 | 1(Win) | true |
| Glaze | 5355.54 | 0.0640939 | 209.395ms | 11521 | 160 | 276.648 | 2051.57 | 0.146443 | 0.456329 | 2(Loss) | true |
| simdjson (reflection) | 570.915 | 0.0951761 | 1923.63ms | 11521 | 4890 | 1.6406e+06 | 19245 | 0.191882 | 4.33052 | 3(Loss) | true |

----
### Google Maps Response Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 30669.3 | 0.0903301 | 38.7154ms | 11521 | 320 | 33.511 | 358.25 | 0.061098 | 0.0746797 | 1(Win) | true |
| Glaze | 5957.95 | 0.056641 | 187.454ms | 11521 | 80 | 87.2847 | 1844.14 | 0.034581 | 0.409617 | 2(Loss) | true |
| simdjson (reflection) | 572.583 | 0.229806 | 1934.66ms | 11521 | 320 | 622268 | 19189 | 0.21525 | 4.31803 | 3(Loss) | true |

----
### Instruments Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2689.01 | 0.0742433 | 169.461ms | 4669 | 80 | 120.911 | 1655.89 | 0.238355 | 0.905799 | 1(Win) | true |
| Jsonifier (two-stage) | 2237.54 | 0.070149 | 205.373ms | 4669 | 40 | 77.9487 | 1990 | 0.0351883 | 1.09089 | 2(Loss) | true |
| simdjson (reflection) | 1612.83 | 0.0971363 | 277.521ms | 4669 | 30 | 215.752 | 2760.8 | 0.0217376 | 1.52147 | 3(Loss) | true |
| Glaze | 1593.32 | 0.10046 | 280.005ms | 4669 | 30 | 236.455 | 2794.6 | 0.204382 | 1.53877 | 4(Loss) | true |
| simdjson (ondemand) | 1051.8 | 0.557437 | 433.182ms | 4669 | 640 | 356413 | 4233.42 | 0.117582 | 2.33879 | 5(Loss) | true |

----
### Instruments Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2981.14 | 0.0440197 | 155.849ms | 4669 | 160 | 69.1667 | 1493.62 | 0.0978204 | 0.815193 | 1(Win) | true |
| Jsonifier (two-stage) | 2372.02 | 0.0442626 | 194.515ms | 4669 | 160 | 110.46 | 1877.17 | 0.200033 | 1.02844 | 2(Loss) | true |
| Glaze | 1756.68 | 0.345443 | 260.054ms | 4669 | 1280 | 98135.2 | 2534.72 | 0.0189591 | 1.39437 | 3(Loss) | true |
| simdjson (reflection) | 1619.36 | 0.11632 | 279.732ms | 4669 | 40 | 409.199 | 2749.68 | 0.0573123 | 1.51341 | 4(Loss) | true |
| simdjson (ondemand) | 1180.36 | 0.258115 | 390.933ms | 4669 | 1280 | 121355 | 3772.34 | 0.556326 | 2.08302 | 5(Loss) | true |

----
### Instruments Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 12882.9 | 0.065013 | 36.9729ms | 4669 | 640 | 32.3149 | 345.63 | 0.267891 | 0.17761 | 1(Win) | true |
| simdjson (reflection) | 9001.5 | 0.071657 | 52.0286ms | 4669 | 320 | 40.2055 | 494.663 | 0.0758668 | 0.260564 | 2(Loss) | true |
| Glaze | 1974.4 | 0.22267 | 225.174ms | 4669 | 2560 | 64556.6 | 2255.21 | 0.110386 | 1.23893 | 3(Loss) | true |

----
### Instruments Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 16443.5 | 0.141723 | 29.6359ms | 4669 | 160 | 23.5646 | 270.788 | 0.0968456 | 0.136365 | 1(Win) | true |
| simdjson (reflection) | 10249.7 | 0.228989 | 46.0956ms | 4669 | 40 | 39.584 | 434.425 | 0.0134295 | 0.227302 | 2(Loss) | true |
| Glaze | 2249.23 | 0.112739 | 202.251ms | 4669 | 160 | 796.982 | 1979.66 | 0.108802 | 1.08652 | 3(Loss) | true |

----
### Instruments Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 3428.61 | 0.0850354 | 225.099ms | 7932 | 30 | 105.597 | 2206.3 | 0.042321 | 0.713246 | 1(Win) | true |
| Jsonifier | 3336.42 | 0.0770708 | 229.771ms | 7932 | 80 | 244.272 | 2267.26 | 0.139291 | 0.733042 | 2(Loss) | true |
| simdjson (reflection) | 2482.4 | 0.278846 | 315.441ms | 7932 | 1280 | 92419.4 | 3047.28 | 0.157406 | 0.988515 | 3(Loss) | true |
| Glaze | 2202.24 | 0.0821674 | 345.296ms | 7932 | 40 | 318.635 | 3434.93 | 0.266361 | 1.11577 | 4(Loss) | true |
| simdjson (ondemand) | 1785.98 | 0.413664 | 442.894ms | 7932 | 640 | 196466 | 4235.52 | 0.167875 | 1.37765 | 5(Loss) | true |

----
### Instruments Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3676.82 | 0.0727202 | 214.623ms | 7932 | 80 | 179.069 | 2057.36 | 0.120761 | 0.664854 | 1(Win) | true |
| Jsonifier (two-stage) | 3614.08 | 0.0994753 | 214.343ms | 7932 | 40 | 173.404 | 2093.07 | 0.0258857 | 0.676699 | 2(Loss) | true |
| simdjson (reflection) | 2682.25 | 0.0901285 | 289.362ms | 7932 | 40 | 258.435 | 2820.22 | 0.128701 | 0.91452 | 3(Loss) | true |
| Glaze | 2358.99 | 0.0602708 | 328.763ms | 7932 | 80 | 298.825 | 3206.69 | 0.222295 | 1.04159 | 4(Loss) | true |
| simdjson (ondemand) | 1848.82 | 0.239295 | 411.36ms | 7932 | 1280 | 122702 | 4091.54 | 0.518041 | 1.33041 | 5(Loss) | true |

----
### Instruments Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 20673.9 | 0.190939 | 45.1071ms | 9249 | 80 | 53.0911 | 426.65 | 0.181978 | 0.112147 | 1(Win) | true |
| Glaze | 3313.54 | 0.176922 | 270.996ms | 9249 | 30 | 665.413 | 2661.97 | 0.0763263 | 0.739864 | 2(Loss) | true |
| simdjson (reflection) | 530.452 | 0.124453 | 1648.63ms | 9249 | 1280 | 548175 | 16628.3 | 0.369283 | 4.65969 | 3(Loss) | true |

----
### Instruments Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 26697.5 | 0.157394 | 35.4636ms | 9249 | 80 | 21.6328 | 330.387 | 0.0340393 | 0.0851646 | 1(Win) | true |
| Glaze | 3765.38 | 0.163162 | 239.005ms | 9249 | 30 | 438.257 | 2342.53 | 0.0284673 | 0.649832 | 2(Loss) | true |
| simdjson (reflection) | 559.793 | 0.218416 | 1640.84ms | 9249 | 320 | 379013 | 15756.8 | 0.078798 | 4.41553 | 3(Loss) | true |

----
### Marine IK Reverse Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 768.335 | 0.127496 | 575.166ms | 4604 | 4890 | 259582 | 5714.58 | 0.264998 | 3.20692 | 1(Win) | true |
| Jsonifier (two-stage) | 707.257 | 0.309816 | 627.068ms | 4604 | 640 | 236757 | 6208.09 | 0.0309732 | 3.48499 | 2(Loss) | true |
| Glaze | 680.317 | 0.135134 | 653.656ms | 4604 | 4890 | 371950 | 6453.93 | 0.170406 | 3.62417 | 3(Loss) | true |
| simdjson (reflection) | 673.587 | 0.329348 | 660.406ms | 4604 | 640 | 294967 | 6518.41 | 0.168922 | 3.66023 | 4(Loss) | true |
| simdjson (ondemand) | 515.171 | 0.127444 | 853.086ms | 4604 | 2560 | 302027 | 8522.83 | 0.377274 | 4.79022 | 5(Loss) | true |

----
### Marine IK Reverse Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 905.265 | 0.359314 | 565.346ms | 4604 | 640 | 194378 | 4850.2 | 0.00241608 | 2.71958 | 1(Win) | true |
| Jsonifier (two-stage) | 817.501 | 0.0665441 | 629.039ms | 4604 | 80 | 1021.89 | 5370.9 | 0.072096 | 3.01224 | 2(Loss) | true |
| Glaze | 765.113 | 0.0788107 | 660.962ms | 4604 | 40 | 818.182 | 5738.65 | 0.257108 | 3.22087 | 3(Loss) | true |
| simdjson (reflection) | 718.669 | 0.293797 | 695.921ms | 4604 | 320 | 103100 | 6109.52 | 0.182221 | 3.42967 | 4(Loss) | true |
| simdjson (ondemand) | 565.372 | 0.182103 | 865.987ms | 4604 | 1280 | 256004 | 7766.07 | 0.0565176 | 4.36368 | 5(Loss) | true |

----
### Marine IK Reverse Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2083.64 | 0.0287476 | 228.208ms | 4918 | 320 | 133.995 | 2250.95 | 0.0609093 | 1.17432 | 1(Win) | true |
| simdjson (reflection) | 1491.29 | 0.0552723 | 325.207ms | 4918 | 30 | 90.654 | 3145.03 | 0.113535 | 1.64711 | 2(Loss) | true |
| Glaze | 1033.99 | 0.14968 | 425.247ms | 4604 | 30 | 1211.97 | 4246.4 | 0.0699119 | 2.37841 | 3(Loss) | true |

----
### Marine IK Reverse Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2091.82 | 0.0641474 | 228.526ms | 4918 | 40 | 82.7462 | 2242.15 | 0.0215613 | 1.16913 | 1(Win) | true |
| simdjson (reflection) | 1487.54 | 0.0336493 | 317.213ms | 4918 | 80 | 90.05 | 3152.97 | 0.0309327 | 1.6503 | 2(Loss) | true |
| Glaze | 1139.94 | 0.0439898 | 402.757ms | 4604 | 160 | 459.338 | 3851.71 | 0.241383 | 2.15681 | 3(Loss) | true |

----
### Marine IK Reverse Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 2513.86 | 0.179986 | 735.683ms | 18245 | 2560 | 397303 | 6921.54 | 1.01255 | 0.980972 | 1(Win) | true |
| simdjson (reflection) | 2357.62 | 0.1054 | 748.68ms | 18245 | 4890 | 295891 | 7380.22 | 0.0424865 | 1.04638 | 2(Loss) | true |
| Jsonifier | 2222.76 | 0.0576738 | 777.389ms | 18245 | 40 | 815.307 | 7828.02 | 0.156841 | 1.10979 | 3(Loss) | true |
| simdjson (ondemand) | 1898.78 | 0.309605 | 921.139ms | 18245 | 320 | 257575 | 9163.66 | 0.639526 | 1.30009 | 4(Loss) | true |
| Glaze | 1778.52 | 0.0682204 | 991.331ms | 18245 | 40 | 1781.79 | 9783.27 | 0.104066 | 1.38838 | 5(Loss) | true |

----
### Marine IK Reverse Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 2839.78 | 0.106584 | 703.06ms | 18245 | 30 | 1279.45 | 6127.17 | 0.213346 | 0.867801 | 1(Win) | true |
| Jsonifier | 2597.91 | 0.0777236 | 776.954ms | 18245 | 40 | 1083.94 | 6697.6 | 0.226433 | 0.949216 | 2(Loss) | true |
| simdjson (reflection) | 2492.77 | 0.199485 | 780.269ms | 18245 | 1280 | 248172 | 6980.11 | 0.142981 | 0.989347 | 3(Loss) | true |
| simdjson (ondemand) | 2143.72 | 0.359393 | 930.126ms | 18245 | 30 | 25527.8 | 8116.63 | 0.113219 | 1.15133 | 4(Loss) | true |
| Glaze | 1932.85 | 0.197192 | 970.884ms | 18245 | 640 | 201674 | 9002.15 | 0.259464 | 1.27711 | 5(Loss) | true |

----
### Marine IK Reverse Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 9309.37 | 0.0894529 | 259.957ms | 24893 | 40 | 208.144 | 2550.1 | 0.172245 | 0.263099 | 1(Win) | true |
| Glaze | 3738.86 | 0.282892 | 632.852ms | 24579 | 640 | 201313 | 6269.38 | 0.0495709 | 0.659447 | 2(Loss) | true |
| simdjson (reflection) | 533.721 | 0.218284 | 4398.69ms | 24893 | 320 | 3.0166e+06 | 44479.8 | 0.806935 | 4.6359 | 3(Loss) | true |

----
### Marine IK Reverse Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 9339.95 | 0.0451607 | 261.283ms | 24893 | 160 | 210.818 | 2541.75 | 0.131973 | 0.262288 | 1(Win) | true |
| Glaze | 3951.46 | 0.0539577 | 598.144ms | 24579 | 80 | 819.615 | 5932.07 | 0.00252869 | 0.623695 | 2(Loss) | true |
| simdjson (reflection) | 541.826 | 0.138849 | 4385.05ms | 24893 | 640 | 2.36866e+06 | 43814.4 | 0.0845965 | 4.56659 | 3(Loss) | true |

----
### Marine IK Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 924.089 | 0.113409 | 480.263ms | 4604 | 30 | 871.076 | 4751.4 | 0.0154317 | 2.6638 | 1(Win) | true |
| Jsonifier (two-stage) | 794.321 | 0.109279 | 546.085ms | 4604 | 30 | 1094.65 | 5527.63 | 0.0066329 | 3.10201 | 2(Loss) | true |
| Glaze STATISTICAL TIE | 668.255 | 0.0865565 | 657.54ms | 4604 | 40 | 1293.74 | 6570.43 | 0.0338753 | 3.69046 | 3(Tie) | true |
| simdjson (reflection) STATISTICAL TIE | 665.566 | 0.239682 | 703.949ms | 4604 | 30 | 7500.31 | 6596.97 | 0.0460019 | 3.70493 | 3(Tie) | true |
| simdjson (ondemand) | 526.604 | 0.0721372 | 856.025ms | 4604 | 80 | 2894.09 | 8337.8 | 0.211232 | 4.68621 | 5(Loss) | true |

----
### Marine IK Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1131.96 | 0.104139 | 467.256ms | 4604 | 40 | 652.676 | 3878.88 | 0.0590458 | 2.17221 | 1(Win) | true |
| Jsonifier (two-stage) | 952.165 | 0.0597557 | 540.886ms | 4604 | 80 | 607.428 | 4611.3 | 0.219628 | 2.58424 | 2(Loss) | true |
| Glaze | 773.955 | 0.122787 | 646.24ms | 4604 | 4890 | 237274 | 5673.09 | 0.081249 | 3.18388 | 3(Loss) | true |
| simdjson (reflection) | 742.183 | 0.161129 | 667.081ms | 4604 | 40 | 3634.61 | 5915.95 | 0.21655 | 3.32168 | 4(Loss) | true |
| simdjson (ondemand) | 549.812 | 0.132756 | 889.765ms | 4604 | 2560 | 287734 | 7985.84 | 0.0998954 | 4.48818 | 5(Loss) | true |

----
### Marine IK Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2085.42 | 0.130714 | 232.84ms | 4918 | 30 | 259.275 | 2249.03 | 0.103856 | 1.17292 | 1(Win) | true |
| simdjson (reflection) | 1496.37 | 0.0312121 | 316.533ms | 4918 | 80 | 76.5665 | 3134.38 | 0.170397 | 1.64045 | 2(Loss) | true |
| Glaze | 1034.35 | 0.0853304 | 432.257ms | 4604 | 40 | 524.81 | 4244.9 | 0.238931 | 2.37803 | 3(Loss) | true |

----
### Marine IK Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2068.07 | 0.0448929 | 232.21ms | 4918 | 80 | 82.9266 | 2267.9 | 0.078205 | 1.18352 | 1(Win) | true |
| simdjson (reflection) | 1506.46 | 0.050715 | 330.521ms | 4918 | 30 | 74.792 | 3113.37 | 0.0738205 | 1.62932 | 2(Loss) | true |
| Glaze | 1092.22 | 0.0628552 | 401.35ms | 4604 | 40 | 255.385 | 4020 | 0.0927828 | 2.25127 | 3(Loss) | true |

----
### Marine IK Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 2713.73 | 0.140073 | 646.502ms | 18245 | 2560 | 206491 | 6411.75 | 0.0269878 | 0.9085 | 1(Win) | true |
| Jsonifier | 2497.58 | 0.132503 | 702.263ms | 18245 | 2560 | 218142 | 6966.67 | 0.14603 | 0.987471 | 2(Loss) | true |
| simdjson (reflection) | 2317.92 | 0.194213 | 755.423ms | 18245 | 1280 | 272055 | 7506.62 | 0.0648277 | 1.06423 | 3(Loss) | true |
| simdjson (ondemand) | 1808.93 | 0.101251 | 966.106ms | 18245 | 4890 | 463817 | 9618.81 | 0.294193 | 1.36475 | 4(Loss) | true |
| Glaze | 1800.13 | 0.172302 | 966.753ms | 18245 | 1280 | 355034 | 9665.83 | 0.0746759 | 1.37151 | 5(Loss) | true |

----
### Marine IK Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 3121.37 | 0.0563788 | 646.805ms | 18245 | 80 | 790.169 | 5574.41 | 0.0724817 | 0.789242 | 1(Win) | true |
| Jsonifier | 2832.3 | 0.120456 | 700.691ms | 18245 | 4890 | 267778 | 6143.35 | 0.0421242 | 0.870294 | 2(Loss) | true |
| simdjson (reflection) | 2530.42 | 0.314537 | 764.823ms | 18245 | 640 | 299383 | 6876.24 | 0.00940828 | 0.974527 | 3(Loss) | true |
| Glaze | 1991.86 | 0.048782 | 948.372ms | 18245 | 40 | 726.356 | 8735.45 | 0.164004 | 1.23901 | 4(Loss) | true |
| simdjson (ondemand) | 1899.7 | 0.0892333 | 1011.01ms | 18245 | 4890 | 326648 | 9159.21 | 0.0315984 | 1.2994 | 5(Loss) | true |

----
### Marine IK Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 9161 | 0.0523413 | 263.368ms | 24893 | 80 | 147.18 | 2591.4 | 0.1072 | 0.267471 | 1(Win) | true |
| Glaze | 3528.9 | 0.254923 | 670.68ms | 24579 | 640 | 183505 | 6642.4 | 0.0661033 | 0.698649 | 2(Loss) | true |
| simdjson (reflection) | 565.776 | 0.0619697 | 4236.07ms | 24893 | 4890 | 3.30624e+06 | 41959.8 | 0.189488 | 4.37328 | 3(Loss) | true |

----
### Marine IK Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 9639.16 | 0.024739 | 251.534ms | 24893 | 320 | 118.792 | 2462.85 | 0.187186 | 0.254143 | 1(Win) | true |
| Glaze | 4109.98 | 0.17106 | 576.376ms | 24579 | 2560 | 243660 | 5703.28 | 0.229857 | 0.599669 | 2(Loss) | true |
| simdjson (reflection) | 565.033 | 0.0466802 | 4250.84ms | 24893 | 4890 | 1.88097e+06 | 42014.9 | 0.00177487 | 4.37904 | 3(Loss) | true |

----
### Random Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2130.34 | 0.114093 | 231.154ms | 5094 | 30 | 203.076 | 2280.4 | 0.105134 | 1.1489 | 1(Win) | true |
| Jsonifier (two-stage) | 1943.54 | 0.0896283 | 259.704ms | 5094 | 160 | 803.051 | 2499.57 | 0.0690594 | 1.26059 | 2(Loss) | true |
| simdjson (reflection) | 1411.52 | 0.475628 | 348.269ms | 5094 | 320 | 85748.9 | 3441.69 | 0.108568 | 1.74068 | 3(Loss) | true |
| simdjson (ondemand) | 1274.1 | 0.152918 | 386.966ms | 5094 | 4890 | 166239 | 3812.9 | 0.449145 | 1.92991 | 4(Loss) | true |
| Glaze | 1254.39 | 0.102386 | 391.682ms | 5094 | 30 | 471.683 | 3872.8 | 0.0844202 | 1.96127 | 5(Loss) | true |

----
### Random Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2642.7 | 0.0751207 | 229.001ms | 5094 | 80 | 152.556 | 1838.28 | 0.0952887 | 0.923859 | 1(Win) | true |
| Jsonifier (two-stage) | 2342.73 | 0.0757034 | 255.491ms | 5094 | 320 | 788.596 | 2073.66 | 0.000904192 | 1.0435 | 2(Loss) | true |
| simdjson (ondemand) | 1560.28 | 0.147125 | 398.663ms | 5094 | 80 | 1678.73 | 3113.56 | 0.0060224 | 1.57324 | 3(Loss) | true |
| simdjson (reflection) | 1524.62 | 0.0556919 | 396.171ms | 5094 | 160 | 503.844 | 3186.37 | 0.0570465 | 1.61068 | 4(Loss) | true |
| Glaze | 1484.75 | 0.138863 | 372.992ms | 5094 | 30 | 619.306 | 3271.93 | 0.173491 | 1.65453 | 5(Loss) | true |

----
### Random Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 18632.1 | 0.0771423 | 28.6905ms | 5094 | 640 | 25.8918 | 260.734 | 0.020371 | 0.119322 | 1(Win) | true |
| simdjson (reflection) | 11388.1 | 0.057605 | 45.1908ms | 5094 | 640 | 38.6468 | 426.586 | 0.103031 | 0.203733 | 2(Loss) | true |
| Glaze | 3716.92 | 0.120277 | 134.116ms | 5094 | 30 | 74.1379 | 1307 | 0.101911 | 0.651957 | 3(Loss) | true |

----
### Random Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 20216.5 | 0.0354125 | 26.5786ms | 5094 | 30 | 0.217241 | 240.3 | 0.0138696 | 0.109043 | 1(Win) | true |
| simdjson (reflection) | 12698.5 | 0.0588522 | 41.029ms | 5094 | 320 | 16.2214 | 382.566 | 0.134599 | 0.181338 | 2(Loss) | true |
| Glaze | 3023.47 | 0.288321 | 123.098ms | 5094 | 30 | 643.84 | 1606.77 | 0.164159 | 0.803874 | 3(Loss) | true |

----
### Random Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2692.64 | 0.249635 | 287.762ms | 8051 | 2560 | 129716 | 2851.49 | 0.0858053 | 0.910818 | 1(Win) | true |
| Jsonifier (two-stage) | 2122.06 | 0.188414 | 366.996ms | 8051 | 2560 | 118973 | 3618.19 | 0.134867 | 1.15799 | 2(Loss) | true |
| simdjson (reflection) | 2078.57 | 0.104891 | 374.704ms | 8051 | 30 | 450.369 | 3693.9 | 0 | 1.18217 | 3(Loss) | true |
| simdjson (ondemand) | 1855.24 | 0.149332 | 418.445ms | 8051 | 30 | 1145.84 | 4138.57 | 0.031402 | 1.32588 | 4(Loss) | true |
| Glaze | 1622.81 | 0.309501 | 489.015ms | 8051 | 640 | 137237 | 4731.33 | 0.0128482 | 1.51707 | 5(Loss) | true |

----
### Random Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3276.81 | 0.0530576 | 281.893ms | 8051 | 160 | 247.294 | 2343.14 | 0.178128 | 0.747028 | 1(Win) | true |
| Jsonifier (two-stage) | 2811.36 | 0.237443 | 321.519ms | 8051 | 40 | 1682.07 | 2731.07 | 0.205775 | 0.871528 | 2(Loss) | true |
| simdjson (ondemand) | 2271.27 | 0.251321 | 382.531ms | 8051 | 1280 | 92391.3 | 3380.51 | 0.106333 | 1.08144 | 3(Loss) | true |
| simdjson (reflection) | 2216.95 | 0.0581642 | 385.967ms | 8051 | 80 | 324.631 | 3463.34 | 0.134443 | 1.1078 | 4(Loss) | true |
| Glaze | 1905.26 | 0.0476031 | 455.231ms | 8051 | 80 | 294.41 | 4029.91 | 0.0839883 | 1.2907 | 5(Loss) | true |

----
### Random Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 29989.4 | 0.100037 | 32.0184ms | 9255 | 320 | 27.739 | 294.312 | 0.142483 | 0.0753353 | 1(Win) | true |
| Glaze | 4051.02 | 0.387256 | 226.131ms | 9255 | 40 | 2847.61 | 2178.78 | 0.00879622 | 0.603976 | 2(Loss) | true |
| simdjson (reflection) | 593.549 | 0.0689344 | 1498.74ms | 9255 | 4890 | 513832 | 14870.3 | 0.181143 | 4.16407 | 3(Loss) | true |

----
### Random Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 33477.4 | 0.0778214 | 28.7691ms | 9255 | 640 | 26.9419 | 263.648 | 0.0479812 | 0.0666699 | 1(Win) | true |
| Glaze | 4739.09 | 0.0600675 | 187.36ms | 9255 | 80 | 100.123 | 1862.44 | 0.0623793 | 0.515065 | 2(Loss) | true |
| simdjson (reflection) | 584.59 | 0.353766 | 1547.71ms | 9255 | 160 | 456458 | 15098.2 | 0.00935455 | 4.22793 | 3(Loss) | true |

----
### Twitter Partial Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 7263.22 | 0.0920389 | 40.7856ms | 2889 | 320 | 39.0059 | 379.331 | 0 | 0.317666 | 1(Win) | true |
| Jsonifier (two-stage) | 7188.31 | 0.103386 | 40.9049ms | 2889 | 320 | 50.248 | 383.284 | 0.00733843 | 0.321102 | 2(Loss) | true |
| simdjson (ondemand) | 7032.8 | 0.0356874 | 41.7591ms | 2889 | 1280 | 25.0195 | 391.759 | 0.00757742 | 0.329031 | 3(Loss) | true |
| simdjson (reflection) | 6818.87 | 0.111394 | 43.1144ms | 2889 | 160 | 32.4126 | 404.05 | 0.114597 | 0.339689 | 4(Loss) | true |
| Glaze | 3190.04 | 0.0438806 | 93.2669ms | 2889 | 320 | 45.9619 | 863.678 | 1.21561 | 0.753217 | 5(Loss) | true |

----
### Twitter Partial Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 7720.66 | 0.126274 | 38.5926ms | 2889 | 160 | 32.4886 | 356.856 | 0.0192617 | 0.296426 | 1(Win) | true |
| Jsonifier | 7667.68 | 0.0833025 | 38.9171ms | 2889 | 320 | 28.6704 | 359.322 | 0.0443741 | 0.299064 | 2(Loss) | true |
| simdjson (reflection) | 7053.07 | 0.175086 | 41.8603ms | 2889 | 30 | 14.0333 | 390.633 | 0.196648 | 0.327253 | 3(Loss) | true |
| simdjson (ondemand) | 6955.35 | 0.0851596 | 42.491ms | 2889 | 320 | 36.4146 | 396.122 | 0.086064 | 0.331329 | 4(Loss) | true |
| Glaze | 3207.83 | 0.166367 | 88.6465ms | 2889 | 80 | 163.342 | 858.888 | 0.191018 | 0.748814 | 5(Loss) | true |

----
### Twitter Partial Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 7876.14 | 0.139703 | 49.2748ms | 3808 | 80 | 33.1948 | 461.087 | 0.0298119 | 0.296626 | 1(Win) | true |
| simdjson (ondemand) | 7756.91 | 0.130732 | 49.7648ms | 3808 | 80 | 29.969 | 468.175 | 0.0587042 | 0.301244 | 2(Loss) | true |
| simdjson (reflection) | 7695.04 | 0.0442244 | 49.7225ms | 3808 | 640 | 27.8789 | 471.939 | 0.01953 | 0.303646 | 3(Loss) | true |
| Jsonifier (two-stage) | 7584.88 | 0.0840935 | 50.4094ms | 3808 | 160 | 25.9383 | 478.794 | 0.116313 | 0.307895 | 4(Loss) | true |
| Glaze | 3842.24 | 0.0371682 | 98.1482ms | 3808 | 320 | 39.4928 | 945.175 | 0.168904 | 0.627405 | 5(Loss) | true |

----
### Twitter Partial Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 8329.04 | 0.0660839 | 48.1308ms | 3808 | 320 | 26.5672 | 436.016 | 0.0408696 | 0.279408 | 1(Win) | true |
| simdjson (reflection) | 8211.13 | 0.0439187 | 46.9861ms | 3808 | 640 | 24.1472 | 442.277 | 0.00247294 | 0.283792 | 2(Loss) | true |
| Jsonifier STATISTICAL TIE | 8118.52 | 0.0814713 | 48.1069ms | 3808 | 320 | 42.5011 | 447.322 | 0.0802747 | 0.286775 | 3(Tie) | true |
| simdjson (ondemand) STATISTICAL TIE | 8115.06 | 0.0701979 | 47.062ms | 3808 | 320 | 31.5798 | 447.512 | 0.0572938 | 0.286964 | 3(Tie) | true |
| Glaze | 3903.12 | 0.129515 | 96.0095ms | 3808 | 30 | 43.5644 | 930.433 | 0.219015 | 0.616745 | 5(Loss) | true |

----
### Twitter Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2436.62 | 0.18139 | 115.735ms | 2889 | 30 | 126.202 | 1130.73 | 0.0559795 | 0.992316 | 1(Win) | true |
| Jsonifier (two-stage) | 2055.97 | 0.0693354 | 137.216ms | 2889 | 320 | 276.263 | 1340.08 | 0.000466387 | 1.17985 | 2(Loss) | true |
| Glaze | 2019.84 | 0.127167 | 137.372ms | 2889 | 40 | 120.356 | 1364.05 | 0.0476749 | 1.20233 | 3(Loss) | true |
| simdjson (reflection) | 1995.66 | 0.22492 | 142.175ms | 2889 | 40 | 385.687 | 1380.58 | 0.0585848 | 1.21761 | 4(Loss) | true |
| simdjson (ondemand) | 1126.1 | 0.117115 | 248.698ms | 2889 | 30 | 246.309 | 2446.63 | 0.0857586 | 2.17396 | 5(Loss) | true |

----
### Twitter Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2786.8 | 0.0832669 | 106.602ms | 2889 | 160 | 108.43 | 988.65 | 0.473837 | 0.864707 | 1(Win) | true |
| Jsonifier (two-stage) | 2287.89 | 0.095335 | 131.364ms | 2889 | 160 | 210.887 | 1204.24 | 0.159067 | 1.05777 | 2(Loss) | true |
| Glaze | 2267.6 | 0.0722713 | 129.062ms | 2889 | 160 | 123.371 | 1215.01 | 0.210459 | 1.06883 | 3(Loss) | true |
| simdjson (reflection) | 2163.03 | 0.184872 | 134.419ms | 2889 | 80 | 443.608 | 1273.75 | 0.121836 | 1.12152 | 4(Loss) | true |
| simdjson (ondemand) | 1224.03 | 0.0422408 | 235.353ms | 2889 | 320 | 289.284 | 2250.9 | 0.177253 | 1.99926 | 5(Loss) | true |

----
### Twitter Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 10349 | 0.0667998 | 29.8752ms | 2963 | 1280 | 42.5821 | 273.045 | 0.071766 | 0.215544 | 1(Win) | true |
| simdjson (reflection) | 9259.02 | 0.141211 | 33.1851ms | 2963 | 320 | 59.4318 | 305.188 | 0.0818498 | 0.243952 | 2(Loss) | true |
| Glaze | 5398.84 | 0.130532 | 54.9682ms | 2963 | 1280 | 597.458 | 523.397 | 0.254697 | 0.435376 | 3(Loss) | true |

----
### Twitter Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 13453.3 | 0.0907947 | 23.5583ms | 2963 | 1280 | 46.5519 | 210.041 | 0.124386 | 0.160567 | 1(Win) | true |
| simdjson (reflection) | 8377.47 | 0.900208 | 35.7956ms | 2963 | 2560 | 23602.8 | 337.302 | 0.0211975 | 0.269655 | 2(Loss) | true |
| Glaze | 7163.29 | 0.139212 | 42.8769ms | 2963 | 80 | 24.1259 | 394.475 | 0.0316977 | 0.322743 | 3(Loss) | true |

----
### Twitter Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2660.15 | 0.0736663 | 139.929ms | 3808 | 160 | 161.822 | 1365.18 | 0.0838503 | 0.912339 | 1(Win) | true |
| Jsonifier (two-stage) | 2496.93 | 0.181675 | 148.842ms | 3808 | 40 | 279.276 | 1454.42 | 0.247559 | 0.97326 | 2(Loss) | true |
| simdjson (reflection) | 2435.06 | 0.1249 | 154.84ms | 3808 | 80 | 277.579 | 1491.38 | 0.142283 | 0.998349 | 3(Loss) | true |
| Glaze | 2109.28 | 0.0637001 | 179.061ms | 3808 | 80 | 96.2272 | 1721.72 | 0.0973809 | 1.15522 | 4(Loss) | true |
| simdjson (ondemand) | 1438.29 | 0.0849617 | 259.396ms | 3808 | 80 | 368.161 | 2524.94 | 0.155195 | 1.70306 | 5(Loss) | true |

----
### Twitter Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2879.07 | 0.0928486 | 133.624ms | 3808 | 80 | 109.731 | 1261.38 | 0.00990884 | 0.840484 | 1(Win) | true |
| Jsonifier (two-stage) | 2714 | 0.117178 | 142.236ms | 3808 | 160 | 393.356 | 1338.09 | 0.0695469 | 0.893458 | 2(Loss) | true |
| simdjson (reflection) | 2601.45 | 0.125169 | 148.775ms | 3808 | 160 | 488.516 | 1395.99 | 0.0797563 | 0.933868 | 3(Loss) | true |
| Glaze | 2250.51 | 0.0896496 | 171.03ms | 3808 | 40 | 83.7122 | 1613.67 | 0.0335785 | 1.08181 | 4(Loss) | true |
| simdjson (ondemand) | 1491.86 | 0.0619398 | 251.486ms | 3808 | 160 | 363.745 | 2434.27 | 0.015146 | 1.64038 | 5(Loss) | true |

----
### Twitter Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 14552.2 | 0.446411 | 30.6233ms | 4300 | 30 | 47.4759 | 281.8 | 0.353607 | 0.153783 | 1(Win) | true |
| Glaze | 3782.57 | 0.045721 | 110.852ms | 4300 | 640 | 157.244 | 1084.13 | 0.347856 | 0.638158 | 2(Loss) | true |
| simdjson (reflection) | 612.098 | 0.125371 | 680.161ms | 4300 | 40 | 2821.94 | 6699.57 | 0.14594 | 4.02802 | 3(Loss) | true |

----
### Twitter Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 17891.1 | 0.0473675 | 25.2683ms | 4300 | 2560 | 30.1761 | 229.209 | 0.021819 | 0.122237 | 1(Win) | true |
| Glaze | 4677.54 | 0.0561901 | 91.6245ms | 4300 | 160 | 38.8277 | 876.7 | 0.187852 | 0.512874 | 2(Loss) | true |
| simdjson (reflection) | 601.737 | 0.0977373 | 660.315ms | 4300 | 30 | 1330.96 | 6814.93 | 0.202416 | 4.0973 | 3(Loss) | true |

----
### Minify Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Minify%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Minify%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Minify%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 25788 | 0.156672 | 1729.11ms | 466906 | 4890 | 3.57862e+06 | 17266.8 | 0.215781 | 0.0958497 | 1(Win) | true |
| simdjson (ondemand) | 16177.6 | 0.11714 | 2784ms | 466906 | 1280 | 1.3306e+06 | 27524.2 | 0.0523762 | 0.152886 | 2(Loss) | true |
| Glaze | 2568.53 | 0.250716 | 8668.58ms | 466906 | 40 | 7.55642e+06 | 173359 | 0.315935 | 0.963754 | 3(Loss) | true |

----
### Minify Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Minify%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Minify%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Minify%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 25829.4 | 0.177478 | 1727.75ms | 466906 | 1280 | 1.1982e+06 | 17239.1 | 0.0652387 | 0.0956932 | 1(Win) | true |
| simdjson (ondemand) | 17762.9 | 0.015269 | 2482.66ms | 466906 | 30 | 439.513 | 25067.7 | 0.0810478 | 0.139233 | 2(Loss) | true |
| Glaze | 2683.41 | 0.130648 | 8665.34ms | 466906 | 160 | 7.51987e+06 | 165937 | 0.00932498 | 0.92248 | 3(Loss) | true |

----
### Prettify Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Prettify%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Prettify%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Prettify%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 5114.94 | 0.153792 | 6850.97ms | 699405 | 320 | 1.28704e+07 | 130403 | 0.0265213 | 0.483923 | 1(Win) | true |
| Glaze | 3254.63 | 0.238482 | 5497.42ms | 699405 | 30 | 7.16618e+06 | 204940 | 0.68029 | 0.760595 | 2(Loss) | true |
| simdjson (ondemand) | 2750.94 | 0.254522 | 6892.22ms | 767297 | 320 | 1.46678e+08 | 266000 | 0.107473 | 0.899856 | 3(Loss) | true |

----
### Prettify Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Prettify%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Prettify%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Prettify%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 4976.17 | 0.163556 | 6993.26ms | 699405 | 160 | 7.68989e+06 | 134040 | 0.235693 | 0.497423 | 1(Win) | true |
| Glaze | 3377.8 | 0.124222 | 5066.68ms | 699405 | 160 | 9.62726e+06 | 197467 | 0.318632 | 0.732862 | 2(Loss) | true |
| simdjson (ondemand) | 2625.89 | 0.0813632 | 6996.94ms | 767297 | 320 | 1.64505e+07 | 278668 | 0.253048 | 0.942691 | 3(Loss) | true |

----
### Validate Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Validate%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Validate%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Validate%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3089.49 | 0.0957479 | 9842.45ms | 631514 | 320 | 1.11481e+07 | 194938 | 0.0775591 | 0.801237 | 1(Win) | true |
| Glaze | 2346.2 | 0.0521101 | 6440.79ms | 631514 | 640 | 1.14515e+07 | 256696 | 0.246634 | 1.05514 | 2(Loss) | true |
