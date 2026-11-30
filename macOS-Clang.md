# Json-Performance: Jsonifier (Fused vs Two-Stage) vs Glaze vs simdjson
Just a bit of performance profiling of some JSON libraries (compiled and run on macOS 25.6.0 using the Clang 23.1.6 compiler).  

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
* **simdjson (reflection):** Not in this run, since this toolchain does not support P2996 static reflection yet.
* **Jsonifier:** We test both the fused scalar structural iteration and the two-stage indexing. The Partial tests always use two-stage parsing.
* **Summary Rows:** `*(combined)` rows are the best rank across each library's variants, they don't sum with the per-test rows.

---
*Generated with BenchmarkSuite commit: [23af44c](https://github.com/nihilai-collective/benchmarksuite/commit/23af44c)*

----
### Bool Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/macOS-Clang/Bool%20Test%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Bool%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Glaze | 1087.11 | 0.820051 | 89.5284ms | 905 | 2560 | 108510 | 793.916 | 1.58025 | 1(Win) | true |
| Jsonifier | 982.141 | 0.422248 | 90.8455ms | 905 | 640 | 8811.78 | 878.769 | 0.367268 | 2(Loss) | true |
| simdjson (ondemand) | 266.893 | 0.22572 | 325.571ms | 905 | 4890 | 260538 | 3233.78 | 0.644238 | 3(Loss) | true |

----
### Bool Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/macOS-Clang/Bool%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Bool%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Glaze STATISTICAL TIE | 1157.09 | 0.397749 | 79.1149ms | 905 | 1280 | 11266.6 | 745.902 | 3.75492 | 1(Tie) | true |
| Jsonifier STATISTICAL TIE | 1138.34 | 0.891715 | 105.851ms | 905 | 1280 | 58507.5 | 758.184 | 2.20938 | 1(Tie) | true |
| simdjson (ondemand) | 271.219 | 0.694776 | 341.147ms | 905 | 320 | 156421 | 3182.21 | 1.00867 | 3(Loss) | true |

----
### Bool Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/macOS-Clang/Bool%20Test%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Bool%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1840.93 | 0.432061 | 53.2867ms | 905 | 80 | 328.247 | 468.825 | 0.714286 | 1(Win) | true |
| Glaze | 117.642 | 0.552116 | 762.976ms | 905 | 1280 | 2.10011e+06 | 7336.44 | 1.36291 | 2(Loss) | true |

----
### Bool Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/macOS-Clang/Bool%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Bool%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2903.7 | 0.876826 | 42.8193ms | 905 | 30 | 203.771 | 297.233 | 0.0112158 | 1(Win) | true |
| Glaze | 703.728 | 0.312085 | 145.292ms | 905 | 30 | 439.495 | 1226.43 | 0.458703 | 2(Loss) | true |

----
### Double Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/macOS-Clang/Double%20Test%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Double%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 858.188 | 0.224931 | 211.651ms | 1811 | 30 | 614.741 | 2012.5 | 0.0696136 | 1(Win) | true |
| Glaze | 762.56 | 0.148152 | 242.565ms | 1811 | 160 | 1801.44 | 2264.88 | 0.0828546 | 2(Loss) | true |
| simdjson (ondemand) | 260.767 | 0.223551 | 667.951ms | 1811 | 4890 | 1.07199e+06 | 6623.16 | 0.537445 | 3(Loss) | true |

----
### Double Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/macOS-Clang/Double%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Double%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1055.04 | 0.164551 | 180.493ms | 1811 | 80 | 580.481 | 1637 | 0.662955 | 1(Win) | true |
| Glaze | 936.438 | 0.305217 | 205.328ms | 1811 | 30 | 950.644 | 1844.33 | 0.00542231 | 2(Loss) | true |
| simdjson (ondemand) | 297.496 | 0.139001 | 601.896ms | 1811 | 30 | 1953.57 | 5805.47 | 0.358415 | 3(Loss) | true |

----
### Double Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/macOS-Clang/Double%20Test%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Double%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 298.713 | 0.148991 | 644.883ms | 1997 | 4890 | 441239 | 6375.64 | 0.171662 | 1(Win) | true |
| Glaze | 205.501 | 0.210581 | 850.729ms | 1798 | 2560 | 790372 | 8344.02 | 0.246055 | 2(Loss) | true |

----
### Double Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/macOS-Clang/Double%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Double%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 901.645 | 0.119918 | 223.572ms | 1997 | 160 | 1026.53 | 2112.24 | 0.207556 | 1(Win) | true |
| Glaze | 655.285 | 0.207939 | 286.847ms | 1798 | 30 | 888.202 | 2616.73 | 0.165876 | 2(Loss) | true |

----
### Int64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/macOS-Clang/Int64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Int64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1065.19 | 0.186066 | 131.778ms | 1313 | 80 | 382.733 | 1175.54 | 0.213276 | 1(Win) | true |
| Glaze | 617.855 | 0.358132 | 199.646ms | 1313 | 1280 | 67430.1 | 2026.65 | 0.462901 | 2(Loss) | true |
| simdjson (ondemand) | 283.159 | 0.108315 | 459.112ms | 1313 | 30 | 688.282 | 4422.17 | 0.127978 | 3(Loss) | true |

----
### Int64 Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/macOS-Clang/Int64%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Int64%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1369.86 | 0.293402 | 97.2788ms | 1313 | 160 | 1150.86 | 914.087 | 0.0602055 | 1(Win) | true |
| Glaze | 792.967 | 0.251096 | 167.784ms | 1313 | 80 | 1257.74 | 1579.1 | 0.261909 | 2(Loss) | true |
| simdjson (ondemand) | 313.789 | 0.0480811 | 416.767ms | 1313 | 320 | 1178.02 | 3990.5 | 0.873382 | 3(Loss) | true |

----
### Int64 Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/macOS-Clang/Int64%20Test%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Int64%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1166.16 | 0.0785319 | 113.245ms | 1313 | 1280 | 910.155 | 1073.76 | 0.0485534 | 1(Win) | true |
| Glaze | 172.763 | 0.089037 | 770.676ms | 1313 | 80 | 3331.67 | 7247.95 | 0.0131054 | 2(Loss) | true |

----
### Int64 Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/macOS-Clang/Int64%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Int64%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1167.02 | 0.578565 | 110.476ms | 1313 | 640 | 24663.6 | 1072.97 | 0.491385 | 1(Win) | true |
| Glaze | 789.249 | 0.439759 | 177.898ms | 1313 | 1280 | 62307.5 | 1586.54 | 0.0429086 | 2(Loss) | true |

----
### String Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/macOS-Clang/String%20Test%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/String%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1001.78 | 0.124672 | 381.643ms | 4215 | 40 | 1001.02 | 4012.57 | 0.068695 | 1(Win) | true |
| Glaze | 782.279 | 0.185303 | 530.558ms | 4215 | 2560 | 232101 | 5138.5 | 1.04572 | 2(Loss) | true |
| simdjson (ondemand) | 579.616 | 0.739296 | 652.657ms | 4215 | 1280 | 3.36481e+06 | 6935.17 | 0.969575 | 3(Loss) | true |

----
### String Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/macOS-Clang/String%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/String%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1509.12 | 0.122019 | 326.747ms | 4215 | 4890 | 51655.1 | 2663.63 | 0.202781 | 1(Win) | true |
| Glaze | 969.584 | 1.20225 | 466.063ms | 4215 | 80 | 198748 | 4145.84 | 0.551414 | 2(Loss) | true |
| simdjson (ondemand) | 774.465 | 0.717084 | 585.052ms | 4215 | 160 | 221642 | 5190.34 | 0.0367134 | 3(Loss) | true |

----
### String Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/macOS-Clang/String%20Test%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/String%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 663.501 | 0.109648 | 573.735ms | 4215 | 40 | 1765.11 | 6058.38 | 0.159952 | 1(Win) | true |
| Glaze | 479.34 | 0.274567 | 830.981ms | 4215 | 1280 | 678602 | 8385.99 | 0.121742 | 2(Loss) | true |

----
### String Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/macOS-Clang/String%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/String%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 3216.42 | 0.186147 | 145.13ms | 4215 | 160 | 865.934 | 1249.76 | 0.354823 | 1(Win) | true |
| Glaze | 1923.71 | 0.182995 | 231.777ms | 4215 | 40 | 584.866 | 2089.57 | 0.034684 | 2(Loss) | true |

----
### Uint64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/macOS-Clang/Uint64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Uint64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1023.21 | 0.290825 | 117.191ms | 1213 | 30 | 324.323 | 1130.57 | 0.245315 | 1(Win) | true |
| Glaze | 586.466 | 0.462996 | 199.391ms | 1213 | 1280 | 106758 | 1972.5 | 2.11548 | 2(Loss) | true |
| simdjson (ondemand) | 253.03 | 0.0979883 | 476.735ms | 1213 | 40 | 802.763 | 4571.82 | 0.0216955 | 3(Loss) | true |

----
### Uint64 Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/macOS-Clang/Uint64%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Uint64%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1416.11 | 0.0799232 | 87.0812ms | 1213 | 1280 | 545.611 | 816.891 | 0.0361639 | 1(Win) | true |
| Glaze | 729.191 | 0.43528 | 163.964ms | 1213 | 40 | 1907.38 | 1586.42 | 2.45188 | 2(Loss) | true |
| simdjson (ondemand) | 267.056 | 0.0526712 | 459.69ms | 1213 | 80 | 416.441 | 4331.7 | 0.154913 | 3(Loss) | true |

----
### Uint64 Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/macOS-Clang/Uint64%20Test%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Uint64%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1056.66 | 0.472095 | 109.884ms | 1213 | 40 | 1068.49 | 1094.78 | 0.15018 | 1(Win) | true |
| Glaze | 162.232 | 0.111186 | 731.561ms | 1213 | 30 | 1885.7 | 7130.57 | 0.388357 | 2(Loss) | true |

----
### Uint64 Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/macOS-Clang/Uint64%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Uint64%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1338.62 | 0.175845 | 97.5852ms | 1213 | 320 | 738.956 | 864.178 | 0.0473941 | 1(Win) | true |
| Glaze | 746.077 | 0.207925 | 172.28ms | 1213 | 2560 | 26607.8 | 1550.52 | 0.0365923 | 2(Loss) | true |

----
### Apache Builds Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1243.98 | 0.104274 | 7295.16ms | 94653 | 2560 | 1.46566e+07 | 72563.9 | 0.681757 | 1(Win) | true |
| Jsonifier (two-stage) | 1176.22 | 0.243696 | 8033.29ms | 94653 | 160 | 5.59644e+06 | 76744.5 | 0.363399 | 2(Loss) | true |
| Glaze | 1025.89 | 0.513797 | 8858.89ms | 94653 | 320 | 6.5403e+07 | 87989.7 | 0.218406 | 3(Loss) | true |
| simdjson (ondemand) | 773.776 | 0.965406 | 5827.68ms | 94653 | 40 | 5.07364e+07 | 116659 | 0.438506 | 4(Loss) | true |

----
### Apache Builds Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Apache%20Builds%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Apache%20Builds%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1717.27 | 0.116934 | 6918.28ms | 94653 | 2560 | 9.67189e+06 | 52564.8 | 0.347922 | 1(Win) | true |
| Jsonifier (two-stage) | 1501.48 | 0.338973 | 7867.64ms | 94653 | 320 | 1.32896e+07 | 60119.4 | 0.375514 | 2(Loss) | true |
| Glaze | 1346.43 | 0.110954 | 8256.18ms | 94653 | 4890 | 2.70583e+07 | 67042.7 | 0.199972 | 3(Loss) | true |
| simdjson (ondemand) | 981.568 | 0.251962 | 5628.61ms | 94653 | 640 | 3.4362e+07 | 91963.2 | 0.0108676 | 4(Loss) | true |

----
### Apache Builds Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Apache%20Builds%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Apache%20Builds%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 9822.77 | 0.438129 | 947.442ms | 94653 | 1280 | 2.07498e+06 | 9189.68 | 0.435844 | 1(Win) | true |
| Glaze | 3370.21 | 0.293796 | 2793.64ms | 94653 | 160 | 990756 | 26784.1 | 0.139269 | 2(Loss) | true |

----
### Apache Builds Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Apache%20Builds%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Apache%20Builds%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 10460.9 | 0.264193 | 881.818ms | 94653 | 2560 | 1.33049e+06 | 8629.07 | 0.351619 | 1(Win) | true |
| Glaze | 3646.26 | 0.847275 | 2620.02ms | 94653 | 320 | 1.4079e+07 | 24756.3 | 0.58672 | 2(Loss) | true |

----
### Apache Builds Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1266.81 | 0.373743 | 9659.41ms | 124597 | 1280 | 1.57307e+08 | 93798.4 | 1.3665 | 1(Win) | true |
| Jsonifier (two-stage) | 1170.27 | 0.32466 | 5272.14ms | 124597 | 1280 | 1.39093e+08 | 101536 | 0.973225 | 2(Loss) | true |
| Glaze | 1149.17 | 0.32202 | 5322.2ms | 124597 | 1280 | 1.41913e+08 | 103400 | 0.701949 | 3(Loss) | true |
| simdjson (ondemand) | 922.218 | 0.580811 | 6741.82ms | 124597 | 320 | 1.79212e+08 | 128847 | 1.77463 | 4(Loss) | true |

----
### Apache Builds Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1612.22 | 0.251785 | 9067.78ms | 124597 | 2560 | 8.81591e+07 | 73702.7 | 1.15813 | 1(Win) | true |
| Jsonifier (two-stage) | 1585.94 | 0.239208 | 9452.94ms | 124597 | 2560 | 8.22309e+07 | 74924.2 | 1.03481 | 2(Loss) | true |
| Glaze | 1325.28 | 0.518222 | 5221.3ms | 124597 | 640 | 1.38169e+08 | 89660 | 0.799785 | 3(Loss) | true |
| simdjson (ondemand) | 1065.75 | 0.983793 | 6509.29ms | 124597 | 160 | 1.925e+08 | 111494 | 0.778072 | 4(Loss) | true |

----
### Apache Builds Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 10359.2 | 0.644709 | 1270.24ms | 136037 | 640 | 4.17225e+06 | 12523.7 | 1.32744 | 1(Win) | true |
| Glaze | 3041.87 | 0.274093 | 4401.71ms | 136076 | 2560 | 3.50042e+07 | 42662 | 1.62226 | 2(Loss) | true |

----
### Apache Builds Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 9857.19 | 0.291269 | 1281.13ms | 136037 | 4890 | 7.1863e+06 | 13161.5 | 0.389387 | 1(Win) | true |
| Glaze | 3378.23 | 0.207379 | 3840.77ms | 136076 | 4890 | 3.1033e+07 | 38414.3 | 0.452663 | 2(Loss) | true |

----
### Canada Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Canada%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Canada%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 633.278 | 1.43004 | 5179.4ms | 2251027 | 30 | 7.04999e+10 | 3.3899e+06 | 0.0791397 | 1(Win) | true |
| Jsonifier (two-stage) | 531.224 | 1.10159 | 5946.1ms | 2251027 | 30 | 5.94518e+10 | 4.04113e+06 | 0.951165 | 2(Loss) | true |
| Glaze | 484.318 | 0.501696 | 6690.93ms | 2251027 | 80 | 3.95615e+10 | 4.43252e+06 | 1.24536 | 3(Loss) | true |
| simdjson (ondemand) | 409.438 | 1.10083 | 7475.8ms | 2251027 | 80 | 2.6651e+11 | 5.24315e+06 | 1.34687 | 4(Loss) | true |

----
### Canada Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Canada%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Canada%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 738.364 | 0.694183 | 5430.02ms | 2251027 | 80 | 3.25881e+10 | 2.90744e+06 | 1.18767 | 1(Win) | true |
| Jsonifier (two-stage) | 646.94 | 0.898738 | 5941.98ms | 2251027 | 30 | 2.66822e+10 | 3.31831e+06 | 0.58731 | 2(Loss) | true |
| Glaze | 561.986 | 1.21675 | 6608.31ms | 2251027 | 30 | 6.48083e+10 | 3.81993e+06 | 0.115454 | 3(Loss) | true |
| simdjson (ondemand) | 506.35 | 0.68014 | 7449.86ms | 2251027 | 40 | 3.32595e+10 | 4.23965e+06 | 0.648965 | 4(Loss) | true |

----
### Canada Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Canada%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Canada%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Glaze | 1540.98 | 0.526632 | 8341.17ms | 2090234 | 160 | 7.42561e+09 | 1.2936e+06 | 0.0402838 | 1(Win) | true |
| Jsonifier | 1416.1 | 0.84798 | 8891.49ms | 2090326 | 320 | 4.55995e+10 | 1.40773e+06 | 1.58287 | 2(Loss) | true |

----
### Canada Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Canada%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Canada%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Glaze | 1618.58 | 0.718403 | 7803.29ms | 2090234 | 80 | 6.26248e+09 | 1.23157e+06 | 2.19167 | 1(Win) | true |
| Jsonifier | 1424.08 | 0.475055 | 8985.88ms | 2090326 | 160 | 7.07561e+09 | 1.39984e+06 | 1.9835 | 2(Loss) | true |

----
### Canada Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Canada%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Canada%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier STATISTICAL TIE | 1206.08 | 0.83118 | 6323.8ms | 5373214 | 40 | 4.98849e+10 | 4.24874e+06 | 1.55821 | 1(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 1190.97 | 1.06729 | 6485.98ms | 5373214 | 40 | 8.43512e+10 | 4.30262e+06 | 0.0945501 | 1(Tie) | true |
| Glaze | 983.03 | 0.629979 | 8006ms | 5373214 | 80 | 8.62735e+10 | 5.21276e+06 | 0.951755 | 3(Loss) | true |
| simdjson (ondemand) | 922.977 | 0.79249 | 8446.65ms | 5373214 | 30 | 5.80758e+10 | 5.55192e+06 | 1.01104 | 4(Loss) | true |

----
### Canada Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Canada%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Canada%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1460.35 | 0.867147 | 6151.91ms | 5373214 | 40 | 3.7034e+10 | 3.50895e+06 | 0.713298 | 1(Win) | true |
| Jsonifier (two-stage) | 1314.6 | 0.617251 | 6807.56ms | 5373214 | 80 | 4.63123e+10 | 3.898e+06 | 2.06955 | 2(Loss) | true |
| simdjson (ondemand) STATISTICAL TIE | 1106.86 | 0.759913 | 8119.76ms | 5373214 | 30 | 3.71304e+10 | 4.62957e+06 | 2.46802 | 3(Tie) | true |
| Glaze STATISTICAL TIE | 1090.06 | 0.543404 | 8108.7ms | 5373214 | 80 | 5.22044e+10 | 4.70095e+06 | 0.593126 | 3(Tie) | true |

----
### Canada Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Canada%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Canada%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 3981.35 | 1.05707 | 5175.23ms | 6661989 | 40 | 1.13818e+10 | 1.59578e+06 | 0.522385 | 1(Win) | true |
| Glaze | 2854.79 | 0.607498 | 7103.76ms | 6661897 | 160 | 2.92454e+10 | 2.22548e+06 | 0.187537 | 2(Loss) | true |

----
### Canada Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Canada%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Canada%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 3816.4 | 0.871438 | 10002ms | 6661989 | 30 | 6.31385e+09 | 1.66475e+06 | 1.38283 | 1(Win) | true |
| Glaze | 3263.51 | 0.898916 | 6298.57ms | 6661897 | 40 | 1.22497e+10 | 1.94676e+06 | 0.430169 | 2(Loss) | true |

----
### CitmCatalog Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1755.62 | 0.230664 | 6828.71ms | 500299 | 1280 | 5.02997e+08 | 271768 | 0.541632 | 1(Win) | true |
| Jsonifier (two-stage) | 1152.26 | 0.334695 | 5361.21ms | 500299 | 640 | 1.22925e+09 | 414077 | 0.0959011 | 2(Loss) | true |
| Glaze | 1008.7 | 0.307035 | 5962.03ms | 500299 | 640 | 1.34985e+09 | 473005 | 1.84554 | 3(Loss) | true |
| simdjson (ondemand) | 691.089 | 0.533459 | 8490.06ms | 500299 | 320 | 4.34053e+09 | 690392 | 2.51047 | 4(Loss) | true |

----
### CitmCatalog Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/CitmCatalog%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/CitmCatalog%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2109.78 | 0.212412 | 6828.74ms | 500299 | 1280 | 2.95361e+08 | 226148 | 0.187841 | 1(Win) | true |
| Jsonifier (two-stage) | 1298.33 | 0.75873 | 9832.46ms | 500299 | 30 | 2.3323e+08 | 367489 | 0.333741 | 2(Loss) | true |
| Glaze | 1196.05 | 0.913144 | 6058.79ms | 500299 | 80 | 1.06152e+09 | 398915 | 2.87463 | 3(Loss) | true |
| simdjson (ondemand) | 770.412 | 0.738503 | 8400.29ms | 500299 | 320 | 6.69371e+09 | 619308 | 1.58784 | 4(Loss) | true |

----
### CitmCatalog Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/CitmCatalog%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/CitmCatalog%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 5691.1 | 0.200025 | 8773.01ms | 500299 | 2560 | 7.19906e+07 | 83836.5 | 0.868833 | 1(Win) | true |
| Glaze | 1757.62 | 0.71614 | 6851.74ms | 500299 | 80 | 3.0234e+08 | 271459 | 0.878761 | 2(Loss) | true |

----
### CitmCatalog Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/CitmCatalog%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/CitmCatalog%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 5373.88 | 0.249362 | 9179.15ms | 500299 | 2560 | 1.25482e+08 | 88785.5 | 0.626142 | 1(Win) | true |
| Glaze | 1828.63 | 0.340889 | 6460.74ms | 500299 | 640 | 5.06309e+08 | 260919 | 0.656757 | 2(Loss) | true |

----
### CitmCatalog Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2869.51 | 0.389884 | 9760.76ms | 1151920 | 640 | 1.42588e+09 | 382838 | 0.793329 | 1(Win) | true |
| Jsonifier (two-stage) | 2408.14 | 1.25994 | 5955.9ms | 1151920 | 30 | 9.91064e+08 | 456185 | 0.134439 | 2(Loss) | true |
| Glaze | 1730 | 0.397938 | 7990.68ms | 1151920 | 320 | 2.0433e+09 | 635003 | 1.33278 | 3(Loss) | true |
| simdjson (ondemand) | 1496.22 | 0.74602 | 9688ms | 1151920 | 160 | 4.80035e+09 | 734220 | 0.883112 | 4(Loss) | true |

----
### CitmCatalog Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/CitmCatalog%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/CitmCatalog%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 3126.97 | 0.20237 | 9930.89ms | 1151920 | 1280 | 6.46995e+08 | 351317 | 1.02023 | 1(Win) | true |
| Jsonifier (two-stage) | 2699.89 | 0.955451 | 5659.47ms | 1151920 | 80 | 1.2091e+09 | 406890 | 2.57727 | 2(Loss) | true |
| Glaze | 2020.73 | 0.295468 | 7784.65ms | 1151920 | 320 | 8.25656e+08 | 543643 | 2.85009 | 3(Loss) | true |
| simdjson (ondemand) | 1572.75 | 0.253829 | 9415.2ms | 1151920 | 640 | 2.01182e+09 | 698495 | 0.651038 | 4(Loss) | true |

----
### CitmCatalog Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/CitmCatalog%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/CitmCatalog%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 9890.06 | 0.521165 | 7268.56ms | 1439562 | 640 | 3.34961e+08 | 138813 | 0.031402 | 1(Win) | true |
| Glaze | 3531.06 | 0.744931 | 10122.7ms | 1439584 | 160 | 1.34219e+09 | 388805 | 0.27525 | 2(Loss) | true |

----
### CitmCatalog Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/CitmCatalog%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/CitmCatalog%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 10027.4 | 0.39775 | 7111.49ms | 1439562 | 640 | 1.89794e+08 | 136912 | 2.71624 | 1(Win) | true |
| Glaze | 3787.66 | 0.961737 | 8712.7ms | 1439584 | 320 | 3.88863e+09 | 362465 | 2.94444 | 2(Loss) | true |

----
### Discord Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Discord%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Discord%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1916.19 | 0.501534 | 2747.48ms | 56369 | 1280 | 2.53405e+07 | 28054.5 | 0.259694 | 1(Win) | true |
| Jsonifier (two-stage) | 1322.78 | 0.912601 | 4008.71ms | 56369 | 160 | 2.20082e+07 | 40639.8 | 0.0249846 | 2(Loss) | true |
| Glaze | 1273.9 | 0.518783 | 4400.4ms | 56369 | 640 | 3.06736e+07 | 42199.4 | 1.04952 | 3(Loss) | true |
| simdjson (ondemand) | 586.1 | 0.37443 | 8948.88ms | 56369 | 1280 | 1.50969e+08 | 91720.9 | 2.80124 | 4(Loss) | true |

----
### Discord Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Discord%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Discord%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2717.61 | 0.552259 | 2583.14ms | 56369 | 160 | 1.90948e+06 | 19781.3 | 0.723946 | 1(Win) | true |
| Glaze | 1654.88 | 0.307619 | 3662.38ms | 56369 | 1280 | 1.27816e+07 | 32484.4 | 1.15843 | 2(Loss) | true |
| Jsonifier (two-stage) | 1546.83 | 0.590662 | 3471.44ms | 56369 | 640 | 2.69683e+07 | 34753.4 | 0.966991 | 3(Loss) | true |
| simdjson (ondemand) | 692.062 | 1.22419 | 7885.5ms | 56369 | 80 | 7.23394e+07 | 77677.5 | 0.231667 | 4(Loss) | true |

----
### Discord Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Discord%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Discord%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 9397.96 | 0.314488 | 543.832ms | 56369 | 2560 | 828439 | 5720.14 | 2.37599 | 1(Win) | true |
| Glaze | 2895.01 | 0.518921 | 1930.36ms | 56369 | 1280 | 1.18849e+07 | 18569.1 | 0.247205 | 2(Loss) | true |

----
### Discord Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Discord%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Discord%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 10624.6 | 0.295798 | 531.196ms | 56369 | 4890 | 1.09537e+06 | 5059.75 | 1.48139 | 1(Win) | true |
| Glaze | 3001.12 | 0.356286 | 1733.23ms | 56369 | 1280 | 5.21341e+06 | 17912.5 | 2.78579 | 2(Loss) | true |

----
### Discord Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Discord%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Discord%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1868.75 | 0.548526 | 3985.04ms | 83958 | 640 | 3.53504e+07 | 42846 | 0.597234 | 1(Win) | true |
| Jsonifier (two-stage) | 1600.1 | 1.82019 | 4565.33ms | 83958 | 4890 | 4.0567e+09 | 50039.8 | 0.359065 | 2(Loss) | true |
| Glaze | 1398.14 | 0.223447 | 5536.31ms | 83958 | 4890 | 8.00717e+07 | 57267.8 | 0.0108164 | 3(Loss) | true |
| simdjson (ondemand) | 860.461 | 0.781221 | 8838.34ms | 83958 | 320 | 1.69106e+08 | 93053.2 | 3.12319 | 4(Loss) | true |

----
### Discord Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Discord%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Discord%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2367.98 | 1.11957 | 3771ms | 83958 | 160 | 2.29292e+07 | 33813 | 4.33623 | 1(Win) | true |
| Jsonifier (two-stage) | 1955.83 | 0.97384 | 3941.78ms | 83958 | 80 | 1.27154e+07 | 40938.5 | 0.167745 | 2(Loss) | true |
| Glaze | 1713.81 | 0.351514 | 4721.5ms | 83958 | 1280 | 3.45219e+07 | 46719.7 | 1.01933 | 3(Loss) | true |
| simdjson (ondemand) | 1002.25 | 0.616952 | 8244.41ms | 83958 | 320 | 7.77358e+07 | 79888.5 | 2.37096 | 4(Loss) | true |

----
### Discord Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Discord%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Discord%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 11055.6 | 0.424116 | 931.173ms | 94370 | 2560 | 3.05153e+06 | 8140.55 | 3.47658 | 1(Win) | true |
| Glaze | 2436.5 | 0.268956 | 3757.28ms | 94370 | 2560 | 2.52662e+07 | 36937.5 | 0.134462 | 2(Loss) | true |

----
### Discord Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Discord%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Discord%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 11061.5 | 1.07043 | 827.326ms | 94370 | 160 | 1.21361e+06 | 8136.18 | 3.36252 | 1(Win) | true |
| Glaze | 2763.95 | 0.279252 | 3142.54ms | 94370 | 2560 | 2.11661e+07 | 32561.5 | 0.61005 | 2(Loss) | true |

----
### Github Events Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Github%20Events%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Github%20Events%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1662.33 | 0.575767 | 3389.44ms | 53331 | 40 | 1.2413e+06 | 30595.8 | 1.03654 | 1(Win) | true |
| Jsonifier (two-stage) | 1436.62 | 0.278506 | 3698.27ms | 53331 | 1280 | 1.24438e+07 | 35402.8 | 0.305495 | 2(Loss) | true |
| Glaze | 1150.18 | 0.949683 | 3974.18ms | 53331 | 320 | 5.64331e+07 | 44219.4 | 0.819721 | 3(Loss) | true |
| simdjson (ondemand) | 760.986 | 0.175368 | 6462.01ms | 53331 | 4890 | 6.7176e+07 | 66834.9 | 0.024691 | 4(Loss) | true |

----
### Github Events Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Github%20Events%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Github%20Events%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2267.7 | 0.059165 | 2919.69ms | 53331 | 40 | 7043.31 | 22428.2 | 0.21261 | 1(Win) | true |
| Jsonifier (two-stage) | 1908.85 | 0.609677 | 3304.06ms | 53331 | 320 | 8.44434e+06 | 26644.5 | 2.54589 | 2(Loss) | true |
| Glaze | 1633.55 | 0.214158 | 3554.51ms | 53331 | 4890 | 2.17406e+07 | 31134.9 | 0.733106 | 3(Loss) | true |
| simdjson (ondemand) | 944.483 | 1.31222 | 6541.94ms | 53331 | 30 | 1.49799e+07 | 53850 | 0.0825069 | 4(Loss) | true |

----
### Github Events Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Github%20Events%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Github%20Events%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 13947.2 | 0.722566 | 492.214ms | 58581 | 320 | 268067 | 4005.61 | 0.156644 | 1(Win) | true |
| Glaze | 3942.53 | 0.347159 | 1394.01ms | 58581 | 2560 | 6.19526e+06 | 14170.4 | 0.986833 | 2(Loss) | true |

----
### Github Events Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Github%20Events%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Github%20Events%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 10992.8 | 0.367835 | 451.582ms | 58581 | 640 | 223658 | 5082.17 | 0.370179 | 1(Win) | true |
| Glaze | 5223.26 | 0.210893 | 1081.28ms | 58581 | 4890 | 2.48807e+06 | 10695.8 | 0.217144 | 2(Loss) | true |

----
### Github Events Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1868.89 | 0.354098 | 3673.97ms | 65103 | 80 | 1.10706e+06 | 33221.3 | 0.908846 | 1(Win) | true |
| Glaze | 1605.72 | 0.396244 | 4281.52ms | 65103 | 160 | 3.75586e+06 | 38666.2 | 0.690329 | 2(Loss) | true |
| Jsonifier (two-stage) | 1585.89 | 0.272473 | 3913.56ms | 65103 | 4890 | 5.56429e+07 | 39149.6 | 0.669216 | 3(Loss) | true |
| simdjson (ondemand) | 865.79 | 0.41401 | 7076.2ms | 65103 | 1280 | 1.12826e+08 | 71711.5 | 0.934434 | 4(Loss) | true |

----
### Github Events Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Github%20Events%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Github%20Events%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2139.37 | 0.838125 | 3547.07ms | 65103 | 160 | 9.46599e+06 | 29021.1 | 0.815052 | 1(Win) | true |
| Jsonifier (two-stage) | 2049.41 | 0.253799 | 3661.39ms | 65103 | 4890 | 2.89091e+07 | 30295.1 | 0.373492 | 2(Loss) | true |
| Glaze | 1896.07 | 0.387261 | 3816.47ms | 65103 | 2560 | 4.11663e+07 | 32745.1 | 2.33348 | 3(Loss) | true |
| simdjson (ondemand) | 1119.84 | 0.258849 | 6431.89ms | 65103 | 2560 | 5.27256e+07 | 55442.6 | 1.55976 | 4(Loss) | true |

----
### Github Events Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Github%20Events%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Github%20Events%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 10549.8 | 1.41642 | 672.486ms | 78778 | 160 | 1.6279e+06 | 7121.33 | 0.966499 | 1(Win) | true |
| Glaze | 3413.98 | 0.561115 | 2168.58ms | 78778 | 1280 | 1.95165e+07 | 22006.1 | 0.326397 | 2(Loss) | true |

----
### Github Events Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Github%20Events%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Github%20Events%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 13173 | 0.289317 | 603.412ms | 78778 | 2560 | 696993 | 5703.23 | 0.73148 | 1(Win) | true |
| Glaze | 4587.53 | 0.30924 | 1688.41ms | 78778 | 2560 | 6.56572e+06 | 16376.7 | 0.434291 | 2(Loss) | true |

----
### Google Maps Response Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1585.82 | 0.316279 | 683.158ms | 11812 | 2560 | 1.29217e+06 | 7103.45 | 0.220984 | 1(Win) | true |
| Jsonifier (two-stage) | 1360.62 | 0.15684 | 916.04ms | 11812 | 30 | 5058.35 | 8279.17 | 0.88097 | 2(Loss) | true |
| Glaze | 829.404 | 0.712902 | 1315.34ms | 11812 | 1280 | 1.20001e+07 | 13581.8 | 0.41563 | 3(Loss) | true |
| simdjson (ondemand) | 754.721 | 0.170983 | 1543.01ms | 11812 | 4890 | 3.18487e+06 | 14925.8 | 1.49519 | 4(Loss) | true |

----
### Google Maps Response Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2014.09 | 0.0351054 | 656.341ms | 11812 | 160 | 616.817 | 5592.99 | 0.495699 | 1(Win) | true |
| Jsonifier (two-stage) | 1373.32 | 0.460177 | 892.838ms | 11812 | 80 | 113984 | 8202.6 | 0.274445 | 2(Loss) | true |
| Glaze | 862.349 | 1.46001 | 1135.53ms | 11812 | 80 | 2.90994e+06 | 13062.9 | 3.59754 | 3(Loss) | true |
| simdjson (ondemand) | 828.802 | 0.148203 | 1443.65ms | 11812 | 30 | 12172.6 | 13591.7 | 0.0811113 | 4(Loss) | true |

----
### Google Maps Response Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 9027.01 | 0.168283 | 143.176ms | 11812 | 40 | 176.4 | 1247.9 | 0.0613988 | 1(Win) | true |
| Glaze | 2293.97 | 0.450252 | 573.18ms | 11812 | 640 | 312869 | 4910.61 | 0.134456 | 2(Loss) | true |

----
### Google Maps Response Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 8630.06 | 0.258302 | 135.797ms | 11812 | 2560 | 29101.6 | 1305.3 | 0.668863 | 1(Win) | true |
| Glaze | 2129.46 | 0.409114 | 514.045ms | 11812 | 2560 | 1.19905e+06 | 5289.97 | 0.767142 | 2(Loss) | true |

----
### Google Maps Response Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2444.15 | 0.380825 | 1001.12ms | 25388 | 2560 | 3.64328e+06 | 9906.07 | 0.401033 | 1(Win) | true |
| Jsonifier (two-stage) | 2322.49 | 0.0540262 | 1092.11ms | 25388 | 40 | 1268.87 | 10425 | 0.065751 | 2(Loss) | true |
| Glaze | 1702.18 | 0.118067 | 1531.24ms | 25388 | 40 | 11281.4 | 14224 | 0.00316376 | 3(Loss) | true |
| simdjson (ondemand) | 1560.55 | 0.097322 | 1634.09ms | 25388 | 4890 | 1.11489e+06 | 15515 | 0.0149581 | 4(Loss) | true |

----
### Google Maps Response Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2628.16 | 1.1544 | 968.192ms | 25388 | 80 | 904807 | 9212.5 | 4.20732 | 1(Win) | true |
| Jsonifier (two-stage) | 2395.73 | 0.044265 | 1049.9ms | 25388 | 40 | 800.5 | 10106.2 | 0.379917 | 2(Loss) | true |
| simdjson (ondemand) | 1728.92 | 0.0938577 | 1519.66ms | 25388 | 40 | 6910.48 | 14004.1 | 0.0193433 | 3(Loss) | true |
| Glaze | 1617.15 | 0.318712 | 1601.94ms | 25388 | 2560 | 5.82898e+06 | 14971.9 | 0.858819 | 4(Loss) | true |

----
### Google Maps Response Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 10258 | 1.19848 | 276.622ms | 31235 | 160 | 193796 | 2903.89 | 0.403212 | 1(Win) | true |
| Glaze | 2890.29 | 1.12579 | 950.884ms | 31235 | 80 | 1.07698e+06 | 10306.2 | 2.34938 | 2(Loss) | true |

----
### Google Maps Response Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 11174.2 | 1.56722 | 254.913ms | 31235 | 80 | 139635 | 2665.78 | 1.30689 | 1(Win) | true |
| Glaze | 3680.87 | 0.394492 | 824.364ms | 31235 | 2560 | 2.60915e+06 | 8092.65 | 0.366134 | 2(Loss) | true |

----
### Instruments Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Instruments%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Instruments%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2214.61 | 1.42714 | 4569.22ms | 108313 | 80 | 3.5448e+07 | 46642.7 | 0.300195 | 1(Win) | true |
| Jsonifier (two-stage) | 1553.12 | 0.288664 | 6899.09ms | 108313 | 1280 | 4.71791e+07 | 66508.5 | 0.177835 | 2(Loss) | true |
| Glaze | 1333.27 | 0.569064 | 8041.67ms | 108313 | 640 | 1.24402e+08 | 77475.2 | 0.902982 | 3(Loss) | true |
| simdjson (ondemand) | 601.692 | 0.19465 | 8652.72ms | 108313 | 1280 | 1.42932e+08 | 171675 | 0.679778 | 4(Loss) | true |

----
### Instruments Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Instruments%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Instruments%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2802.61 | 1.07666 | 4108.92ms | 108313 | 80 | 1.25975e+07 | 36856.8 | 0.0948721 | 1(Win) | true |
| Jsonifier (two-stage) | 1683.14 | 0.472423 | 6220.79ms | 108313 | 640 | 5.37973e+07 | 61370.5 | 0.746474 | 2(Loss) | true |
| Glaze | 1530.39 | 0.42281 | 7547.62ms | 108313 | 160 | 1.30307e+07 | 67496.1 | 0.545273 | 3(Loss) | true |
| simdjson (ondemand) | 638.904 | 0.266137 | 8379.11ms | 108313 | 640 | 1.1849e+08 | 161676 | 1.0203 | 4(Loss) | true |

----
### Instruments Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Instruments%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Instruments%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 10125.1 | 0.22182 | 1001.29ms | 108313 | 4890 | 2.50421e+06 | 10201.9 | 0.00329269 | 1(Win) | true |
| Glaze | 2025.88 | 0.170677 | 5231.65ms | 108313 | 4890 | 3.70333e+07 | 50987.8 | 0.68171 | 2(Loss) | true |

----
### Instruments Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Instruments%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Instruments%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 10873.6 | 0.273451 | 979.273ms | 108313 | 1280 | 863736 | 9499.62 | 0.0899364 | 1(Win) | true |
| Glaze | 2285.57 | 0.198171 | 4515.72ms | 108313 | 2560 | 2.05348e+07 | 45194.5 | 0.237499 | 2(Loss) | true |

----
### Instruments Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Instruments%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Instruments%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier STATISTICAL TIE | 2519.08 | 1.55633 | 6924.99ms | 183677 | 40 | 4.68475e+07 | 69536.4 | 0.37369 | 1(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 2484.19 | 0.197851 | 7684.76ms | 183677 | 640 | 1.24565e+07 | 70513.1 | 1.12801 | 1(Tie) | true |
| Glaze | 1733.81 | 0.346089 | 5215.78ms | 183677 | 640 | 7.82461e+07 | 101031 | 1.47243 | 3(Loss) | true |
| simdjson (ondemand) | 909.337 | 0.432347 | 5009.52ms | 183677 | 1280 | 8.87841e+08 | 192633 | 2.44496 | 4(Loss) | true |

----
### Instruments Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Instruments%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Instruments%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2714.61 | 0.232494 | 6630.75ms | 183677 | 2560 | 5.7618e+07 | 64528 | 0.287158 | 1(Win) | true |
| Jsonifier (two-stage) | 2522.1 | 0.216119 | 7347.6ms | 183677 | 1280 | 2.88392e+07 | 69453.3 | 0.42244 | 2(Loss) | true |
| Glaze | 1916.41 | 0.286344 | 9751.63ms | 183677 | 320 | 2.1921e+07 | 91404.4 | 0.115534 | 3(Loss) | true |
| simdjson (ondemand) | 981.322 | 0.929163 | 9131.22ms | 183677 | 80 | 2.2007e+08 | 178502 | 0.598047 | 4(Loss) | true |

----
### Instruments Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Instruments%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Instruments%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 13710.8 | 0.463689 | 1514.16ms | 213963 | 1280 | 6.09556e+06 | 14882.5 | 0.333547 | 1(Win) | true |
| Glaze | 2796.22 | 0.328143 | 7461.14ms | 213963 | 1280 | 7.33958e+07 | 72974 | 0.479781 | 2(Loss) | true |

----
### Instruments Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Instruments%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Instruments%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 14177.4 | 0.62027 | 1468.94ms | 213963 | 80 | 637585 | 14392.7 | 0.714631 | 1(Win) | true |
| Glaze | 3195.47 | 0.167761 | 6347.73ms | 213963 | 4890 | 5.61179e+07 | 63856.4 | 0.143825 | 2(Loss) | true |

----
### Marine IK Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 567.181 | 0.614474 | 9685.23ms | 1834197 | 40 | 1.43653e+10 | 3.08407e+06 | 0.209397 | 1(Win) | true |
| Jsonifier (two-stage) | 551.569 | 0.269872 | 9823.45ms | 1834197 | 160 | 1.172e+10 | 3.17137e+06 | 2.64519 | 2(Loss) | true |
| Glaze DID NOT CONVERGE | 417.247 | 1.37489 | 6120.84ms | 1834197 | 30 | 9.96694e+10 | 4.19231e+06 | 8.3504 | -(Loss) | false |
| simdjson (ondemand) | 344.231 | 0.655121 | 7633.21ms | 1834197 | 40 | 4.43299e+10 | 5.08155e+06 | 1.78972 | 4(Loss) | true |

----
### Marine IK Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 650.601 | 1.02973 | 9338.51ms | 1834197 | 40 | 3.06597e+10 | 2.68863e+06 | 2.87623 | 1(Win) | true |
| Jsonifier (two-stage) | 606.074 | 0.617137 | 5032.66ms | 1834197 | 80 | 2.53802e+10 | 2.88616e+06 | 1.36886 | 2(Loss) | true |
| Glaze | 449.465 | 0.927126 | 6397.03ms | 1834197 | 80 | 1.04152e+11 | 3.89179e+06 | 0.227329 | 3(Loss) | true |
| simdjson (ondemand) | 388.349 | 0.904125 | 7544.46ms | 1834197 | 30 | 4.97539e+10 | 4.50427e+06 | 0.691223 | 4(Loss) | true |

----
### Marine IK Reverse Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1607.54 | 0.389076 | 7546.36ms | 1922245 | 320 | 6.29956e+09 | 1.14037e+06 | 1.76836 | 1(Win) | true |
| Glaze | 774.886 | 0.360478 | 6963.8ms | 1833577 | 160 | 1.05877e+10 | 2.25664e+06 | 0.764101 | 2(Loss) | true |

----
### Marine IK Reverse Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1491.09 | 0.392954 | 7626.38ms | 1922245 | 320 | 7.46869e+09 | 1.22943e+06 | 0.358113 | 1(Win) | true |
| Glaze | 780.425 | 0.564915 | 7052.51ms | 1833577 | 80 | 1.28172e+10 | 2.24062e+06 | 0.525247 | 2(Loss) | true |

----
### Marine IK Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier (two-stage) | 1686.75 | 0.788015 | 6456.45ms | 7351818 | 80 | 8.58319e+10 | 4.15666e+06 | 0.616183 | 1(Win) | true |
| Jsonifier | 1562.75 | 0.744789 | 6485.49ms | 7351818 | 40 | 4.46621e+10 | 4.48648e+06 | 0.86401 | 2(Loss) | true |
| Glaze DID NOT CONVERGE | 1316.4 | 0.864476 | 8288.27ms | 7351818 | 40 | 8.47971e+10 | 5.32608e+06 | 7.88902 | -(Loss) | false |
| simdjson (ondemand) | 1190.03 | 0.618093 | 8923.58ms | 7351818 | 80 | 1.06089e+11 | 5.89163e+06 | 0.858649 | 4(Loss) | true |

----
### Marine IK Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier (two-stage) | 1901.47 | 0.694297 | 6300.93ms | 7351818 | 40 | 2.62156e+10 | 3.68727e+06 | 3.6843 | 1(Win) | true |
| Jsonifier | 1786.91 | 0.736033 | 6515.76ms | 7351818 | 30 | 2.50207e+10 | 3.92367e+06 | 0.352518 | 2(Loss) | true |
| Glaze STATISTICAL TIE | 1301.11 | 1.03211 | 8423.44ms | 7351818 | 40 | 1.2373e+11 | 5.38865e+06 | 1.1897 | 3(Tie) | true |
| simdjson (ondemand) STATISTICAL TIE | 1299.44 | 0.757945 | 8888.89ms | 7351818 | 40 | 6.68976e+10 | 5.39557e+06 | 1.26107 | 3(Tie) | true |

----
### Marine IK Reverse Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 4705.99 | 0.682051 | 6579.6ms | 10018896 | 160 | 3.06825e+10 | 2.03034e+06 | 1.90392 | 1(Win) | true |
| Glaze | 2675.92 | 1.04922 | 5517.51ms | 9930228 | 30 | 4.13645e+10 | 3.53904e+06 | 2.77384 | 2(Loss) | true |

----
### Marine IK Reverse Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 4508.06 | 0.594835 | 6465.31ms | 10018896 | 160 | 2.54316e+10 | 2.11949e+06 | 2.95724 | 1(Win) | true |
| Glaze | 2624.69 | 0.512757 | 5226.42ms | 9930228 | 40 | 1.36913e+10 | 3.60812e+06 | 0.0941526 | 2(Loss) | true |

----
### Marine IK Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier (two-stage) STATISTICAL TIE | 507.199 | 1.36325 | 5285.81ms | 1834197 | 40 | 8.84192e+10 | 3.4488e+06 | 1.61797 | 1(Tie) | true |
| Jsonifier STATISTICAL TIE | 503.349 | 0.91041 | 5036.78ms | 1834197 | 30 | 3.00296e+10 | 3.47518e+06 | 3.71067 | 1(Tie) | true |
| Glaze | 381.917 | 0.756464 | 6905.44ms | 1834197 | 80 | 9.60331e+10 | 4.58012e+06 | 1.73444 | 3(Loss) | true |
| simdjson (ondemand) | 321.949 | 0.638327 | 7985.53ms | 1834197 | 80 | 9.62266e+10 | 5.43325e+06 | 4.16197 | 4(Loss) | true |

----
### Marine IK Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Marine%20IK%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Marine%20IK%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 594.464 | 1.1866 | 5041.28ms | 1834197 | 30 | 3.65737e+10 | 2.94252e+06 | 1.69383 | 1(Win) | true |
| Jsonifier (two-stage) | 548.205 | 0.959008 | 5393.21ms | 1834197 | 40 | 3.74551e+10 | 3.19083e+06 | 2.05362 | 2(Loss) | true |
| Glaze | 401.718 | 0.770526 | 7064.98ms | 1834197 | 30 | 3.37711e+10 | 4.35436e+06 | 0.734579 | 3(Loss) | true |
| simdjson (ondemand) | 357.785 | 0.856149 | 8069.97ms | 1834197 | 80 | 1.40164e+11 | 4.88904e+06 | 3.07997 | 4(Loss) | true |

----
### Marine IK Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Marine%20IK%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Marine%20IK%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1432.42 | 1.2596 | 7696.52ms | 1922245 | 30 | 7.79584e+09 | 1.27979e+06 | 2.54539 | 1(Win) | true |
| Glaze | 695.297 | 0.60686 | 7594.99ms | 1833577 | 160 | 3.72696e+10 | 2.51495e+06 | 0.800464 | 2(Loss) | true |

----
### Marine IK Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Marine%20IK%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Marine%20IK%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1353.33 | 0.682397 | 8142.47ms | 1922245 | 160 | 1.36712e+10 | 1.35458e+06 | 2.84739 | 1(Win) | true |
| Glaze | 705.461 | 0.582883 | 7560.74ms | 1833577 | 160 | 3.33991e+10 | 2.47871e+06 | 2.06811 | 2(Loss) | true |

----
### Marine IK Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier STATISTICAL TIE | 1633.84 | 2.7037 | 6101.77ms | 7351818 | 30 | 4.03841e+11 | 4.29127e+06 | 0.563558 | 1(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE DID NOT CONVERGE | 1594.07 | 1.23618 | 6417.65ms | 7351818 | 30 | 8.8686e+10 | 4.39832e+06 | 5.80874 | -(Tie) | false |
| Glaze | 1229.22 | 0.926131 | 8706.54ms | 7351818 | 80 | 2.23235e+11 | 5.70379e+06 | 2.3642 | 3(Loss) | true |
| simdjson (ondemand) | 1183.23 | 1.04581 | 8959.87ms | 7351818 | 40 | 1.5361e+11 | 5.92552e+06 | 0.717717 | 4(Loss) | true |

----
### Marine IK Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Marine%20IK%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Marine%20IK%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier STATISTICAL TIE | 1842.8 | 1.38134 | 6322.87ms | 7351818 | 30 | 8.28622e+10 | 3.80466e+06 | 1.5208 | 1(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE DID NOT CONVERGE | 1779.68 | 1.62935 | 6261.79ms | 7351818 | 40 | 1.64813e+11 | 3.9396e+06 | 7.95189 | -(Tie) | false |
| Glaze | 1347.99 | 1.28595 | 8428.11ms | 7351818 | 40 | 1.78946e+11 | 5.20126e+06 | 0.117155 | 3(Loss) | true |
| simdjson (ondemand) | 1219.71 | 0.650668 | 9307.58ms | 7351818 | 80 | 1.11914e+11 | 5.74828e+06 | 4.40808 | 4(Loss) | true |

----
### Marine IK Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Marine%20IK%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Marine%20IK%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 4572.57 | 1.0744 | 6621.42ms | 10018896 | 30 | 1.51206e+10 | 2.08958e+06 | 0.605614 | 1(Win) | true |
| Glaze | 2382.74 | 0.498429 | 6152.36ms | 9930228 | 40 | 1.56976e+10 | 3.97451e+06 | 0.528539 | 2(Loss) | true |

----
### Marine IK Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Marine%20IK%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Marine%20IK%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier DID NOT CONVERGE | 4445.69 | 0.921731 | 6558.12ms | 10018896 | 40 | 1.56975e+10 | 2.14922e+06 | 7.20068 | -(Win) | false |
| Glaze | 2661.87 | 0.885446 | 5372.1ms | 9930228 | 30 | 2.97707e+10 | 3.55772e+06 | 0.385191 | 2(Loss) | true |

----
### Random Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Random%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Random%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1192.64 | 0.422815 | 9611.53ms | 461466 | 320 | 7.78958e+08 | 369004 | 0.733311 | 1(Win) | true |
| Jsonifier (two-stage) | 953.893 | 0.263452 | 5875.2ms | 461466 | 320 | 4.72753e+08 | 461360 | 0.937854 | 2(Loss) | true |
| Glaze | 693.701 | 0.343509 | 8030.57ms | 461466 | 640 | 3.03943e+09 | 634406 | 0.278957 | 3(Loss) | true |
| simdjson (ondemand) | 520.651 | 0.935312 | 5142.51ms | 461466 | 30 | 1.87508e+09 | 845265 | 1.49795 | 4(Loss) | true |

----
### Random Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Random%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Random%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1530.87 | 1.86617 | 8903.71ms | 461466 | 30 | 8.63427e+08 | 287475 | 0.766782 | 1(Win) | true |
| Jsonifier (two-stage) | 1231.98 | 0.393398 | 6164.39ms | 461466 | 40 | 7.89948e+07 | 357221 | 1.29368 | 2(Loss) | true |
| Glaze | 961.714 | 1.11022 | 7694.62ms | 461466 | 30 | 7.74325e+08 | 457608 | 2.77413 | 3(Loss) | true |
| simdjson (ondemand) | 666.682 | 0.462237 | 9798.27ms | 461466 | 320 | 2.97935e+09 | 660117 | 3.39713 | 4(Loss) | true |

----
### Random Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Random%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Random%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 10865 | 0.339045 | 4323.86ms | 461466 | 80 | 1.50878e+06 | 40505.2 | 0.202649 | 1(Win) | true |
| Glaze | 2575.83 | 0.138721 | 9273.7ms | 461466 | 2560 | 1.43803e+08 | 170853 | 0.875042 | 2(Loss) | true |

----
### Random Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Random%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Random%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 10395.4 | 0.337232 | 4234.9ms | 461466 | 160 | 3.26117e+06 | 42334.9 | 0.464712 | 1(Win) | true |
| Glaze | 2807.58 | 0.385845 | 8099.43ms | 461466 | 320 | 1.17055e+08 | 156750 | 0.499637 | 2(Loss) | true |

----
### Random Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Random%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Random%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1422.68 | 0.581495 | 5923.25ms | 728486 | 640 | 5.16064e+09 | 488332 | 1.93974 | 1(Win) | true |
| Jsonifier (two-stage) | 1228.98 | 0.509883 | 6881.45ms | 728486 | 320 | 2.65855e+09 | 565297 | 0.19917 | 2(Loss) | true |
| Glaze | 1204.37 | 0.0703186 | 7877.43ms | 728486 | 640 | 1.05303e+08 | 576847 | 0.0849655 | 3(Loss) | true |
| simdjson (ondemand) | 984.134 | 0.131638 | 9072.08ms | 728486 | 640 | 5.52683e+08 | 705939 | 0.683642 | 4(Loss) | true |

----
### Random Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Random%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Random%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1967.59 | 0.372676 | 5697.85ms | 728486 | 640 | 1.10819e+09 | 353091 | 0.42261 | 1(Win) | true |
| Jsonifier (two-stage) | 1717.21 | 0.434665 | 6284.74ms | 728486 | 640 | 1.97917e+09 | 404573 | 0.170395 | 2(Loss) | true |
| simdjson (ondemand) STATISTICAL TIE | 1128.34 | 0.0649985 | 8898.47ms | 728486 | 320 | 5.12532e+07 | 615719 | 0.171065 | 3(Tie) | true |
| Glaze STATISTICAL TIE | 1117.71 | 1.309 | 8536.92ms | 728486 | 40 | 2.64804e+09 | 621572 | 1.33453 | 3(Tie) | true |

----
### Random Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Random%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Random%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 11637.8 | 0.0116631 | 7162.87ms | 837491 | 40 | 2562.76 | 68629.2 | 3.64276e-05 | 1(Win) | true |
| Glaze | 3282.21 | 0.174039 | 6390.71ms | 837491 | 80 | 1.43487e+07 | 243341 | 0.00557829 | 2(Loss) | true |

----
### Random Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Random%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Random%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 13189.7 | 0.255795 | 6476.23ms | 837491 | 640 | 1.53553e+07 | 60554.6 | 1.34915 | 1(Win) | true |
| Glaze | 3613.83 | 0.0523532 | 5666.51ms | 837491 | 1280 | 1.71365e+07 | 221010 | 0.0330806 | 2(Loss) | true |

----
### Twitter Partial Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Twitter%20Partial%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Twitter%20Partial%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier STATISTICAL TIE | 5338.67 | 0.12887 | 8755.56ms | 466906 | 640 | 7.39395e+06 | 83405.8 | 0.198126 | 1(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 5328.65 | 0.0706395 | 8633.3ms | 466906 | 2560 | 8.91991e+06 | 83562.7 | 0.0655547 | 1(Tie) | true |
| simdjson (ondemand) | 3768.15 | 0.493153 | 5830.31ms | 466906 | 160 | 5.43359e+07 | 118169 | 1.32346 | 3(Loss) | true |
| Glaze | 2291.56 | 0.113947 | 5051.32ms | 466906 | 320 | 1.56875e+07 | 194311 | 0.0420427 | 4(Loss) | true |

----
### Twitter Partial Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Twitter%20Partial%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Twitter%20Partial%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier (two-stage) STATISTICAL TIE | 5458.33 | 0.0747462 | 8667.49ms | 466906 | 1280 | 4.75913e+06 | 81577.4 | 0.139593 | 1(Tie) | true |
| Jsonifier STATISTICAL TIE | 5452.38 | 0.0400979 | 8611.29ms | 466906 | 4890 | 5.24372e+06 | 81666.4 | 0.0348025 | 1(Tie) | true |
| simdjson (ondemand) | 4177.43 | 0.0517055 | 5621.88ms | 466906 | 2560 | 7.77597e+06 | 106591 | 0.0273521 | 3(Loss) | true |
| Glaze | 2323.08 | 0.105292 | 5074.04ms | 466906 | 320 | 1.30339e+07 | 191675 | 0.0441226 | 4(Loss) | true |

----
### Twitter Partial Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Twitter%20Partial%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Twitter%20Partial%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier (two-stage) | 5726.17 | 0.184733 | 5555.63ms | 631514 | 160 | 6.04012e+06 | 105177 | 0.0757574 | 1(Win) | true |
| simdjson (ondemand) | 4861.97 | 0.216281 | 6683.61ms | 631514 | 80 | 5.74205e+06 | 123871 | 0.0415783 | 2(Loss) | true |
| Jsonifier | 4744.41 | 0.39134 | 6438.93ms | 631514 | 1280 | 3.15879e+08 | 126941 | 0.15206 | 3(Loss) | true |
| Glaze | 2750.18 | 0.130161 | 5767.17ms | 631514 | 320 | 2.59989e+07 | 218989 | 0.078544 | 4(Loss) | true |

----
### Twitter Partial Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Twitter%20Partial%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Twitter%20Partial%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier (two-stage) | 5811.31 | 0.24699 | 5507.35ms | 631514 | 160 | 1.04833e+07 | 103636 | 0.144252 | 1(Win) | true |
| Jsonifier | 5772.04 | 0.0724389 | 5687.42ms | 631514 | 2560 | 1.46249e+07 | 104341 | 0.642509 | 2(Loss) | true |
| simdjson (ondemand) | 4925.82 | 0.110492 | 6485.05ms | 631514 | 640 | 1.16801e+07 | 122266 | 0.223559 | 3(Loss) | true |
| Glaze | 2797.32 | 0.0677575 | 5746.21ms | 631514 | 640 | 1.362e+07 | 215299 | 0.037563 | 4(Loss) | true |

----
### Twitter Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Twitter%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Twitter%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2359.12 | 0.232954 | 5420.5ms | 466906 | 40 | 7.73323e+06 | 188747 | 0.347742 | 1(Win) | true |
| Jsonifier (two-stage) | 1934.85 | 0.123137 | 6141.17ms | 466906 | 320 | 2.56975e+07 | 230134 | 0.274159 | 2(Loss) | true |
| Glaze | 1761.88 | 0.242991 | 6783.49ms | 466906 | 80 | 3.017e+07 | 252728 | 0.0117455 | 3(Loss) | true |
| simdjson (ondemand) | 853.272 | 0.162081 | 6906.7ms | 466906 | 30 | 2.14619e+07 | 521846 | 0.150151 | 4(Loss) | true |

----
### Twitter Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Twitter%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Twitter%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2992.35 | 0.0452752 | 9230.84ms | 466906 | 2560 | 1.16197e+07 | 148805 | 0.435385 | 1(Win) | true |
| Jsonifier (two-stage) | 2361.06 | 0.257321 | 5818.11ms | 466906 | 40 | 9.42006e+06 | 188592 | 0.093448 | 2(Loss) | true |
| Glaze | 1979.58 | 0.363662 | 6560.68ms | 466906 | 320 | 2.14121e+08 | 224935 | 0.436787 | 3(Loss) | true |
| simdjson (ondemand) | 762.951 | 0.323358 | 7339.13ms | 466906 | 640 | 2.27936e+09 | 583624 | 1.13532 | 4(Loss) | true |

----
### Twitter Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Twitter%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Twitter%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 11454.6 | 0.827917 | 3561.03ms | 475954 | 160 | 1.72211e+07 | 39626.3 | 1.19366 | 1(Win) | true |
| Glaze | 4524.51 | 0.0535506 | 5400.22ms | 475954 | 2560 | 7.38851e+06 | 100321 | 0.0143065 | 2(Loss) | true |

----
### Twitter Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Twitter%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Twitter%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 13587.9 | 0.164134 | 3374.18ms | 475954 | 1280 | 3.84793e+06 | 33405 | 0.360515 | 1(Win) | true |
| Glaze | 5044.16 | 0.0713681 | 9393.44ms | 475954 | 1280 | 5.27922e+06 | 89986.2 | 0.00997735 | 2(Loss) | true |

----
### Twitter Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Twitter%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Twitter%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2550.25 | 0.276778 | 6354.05ms | 631514 | 30 | 1.2817e+07 | 236157 | 0.0747236 | 1(Win) | true |
| Jsonifier (two-stage) | 2288.77 | 0.197533 | 6856.73ms | 631514 | 80 | 2.16138e+07 | 263136 | 0.00257465 | 2(Loss) | true |
| Glaze | 1988.59 | 0.060732 | 7794.35ms | 631514 | 640 | 2.16516e+07 | 302857 | 0.0819447 | 3(Loss) | true |
| simdjson (ondemand) | 1121.2 | 0.0660996 | 6982.87ms | 631514 | 320 | 4.03412e+07 | 537156 | 0.0644187 | 4(Loss) | true |

----
### Twitter Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Twitter%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Twitter%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 3124.38 | 0.121645 | 5702.61ms | 631514 | 320 | 1.75945e+07 | 192761 | 0.127096 | 1(Win) | true |
| Jsonifier (two-stage) | 2763.11 | 0.273134 | 6353.89ms | 631514 | 30 | 1.06326e+07 | 217964 | 0.0522749 | 2(Loss) | true |
| Glaze | 2315.47 | 0.0933306 | 7444.64ms | 631514 | 320 | 1.88576e+07 | 260102 | 0.113352 | 3(Loss) | true |
| simdjson (ondemand) | 1207.41 | 0.0518465 | 6854.31ms | 631514 | 640 | 4.28034e+07 | 498804 | 0.12566 | 4(Loss) | true |

----
### Twitter Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Twitter%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Twitter%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 14145.9 | 0.127562 | 4902.08ms | 716365 | 640 | 2.42902e+06 | 48295.2 | 0.0924503 | 1(Win) | true |
| Glaze | 4191.71 | 0.23659 | 8624.6ms | 716365 | 30 | 4.46066e+06 | 162983 | 0.192165 | 2(Loss) | true |

----
### Twitter Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Twitter%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Twitter%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 14270.7 | 0.0689386 | 4852.29ms | 716365 | 2560 | 2.78832e+06 | 47872.8 | 0.0370025 | 1(Win) | true |
| Glaze | 4797.71 | 0.0852326 | 7410.61ms | 716365 | 640 | 9.42742e+06 | 142397 | 0.0892689 | 2(Loss) | true |

----
### Apache Builds Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1593.94 | 0.107897 | 162.666ms | 2632 | 160 | 461.921 | 1574.76 | 0.0805032 | 1(Win) | true |
| Jsonifier (two-stage) | 1426.68 | 0.0418626 | 180.423ms | 2632 | 640 | 347.178 | 1759.38 | 0.0369312 | 2(Loss) | true |
| Glaze | 1195.46 | 0.084314 | 214.569ms | 2632 | 640 | 2005.78 | 2099.67 | 0.0777046 | 3(Loss) | true |
| simdjson (ondemand) | 871.318 | 0.923827 | 303.33ms | 2632 | 80 | 56661.7 | 2880.78 | 0.785425 | 4(Loss) | true |

----
### Apache Builds Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2099.21 | 0.107675 | 146.093ms | 2632 | 320 | 530.446 | 1195.72 | 0.0128077 | 1(Win) | true |
| Jsonifier (two-stage) | 1790.91 | 0.192598 | 174.864ms | 2632 | 80 | 582.933 | 1401.56 | 0.0330098 | 2(Loss) | true |
| Glaze | 1740.08 | 0.159853 | 168.845ms | 2632 | 4890 | 26000.8 | 1442.5 | 0.371196 | 3(Loss) | true |
| simdjson (ondemand) | 1243.71 | 0.145 | 229.334ms | 2632 | 160 | 1370.22 | 2018.21 | 0.463599 | 4(Loss) | true |

----
### Apache Builds Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 8154.46 | 0.283888 | 33.9509ms | 2632 | 640 | 488.714 | 307.816 | 0.122691 | 1(Win) | true |
| Glaze | 3085.57 | 0.115561 | 84.7413ms | 2632 | 2560 | 2262.38 | 813.487 | 0.0069142 | 2(Loss) | true |

----
### Apache Builds Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 8807.57 | 0.133689 | 31.5544ms | 2632 | 4890 | 709.844 | 284.99 | 0.137099 | 1(Win) | true |
| Glaze | 3917.93 | 0.177159 | 67.014ms | 2632 | 4890 | 6299.32 | 640.663 | 0.0190999 | 2(Loss) | true |

----
### Apache Builds Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1702.37 | 0.0626451 | 193.045ms | 3370 | 320 | 447.586 | 1887.89 | 0.0891339 | 1(Win) | true |
| Jsonifier (two-stage) | 1674.2 | 0.0312072 | 195.81ms | 3370 | 640 | 229.686 | 1919.65 | 0.0207514 | 2(Loss) | true |
| Glaze | 1393.13 | 0.0694349 | 235.002ms | 3370 | 640 | 1642.16 | 2306.96 | 0.0126671 | 3(Loss) | true |
| simdjson (ondemand) | 1154.6 | 0.142028 | 281.248ms | 3370 | 2560 | 40011.9 | 2783.55 | 0.120368 | 4(Loss) | true |

----
### Apache Builds Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2120.15 | 0.141796 | 179.662ms | 3370 | 160 | 739.217 | 1515.88 | 0.151958 | 1(Win) | true |
| Jsonifier (two-stage) | 2086.71 | 0.0411009 | 180.536ms | 3370 | 640 | 256.461 | 1540.17 | 0.0207929 | 2(Loss) | true |
| Glaze | 1923.05 | 0.124142 | 191.626ms | 3370 | 320 | 1377.41 | 1671.24 | 0.026185 | 3(Loss) | true |
| simdjson (ondemand) | 1507.8 | 0.148966 | 239.258ms | 3370 | 2560 | 25809.9 | 2131.51 | 0.167047 | 4(Loss) | true |

----
### Apache Builds Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 8951.06 | 0.268076 | 41.5618ms | 3643 | 4890 | 5294.11 | 388.137 | 0.0745007 | 1(Win) | true |
| Glaze | 3246.11 | 0.0930446 | 112.671ms | 3682 | 320 | 324.171 | 1081.73 | 0.19132 | 2(Loss) | true |

----
### Apache Builds Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 10092.6 | 0.303146 | 37.9335ms | 3643 | 640 | 696.941 | 344.236 | 0.0304208 | 1(Win) | true |
| Glaze | 3722.79 | 0.286262 | 107.547ms | 3682 | 80 | 583.24 | 943.225 | 0.611154 | 2(Loss) | true |

----
### Canada Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Canada%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Canada%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 701.914 | 0.0808379 | 657.297ms | 4630 | 80 | 2068.78 | 6290.68 | 0.0839247 | 1(Win) | true |
| Jsonifier (two-stage) | 627.466 | 0.134549 | 718.484ms | 4630 | 1280 | 114750 | 7037.05 | 1.16478 | 2(Loss) | true |
| Glaze | 494.658 | 0.0697578 | 906.754ms | 4630 | 30 | 1163.21 | 8926.4 | 0.015308 | 3(Loss) | true |
| simdjson (ondemand) | 454.474 | 0.0481193 | 998.827ms | 4630 | 80 | 1748.53 | 9715.66 | 0.0525935 | 4(Loss) | true |

----
### Canada Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Canada%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Canada%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 852.369 | 0.116299 | 653.969ms | 4630 | 1280 | 46459.1 | 5180.28 | 0.00880666 | 1(Win) | true |
| Jsonifier (two-stage) | 745.045 | 0.0928879 | 736.156ms | 4630 | 2560 | 77580.8 | 5926.5 | 0.0680935 | 2(Loss) | true |
| Glaze | 560.756 | 0.0333465 | 904.177ms | 4630 | 160 | 1103.15 | 7874.21 | 0.0431182 | 3(Loss) | true |
| simdjson (ondemand) | 510.507 | 0.107065 | 1016.61ms | 4630 | 2560 | 219528 | 8649.27 | 0.403534 | 4(Loss) | true |

----
### Canada Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Canada%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Canada%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1840.92 | 0.1983 | 282.467ms | 4630 | 30 | 678.671 | 2398.53 | 0.173416 | 1(Win) | true |
| Glaze | 1540.88 | 0.542071 | 314.496ms | 4630 | 40 | 9651.53 | 2865.57 | 0.101595 | 2(Loss) | true |

----
### Canada Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Canada%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Canada%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1962.3 | 0.0719411 | 238.5ms | 4630 | 4890 | 12814.2 | 2250.17 | 0.0657529 | 1(Win) | true |
| Glaze | 1724.53 | 0.358149 | 269.726ms | 4630 | 80 | 6727.26 | 2560.41 | 0.408333 | 2(Loss) | true |

----
### Canada Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Canada%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Canada%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1435.43 | 0.07166 | 811.525ms | 11579 | 40 | 1215.6 | 7692.88 | 0.0371418 | 1(Win) | true |
| Jsonifier (two-stage) | 1385.81 | 0.0575613 | 804.726ms | 11579 | 80 | 1683.01 | 7968.32 | 0.0319915 | 2(Loss) | true |
| simdjson (ondemand) | 1063.97 | 0.022359 | 1051.12ms | 11579 | 160 | 861.6 | 10378.6 | 0.0853188 | 3(Loss) | true |
| Glaze | 1054.26 | 0.0283871 | 1072.93ms | 11579 | 160 | 1414.52 | 10474.3 | 0.0724322 | 4(Loss) | true |

----
### Canada Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Canada%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Canada%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1742.55 | 0.0612546 | 772.944ms | 11579 | 4890 | 73681.2 | 6337.02 | 0.4476 | 1(Win) | true |
| Jsonifier (two-stage) | 1603.28 | 0.0657337 | 810.885ms | 11579 | 40 | 819.897 | 6887.5 | 0.0203225 | 2(Loss) | true |
| simdjson (ondemand) | 1192 | 0.0658185 | 1087.87ms | 11579 | 30 | 1115.33 | 9263.9 | 0.0464383 | 3(Loss) | true |
| Glaze | 1066.92 | 0.219153 | 1153.75ms | 11579 | 2560 | 1.31709e+06 | 10350 | 0.13045 | 4(Loss) | true |

----
### Canada Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Canada%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Canada%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 5427.85 | 0.0521425 | 273.786ms | 14795 | 320 | 587.906 | 2599.48 | 0.0200801 | 1(Win) | true |
| Glaze | 2881.12 | 0.613311 | 461.317ms | 14795 | 640 | 577362 | 4897.26 | 0.678496 | 2(Loss) | true |

----
### Canada Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Canada%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Canada%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 5381.45 | 0.118566 | 283.814ms | 14795 | 40 | 386.554 | 2621.9 | 0.308614 | 1(Win) | true |
| Glaze | 3904.08 | 0.0360561 | 368.331ms | 14795 | 320 | 543.377 | 3614.07 | 0.116608 | 2(Loss) | true |

----
### CitmCatalog Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1256.97 | 0.0773978 | 258.508ms | 3223 | 160 | 573.126 | 2445.32 | 0.0214649 | 1(Win) | true |
| Jsonifier (two-stage) | 916.37 | 0.354229 | 349.043ms | 3223 | 4890 | 690330 | 3354.2 | 0.17629 | 2(Loss) | true |
| Glaze | 874.298 | 0.184289 | 357.858ms | 3223 | 80 | 3358.09 | 3515.61 | 0.265605 | 3(Loss) | true |
| simdjson (ondemand) | 699.315 | 0.137132 | 447.614ms | 3223 | 80 | 2906.31 | 4395.29 | 0.0116616 | 4(Loss) | true |

----
### CitmCatalog Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1779.1 | 0.421863 | 245.092ms | 3223 | 640 | 33997.3 | 1727.67 | 0.792167 | 1(Win) | true |
| Jsonifier (two-stage) | 1314.37 | 0.738034 | 301.512ms | 3223 | 80 | 23830.1 | 2338.53 | 1.26115 | 2(Loss) | true |
| Glaze | 1166.79 | 0.100169 | 312.322ms | 3223 | 4890 | 34049.5 | 2634.31 | 0.283731 | 3(Loss) | true |
| simdjson (ondemand) | 886.518 | 0.149024 | 402.051ms | 3223 | 80 | 2135.75 | 3467.15 | 0.0136981 | 4(Loss) | true |

----
### CitmCatalog Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 6543.01 | 0.114283 | 50.1864ms | 3223 | 1280 | 368.926 | 469.767 | 0.18691 | 1(Win) | true |
| Glaze | 1967.5 | 0.0883619 | 160.337ms | 3223 | 320 | 609.777 | 1562.23 | 0.0160053 | 2(Loss) | true |

----
### CitmCatalog Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 7387.55 | 0.0591992 | 44.9607ms | 3223 | 2560 | 155.307 | 416.064 | 0.0589951 | 1(Win) | true |
| Glaze | 2189.99 | 0.0591376 | 144.735ms | 3223 | 640 | 440.904 | 1403.52 | 0.0342771 | 2(Loss) | true |

----
### CitmCatalog Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1803.8 | 0.0803908 | 313.706ms | 5839 | 80 | 492.724 | 3087.1 | 0.148785 | 1(Win) | true |
| Jsonifier (two-stage) | 1587.71 | 0.504679 | 368.881ms | 5839 | 40 | 12532.1 | 3507.25 | 1.12983 | 2(Loss) | true |
| Glaze | 1294.91 | 0.077372 | 439.576ms | 5839 | 160 | 1771.27 | 4300.29 | 0.0306759 | 3(Loss) | true |
| simdjson (ondemand) | 1183.23 | 0.106479 | 474.414ms | 5839 | 2560 | 64284.6 | 4706.21 | 0.0878685 | 4(Loss) | true |

----
### CitmCatalog Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2501.78 | 0.058458 | 293.703ms | 5839 | 320 | 541.773 | 2225.82 | 0.107379 | 1(Win) | true |
| Jsonifier (two-stage) | 2237.43 | 0.195521 | 302.807ms | 5839 | 30 | 710.372 | 2488.8 | 0.0562837 | 2(Loss) | true |
| Glaze | 1621.92 | 0.172597 | 398.849ms | 5839 | 40 | 1404.56 | 3433.28 | 0.038122 | 3(Loss) | true |
| simdjson (ondemand) | 1497.31 | 0.10708 | 415.402ms | 5839 | 160 | 2537.43 | 3719.01 | 0.00789799 | 4(Loss) | true |

----
### CitmCatalog Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 10028.3 | 0.0813149 | 69.2818ms | 6938 | 1280 | 368.436 | 659.791 | 0.0424083 | 1(Win) | true |
| Glaze | 2886.04 | 0.056355 | 239.251ms | 6960 | 320 | 537.561 | 2299.89 | 0.129729 | 2(Loss) | true |

----
### CitmCatalog Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 10520.8 | 0.201429 | 68.9925ms | 6938 | 160 | 256.765 | 628.906 | 0.126371 | 1(Win) | true |
| Glaze | 3266.64 | 0.0316046 | 207.465ms | 6960 | 1280 | 527.872 | 2031.93 | 0.0106514 | 2(Loss) | true |

----
### Discord Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Discord%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Discord%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2164.46 | 0.139942 | 227.816ms | 4857 | 4890 | 43857.2 | 2140.02 | 0.368518 | 1(Win) | true |
| Jsonifier (two-stage) | 1590.96 | 0.0768919 | 296.105ms | 4857 | 160 | 801.858 | 2911.44 | 0.106805 | 2(Loss) | true |
| Glaze | 1355.68 | 0.176293 | 343.957ms | 4857 | 2560 | 92883.1 | 3416.74 | 0.00652763 | 3(Loss) | true |
| simdjson (ondemand) | 640.999 | 0.0887263 | 725.688ms | 4857 | 4890 | 201018 | 7226.21 | 0.109753 | 4(Loss) | true |

----
### Discord Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Discord%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Discord%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2664.6 | 0.229721 | 191.229ms | 4857 | 1280 | 20411.9 | 1738.35 | 0.0238137 | 1(Win) | true |
| Jsonifier (two-stage) | 1990.48 | 0.0573534 | 248.752ms | 4857 | 320 | 570.019 | 2327.07 | 0.0110129 | 2(Loss) | true |
| Glaze | 1864.85 | 0.264708 | 279.146ms | 4857 | 80 | 3458.37 | 2483.84 | 0.272522 | 3(Loss) | true |
| simdjson (ondemand) | 728.264 | 0.143712 | 684.247ms | 4857 | 40 | 3341.97 | 6360.32 | 0.314255 | 4(Loss) | true |

----
### Discord Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Discord%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Discord%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 10374.2 | 0.31066 | 50.3067ms | 4857 | 320 | 615.668 | 446.491 | 0.616189 | 1(Win) | true |
| Glaze | 2841.32 | 0.600575 | 169.643ms | 4857 | 40 | 3834.33 | 1630.22 | 3.78369 | 2(Loss) | true |

----
### Discord Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Discord%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Discord%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 11456.3 | 0.136388 | 45.156ms | 4857 | 1280 | 389.232 | 404.32 | 0.655244 | 1(Win) | true |
| Glaze | 3825.36 | 0.117934 | 127.72ms | 4857 | 320 | 652.562 | 1210.87 | 0.187459 | 2(Loss) | true |

----
### Discord Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Discord%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Discord%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier DID NOT CONVERGE | 2062.48 | 0.240528 | 303.811ms | 6701 | 2560 | 142190 | 3098.49 | 6.372 | -(Win) | false |
| Jsonifier (two-stage) | 1992.34 | 0.0503895 | 338.689ms | 6701 | 320 | 835.952 | 3207.57 | 0.285785 | 2(Loss) | true |
| Glaze | 1529.15 | 0.178576 | 461.648ms | 6701 | 160 | 8911.34 | 4179.16 | 0.301505 | 3(Loss) | true |
| simdjson (ondemand) | 737.867 | 0.334009 | 818.309ms | 6701 | 2560 | 2.14229e+06 | 8660.87 | 0.032995 | 4(Loss) | true |

----
### Discord Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Discord%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Discord%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2650.67 | 0.0535402 | 274.835ms | 6701 | 320 | 533.186 | 2410.93 | 0.032415 | 1(Win) | true |
| Jsonifier (two-stage) | 2480.79 | 0.0436536 | 277.751ms | 6701 | 320 | 404.658 | 2576.02 | 0.00897784 | 2(Loss) | true |
| Glaze | 1856.19 | 0.189507 | 355.023ms | 6701 | 4890 | 208158 | 3442.84 | 0.0106334 | 3(Loss) | true |
| simdjson (ondemand) | 821.039 | 0.87324 | 721.075ms | 6701 | 640 | 2.95665e+06 | 7783.52 | 1.15646 | 4(Loss) | true |

----
### Discord Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Discord%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Discord%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 12346.2 | 0.100912 | 60.1523ms | 7376 | 1280 | 423.129 | 569.755 | 0.039369 | 1(Win) | true |
| Glaze | 3050.1 | 0.165489 | 237.569ms | 7376 | 40 | 582.654 | 2306.25 | 0.14937 | 2(Loss) | true |

----
### Discord Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Discord%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Discord%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 12873.9 | 0.056817 | 57.7817ms | 7376 | 2560 | 246.728 | 546.4 | 0.157097 | 1(Win) | true |
| Glaze | 3589.18 | 0.0798081 | 203.486ms | 7376 | 160 | 391.44 | 1959.86 | 0.00573987 | 2(Loss) | true |

----
### Github Events Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1600.33 | 0.108326 | 105.054ms | 1691 | 320 | 381.312 | 1007.71 | 0.239451 | 1(Win) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 1386.78 | 0.0753431 | 126.634ms | 1691 | 640 | 491.292 | 1162.88 | 0.0319889 | 2(Tie) | true |
| Glaze STATISTICAL TIE | 1383.17 | 0.336518 | 119.696ms | 1691 | 2560 | 39409.1 | 1165.92 | 0.0339506 | 2(Tie) | true |
| simdjson (ondemand) | 975.717 | 0.284197 | 169.175ms | 1691 | 2560 | 56483.1 | 1652.8 | 1.14828 | 4(Loss) | true |

----
### Github Events Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2146.31 | 0.323905 | 94.5713ms | 1691 | 30 | 177.689 | 751.367 | 0.369579 | 1(Win) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 1813.07 | 0.130056 | 110.06ms | 1691 | 320 | 428.225 | 889.466 | 0.484721 | 2(Tie) | true |
| Glaze STATISTICAL TIE | 1809.4 | 0.087888 | 106.487ms | 1691 | 1280 | 785.389 | 891.267 | 0.190726 | 2(Tie) | true |
| simdjson (ondemand) | 1194.36 | 0.136551 | 153.214ms | 1691 | 320 | 1087.81 | 1350.23 | 0.370052 | 4(Loss) | true |

----
### Github Events Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 9010.94 | 0.300744 | 24.2796ms | 1996 | 1280 | 516.635 | 211.247 | 0.334701 | 1(Win) | true |
| Glaze | 3433.46 | 0.05232 | 58.9163ms | 1996 | 4890 | 411.436 | 554.407 | 0.106635 | 2(Loss) | true |

----
### Github Events Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 12059.5 | 0.308612 | 18.873ms | 1996 | 1280 | 303.734 | 157.845 | 0.0618304 | 1(Win) | true |
| Glaze | 4894.31 | 0.30584 | 42.1674ms | 1996 | 320 | 452.769 | 388.928 | 0.0971279 | 2(Loss) | true |

----
### Github Events Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1720.63 | 0.100165 | 122.356ms | 2158 | 320 | 459.318 | 1196.09 | 0.0870779 | 1(Win) | true |
| Jsonifier (two-stage) | 1623.54 | 0.03429 | 129.865ms | 2158 | 2560 | 483.672 | 1267.62 | 0.0855869 | 2(Loss) | true |
| Glaze | 1503.58 | 0.386397 | 151.979ms | 2158 | 40 | 1118.86 | 1368.75 | 0.156831 | 3(Loss) | true |
| simdjson (ondemand) | 1299.56 | 0.145456 | 165.667ms | 2158 | 2560 | 13583.5 | 1583.63 | 0.149207 | 4(Loss) | true |

----
### Github Events Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2292.67 | 0.183376 | 109.029ms | 2158 | 160 | 433.535 | 897.656 | 0.204975 | 1(Win) | true |
| Jsonifier (two-stage) | 2131.29 | 0.101239 | 115.433ms | 2158 | 320 | 305.821 | 965.628 | 0.106359 | 2(Loss) | true |
| Glaze | 1973.98 | 0.114378 | 121.053ms | 2158 | 640 | 910.078 | 1042.58 | 0.0626845 | 3(Loss) | true |
| simdjson (ondemand) | 1596.65 | 0.344985 | 147.831ms | 2158 | 30 | 593.206 | 1288.97 | 0.00775875 | 4(Loss) | true |

----
### Github Events Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 10984.5 | 0.137345 | 28.0764ms | 2866 | 640 | 74.7477 | 248.827 | 0.42083 | 1(Win) | true |
| Glaze | 3183.82 | 0.132875 | 89.3975ms | 2866 | 320 | 416.382 | 858.475 | 0.0458452 | 2(Loss) | true |

----
### Github Events Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 13823.7 | 0.25807 | 22.6915ms | 2866 | 1280 | 333.266 | 197.721 | 0.0319951 | 1(Win) | true |
| Glaze | 4404.17 | 0.0731992 | 65.4074ms | 2866 | 1280 | 264.148 | 620.601 | 0.0361163 | 2(Loss) | true |

----
### Google Maps Response Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1773.71 | 0.117975 | 236.269ms | 4390 | 80 | 620.339 | 2360.38 | 0.00105916 | 1(Win) | true |
| Jsonifier (two-stage) | 1373.93 | 0.126332 | 309.985ms | 4390 | 30 | 444.579 | 3047.2 | 0.0437752 | 2(Loss) | true |
| Glaze | 998.586 | 0.129566 | 422.663ms | 4390 | 1280 | 37770.1 | 4192.56 | 0.0609526 | 3(Loss) | true |
| simdjson (ondemand) | 822.088 | 0.0680475 | 525.189ms | 4390 | 160 | 1921.49 | 5092.68 | 0.123187 | 4(Loss) | true |

----
### Google Maps Response Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2039.62 | 0.112658 | 221.354ms | 4390 | 80 | 427.8 | 2052.65 | 0.0268018 | 1(Win) | true |
| Jsonifier (two-stage) | 1476.29 | 0.0710194 | 300.125ms | 4390 | 80 | 324.511 | 2835.91 | 0.0180751 | 2(Loss) | true |
| Glaze | 1121.29 | 0.199842 | 424.548ms | 4390 | 2560 | 142531 | 3733.77 | 0.377532 | 3(Loss) | true |
| simdjson (ondemand) | 901.766 | 0.144325 | 481.738ms | 4390 | 80 | 3591.83 | 4642.7 | 0.133902 | 4(Loss) | true |

----
### Google Maps Response Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 8569.64 | 0.109407 | 52.4402ms | 4390 | 1280 | 365.681 | 488.542 | 0.0694511 | 1(Win) | true |
| Glaze | 2302.23 | 0.0700122 | 186.29ms | 4390 | 320 | 518.715 | 1818.51 | 0.0575346 | 2(Loss) | true |

----
### Google Maps Response Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 9047.18 | 0.0570933 | 49.4393ms | 4390 | 2560 | 178.695 | 462.755 | 0.0196721 | 1(Win) | true |
| Glaze | 2612.97 | 0.0802703 | 165.331ms | 4390 | 320 | 529.323 | 1602.25 | 0.0405844 | 2(Loss) | true |

----
### Google Maps Response Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2499.81 | 0.517277 | 360.497ms | 9378 | 30 | 10274.8 | 3577.7 | 1.93963 | 1(Win) | true |
| Jsonifier (two-stage) | 1804.12 | 1.6629 | 441.765ms | 9378 | 40 | 271820 | 4957.3 | 1.97618 | 2(Loss) | true |
| Glaze | 1689.39 | 0.119678 | 538.074ms | 9378 | 2560 | 102761 | 5293.95 | 0.0965698 | 3(Loss) | true |
| simdjson (ondemand) | 1452.82 | 0.77071 | 656.316ms | 9378 | 320 | 720320 | 6155.98 | 0.170195 | 4(Loss) | true |

----
### Google Maps Response Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier (two-stage) | 2549.28 | 0.0875194 | 437.993ms | 9378 | 30 | 282.823 | 3508.27 | 0.478295 | 1(Win) | true |
| Jsonifier | 2136.32 | 1.1162 | 389.301ms | 9378 | 160 | 349376 | 4186.44 | 0.0113474 | 2(Loss) | true |
| Glaze | 1837.79 | 0.095194 | 532.013ms | 9378 | 2560 | 54940 | 4866.48 | 0.974424 | 3(Loss) | true |
| simdjson (ondemand) | 1706.42 | 0.130013 | 634.209ms | 9378 | 160 | 7429.21 | 5241.13 | 0.378132 | 4(Loss) | true |

----
### Google Maps Response Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 13093.9 | 0.19222 | 96.2653ms | 11521 | 80 | 208.126 | 839.112 | 0.183566 | 1(Win) | true |
| Glaze | 2897.53 | 0.231412 | 369.331ms | 11521 | 4890 | 376535 | 3791.95 | 1.83503 | 2(Loss) | true |

----
### Google Maps Response Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 13338.7 | 0.139296 | 87.7092ms | 11521 | 640 | 842.576 | 823.716 | 0.328973 | 1(Win) | true |
| Glaze | 4325.3 | 0.124154 | 294.463ms | 11521 | 30 | 298.392 | 2540.23 | 1.35144 | 2(Loss) | true |

----
### Instruments Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Instruments%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Instruments%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2291.74 | 0.308848 | 187.777ms | 4669 | 4890 | 176083 | 1942.94 | 0.869481 | 1(Win) | true |
| Jsonifier (two-stage) | 1579.38 | 0.30175 | 294.012ms | 4669 | 2560 | 185272 | 2819.28 | 1.12259 | 2(Loss) | true |
| Glaze | 1295.96 | 0.457779 | 382.149ms | 4669 | 640 | 158327 | 3435.83 | 0.266885 | 3(Loss) | true |
| simdjson (ondemand) | 529.62 | 0.3645 | 812.413ms | 4669 | 1280 | 1.20205e+06 | 8407.35 | 0.0898145 | 4(Loss) | true |

----
### Instruments Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Instruments%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Instruments%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2894.14 | 0.638909 | 180.222ms | 4669 | 40 | 3864.97 | 1538.53 | 0.294327 | 1(Win) | true |
| Jsonifier (two-stage) | 1601.17 | 0.28322 | 280.557ms | 4669 | 4890 | 303340 | 2780.91 | 1.13533 | 2(Loss) | true |
| Glaze | 1564.07 | 0.224922 | 328.13ms | 4669 | 40 | 1640.06 | 2846.88 | 0.037775 | 3(Loss) | true |
| simdjson (ondemand) | 669.442 | 0.11014 | 711.143ms | 4669 | 30 | 1610.03 | 6651.37 | 0.000501148 | 4(Loss) | true |

----
### Instruments Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Instruments%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Instruments%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 10632.4 | 0.0482328 | 45.0921ms | 4669 | 2560 | 104.451 | 418.788 | 0.0274304 | 1(Win) | true |
| Glaze | 2078.25 | 0.212961 | 218.784ms | 4669 | 2560 | 53295.4 | 2142.53 | 0.103921 | 2(Loss) | true |

----
### Instruments Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Instruments%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Instruments%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 12094.4 | 0.171388 | 40.2016ms | 4669 | 640 | 254.813 | 368.164 | 0.127058 | 1(Win) | true |
| Glaze | 2353.53 | 0.215685 | 193.997ms | 4669 | 640 | 10656.8 | 1891.93 | 0.0413109 | 2(Loss) | true |

----
### Instruments Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 3044.49 | 0.295434 | 315.476ms | 7932 | 30 | 1616.51 | 2484.67 | 0.618234 | 1(Win) | true |
| Jsonifier (two-stage) | 2672.83 | 0.0399651 | 287.693ms | 7932 | 640 | 818.774 | 2830.16 | 0.0534155 | 2(Loss) | true |
| Glaze | 1759.47 | 0.148495 | 434.026ms | 7932 | 1280 | 52171.8 | 4299.33 | 0.0302645 | 3(Loss) | true |
| simdjson (ondemand) | 983.302 | 0.0474377 | 759.58ms | 7932 | 160 | 2130.88 | 7693 | 0.0051998 | 4(Loss) | true |

----
### Instruments Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 3348.07 | 0.154802 | 241.165ms | 7932 | 40 | 489.317 | 2259.38 | 0.198407 | 1(Win) | true |
| Jsonifier (two-stage) | 2893.35 | 0.0533645 | 312.015ms | 7932 | 320 | 622.901 | 2614.46 | 0.0746408 | 2(Loss) | true |
| Glaze | 2008.57 | 0.0814678 | 398.791ms | 7932 | 160 | 1506.21 | 3766.14 | 0.275549 | 3(Loss) | true |
| simdjson (ondemand) | 1104.69 | 0.0568548 | 703.14ms | 7932 | 160 | 2425.15 | 6847.66 | 0.0267499 | 4(Loss) | true |

----
### Instruments Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 15174.1 | 0.175807 | 64.1689ms | 9249 | 80 | 83.5492 | 581.288 | 0.00645161 | 1(Win) | true |
| Glaze | 3202.01 | 0.0933159 | 278.066ms | 9249 | 80 | 528.623 | 2754.69 | 0.0548763 | 2(Loss) | true |

----
### Instruments Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 16399.3 | 0.0670048 | 56.991ms | 9249 | 1280 | 166.249 | 537.859 | 0.0412685 | 1(Win) | true |
| Glaze | 3725.33 | 0.050993 | 242.827ms | 9249 | 320 | 466.479 | 2367.72 | 0.0766091 | 2(Loss) | true |

----
### Marine IK Reverse Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 668.66 | 0.0378586 | 671.387ms | 4604 | 320 | 1977.6 | 6566.44 | 0.0705744 | 1(Win) | true |
| Jsonifier (two-stage) | 565.96 | 0.151401 | 831.722ms | 4604 | 640 | 88295.5 | 7758 | 0.106516 | 2(Loss) | true |
| Glaze | 391.402 | 0.0640859 | 1167.93ms | 4604 | 4890 | 252730 | 11217.9 | 0.383005 | 3(Loss) | true |
| simdjson (ondemand) | 329.562 | 0.0706507 | 1345.49ms | 4604 | 40 | 3543.96 | 13322.9 | 0.00569164 | 4(Loss) | true |

----
### Marine IK Reverse Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 870.165 | 0.0476195 | 648.78ms | 4604 | 160 | 923.755 | 5045.84 | 0.0404872 | 1(Win) | true |
| Jsonifier (two-stage) | 700.136 | 0.0794391 | 771.53ms | 4604 | 4890 | 121362 | 6271.24 | 0.000622014 | 2(Loss) | true |
| Glaze | 457.767 | 0.0895251 | 1106.81ms | 4604 | 30 | 2212.04 | 9591.6 | 0.0128601 | 3(Loss) | true |
| simdjson (ondemand) | 375.137 | 0.0719147 | 1317.63ms | 4604 | 40 | 2833.91 | 11704.3 | 0.0227785 | 4(Loss) | true |

----
### Marine IK Reverse Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2809.7 | 0.120498 | 170.949ms | 4918 | 80 | 323.67 | 1669.28 | 0.0329376 | 1(Win) | true |
| Glaze | 864.769 | 1.08524 | 484.836ms | 4604 | 320 | 971568 | 5077.33 | 0.382957 | 2(Loss) | true |

----
### Marine IK Reverse Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2926.69 | 0.12314 | 163.357ms | 4918 | 4890 | 19042.9 | 1602.55 | 0.0605131 | 1(Win) | true |
| Glaze | 1030.64 | 0.289505 | 421.82ms | 4604 | 2560 | 389415 | 4260.2 | 0.148532 | 2(Loss) | true |

----
### Marine IK Reverse Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier (two-stage) | 1936.35 | 0.0739433 | 936.403ms | 18245 | 4890 | 215887 | 8985.87 | 0.245349 | 1(Win) | true |
| Jsonifier | 1825.75 | 0.0586776 | 1107.52ms | 18245 | 160 | 5003.47 | 9530.23 | 0.2829 | 2(Loss) | true |
| Glaze | 1230.87 | 0.11302 | 1433.42ms | 18245 | 30 | 7657.59 | 14136.2 | 0.0494939 | 3(Loss) | true |
| simdjson (ondemand) | 1211.6 | 0.0894852 | 1517.26ms | 18245 | 30 | 4954.45 | 14361 | 0.0382834 | 4(Loss) | true |

----
### Marine IK Reverse Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier (two-stage) | 2340.27 | 0.0572255 | 907.207ms | 18245 | 80 | 1448.19 | 7434.94 | 0.174377 | 1(Win) | true |
| Jsonifier | 2086.09 | 0.450321 | 995.422ms | 18245 | 640 | 902916 | 8340.87 | 0.149808 | 2(Loss) | true |
| Glaze | 1372.99 | 0.0787114 | 1429.4ms | 18245 | 2560 | 254722 | 12672.9 | 0.0616556 | 3(Loss) | true |
| simdjson (ondemand) | 1366.02 | 0.0703604 | 1439.45ms | 18245 | 30 | 2409.63 | 12737.6 | 0.466247 | 4(Loss) | true |

----
### Marine IK Reverse Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 6065.97 | 0.123285 | 395.433ms | 24893 | 2560 | 59595.4 | 3913.6 | 0.0465606 | 1(Win) | true |
| Glaze | 3283.53 | 0.0806594 | 728.858ms | 24579 | 30 | 994.668 | 7138.77 | 0.00233462 | 2(Loss) | true |

----
### Marine IK Reverse Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 6489.24 | 0.12663 | 376.345ms | 24893 | 30 | 643.816 | 3658.33 | 0.00273356 | 1(Win) | true |
| Glaze | 3895.88 | 0.0888109 | 627.305ms | 24579 | 40 | 1142.11 | 6016.7 | 0.0692038 | 2(Loss) | true |

----
### Marine IK Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 682.135 | 0.349868 | 629.629ms | 4604 | 160 | 81144.7 | 6436.73 | 0.230558 | 1(Win) | true |
| Jsonifier (two-stage) | 577.635 | 0.090186 | 828.837ms | 4604 | 30 | 1409.82 | 7601.2 | 2.73991 | 2(Loss) | true |
| Glaze | 390.088 | 0.0783135 | 1196.67ms | 4604 | 4890 | 379952 | 11255.7 | 0.00953583 | 3(Loss) | true |
| simdjson (ondemand) | 298.031 | 0.186057 | 1463.57ms | 4604 | 4890 | 3.6741e+06 | 14732.4 | 1.08188 | 4(Loss) | true |

----
### Marine IK Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 949.218 | 0.0588087 | 620.328ms | 4604 | 80 | 591.987 | 4625.61 | 0.0321476 | 1(Win) | true |
| Jsonifier (two-stage) | 726.836 | 0.0724952 | 780.751ms | 4604 | 160 | 3068.57 | 6040.86 | 0.837971 | 2(Loss) | true |
| Glaze | 456.424 | 0.0959249 | 1108.48ms | 4604 | 40 | 3406.1 | 9619.83 | 0.0236435 | 3(Loss) | true |
| simdjson (ondemand) | 337.634 | 0.157779 | 1423.49ms | 4604 | 4890 | 2.05866e+06 | 13004.4 | 1.17522 | 4(Loss) | true |

----
### Marine IK Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2772.51 | 0.131508 | 183.131ms | 4918 | 160 | 791.871 | 1691.67 | 0.0299171 | 1(Win) | true |
| Glaze | 1053.58 | 0.0879271 | 468.309ms | 4604 | 160 | 2148.33 | 4167.43 | 4.0699 | 2(Loss) | true |

----
### Marine IK Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2786.17 | 0.213336 | 174.979ms | 4918 | 40 | 515.881 | 1683.38 | 0.0064359 | 1(Win) | true |
| Glaze | 952.978 | 0.332987 | 456.804ms | 4604 | 2560 | 602559 | 4607.37 | 0.893957 | 2(Loss) | true |

----
### Marine IK Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier (two-stage) | 2021.62 | 0.396426 | 867.695ms | 18245 | 30 | 34924.9 | 8606.87 | 0.0344567 | 1(Win) | true |
| Jsonifier | 1860.83 | 0.167098 | 907.9ms | 18245 | 4890 | 1.19378e+06 | 9350.53 | 0.175541 | 2(Loss) | true |
| simdjson (ondemand) | 1213.32 | 0.0624526 | 1551.69ms | 18245 | 40 | 3208.45 | 14340.6 | 0.0702463 | 3(Loss) | true |
| Glaze | 1168.97 | 0.0946924 | 1498.05ms | 18245 | 30 | 5959.8 | 14884.7 | 0.0282089 | 4(Loss) | true |

----
### Marine IK Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier (two-stage) | 2480.31 | 0.097994 | 852.98ms | 18245 | 4890 | 231091 | 7015.16 | 0.0267331 | 1(Win) | true |
| Jsonifier | 2444.47 | 0.0975856 | 928.879ms | 18245 | 30 | 1447.48 | 7118.03 | 0.0196645 | 2(Loss) | true |
| Glaze | 1370.23 | 0.117321 | 1555.57ms | 18245 | 30 | 6658.53 | 12698.5 | 0.0123359 | 3(Loss) | true |
| simdjson (ondemand) | 1361.58 | 0.0588448 | 1435.56ms | 18245 | 30 | 1696.44 | 12779.1 | 0.0659496 | 4(Loss) | true |

----
### Marine IK Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 6258.43 | 0.0385036 | 400.272ms | 24893 | 320 | 682.616 | 3793.25 | 0.0208473 | 1(Win) | true |
| Glaze | 3278.58 | 0.0924149 | 720.745ms | 24579 | 4890 | 213476 | 7149.54 | 0.0628202 | 2(Loss) | true |

----
### Marine IK Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 6608.72 | 0.0586112 | 366.385ms | 24893 | 160 | 709.252 | 3592.19 | 0.0012179 | 1(Win) | true |
| Glaze | 3930.79 | 0.033672 | 605.116ms | 24579 | 320 | 1290.2 | 5963.27 | 0.0388466 | 2(Loss) | true |

----
### Random Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Random%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Random%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1507.32 | 0.0270058 | 327.61ms | 5094 | 640 | 484.842 | 3222.95 | 0.07122 | 1(Win) | true |
| Jsonifier (two-stage) | 1204.95 | 0.0453505 | 410.28ms | 5094 | 160 | 534.892 | 4031.72 | 0.027586 | 2(Loss) | true |
| Glaze | 916.136 | 0.0646179 | 548.197ms | 5094 | 320 | 3757.12 | 5302.73 | 0.110787 | 3(Loss) | true |
| simdjson (ondemand) | 612.207 | 0.14231 | 801.146ms | 5094 | 4890 | 623589 | 7935.25 | 0.0982242 | 4(Loss) | true |

----
### Random Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Random%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Random%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1941.89 | 0.024242 | 322.262ms | 5094 | 640 | 235.388 | 2501.69 | 0.0309887 | 1(Win) | true |
| Jsonifier (two-stage) | 1462.2 | 0.0696939 | 405.685ms | 5094 | 80 | 428.927 | 3322.4 | 0.0157993 | 2(Loss) | true |
| Glaze | 1111.63 | 0.0903448 | 513.593ms | 5094 | 4890 | 76228.2 | 4370.19 | 0.322669 | 3(Loss) | true |
| simdjson (ondemand) | 671.793 | 0.273023 | 775.968ms | 5094 | 2560 | 997899 | 7231.42 | 0.172763 | 4(Loss) | true |

----
### Random Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Random%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Random%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 10160.6 | 0.345171 | 51.0529ms | 5094 | 160 | 435.783 | 478.125 | 0.107075 | 1(Win) | true |
| Glaze | 2754.32 | 0.095345 | 181.879ms | 5094 | 160 | 452.486 | 1763.78 | 0.105132 | 2(Loss) | true |

----
### Random Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Random%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Random%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 9687.53 | 0.468219 | 51.4487ms | 5094 | 1280 | 7056.67 | 501.471 | 0.452746 | 1(Win) | true |
| Glaze | 3393.04 | 0.0854721 | 147.609ms | 5094 | 320 | 479.224 | 1431.76 | 0.034279 | 2(Loss) | true |

----
### Random Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Random%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Random%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1914.24 | 0.0222974 | 405.658ms | 8051 | 640 | 511.911 | 4011 | 0.00814233 | 1(Win) | true |
| Jsonifier (two-stage) | 1724.83 | 0.110572 | 448.617ms | 8051 | 30 | 726.809 | 4451.47 | 0.0329588 | 2(Loss) | true |
| Glaze | 1265.84 | 0.0708927 | 614.063ms | 8051 | 4890 | 90418.4 | 6065.59 | 0.0208915 | 3(Loss) | true |
| simdjson (ondemand) | 1003.56 | 0.0716816 | 799.079ms | 8051 | 320 | 9624.48 | 7650.78 | 0.152285 | 4(Loss) | true |

----
### Random Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Random%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Random%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2333.32 | 0.0425454 | 462.031ms | 8051 | 30 | 58.8 | 3290.6 | 0.283841 | 1(Win) | true |
| Jsonifier (two-stage) | 1978.55 | 0.0853721 | 460.621ms | 8051 | 30 | 329.275 | 3880.63 | 0.106398 | 2(Loss) | true |
| Glaze | 1362.89 | 0.221796 | 610.257ms | 8051 | 2560 | 399689 | 5633.63 | 0.465357 | 3(Loss) | true |
| simdjson (ondemand) | 1181.5 | 0.352427 | 763.592ms | 8051 | 30 | 15736 | 6498.57 | 0.0205131 | 4(Loss) | true |

----
### Random Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Random%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Random%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 10585.1 | 0.287255 | 85.5276ms | 9255 | 80 | 458.973 | 833.837 | 0.438147 | 1(Win) | true |
| Glaze | 3151.65 | 0.0595579 | 285.913ms | 9255 | 160 | 445.119 | 2800.52 | 0.149526 | 2(Loss) | true |

----
### Random Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Random%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Random%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 13450 | 0.49612 | 81.5208ms | 9255 | 40 | 423.974 | 656.225 | 0.53493 | 1(Win) | true |
| Glaze | 3885.89 | 0.0797227 | 237.104ms | 9255 | 160 | 524.635 | 2271.36 | 0.0710431 | 2(Loss) | true |

----
### Twitter Partial Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier (two-stage) | 4027.69 | 0.121896 | 71.5826ms | 2889 | 640 | 444.983 | 684.056 | 0.00822233 | 1(Win) | true |
| Jsonifier | 3858.23 | 0.175513 | 74.6064ms | 2889 | 160 | 251.336 | 714.1 | 0.0753263 | 2(Loss) | true |
| simdjson (ondemand) | 3447.09 | 0.0915009 | 87.2995ms | 2889 | 640 | 342.312 | 799.273 | 0.271189 | 3(Loss) | true |
| Glaze | 2142.74 | 0.0828839 | 142.906ms | 2889 | 320 | 363.451 | 1285.81 | 0.152879 | 4(Loss) | true |

----
### Twitter Partial Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier STATISTICAL TIE | 4381.75 | 0.128287 | 68.3317ms | 2889 | 320 | 208.215 | 628.781 | 0.0218629 | 1(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 4372.28 | 0.0670825 | 69.6137ms | 2889 | 1280 | 228.722 | 630.144 | 0.104251 | 1(Tie) | true |
| simdjson (ondemand) | 3779.53 | 0.081659 | 77.9087ms | 2889 | 1280 | 453.564 | 728.971 | 0.0532359 | 3(Loss) | true |
| Glaze | 2007.31 | 0.269169 | 144.021ms | 2889 | 4890 | 66745.6 | 1372.56 | 0.89858 | 4(Loss) | true |

----
### Twitter Partial Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 4532.04 | 0.122759 | 83.3973ms | 3808 | 320 | 309.646 | 801.316 | 0.0315787 | 1(Win) | true |
| Jsonifier (two-stage) | 3815.7 | 0.236277 | 95.2035ms | 3808 | 4890 | 24728.5 | 951.75 | 0.456119 | 2(Loss) | true |
| simdjson (ondemand) | 3679.82 | 0.326899 | 95.5558ms | 3808 | 2560 | 26644.6 | 986.895 | 0.623686 | 3(Loss) | true |
| Glaze | 2596.93 | 0.120063 | 143.019ms | 3808 | 160 | 451.037 | 1398.42 | 0.112055 | 4(Loss) | true |

----
### Twitter Partial Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier (two-stage) STATISTICAL TIE | 4636.12 | 0.21985 | 89.936ms | 3808 | 160 | 474.523 | 783.325 | 0.20702 | 1(Tie) | true |
| Jsonifier STATISTICAL TIE | 4605.62 | 0.495334 | 88.9131ms | 3808 | 80 | 1220.4 | 788.513 | 0.122214 | 1(Tie) | true |
| simdjson (ondemand) | 4080.05 | 0.242643 | 94.753ms | 3808 | 2560 | 11940.9 | 890.085 | 0.0097876 | 3(Loss) | true |
| Glaze | 2691.16 | 0.147112 | 140.456ms | 3808 | 2560 | 10089.1 | 1349.45 | 0.136178 | 4(Loss) | true |

----
### Twitter Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Twitter%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Twitter%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2393.46 | 0.0925521 | 118.59ms | 2889 | 4890 | 5550.42 | 1151.12 | 0.157754 | 1(Win) | true |
| Jsonifier (two-stage) | 1931.16 | 0.0766651 | 147.425ms | 2889 | 320 | 382.829 | 1426.69 | 0.2493 | 2(Loss) | true |
| Glaze | 1879.66 | 0.138045 | 149.907ms | 2889 | 160 | 655.09 | 1465.78 | 0.01322 | 3(Loss) | true |
| simdjson (ondemand) | 841.278 | 0.138649 | 330.713ms | 2889 | 80 | 1649.44 | 3274.97 | 0.381606 | 4(Loss) | true |

----
### Twitter Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Twitter%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Twitter%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2953.59 | 0.089422 | 111.234ms | 2889 | 640 | 445.312 | 932.82 | 0.013231 | 1(Win) | true |
| Jsonifier (two-stage) | 2265.82 | 0.0859358 | 140.019ms | 2889 | 320 | 349.416 | 1215.97 | 0.0179865 | 2(Loss) | true |
| Glaze | 2206.96 | 0.058294 | 141.438ms | 2889 | 1280 | 677.899 | 1248.4 | 0.0748392 | 3(Loss) | true |
| simdjson (ondemand) | 893.669 | 0.173656 | 323.788ms | 2889 | 2560 | 73377.2 | 3082.98 | 0.0994726 | 4(Loss) | true |

----
### Twitter Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Twitter%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Twitter%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 9950.11 | 0.586851 | 31.1603ms | 2963 | 4890 | 13582.3 | 283.991 | 0.918087 | 1(Win) | true |
| Glaze | 3643.97 | 0.138698 | 80.9931ms | 2963 | 640 | 740.339 | 775.455 | 0.0231773 | 2(Loss) | true |

----
### Twitter Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Twitter%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Twitter%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 11987.9 | 0.249534 | 26.9033ms | 2963 | 1280 | 442.839 | 235.716 | 0.572 | 1(Win) | true |
| Glaze | 4584.46 | 0.163481 | 65.0036ms | 2963 | 1280 | 1299.66 | 616.373 | 0.00722525 | 2(Loss) | true |

----
### Twitter Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2554.11 | 0.0856057 | 148.202ms | 3808 | 160 | 237.05 | 1421.86 | 0.107369 | 1(Win) | true |
| Jsonifier (two-stage) | 2330.3 | 0.157822 | 165.837ms | 3808 | 4890 | 29581.1 | 1558.42 | 0.723516 | 2(Loss) | true |
| Glaze | 2088.52 | 0.0932361 | 178.257ms | 3808 | 320 | 841.077 | 1738.84 | 0.0453094 | 3(Loss) | true |
| simdjson (ondemand) | 1092.74 | 0.128511 | 339.892ms | 3808 | 80 | 1459.25 | 3323.39 | 0.0146709 | 4(Loss) | true |

----
### Twitter Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 3039.75 | 0.306723 | 152.113ms | 3808 | 30 | 402.838 | 1194.7 | 0.0307005 | 1(Win) | true |
| Jsonifier (two-stage) | 2740.93 | 0.0876907 | 150.902ms | 3808 | 320 | 431.972 | 1324.95 | 0.067881 | 2(Loss) | true |
| Glaze | 2378.52 | 0.100147 | 170.177ms | 3808 | 320 | 748.185 | 1526.83 | 0.0478704 | 3(Loss) | true |
| simdjson (ondemand) | 1030.24 | 1.24135 | 373.869ms | 3808 | 80 | 153178 | 3524.99 | 0.148803 | 4(Loss) | true |

----
### Twitter Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 9930.41 | 0.20194 | 45.6976ms | 4300 | 1280 | 890.135 | 412.954 | 0.838058 | 1(Win) | true |
| Glaze | 2760.01 | 0.847181 | 149.322ms | 4300 | 320 | 50701.2 | 1485.79 | 4.94134 | 2(Loss) | true |

----
### Twitter Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 11750.9 | 0.396977 | 39.8723ms | 4300 | 320 | 614.153 | 348.978 | 0.0134303 | 1(Win) | true |
| Glaze | 4037.14 | 0.246185 | 106.367ms | 4300 | 4890 | 30578.8 | 1015.77 | 0.266658 | 2(Loss) | true |

----
### Minify Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Minify%20Test.json):

<p align="left"><a href="./graphs/macOS-Clang/Minify%20Test%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Minify%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| simdjson (ondemand) | 7565.75 | 0.0330003 | 6032.45ms | 466906 | 30 | 11316.5 | 58854.2 | 0.656392 | 1(Win) | true |
| Jsonifier | 6981.17 | 0.279252 | 6057.03ms | 466906 | 1280 | 4.06073e+07 | 63782.4 | 0.292932 | 2(Loss) | true |
| Glaze | 1733.66 | 0.0861066 | 6713.09ms | 466906 | 1280 | 6.26058e+07 | 256842 | 0.286421 | 3(Loss) | true |

----
### Minify Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Minify%20Test.json):

<p align="left"><a href="./graphs/macOS-Clang/Minify%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Minify%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 7865.33 | 0.0354334 | 5764.92ms | 466906 | 30 | 12071.8 | 56612.5 | 0.0783126 | 1(Win) | true |
| simdjson (ondemand) | 7616.64 | 0.0917436 | 5997.16ms | 466906 | 1280 | 3.68208e+06 | 58461 | 0.00839573 | 2(Loss) | true |
| Glaze | 1740.25 | 0.204617 | 6827.53ms | 466906 | 160 | 4.38572e+07 | 255870 | 0.188269 | 3(Loss) | true |

----
### Prettify Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Prettify%20Test.json):

<p align="left"><a href="./graphs/macOS-Clang/Prettify%20Test%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Prettify%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 3387.23 | 0.0551762 | 5093.27ms | 699405 | 1280 | 1.51106e+07 | 196917 | 0.163482 | 1(Win) | true |
| Glaze | 2505.19 | 0.143802 | 7015.31ms | 699405 | 640 | 9.3818e+07 | 266249 | 0.295118 | 2(Loss) | true |
| simdjson (ondemand) | 1627.48 | 0.0862013 | 5860.82ms | 767297 | 320 | 4.80698e+07 | 449622 | 0.0315214 | 3(Loss) | true |

----
### Prettify Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Prettify%20Test.json):

<p align="left"><a href="./graphs/macOS-Clang/Prettify%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Prettify%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 3348.32 | 0.159006 | 5149.45ms | 699405 | 160 | 1.60527e+07 | 199206 | 0.134391 | 1(Win) | true |
| Glaze | 2520.16 | 0.577143 | 6820.35ms | 699405 | 30 | 6.99988e+07 | 264668 | 0.192261 | 2(Loss) | true |
| simdjson (ondemand) | 1635.63 | 0.137584 | 5753.32ms | 767297 | 80 | 3.031e+07 | 447383 | 0.0609385 | 3(Loss) | true |

----
### Validate Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Validate%20Test.json):

<p align="left"><a href="./graphs/macOS-Clang/Validate%20Test%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Validate%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2510.68 | 0.200971 | 6101.52ms | 631514 | 40 | 9.29633e+06 | 239879 | 0.185537 | 1(Win) | true |
| Glaze | 1984.06 | 0.119371 | 7789.89ms | 631514 | 160 | 2.10076e+07 | 303549 | 0.112848 | 2(Loss) | true |
