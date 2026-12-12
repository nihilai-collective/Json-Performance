# Json-Performance: Jsonifier (Fused vs Two-Stage) vs Glaze vs simdjson (AVX512)
Just a bit of performance profiling of some JSON libraries (compiled and run on Linux 7.0.0-1020-azure using the GCC 16.2.0 compiler).  

Latest results: (Dec 12, 2026)
#### Here are the commits we used:
----
| Jsonifier: [8592946](https://github.com/nihilai-collective/Jsonifier/commit/8592946)  
| Glaze: [bc55f19d](https://github.com/stephenberry/glaze/commit/bc55f19d)  
| simdjson: [3895ad6ff](https://github.com/simdjson/simdjson/commit/3895ad6ff)  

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
### Bool Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Bool%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Bool%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 4544.3 | 0.154411 | 22.0574ms | 905 | 80 | 6.88038 | 189.925 | 0.718766 | 0.469227 | 1(Win) | true |
| Glaze | 3078.01 | 0.16543 | 38.936ms | 905 | 30 | 6.45517 | 280.4 | 1.17481 | 0.730571 | 2(Loss) | true |
| simdjson (reflection) | 1607.07 | 0.102304 | 56.7762ms | 905 | 80 | 24.1494 | 537.05 | 0.00465484 | 1.46366 | 3(Loss) | true |
| simdjson (ondemand) | 545.402 | 0.0244964 | 165.535ms | 905 | 320 | 48.0859 | 1582.46 | 0.44073 | 4.46191 | 4(Loss) | true |

----
### String Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/String%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/String%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1609.05 | 0.112838 | 255.111ms | 4215 | 160 | 1271.42 | 2498.2 | 0.340399 | 1.52249 | 1(Win) | true |
| simdjson (reflection) | 1497.82 | 0.294103 | 277.941ms | 4215 | 30 | 1868.96 | 2683.73 | 0.249029 | 1.63625 | 2(Loss) | true |
| Glaze | 1017.1 | 0.473701 | 409.566ms | 4215 | 320 | 112156 | 3952.14 | 0.18648 | 2.41783 | 3(Loss) | true |

----
### Github Events Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2079.15 | 0.192497 | 2953.82ms | 65103 | 640 | 2.11476e+06 | 29861.8 | 0.126334 | 1.18968 | 1(Win) | true |
| simdjson (reflection) | 2006.79 | 0.128688 | 3142.15ms | 65103 | 2560 | 4.05803e+06 | 30938.5 | 0.1237 | 1.23259 | 2(Loss) | true |
| Jsonifier (two-stage) | 1803.73 | 0.631108 | 3358.34ms | 65103 | 80 | 3.77536e+06 | 34421.6 | 0.542561 | 1.37141 | 3(Loss) | true |
| Glaze | 1630.41 | 0.0627494 | 3862.84ms | 65103 | 4890 | 2.79212e+06 | 38080.6 | 0.732647 | 1.51742 | 4(Loss) | true |
| simdjson (ondemand) | 1527.1 | 0.263808 | 4213.11ms | 65103 | 320 | 3.68123e+06 | 40656.9 | 0.157756 | 1.62017 | 5(Loss) | true |

----
### Github Events Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2410.88 | 0.0655413 | 91.949ms | 2158 | 320 | 100.168 | 853.641 | 0.360019 | 0.994727 | 1(Win) | true |
| simdjson (reflection) | 2233.78 | 0.268765 | 96.0512ms | 2158 | 4890 | 29983.1 | 921.321 | 0.971987 | 1.07551 | 2(Loss) | true |
| Glaze | 2117.19 | 0.0720553 | 103.509ms | 2158 | 160 | 78.4937 | 972.056 | 0.457951 | 1.13839 | 3(Loss) | true |
| Jsonifier (two-stage) | 2085.93 | 0.107574 | 107.737ms | 2158 | 160 | 180.236 | 986.625 | 0.18023 | 1.15566 | 4(Loss) | true |
| simdjson (ondemand) | 1630.75 | 0.3603 | 129.605ms | 2158 | 1280 | 26464.6 | 1262.01 | 0.456958 | 1.4869 | 5(Loss) | true |

----
### Twitter Partial Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Partial%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Partial%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 10425.2 | 0.626436 | 5949.56ms | 631514 | 40 | 5.23851e+06 | 57769.3 | 0.0527827 | 0.237311 | 1(Win) | true |
| Jsonifier | 9894.7 | 0.158609 | 5931.73ms | 631514 | 1280 | 1.19296e+07 | 60866.8 | 0.00130663 | 0.25003 | 2(Loss) | true |
| simdjson (reflection) STATISTICAL TIE | 8844.67 | 0.212998 | 6849.54ms | 631514 | 320 | 6.73137e+06 | 68092.9 | 0.205184 | 0.279782 | 3(Tie) | true |
| simdjson (ondemand) STATISTICAL TIE | 8833 | 0.0957165 | 6750.45ms | 631514 | 2560 | 1.09034e+07 | 68182.8 | 0.729642 | 0.280134 | 3(Tie) | true |
| Glaze | 3905.54 | 0.122612 | 8176.12ms | 631514 | 640 | 2.28799e+07 | 154206 | 1.4517 | 0.633807 | 5(Loss) | true |
