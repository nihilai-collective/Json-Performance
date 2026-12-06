# Json-Performance: Jsonifier (Fused vs Two-Stage) vs Glaze vs simdjson
Just a bit of performance profiling of some JSON libraries (compiled and run on macOS 25.6.0 using the Clang 23.1.6 compiler).  

Latest results: (Dec 05, 2026)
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
*Generated with BenchmarkSuite commit: [e9bab72](https://github.com/nihilai-collective/benchmarksuite/commit/e9bab72)*

----
### Bool Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/macOS-Clang/Bool%20Test%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Bool%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Glaze | 1257.71 | 0.146535 | 75.8187ms | 905 | 4890 | 4944.55 | 686.227 | 0.310453 | 1(Win) | true |
| Jsonifier | 881.915 | 0.239559 | 83.1076ms | 905 | 80 | 439.702 | 978.638 | 0.0548931 | 2(Loss) | true |
| simdjson (ondemand) | 308.699 | 0.115324 | 283.502ms | 905 | 160 | 1663.36 | 2795.85 | 0.0362013 | 3(Loss) | true |

----
### Bool Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/macOS-Clang/Bool%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Bool%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Glaze | 1357.12 | 0.0612269 | 66.87ms | 905 | 4890 | 741.397 | 635.959 | 0.131387 | 1(Win) | true |
| Jsonifier | 876.78 | 0.211673 | 95.6594ms | 905 | 160 | 694.649 | 984.369 | 0.0489131 | 2(Loss) | true |
| simdjson (ondemand) | 310.144 | 0.0767662 | 283.972ms | 905 | 160 | 730.183 | 2782.82 | 0.0363707 | 3(Loss) | true |

----
### Bool Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/macOS-Clang/Bool%20Test%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Bool%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1988.15 | 0.268472 | 46.563ms | 905 | 320 | 434.656 | 434.109 | 0.062589 | 1(Win) | true |
| Glaze | 130.919 | 0.0820395 | 664.455ms | 905 | 2560 | 74881.6 | 6592.42 | 0.111735 | 2(Loss) | true |

----
### Bool Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/macOS-Clang/Bool%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Bool%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 3142.14 | 0.148957 | 37.725ms | 905 | 2560 | 428.558 | 274.678 | 0.367829 | 1(Win) | true |
| Glaze | 761.19 | 0.169066 | 127.871ms | 905 | 80 | 293.977 | 1133.85 | 0.0463239 | 2(Loss) | true |

----
### Double Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/macOS-Clang/Double%20Test%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Double%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 914.141 | 0.0896946 | 193.975ms | 1811 | 160 | 459.476 | 1889.32 | 0.0406727 | 1(Win) | true |
| Glaze | 770.487 | 1.39116 | 244.835ms | 1811 | 40 | 38897.5 | 2241.57 | 0.119478 | 2(Loss) | true |
| simdjson (ondemand) | 290.421 | 0.0752127 | 593.216ms | 1811 | 40 | 800.246 | 5946.9 | 0.087517 | 3(Loss) | true |

----
### Double Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/macOS-Clang/Double%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Double%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1075.23 | 0.131118 | 165.801ms | 1811 | 4890 | 21690.2 | 1606.26 | 0.12692 | 1(Win) | true |
| Glaze | 917.807 | 0.0411131 | 192.854ms | 1811 | 640 | 383.068 | 1881.77 | 0.0477214 | 2(Loss) | true |
| simdjson (ondemand) | 321.449 | 0.127019 | 608.354ms | 1811 | 40 | 1862.98 | 5372.88 | 0.270137 | 3(Loss) | true |

----
### Double Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/macOS-Clang/Double%20Test%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Double%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 342.957 | 0.0620716 | 565.666ms | 1997 | 160 | 1901 | 5553.14 | 0.112788 | 1(Win) | true |
| Glaze | 224.772 | 0.0944374 | 785.241ms | 1798 | 2560 | 132868 | 7628.63 | 0.050606 | 2(Loss) | true |

----
### Double Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/macOS-Clang/Double%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Double%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1112.29 | 0.0949032 | 181.362ms | 1997 | 4890 | 12911.9 | 1712.22 | 0.531628 | 1(Win) | true |
| Glaze | 715.889 | 0.0534009 | 256.542ms | 1798 | 320 | 523.522 | 2395.21 | 0.117037 | 2(Loss) | true |

----
### Int64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/macOS-Clang/Int64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Int64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1151.97 | 0.0772923 | 111.995ms | 1313 | 320 | 225.874 | 1086.98 | 0.0713492 | 1(Win) | true |
| Glaze | 717.886 | 0.106562 | 182.027ms | 1313 | 4890 | 16894.1 | 1744.25 | 0.188097 | 2(Loss) | true |
| simdjson (ondemand) | 307.676 | 0.0652863 | 412.256ms | 1313 | 80 | 564.777 | 4069.79 | 0.0254862 | 3(Loss) | true |

----
### Int64 Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/macOS-Clang/Int64%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Int64%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1568.02 | 0.124536 | 84.175ms | 1313 | 320 | 316.496 | 798.572 | 0.0497228 | 1(Win) | true |
| Glaze | 859.136 | 0.140002 | 149.742ms | 1313 | 160 | 666.188 | 1457.48 | 0.123224 | 2(Loss) | true |
| simdjson (ondemand) | 325.374 | 0.0843593 | 389.945ms | 1313 | 4890 | 51539.5 | 3848.42 | 0.0741047 | 3(Loss) | true |

----
### Int64 Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/macOS-Clang/Int64%20Test%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Int64%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1263.32 | 0.150627 | 102.461ms | 1313 | 160 | 356.64 | 991.181 | 0.154249 | 1(Win) | true |
| Glaze | 186.341 | 0.0778555 | 682.743ms | 1313 | 30 | 821.131 | 6719.8 | 0.0361983 | 2(Loss) | true |

----
### Int64 Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/macOS-Clang/Int64%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Int64%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1455.31 | 0.29969 | 96.354ms | 1313 | 320 | 2127.72 | 860.419 | 0.181992 | 1(Win) | true |
| Glaze | 861.471 | 0.146594 | 160.013ms | 1313 | 320 | 1452.89 | 1453.53 | 0.101149 | 2(Loss) | true |

----
### String Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/macOS-Clang/String%20Test%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/String%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1184.64 | 0.028443 | 375.488ms | 4215 | 640 | 596.149 | 3393.22 | 0.134416 | 1(Win) | true |
| Glaze | 797.746 | 0.136732 | 482.954ms | 4215 | 30 | 1424.05 | 5038.87 | 0.11126 | 2(Loss) | true |
| simdjson (ondemand) | 697.134 | 0.0990433 | 593.222ms | 4215 | 80 | 2609.17 | 5766.09 | 0.0483196 | 3(Loss) | true |

----
### String Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/macOS-Clang/String%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/String%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1640.05 | 0.100056 | 305.401ms | 4215 | 80 | 481.126 | 2450.99 | 0.0392853 | 1(Win) | true |
| Glaze | 1078.18 | 0.0747518 | 429.594ms | 4215 | 4890 | 37980.9 | 3728.26 | 0.251464 | 2(Loss) | true |
| simdjson (ondemand) | 862.492 | 0.0749549 | 525.927ms | 4215 | 4890 | 59675.3 | 4660.61 | 0.386566 | 3(Loss) | true |

----
### String Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/macOS-Clang/String%20Test%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/String%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 618.548 | 0.0719459 | 515.264ms | 4215 | 30 | 655.816 | 6498.67 | 0.171611 | 1(Win) | true |
| Glaze | 530.224 | 0.119712 | 766.387ms | 4215 | 40 | 3294.68 | 7581.2 | 0.0105513 | 2(Loss) | true |

----
### String Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/macOS-Clang/String%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/String%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 3878.7 | 0.218585 | 120.386ms | 4215 | 80 | 410.538 | 1036.36 | 0.0108541 | 1(Win) | true |
| Glaze | 2066.65 | 0.0663256 | 208.863ms | 4215 | 320 | 532.565 | 1945.05 | 0.000160665 | 2(Loss) | true |

----
### Uint64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/macOS-Clang/Uint64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Uint64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1103.5 | 0.0887461 | 108.398ms | 1213 | 320 | 276.967 | 1048.31 | 0.0134163 | 1(Win) | true |
| Glaze | 655.258 | 0.0636385 | 180.741ms | 1213 | 640 | 807.825 | 1765.42 | 0.173595 | 2(Loss) | true |
| simdjson (ondemand) | 274.544 | 0.0417594 | 499.164ms | 1213 | 160 | 495.367 | 4213.56 | 0.113492 | 3(Loss) | true |

----
### Uint64 Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/macOS-Clang/Uint64%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Uint64%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1522.08 | 0.13547 | 86.4879ms | 1213 | 320 | 339.219 | 760.016 | 0.256326 | 1(Win) | true |
| Glaze | 793.648 | 0.176323 | 150.753ms | 1213 | 160 | 1056.82 | 1457.58 | 0.158829 | 2(Loss) | true |
| simdjson (ondemand) | 289.048 | 0.0409161 | 458.997ms | 1213 | 80 | 214.516 | 4002.12 | 0.0268679 | 3(Loss) | true |

----
### Uint64 Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/macOS-Clang/Uint64%20Test%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Uint64%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1223.73 | 0.179728 | 106.563ms | 1213 | 160 | 461.851 | 945.312 | 0.441022 | 1(Win) | true |
| Glaze | 144.124 | 2.89805 | 772.639ms | 1213 | 30 | 1.62323e+06 | 8026.47 | 0.155907 | 2(Loss) | true |

----
### Uint64 Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/macOS-Clang/Uint64%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Uint64%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1329.55 | 0.368496 | 107.526ms | 1213 | 160 | 1644.75 | 870.075 | 0.197866 | 1(Win) | true |
| Glaze | 707.727 | 0.56034 | 175.262ms | 1213 | 1280 | 107375 | 1634.54 | 0.600235 | 2(Loss) | true |

----
### Apache Builds Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1249.95 | 0.222705 | 7404.21ms | 94653 | 320 | 8.27742e+06 | 72217.5 | 0.0828047 | 1(Win) | true |
| Jsonifier (two-stage) | 1147.16 | 0.138126 | 7777.67ms | 94653 | 640 | 7.56059e+06 | 78688.5 | 0.0792134 | 2(Loss) | true |
| Glaze | 1069.56 | 0.0596409 | 8631.62ms | 94653 | 4890 | 1.23895e+07 | 84397.3 | 0.247317 | 3(Loss) | true |
| simdjson (ondemand) | 873.796 | 0.151133 | 5470.68ms | 94653 | 160 | 3.90018e+06 | 103306 | 0.0126582 | 4(Loss) | true |

----
### Apache Builds Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Apache%20Builds%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Apache%20Builds%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1640.87 | 0.203611 | 7086.45ms | 94653 | 1280 | 1.60596e+07 | 55012.4 | 0.65042 | 1(Win) | true |
| Jsonifier (two-stage) | 1591.21 | 0.0605912 | 7351.36ms | 94653 | 40 | 47259.8 | 56729.2 | 0.0049208 | 2(Loss) | true |
| Glaze | 1398.6 | 0.0733606 | 8016.33ms | 94653 | 4890 | 1.09627e+07 | 64542 | 0.151087 | 3(Loss) | true |
| simdjson (ondemand) | 1046.8 | 0.106901 | 5268.68ms | 94653 | 2560 | 2.17543e+07 | 86232.1 | 0.756062 | 4(Loss) | true |

----
### Apache Builds Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Apache%20Builds%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Apache%20Builds%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 11591.4 | 0.053594 | 775.289ms | 94653 | 40 | 696.769 | 7787.5 | 0.0355396 | 1(Win) | true |
| Glaze | 3577.35 | 0.109661 | 2600.71ms | 94653 | 2560 | 1.96014e+06 | 25233.2 | 0.235101 | 2(Loss) | true |

----
### Apache Builds Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Apache%20Builds%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Apache%20Builds%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 12182 | 0.0339511 | 753.491ms | 94653 | 80 | 506.328 | 7409.98 | 0.00573518 | 1(Win) | true |
| Glaze | 3689.77 | 0.165732 | 2295.42ms | 94653 | 1280 | 2.10423e+06 | 24464.4 | 0.454417 | 2(Loss) | true |

----
### Apache Builds Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1445.96 | 0.0632489 | 8319.46ms | 124597 | 4890 | 1.32105e+07 | 82177.4 | 0.0165776 | 1(Win) | true |
| Glaze | 1369.54 | 0.104554 | 8897.69ms | 124597 | 640 | 5.26661e+06 | 86762.7 | 0.0173942 | 2(Loss) | true |
| Jsonifier (two-stage) | 1354.82 | 0.0546696 | 8889.64ms | 124597 | 2560 | 5.88551e+06 | 87705.3 | 0.0789074 | 3(Loss) | true |
| simdjson (ondemand) | 1092.81 | 0.172976 | 5653.76ms | 124597 | 320 | 1.132e+07 | 108733 | 0.0502456 | 4(Loss) | true |

----
### Apache Builds Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1899.65 | 0.0573576 | 7982.56ms | 124597 | 4890 | 6.2945e+06 | 62551.1 | 0.0956493 | 1(Win) | true |
| Jsonifier (two-stage) | 1756.76 | 0.148797 | 8498.85ms | 124597 | 160 | 1.62069e+06 | 67638.5 | 0.0715979 | 2(Loss) | true |
| Glaze | 1730.34 | 0.048134 | 8325.99ms | 124597 | 4890 | 5.34274e+06 | 68671.3 | 0.0390405 | 3(Loss) | true |
| simdjson (ondemand) | 1346.29 | 0.411127 | 5604.15ms | 124597 | 30 | 3.95014e+06 | 88261.1 | 0.0786544 | 4(Loss) | true |

----
### Apache Builds Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 12132.3 | 0.156818 | 1083.09ms | 136037 | 1280 | 359938 | 10693.3 | 0.249087 | 1(Win) | true |
| Glaze | 3548.86 | 0.0281897 | 3706.16ms | 136076 | 80 | 8500.7 | 36567.2 | 0.115339 | 2(Loss) | true |

----
### Apache Builds Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 12570.2 | 0.0272223 | 1077.54ms | 136037 | 160 | 1263 | 10320.9 | 0.0352566 | 1(Win) | true |
| Glaze | 3971.44 | 0.0548765 | 3377.33ms | 136076 | 30 | 9646.3 | 32676.3 | 0.00775341 | 2(Loss) | true |

----
### Canada Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Canada%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Canada%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 746.682 | 0.0642975 | 9096.05ms | 2251027 | 30 | 1.02518e+08 | 2.87505e+06 | 0.0565329 | 1(Win) | true |
| Jsonifier (two-stage) | 665.331 | 0.0782085 | 10219.3ms | 2251027 | 40 | 2.54715e+08 | 3.22659e+06 | 0.134805 | 2(Loss) | true |
| Glaze | 600.787 | 0.0564933 | 5397.49ms | 2251027 | 80 | 3.2599e+08 | 3.57322e+06 | 0.761942 | 3(Loss) | true |
| simdjson (ondemand) | 538.822 | 0.0611534 | 6078.86ms | 2251027 | 30 | 1.78088e+08 | 3.98415e+06 | 0.0741624 | 4(Loss) | true |

----
### Canada Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Canada%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Canada%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 905.425 | 0.143816 | 9059.42ms | 2251027 | 160 | 1.86032e+09 | 2.37098e+06 | 0.163634 | 1(Win) | true |
| Jsonifier (two-stage) | 790.914 | 0.082554 | 10210.6ms | 2251027 | 30 | 1.50626e+08 | 2.71426e+06 | 0.363415 | 2(Loss) | true |
| Glaze | 702.185 | 0.0658364 | 5483.73ms | 2251027 | 40 | 1.62051e+08 | 3.05724e+06 | 0.101342 | 3(Loss) | true |
| simdjson (ondemand) | 618.436 | 0.0784527 | 6109.58ms | 2251027 | 30 | 2.22489e+08 | 3.47125e+06 | 0.0270917 | 4(Loss) | true |

----
### Canada Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Canada%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Canada%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2254.66 | 0.0512003 | 5708.19ms | 2090326 | 320 | 6.55786e+07 | 884166 | 0.0772411 | 1(Win) | true |
| Glaze | 1889.38 | 0.128905 | 6748.66ms | 2090234 | 30 | 5.54896e+07 | 1.05505e+06 | 0.505432 | 2(Loss) | true |

----
### Canada Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Canada%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Canada%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2259.65 | 0.105837 | 5583.55ms | 2090326 | 40 | 3.48723e+07 | 882212 | 0.102025 | 1(Win) | true |
| Glaze | 1969.92 | 0.149132 | 6500.3ms | 2090234 | 320 | 7.28758e+08 | 1.01192e+06 | 0.0864237 | 2(Loss) | true |

----
### Canada Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Canada%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Canada%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1518.86 | 0.168065 | 5134.18ms | 5373214 | 80 | 2.57204e+09 | 3.37379e+06 | 0.14051 | 1(Win) | true |
| Jsonifier (two-stage) | 1425.33 | 0.0871609 | 5434.9ms | 5373214 | 80 | 7.85544e+08 | 3.59516e+06 | 0.313236 | 2(Loss) | true |
| simdjson (ondemand) | 1191.83 | 0.0773717 | 6501.83ms | 5373214 | 30 | 3.31988e+08 | 4.29951e+06 | 0.268591 | 3(Loss) | true |
| Glaze DID NOT CONVERGE | 1068.65 | 0.428605 | 6453.15ms | 5373214 | 40 | 1.68956e+10 | 4.79513e+06 | 6.22165 | -(Loss) | false |

----
### Canada Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Canada%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Canada%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1797.92 | 0.0714222 | 5107.74ms | 5373214 | 30 | 1.24313e+08 | 2.85013e+06 | 0.038539 | 1(Win) | true |
| Jsonifier (two-stage) | 1645.29 | 0.42171 | 5503.87ms | 5373214 | 30 | 5.17528e+09 | 3.11453e+06 | 0.325706 | 2(Loss) | true |
| Glaze | 1391.57 | 0.0733652 | 6356.6ms | 5373214 | 30 | 2.18956e+08 | 3.68237e+06 | 0.0653625 | 3(Loss) | true |
| simdjson (ondemand) DID NOT CONVERGE | 1135.71 | 1.12126 | 6723.4ms | 5373214 | 40 | 1.02379e+11 | 4.51198e+06 | 7.07574 | -(Loss) | false |

----
### Canada Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Canada%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Canada%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier DID NOT CONVERGE | 5474.42 | 0.504079 | 7107.72ms | 6661989 | 160 | 5.47583e+09 | 1.16056e+06 | 7.80798 | -(Win) | false |
| Glaze | 3314.82 | 0.953403 | 6576.45ms | 6661897 | 40 | 1.33564e+10 | 1.91663e+06 | 1.55796 | 2(Loss) | true |

----
### Canada Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Canada%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Canada%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 6054.93 | 1.6592 | 7124.53ms | 6661989 | 40 | 1.21241e+10 | 1.04929e+06 | 2.02482 | 1(Win) | true |
| Glaze DID NOT CONVERGE | 3124.48 | 0.652927 | 5861.4ms | 6661897 | 160 | 2.82026e+10 | 2.03339e+06 | 5.15633 | -(Loss) | false |

----
### CitmCatalog Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1741.98 | 0.882878 | 6390.44ms | 500299 | 80 | 4.67804e+08 | 273896 | 0.460164 | 1(Win) | true |
| Jsonifier (two-stage) | 1363.62 | 0.296498 | 9024.79ms | 500299 | 320 | 3.44405e+08 | 349895 | 0.328224 | 2(Loss) | true |
| Glaze | 971.469 | 1.3153 | 5592.56ms | 500299 | 30 | 1.2519e+09 | 491135 | 0.0512156 | 3(Loss) | true |
| simdjson (ondemand) | 687.604 | 0.723895 | 8196.65ms | 500299 | 320 | 8.07389e+09 | 693891 | 0.872248 | 4(Loss) | true |

----
### CitmCatalog Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/CitmCatalog%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/CitmCatalog%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2705.08 | 0.385663 | 6013.44ms | 500299 | 40 | 1.85087e+07 | 176380 | 0.11881 | 1(Win) | true |
| Jsonifier (two-stage) | 1414.75 | 0.345053 | 9677.34ms | 500299 | 640 | 8.66664e+08 | 337248 | 1.75469 | 2(Loss) | true |
| Glaze | 1231.68 | 0.687483 | 5442.25ms | 500299 | 80 | 5.67383e+08 | 387375 | 0.224264 | 3(Loss) | true |
| simdjson (ondemand) | 823.315 | 1.22152 | 8250.06ms | 500299 | 80 | 4.00885e+09 | 579514 | 1.03003 | 4(Loss) | true |

----
### CitmCatalog Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/CitmCatalog%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/CitmCatalog%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 8308.01 | 0.320741 | 5865.7ms | 500299 | 80 | 2.71434e+06 | 57429.2 | 0.139693 | 1(Win) | true |
| Glaze | 2123.1 | 0.463652 | 5904.84ms | 500299 | 80 | 8.68541e+07 | 224729 | 0.660419 | 2(Loss) | true |

----
### CitmCatalog Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/CitmCatalog%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/CitmCatalog%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 8354.46 | 0.278557 | 5798.44ms | 500299 | 80 | 2.0246e+06 | 57109.9 | 0.139448 | 1(Win) | true |
| Glaze | 2349.38 | 0.0859478 | 5189.12ms | 500299 | 640 | 1.94986e+07 | 203085 | 0.0616033 | 2(Loss) | true |

----
### CitmCatalog Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2798.97 | 0.342378 | 5085.37ms | 1151920 | 640 | 1.15569e+09 | 392486 | 1.95529 | 1(Win) | true |
| Jsonifier (two-stage) | 2417.36 | 0.275762 | 5881.31ms | 1151920 | 640 | 1.0051e+09 | 454445 | 1.21226 | 2(Loss) | true |
| Glaze | 2013.52 | 0.244632 | 7171.6ms | 1151920 | 30 | 5.34419e+07 | 545590 | 0.146104 | 3(Loss) | true |
| simdjson (ondemand) | 1725.69 | 0.248391 | 8443.42ms | 1151920 | 320 | 8.00097e+08 | 636591 | 0.124501 | 4(Loss) | true |

----
### CitmCatalog Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/CitmCatalog%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/CitmCatalog%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 3242.27 | 0.21038 | 9658.28ms | 1151920 | 1280 | 6.5038e+08 | 338824 | 2.06974 | 1(Win) | true |
| Jsonifier (two-stage) | 2822.48 | 0.697477 | 5336.45ms | 1151920 | 40 | 2.94783e+08 | 389217 | 0.0993063 | 2(Loss) | true |
| Glaze | 2165.87 | 0.190162 | 7743.21ms | 1151920 | 80 | 7.44248e+07 | 507213 | 0.650882 | 3(Loss) | true |
| simdjson (ondemand) | 1555.35 | 1.16229 | 8757.07ms | 1151920 | 40 | 2.69571e+09 | 706307 | 1.7659 | 4(Loss) | true |

----
### CitmCatalog Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/CitmCatalog%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/CitmCatalog%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 13404.9 | 0.679302 | 5412.9ms | 1439562 | 80 | 3.87215e+07 | 102416 | 1.04125 | 1(Win) | true |
| Glaze | 3923.95 | 0.299564 | 9558.86ms | 1439584 | 320 | 3.51527e+08 | 349876 | 0.311909 | 2(Loss) | true |

----
### CitmCatalog Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/CitmCatalog%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/CitmCatalog%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 13697.3 | 0.311212 | 5387.23ms | 1439562 | 640 | 6.2271e+07 | 100230 | 2.63183 | 1(Win) | true |
| Glaze | 4308.02 | 0.543316 | 8236.18ms | 1439584 | 30 | 8.99385e+07 | 318683 | 0.746953 | 2(Loss) | true |

----
### Discord Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Discord%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Discord%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2023.76 | 0.185365 | 2633.1ms | 56369 | 4890 | 1.18557e+07 | 26563.3 | 0.147273 | 1(Win) | true |
| Glaze STATISTICAL TIE | 1514.96 | 0.166245 | 3850.3ms | 56369 | 2560 | 8.90878e+06 | 35484.6 | 0.0983163 | 2(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 1514.88 | 0.188225 | 3671.05ms | 56369 | 2560 | 1.14214e+07 | 35486.4 | 0.0300388 | 2(Tie) | true |
| simdjson (ondemand) | 660.545 | 0.210409 | 8710.5ms | 56369 | 4890 | 1.43388e+08 | 81383.9 | 3.50486 | 4(Loss) | true |

----
### Discord Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Discord%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Discord%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2481.89 | 0.314986 | 2307.1ms | 56369 | 1280 | 5.95811e+06 | 21660 | 0.345077 | 1(Win) | true |
| Glaze | 1862.76 | 0.186626 | 3156.28ms | 56369 | 1280 | 3.71296e+06 | 28859.1 | 0.22273 | 2(Loss) | true |
| Jsonifier (two-stage) | 1759.42 | 0.343944 | 3313.68ms | 56369 | 160 | 1.767e+06 | 30554.1 | 0.0630654 | 3(Loss) | true |
| simdjson (ondemand) | 706.361 | 0.252324 | 7583.78ms | 56369 | 2560 | 9.44023e+07 | 76105.1 | 0.697624 | 4(Loss) | true |

----
### Discord Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Discord%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Discord%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 9911.58 | 1.06695 | 490.324ms | 56369 | 160 | 535805 | 5423.73 | 1.14395 | 1(Win) | true |
| Glaze | 3046.49 | 0.425534 | 1864.31ms | 56369 | 1280 | 7.21705e+06 | 17645.8 | 1.57729 | 2(Loss) | true |

----
### Discord Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Discord%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Discord%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 10727 | 0.883567 | 502.592ms | 56369 | 1280 | 2.50964e+06 | 5011.43 | 3.04747 | 1(Win) | true |
| Glaze | 3344.93 | 0.406066 | 1614.3ms | 56369 | 1280 | 5.45143e+06 | 16071.4 | 2.13075 | 2(Loss) | true |

----
### Discord Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Discord%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Discord%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2374.84 | 0.0756592 | 3489.98ms | 83958 | 4890 | 3.18191e+06 | 33715.4 | 0.239695 | 1(Win) | true |
| Jsonifier (two-stage) | 2166.65 | 0.184592 | 3735.26ms | 83958 | 160 | 744544 | 36955 | 0.350446 | 2(Loss) | true |
| Glaze | 1783.04 | 0.465641 | 4734.55ms | 83958 | 30 | 1.31167e+06 | 44905.6 | 0.738433 | 3(Loss) | true |
| simdjson (ondemand) | 1116.2 | 0.113742 | 7437.66ms | 83958 | 640 | 4.26052e+06 | 71733 | 0.0897926 | 4(Loss) | true |

----
### Discord Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Discord%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Discord%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2706.07 | 0.161136 | 3124.49ms | 83958 | 320 | 727413 | 29588.6 | 0.00953614 | 1(Win) | true |
| Jsonifier (two-stage) | 2436.74 | 0.29679 | 3491.97ms | 83958 | 160 | 1.52168e+06 | 32858.8 | 0.349908 | 2(Loss) | true |
| Glaze | 2029.89 | 0.574793 | 4131.79ms | 83958 | 160 | 8.22473e+06 | 39444.7 | 0.246367 | 3(Loss) | true |
| simdjson (ondemand) | 1210.44 | 0.0591183 | 6966.57ms | 83958 | 2560 | 3.91491e+06 | 66148.3 | 0.0197459 | 4(Loss) | true |

----
### Discord Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Discord%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Discord%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 11627.5 | 0.189091 | 793.176ms | 94370 | 2560 | 548378 | 7740.13 | 0.116228 | 1(Win) | true |
| Glaze | 2997 | 0.150205 | 3550.94ms | 94370 | 640 | 1.3021e+06 | 30029.5 | 0.123849 | 2(Loss) | true |

----
### Discord Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Discord%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Discord%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 12227.4 | 0.848691 | 767.253ms | 94370 | 160 | 624339 | 7360.39 | 0.12704 | 1(Win) | true |
| Glaze | 2599.42 | 1.11939 | 3200.09ms | 94370 | 640 | 9.61298e+07 | 34622.5 | 1.27463 | 2(Loss) | true |

----
### Github Events Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Github%20Events%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Github%20Events%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1786.38 | 0.246589 | 3242.62ms | 53331 | 320 | 1.57728e+06 | 28471.2 | 0.326836 | 1(Win) | true |
| Glaze | 1383.09 | 0.151432 | 3844.1ms | 53331 | 4890 | 1.51637e+07 | 36773.1 | 1.29004 | 2(Loss) | true |
| Jsonifier (two-stage) | 1253.97 | 1.00295 | 3637.6ms | 53331 | 320 | 5.29536e+07 | 40559.4 | 1.71101 | 3(Loss) | true |
| simdjson (ondemand) | 836.428 | 0.104862 | 6129.82ms | 53331 | 4890 | 1.98815e+07 | 60806.6 | 0.0294519 | 4(Loss) | true |

----
### Github Events Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Github%20Events%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Github%20Events%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2141.08 | 0.315991 | 3036.46ms | 53331 | 2560 | 1.4424e+07 | 23754.6 | 2.78672 | 1(Win) | true |
| Glaze STATISTICAL TIE | 1834.49 | 0.65018 | 3503.51ms | 53331 | 160 | 5.19893e+06 | 27724.5 | 0.190175 | 2(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 1823.66 | 0.308745 | 3285.12ms | 53331 | 1280 | 9.49027e+06 | 27889.1 | 1.68632 | 2(Tie) | true |
| simdjson (ondemand) | 964.699 | 0.299146 | 5804.22ms | 53331 | 640 | 1.59193e+07 | 52721.5 | 0.530002 | 4(Loss) | true |

----
### Github Events Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Github%20Events%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Github%20Events%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 14125 | 0.305109 | 408.427ms | 58581 | 40 | 5825.14 | 3955.2 | 0.0624041 | 1(Win) | true |
| Glaze | 4208.48 | 0.576037 | 1227.81ms | 58581 | 320 | 1.87118e+06 | 13274.9 | 0.534007 | 2(Loss) | true |

----
### Github Events Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Github%20Events%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Github%20Events%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 16115.5 | 0.0893052 | 353.815ms | 58581 | 30 | 287.54 | 3466.67 | 0.0134597 | 1(Win) | true |
| Glaze | 6196.33 | 0.0444812 | 914.621ms | 58581 | 80 | 1286.73 | 9016.17 | 0.00554528 | 2(Loss) | true |

----
### Github Events Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1770.26 | 0.679934 | 3650.23ms | 65103 | 80 | 4.5494e+06 | 35072.4 | 1.00422 | 1(Win) | true |
| Glaze | 1702.39 | 0.0631472 | 3774.39ms | 65103 | 2560 | 1.35779e+06 | 36470.6 | 0.0710612 | 2(Loss) | true |
| Jsonifier (two-stage) | 1594.31 | 0.912032 | 4389.97ms | 65103 | 320 | 4.03669e+07 | 38942.8 | 0.215165 | 3(Loss) | true |
| simdjson (ondemand) | 908.547 | 1.22694 | 6739.54ms | 65103 | 160 | 1.12481e+08 | 68336.7 | 1.7088 | 4(Loss) | true |

----
### Github Events Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Github%20Events%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Github%20Events%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2247.42 | 0.595949 | 3386.02ms | 65103 | 1280 | 3.46946e+07 | 27625.9 | 0.386777 | 1(Win) | true |
| Glaze | 2116.16 | 0.136941 | 3872.72ms | 65103 | 80 | 129140 | 29339.5 | 0.18104 | 2(Loss) | true |
| Jsonifier (two-stage) | 1845.67 | 0.387636 | 4062.15ms | 65103 | 2560 | 4.35294e+07 | 33639.4 | 2.44448 | 3(Loss) | true |
| simdjson (ondemand) | 1123.15 | 1.2461 | 6335.37ms | 65103 | 40 | 1.89798e+07 | 55279.2 | 0.874059 | 4(Loss) | true |

----
### Github Events Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Github%20Events%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Github%20Events%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 11648.1 | 0.721335 | 646.939ms | 78778 | 640 | 1.38532e+06 | 6449.84 | 2.06664 | 1(Win) | true |
| Glaze | 4018.35 | 0.104984 | 1969.8ms | 78778 | 1280 | 493145 | 18696.4 | 0.0728804 | 2(Loss) | true |

----
### Github Events Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Github%20Events%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Github%20Events%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 12777.4 | 0.784069 | 572.394ms | 78778 | 320 | 680118 | 5879.8 | 0.567905 | 1(Win) | true |
| Glaze | 4880.56 | 0.81397 | 1658.82ms | 78778 | 160 | 2.51194e+06 | 15393.4 | 0.566937 | 2(Loss) | true |

----
### Google Maps Response Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier STATISTICAL TIE | 1433.11 | 1.45351 | 694.919ms | 11812 | 80 | 1.04428e+06 | 7860.41 | 2.22134 | 1(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 1422.16 | 0.0647774 | 802.928ms | 11812 | 40 | 1053.07 | 7920.9 | 0.0176779 | 1(Tie) | true |
| Glaze | 1039.93 | 0.194235 | 1251.52ms | 11812 | 40 | 17707.4 | 10832.3 | 1.47379 | 3(Loss) | true |
| simdjson (ondemand) | 822.512 | 0.046816 | 1385.4ms | 11812 | 160 | 6577.65 | 13695.6 | 0.127615 | 4(Loss) | true |

----
### Google Maps Response Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1819.33 | 0.0827187 | 675.223ms | 11812 | 30 | 786.961 | 6191.73 | 0.157446 | 1(Win) | true |
| Jsonifier (two-stage) | 1475.74 | 0.0834887 | 792.628ms | 11812 | 40 | 1624.57 | 7633.3 | 0.145189 | 2(Loss) | true |
| Glaze | 913.853 | 0.217742 | 1251.7ms | 11812 | 4890 | 3.5228e+06 | 12326.7 | 2.28568 | 3(Loss) | true |
| simdjson (ondemand) | 866.159 | 0.105084 | 1392.01ms | 11812 | 30 | 5603.36 | 13005.5 | 0.0641167 | 4(Loss) | true |

----
### Google Maps Response Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 9709.22 | 0.0663908 | 119.989ms | 11812 | 640 | 379.729 | 1160.22 | 0.118506 | 1(Win) | true |
| Glaze | 2349.11 | 0.0602296 | 487.766ms | 11812 | 80 | 667.344 | 4795.35 | 0.075537 | 2(Loss) | true |

----
### Google Maps Response Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 10067.3 | 0.0544395 | 115.417ms | 11812 | 640 | 237.481 | 1118.95 | 0.0639142 | 1(Win) | true |
| Glaze | 2625.62 | 0.119029 | 437.143ms | 11812 | 30 | 782.368 | 4290.33 | 0.0660836 | 2(Loss) | true |

----
### Google Maps Response Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2701.63 | 0.0729909 | 900.108ms | 25388 | 4890 | 209243 | 8961.95 | 0.017396 | 1(Win) | true |
| Jsonifier (two-stage) | 2347.34 | 0.0344312 | 1040.13ms | 25388 | 80 | 1009.02 | 10314.6 | 0.0605569 | 2(Loss) | true |
| Glaze | 1756.24 | 0.0541288 | 1388.82ms | 25388 | 4890 | 272303 | 13786.2 | 0.154072 | 3(Loss) | true |
| simdjson (ondemand) | 1636.06 | 0.0631546 | 1500.49ms | 25388 | 80 | 6988.11 | 14798.9 | 0.0136008 | 4(Loss) | true |

----
### Google Maps Response Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2813.54 | 0.0601261 | 889.857ms | 25388 | 30 | 803.155 | 8605.5 | 0.0631778 | 1(Win) | true |
| Jsonifier (two-stage) | 2420.85 | 0.013998 | 1103.36ms | 25388 | 30 | 58.8 | 10001.4 | 0 | 2(Loss) | true |
| Glaze | 1840.77 | 0.0759191 | 1365.97ms | 25388 | 160 | 15954.3 | 13153.1 | 0.134767 | 3(Loss) | true |
| simdjson (ondemand) | 1712.05 | 0.0694475 | 1436.72ms | 25388 | 4890 | 471677 | 14142 | 0.109703 | 4(Loss) | true |

----
### Google Maps Response Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 14202.1 | 0.122011 | 218.464ms | 31235 | 80 | 523.92 | 2097.44 | 0.0839606 | 1(Win) | true |
| Glaze | 3880.16 | 0.0666091 | 780.149ms | 31235 | 40 | 1045.95 | 7677 | 0.0108538 | 2(Loss) | true |

----
### Google Maps Response Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 13572.9 | 0.275335 | 222.098ms | 31235 | 2560 | 93476 | 2194.67 | 0.256905 | 1(Win) | true |
| Glaze | 4391.68 | 0.0521418 | 690.85ms | 31235 | 80 | 1000.65 | 6782.82 | 0.0387157 | 2(Loss) | true |

----
### Instruments Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Instruments%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Instruments%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2201.17 | 0.616052 | 4654.24ms | 108313 | 320 | 2.67449e+07 | 46927.6 | 0.802719 | 1(Win) | true |
| Glaze | 1541.02 | 0.0585235 | 7029.18ms | 108313 | 2560 | 3.93957e+06 | 67030.7 | 0.121117 | 2(Loss) | true |
| Jsonifier (two-stage) | 1470.51 | 0.177985 | 7036.07ms | 108313 | 4890 | 7.64364e+07 | 70244.5 | 0.866485 | 3(Loss) | true |
| simdjson (ondemand) | 642.546 | 0.15467 | 8232.45ms | 108313 | 1280 | 7.91363e+07 | 160759 | 0.0708197 | 4(Loss) | true |

----
### Instruments Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Instruments%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Instruments%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2527.87 | 0.67354 | 4057.64ms | 108313 | 320 | 2.42398e+07 | 40862.6 | 0.206551 | 1(Win) | true |
| Glaze | 1676.53 | 0.282602 | 7507.48ms | 108313 | 160 | 4.85075e+06 | 61612.4 | 0.261027 | 2(Loss) | true |
| Jsonifier (two-stage) | 1604.95 | 0.822203 | 6362.03ms | 108313 | 320 | 8.96075e+07 | 64360.3 | 0.0349814 | 3(Loss) | true |
| simdjson (ondemand) | 715.163 | 0.0420491 | 7877.87ms | 108313 | 2560 | 9.44288e+06 | 144436 | 1.11327 | 4(Loss) | true |

----
### Instruments Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Instruments%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Instruments%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 14071.6 | 0.118319 | 743.767ms | 108313 | 40 | 3017.5 | 7340.7 | 0.0249812 | 1(Win) | true |
| Glaze | 2348.93 | 0.0684104 | 4534.25ms | 108313 | 2560 | 2.31689e+06 | 43975.5 | 0.177081 | 2(Loss) | true |

----
### Instruments Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Instruments%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Instruments%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 14461.2 | 0.155444 | 717.975ms | 108313 | 1280 | 157801 | 7142.93 | 0.0582951 | 1(Win) | true |
| Glaze | 2553.8 | 0.0641953 | 4068.02ms | 108313 | 2560 | 1.72597e+06 | 40447.7 | 0.0309602 | 2(Loss) | true |

----
### Instruments Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Instruments%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Instruments%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2961.97 | 0.129488 | 6084.14ms | 183677 | 640 | 3.75306e+06 | 59139.1 | 0.0329866 | 1(Win) | true |
| Jsonifier (two-stage) | 2510.17 | 0.226664 | 7167.24ms | 183677 | 160 | 4.00304e+06 | 69783.3 | 0.123748 | 2(Loss) | true |
| Glaze | 1951.9 | 0.0392281 | 9113.69ms | 183677 | 4890 | 6.06033e+06 | 89742.3 | 0.0238298 | 3(Loss) | true |
| simdjson (ondemand) | 1130.53 | 0.0740505 | 7976.1ms | 183677 | 640 | 8.42522e+06 | 154943 | 0.0190346 | 4(Loss) | true |

----
### Instruments Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Instruments%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Instruments%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 3284.59 | 0.0486156 | 5589.01ms | 183677 | 4890 | 3.28706e+06 | 53330.3 | 0.012966 | 1(Win) | true |
| Jsonifier (two-stage) | 2770.21 | 0.270274 | 7017.74ms | 183677 | 80 | 2.3366e+06 | 63232.9 | 0.147748 | 2(Loss) | true |
| Glaze | 2079.77 | 0.0602901 | 8961.72ms | 183677 | 2560 | 6.60101e+06 | 84224.6 | 0.424563 | 3(Loss) | true |
| simdjson (ondemand) | 1173.33 | 0.044705 | 7830.99ms | 183677 | 2560 | 1.14031e+07 | 149292 | 0.110757 | 4(Loss) | true |

----
### Instruments Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Instruments%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Instruments%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 16452.3 | 0.102106 | 1311.88ms | 213963 | 4890 | 784221 | 12402.6 | 0.0486316 | 1(Win) | true |
| Glaze | 3238.6 | 0.0592665 | 6477.39ms | 213963 | 4890 | 6.81851e+06 | 63005.8 | 0.167762 | 2(Loss) | true |

----
### Instruments Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Instruments%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Instruments%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 16819.2 | 0.0918283 | 1269.11ms | 213963 | 30 | 3723.41 | 12132 | 0.127098 | 1(Win) | true |
| Glaze | 3678.53 | 0.150595 | 5638.73ms | 213963 | 320 | 2.23306e+06 | 55470.8 | 0.285549 | 2(Loss) | true |

----
### Marine IK Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 656.402 | 0.0951345 | 8429.09ms | 1834197 | 160 | 1.02837e+09 | 2.66487e+06 | 0.114488 | 1(Win) | true |
| Jsonifier (two-stage) | 615.844 | 0.152117 | 8894.85ms | 1834197 | 160 | 2.98694e+09 | 2.84037e+06 | 0.0806382 | 2(Loss) | true |
| Glaze | 487.543 | 0.100658 | 5485.45ms | 1834197 | 40 | 5.21704e+08 | 3.58784e+06 | 0.244036 | 3(Loss) | true |
| simdjson (ondemand) | 427.642 | 0.0791601 | 6295.68ms | 1834197 | 30 | 3.14532e+08 | 4.0904e+06 | 0.0494133 | 4(Loss) | true |

----
### Marine IK Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 748.688 | 0.0889756 | 8451.43ms | 1834197 | 40 | 1.72859e+08 | 2.33639e+06 | 0.272492 | 1(Win) | true |
| Jsonifier (two-stage) | 696.285 | 0.0681167 | 8896.78ms | 1834197 | 80 | 2.34269e+08 | 2.51223e+06 | 0.0353392 | 2(Loss) | true |
| Glaze | 538.743 | 0.149574 | 5470.12ms | 1834197 | 40 | 9.43414e+08 | 3.24687e+06 | 0.0524619 | 3(Loss) | true |
| simdjson (ondemand) | 464.387 | 0.216641 | 6195.71ms | 1834197 | 80 | 5.32728e+09 | 3.76675e+06 | 0.459347 | 4(Loss) | true |

----
### Marine IK Reverse Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1759.07 | 0.119269 | 6591.15ms | 1922245 | 80 | 1.23594e+08 | 1.04214e+06 | 0.142836 | 1(Win) | true |
| Glaze | 927.1 | 0.0945699 | 6291.19ms | 1833577 | 30 | 9.54492e+07 | 1.88613e+06 | 0.0931426 | 2(Loss) | true |

----
### Marine IK Reverse Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1761.14 | 0.102557 | 6918.24ms | 1922245 | 80 | 9.11695e+07 | 1.04092e+06 | 0.264091 | 1(Win) | true |
| Glaze | 821.202 | 0.412873 | 5997.99ms | 1833577 | 160 | 1.23666e+10 | 2.12936e+06 | 0.742719 | 2(Loss) | true |

----
### Marine IK Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1972.06 | 0.13489 | 5449.4ms | 7351818 | 30 | 6.89968e+08 | 3.55529e+06 | 0.0500946 | 1(Win) | true |
| Jsonifier (two-stage) DID NOT CONVERGE | 1941.58 | 0.599296 | 5553.33ms | 7351818 | 30 | 1.40502e+10 | 3.6111e+06 | 5.64555 | -(Loss) | false |
| Glaze | 1525.26 | 0.738129 | 6948.33ms | 7351818 | 30 | 3.45371e+10 | 4.59674e+06 | 1.11665 | 3(Loss) | true |
| simdjson (ondemand) | 1348.54 | 0.41053 | 7759.28ms | 7351818 | 80 | 3.64453e+10 | 5.19913e+06 | 2.17042 | 4(Loss) | true |

----
### Marine IK Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier STATISTICAL TIE | 2174.94 | 0.0771318 | 5389.24ms | 7351818 | 40 | 2.47299e+08 | 3.22364e+06 | 0.0128665 | 1(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 2155.93 | 0.700744 | 5485.08ms | 7351818 | 30 | 1.55797e+10 | 3.25207e+06 | 3.6218 | 1(Tie) | true |
| Glaze | 1660.47 | 0.0471732 | 6974.48ms | 7351818 | 80 | 3.17402e+08 | 4.22245e+06 | 0.0565866 | 3(Loss) | true |
| simdjson (ondemand) | 1523.59 | 0.284742 | 7461.86ms | 7351818 | 40 | 6.86775e+09 | 4.60179e+06 | 0.0363571 | 4(Loss) | true |

----
### Marine IK Reverse Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 6838.96 | 0.0478865 | 8861.83ms | 10018896 | 320 | 1.43231e+08 | 1.39711e+06 | 0.0236703 | 1(Win) | true |
| Glaze | 3197.83 | 0.147102 | 9343.37ms | 9930228 | 160 | 3.03643e+09 | 2.96144e+06 | 0.0979004 | 2(Loss) | true |

----
### Marine IK Reverse Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 6842.81 | 0.0695184 | 8969.76ms | 10018896 | 160 | 1.50762e+08 | 1.39632e+06 | 0.0376907 | 1(Win) | true |
| Glaze | 3303.16 | 0.27596 | 8777.83ms | 9930228 | 40 | 2.50385e+09 | 2.86701e+06 | 0.0010362 | 2(Loss) | true |

----
### Marine IK Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 686.778 | 0.104513 | 8107.09ms | 1834197 | 30 | 2.12581e+08 | 2.54701e+06 | 0.0361353 | 1(Win) | true |
| Jsonifier (two-stage) | 631.634 | 0.0978328 | 8818.2ms | 1834197 | 30 | 2.20217e+08 | 2.76937e+06 | 0.0598418 | 2(Loss) | true |
| Glaze | 488.323 | 0.1063 | 5520.85ms | 1834197 | 80 | 1.15993e+09 | 3.58211e+06 | 0.164394 | 3(Loss) | true |
| simdjson (ondemand) | 427.438 | 0.0820423 | 6304.12ms | 1834197 | 30 | 3.38176e+08 | 4.09235e+06 | 4.2226 | 4(Loss) | true |

----
### Marine IK Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Marine%20IK%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Marine%20IK%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 788.951 | 0.124281 | 7999.83ms | 1834197 | 40 | 3.03712e+08 | 2.21716e+06 | 0.15802 | 1(Win) | true |
| Jsonifier (two-stage) | 716.038 | 0.0932425 | 8701.49ms | 1834197 | 80 | 4.15085e+08 | 2.44292e+06 | 0.195907 | 2(Loss) | true |
| Glaze | 539.619 | 0.0534614 | 5422.66ms | 1834197 | 80 | 2.40264e+08 | 3.24159e+06 | 0.103609 | 3(Loss) | true |
| simdjson (ondemand) | 443.538 | 0.587999 | 6230.2ms | 1834197 | 80 | 4.30204e+10 | 3.94381e+06 | 4.72399 | 4(Loss) | true |

----
### Marine IK Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Marine%20IK%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Marine%20IK%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1759.16 | 0.110631 | 6722.43ms | 1922245 | 80 | 1.06329e+08 | 1.04209e+06 | 0.0940698 | 1(Win) | true |
| Glaze | 903.853 | 0.111504 | 6165.58ms | 1833577 | 30 | 1.39606e+08 | 1.93465e+06 | 0.184331 | 2(Loss) | true |

----
### Marine IK Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Marine%20IK%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Marine%20IK%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1744.37 | 0.239154 | 7048.21ms | 1922245 | 80 | 5.05343e+08 | 1.05092e+06 | 0.677924 | 1(Win) | true |
| Glaze | 924.586 | 0.0601248 | 5944.81ms | 1833577 | 160 | 2.06886e+08 | 1.89126e+06 | 0.146784 | 2(Loss) | true |

----
### Marine IK Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier (two-stage) | 2098.38 | 0.0581291 | 5045.01ms | 7351818 | 80 | 3.01786e+08 | 3.34127e+06 | 0.0936316 | 1(Win) | true |
| Jsonifier | 2036.64 | 0.352654 | 5168.32ms | 7351818 | 80 | 1.17909e+10 | 3.44255e+06 | 0.464771 | 2(Loss) | true |
| Glaze | 1545.26 | 0.073801 | 6881.26ms | 7351818 | 30 | 3.36382e+08 | 4.53726e+06 | 0.108976 | 3(Loss) | true |
| simdjson (ondemand) | 1503.5 | 0.0984167 | 7104.36ms | 7351818 | 30 | 6.31894e+08 | 4.66329e+06 | 0.124338 | 4(Loss) | true |

----
### Marine IK Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Marine%20IK%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Marine%20IK%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier (two-stage) | 2319.39 | 0.257284 | 5216.83ms | 7351818 | 80 | 4.83905e+09 | 3.02289e+06 | 0.0915402 | 1(Win) | true |
| Jsonifier | 2260.3 | 0.147983 | 5273.29ms | 7351818 | 80 | 1.68565e+09 | 3.1019e+06 | 0.192461 | 2(Loss) | true |
| Glaze | 1666.84 | 0.0751802 | 6955.79ms | 7351818 | 30 | 3.00006e+08 | 4.20631e+06 | 0.421065 | 3(Loss) | true |
| simdjson (ondemand) | 1600.61 | 0.371873 | 7166.62ms | 7351818 | 40 | 1.06137e+10 | 4.38034e+06 | 0.0479894 | 4(Loss) | true |

----
### Marine IK Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Marine%20IK%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Marine%20IK%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 6969.48 | 0.0846009 | 8710.53ms | 10018896 | 160 | 2.15233e+08 | 1.37094e+06 | 0.630244 | 1(Win) | true |
| Glaze | 3004.17 | 0.0457337 | 9882.52ms | 9930228 | 160 | 3.32553e+08 | 3.15235e+06 | 0.0137722 | 2(Loss) | true |

----
### Marine IK Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Marine%20IK%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Marine%20IK%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 7011.04 | 0.0993464 | 8699.48ms | 10018896 | 40 | 7.33229e+07 | 1.36282e+06 | 0.051369 | 1(Win) | true |
| Glaze | 3458.66 | 0.0998214 | 8581.28ms | 9930228 | 30 | 2.24115e+08 | 2.73811e+06 | 0.347502 | 2(Loss) | true |

----
### Random Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Random%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Random%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1321.25 | 0.108766 | 8681.38ms | 461466 | 160 | 2.1e+07 | 333085 | 0.00148425 | 1(Win) | true |
| Jsonifier (two-stage) | 1053.53 | 0.144515 | 5416.37ms | 461466 | 160 | 5.83088e+07 | 417727 | 0.000825904 | 2(Loss) | true |
| Glaze | 859.695 | 0.0780685 | 6562.07ms | 461466 | 320 | 5.11085e+07 | 511912 | 0.167868 | 3(Loss) | true |
| simdjson (ondemand) | 654.337 | 0.0620724 | 8794.92ms | 461466 | 320 | 5.5773e+07 | 672571 | 0.00329647 | 4(Loss) | true |

----
### Random Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Random%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Random%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1799.56 | 0.0610354 | 8209.42ms | 461466 | 640 | 1.42591e+07 | 244554 | 0.00663561 | 1(Win) | true |
| Jsonifier (two-stage) | 1330.35 | 0.210022 | 5230.3ms | 461466 | 40 | 1.93081e+07 | 330807 | 0.00182889 | 2(Loss) | true |
| Glaze | 1038.41 | 0.12154 | 6387.86ms | 461466 | 160 | 4.24519e+07 | 423809 | 0.00204834 | 3(Loss) | true |
| simdjson (ondemand) | 749.146 | 0.0926956 | 8953.88ms | 461466 | 640 | 1.89778e+08 | 587453 | 0.904809 | 4(Loss) | true |

----
### Random Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Random%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Random%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 11198.9 | 0.0414376 | 4050.61ms | 461466 | 30 | 7954.91 | 39297.3 | 0.00712466 | 1(Win) | true |
| Glaze | 2739.21 | 0.181418 | 8293.26ms | 461466 | 40 | 3.39822e+06 | 160663 | 0.330829 | 2(Loss) | true |

----
### Random Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Random%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Random%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 11181.6 | 0.0529753 | 4057.01ms | 461466 | 40 | 17389.2 | 39358.3 | 0.102605 | 1(Win) | true |
| Glaze | 2968.89 | 0.31117 | 7711.9ms | 461466 | 30 | 6.38277e+06 | 148233 | 0.0563393 | 2(Loss) | true |

----
### Random Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Random%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Random%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1710.27 | 0.0723721 | 5435.96ms | 728486 | 320 | 2.76571e+07 | 406216 | 0.0713297 | 1(Win) | true |
| Jsonifier (two-stage) | 1450.46 | 0.18982 | 6143.26ms | 728486 | 30 | 2.4799e+07 | 478978 | 0.0115816 | 2(Loss) | true |
| Glaze | 1205.6 | 0.0479534 | 7484.01ms | 728486 | 640 | 4.88713e+07 | 576259 | 0.138645 | 3(Loss) | true |
| simdjson (ondemand) | 987.893 | 0.142641 | 9053.55ms | 728486 | 30 | 3.01881e+07 | 703253 | 0.0596443 | 4(Loss) | true |

----
### Random Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Random%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Random%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2102.51 | 0.866582 | 5128.57ms | 728486 | 80 | 6.55955e+08 | 330432 | 3.91179 | 1(Win) | true |
| Jsonifier (two-stage) | 1784.92 | 0.100957 | 5956.42ms | 728486 | 160 | 2.47057e+07 | 389226 | 0.0346385 | 2(Loss) | true |
| Glaze | 1420.72 | 0.216294 | 7227.03ms | 728486 | 30 | 3.3561e+07 | 489003 | 0.02529 | 3(Loss) | true |
| simdjson (ondemand) | 1128.24 | 0.101607 | 8853.98ms | 728486 | 80 | 3.13169e+07 | 615772 | 0.305863 | 4(Loss) | true |

----
### Random Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Random%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Random%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 11790.3 | 0.0683271 | 6937.56ms | 837491 | 1280 | 2.74225e+06 | 67741.7 | 0.0226591 | 1(Win) | true |
| Glaze | 3251.14 | 0.0965359 | 6304.92ms | 837491 | 1280 | 7.19907e+07 | 245666 | 0.0126426 | 2(Loss) | true |

----
### Random Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Random%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Random%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 12860.4 | 0.564869 | 5955.83ms | 837491 | 320 | 3.93821e+07 | 62104.9 | 0.21555 | 1(Win) | true |
| Glaze | 3627.77 | 0.0666757 | 5682.81ms | 837491 | 1280 | 2.75819e+07 | 220161 | 0.0981935 | 2(Loss) | true |

----
### Twitter Partial Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Twitter%20Partial%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Twitter%20Partial%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier (two-stage) STATISTICAL TIE | 5348.41 | 0.0381204 | 8396.7ms | 466906 | 4890 | 4.9253e+06 | 83254 | 0.0186383 | 1(Tie) | true |
| Jsonifier STATISTICAL TIE | 5342.92 | 0.0375215 | 8439.4ms | 466906 | 4890 | 4.78157e+06 | 83339.5 | 0.0777714 | 1(Tie) | true |
| simdjson (ondemand) | 4106.17 | 0.0683599 | 5635.68ms | 466906 | 1280 | 7.03392e+06 | 108441 | 0.0639331 | 3(Loss) | true |
| Glaze | 2296.92 | 0.0616188 | 10171.6ms | 466906 | 2560 | 3.65289e+07 | 193858 | 0.116148 | 4(Loss) | true |

----
### Twitter Partial Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Twitter%20Partial%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Twitter%20Partial%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier (two-stage) | 5482.39 | 0.0112243 | 8422.54ms | 466906 | 30 | 2493.21 | 81219.4 | 0.0563401 | 1(Win) | true |
| Jsonifier | 5384.76 | 0.102565 | 8476.01ms | 466906 | 2560 | 1.84149e+07 | 82692 | 0.0620651 | 2(Loss) | true |
| simdjson (ondemand) | 4179.41 | 0.168382 | 5604.7ms | 466906 | 320 | 1.02984e+07 | 106540 | 0.262093 | 3(Loss) | true |
| Glaze | 2322.65 | 0.145163 | 10020.2ms | 466906 | 320 | 2.4783e+07 | 191711 | 0.0713041 | 4(Loss) | true |

----
### Twitter Partial Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Twitter%20Partial%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Twitter%20Partial%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier STATISTICAL TIE | 5660.3 | 0.238777 | 5536.11ms | 631514 | 160 | 1.03275e+07 | 106401 | 0.160251 | 1(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 5648.82 | 0.244103 | 5488.33ms | 631514 | 80 | 5.41858e+06 | 106617 | 0.0722629 | 1(Tie) | true |
| simdjson (ondemand) | 4863.68 | 0.057784 | 6396.69ms | 631514 | 1280 | 6.55331e+06 | 123828 | 0.109711 | 3(Loss) | true |
| Glaze | 2751.26 | 0.0511246 | 5715.84ms | 631514 | 1280 | 1.60315e+07 | 218903 | 0.197753 | 4(Loss) | true |

----
### Twitter Partial Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Twitter%20Partial%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Twitter%20Partial%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier STATISTICAL TIE | 5794.55 | 0.202603 | 5475.87ms | 631514 | 40 | 1.7737e+06 | 103935 | 0.0793933 | 1(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 5791.41 | 0.317244 | 5464.74ms | 631514 | 40 | 4.35354e+06 | 103992 | 0.0252809 | 1(Tie) | true |
| simdjson (ondemand) | 4942.2 | 0.121803 | 6408.98ms | 631514 | 320 | 7.05006e+06 | 121860 | 0.0763494 | 3(Loss) | true |
| Glaze | 2785.39 | 0.232383 | 5588.82ms | 631514 | 80 | 2.01973e+07 | 216220 | 0.000254371 | 4(Loss) | true |

----
### Twitter Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Twitter%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Twitter%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2341.61 | 0.175218 | 9906.36ms | 466906 | 80 | 8.8813e+06 | 190158 | 0.0847514 | 1(Win) | true |
| Jsonifier (two-stage) | 1908.37 | 0.181121 | 6117.61ms | 466906 | 80 | 1.42878e+07 | 233328 | 0.149783 | 2(Loss) | true |
| Glaze | 1766.04 | 0.259292 | 6513.04ms | 466906 | 40 | 1.70961e+07 | 252132 | 0.124238 | 3(Loss) | true |
| simdjson (ondemand) | 853.793 | 0.187237 | 6740.36ms | 466906 | 40 | 3.81414e+07 | 521527 | 0.320558 | 4(Loss) | true |

----
### Twitter Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Twitter%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Twitter%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 3008.75 | 0.157344 | 9076.98ms | 466906 | 160 | 8.67572e+06 | 147994 | 0.0438761 | 1(Win) | true |
| Jsonifier (two-stage) | 2320.46 | 0.246153 | 5632.64ms | 466906 | 40 | 8.92448e+06 | 191892 | 0.701481 | 2(Loss) | true |
| Glaze | 2130.84 | 0.085909 | 6078.41ms | 466906 | 640 | 2.06259e+07 | 208967 | 0.218384 | 3(Loss) | true |
| simdjson (ondemand) | 919.424 | 0.200744 | 6472.94ms | 466906 | 40 | 3.7807e+07 | 484299 | 0.0609103 | 4(Loss) | true |

----
### Twitter Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Twitter%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Twitter%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 15821.9 | 0.12365 | 2876.54ms | 475954 | 1280 | 1.61068e+06 | 28688.4 | 0.0109349 | 1(Win) | true |
| Glaze | 4524.73 | 0.0787108 | 5238.69ms | 475954 | 1280 | 7.9804e+06 | 100317 | 0.108305 | 2(Loss) | true |

----
### Twitter Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Twitter%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Twitter%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 15977.9 | 0.101058 | 2853.91ms | 475954 | 40 | 32968.1 | 28408.4 | 0.0888144 | 1(Win) | true |
| Glaze | 5041.88 | 0.0962688 | 9119.05ms | 475954 | 1280 | 9.61448e+06 | 90026.9 | 0.0683061 | 2(Loss) | true |

----
### Twitter Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Twitter%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Twitter%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2587.64 | 0.439977 | 5989.74ms | 631514 | 30 | 3.14586e+07 | 232744 | 0.0751619 | 1(Win) | true |
| Jsonifier (two-stage) | 2274.44 | 0.171268 | 6807.54ms | 631514 | 80 | 1.64536e+07 | 264795 | 0.286733 | 2(Loss) | true |
| Glaze | 1963.95 | 0.116824 | 7886.7ms | 631514 | 160 | 2.05349e+07 | 306656 | 0.0473188 | 3(Loss) | true |
| simdjson (ondemand) | 1115.51 | 0.178684 | 6906.25ms | 631514 | 320 | 2.97812e+08 | 539897 | 0.210282 | 4(Loss) | true |

----
### Twitter Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Twitter%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Twitter%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 3172.58 | 0.152314 | 5676.54ms | 631514 | 80 | 6.68819e+06 | 189832 | 0.0120882 | 1(Win) | true |
| Jsonifier (two-stage) | 2756.08 | 0.111576 | 6324.95ms | 631514 | 160 | 9.51144e+06 | 218520 | 0.033967 | 2(Loss) | true |
| Glaze | 2295.32 | 0.103687 | 7592.88ms | 631514 | 320 | 2.36854e+07 | 262385 | 0.0772895 | 3(Loss) | true |
| simdjson (ondemand) | 1204.24 | 0.218563 | 6751.16ms | 631514 | 40 | 4.77917e+07 | 500115 | 0.254064 | 4(Loss) | true |

----
### Twitter Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Twitter%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Twitter%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 16024 | 0.0526874 | 4398.73ms | 716365 | 30 | 15137.8 | 42634.8 | 0.0260283 | 1(Win) | true |
| Glaze | 4155.2 | 0.099245 | 8518.8ms | 716365 | 640 | 1.70405e+07 | 164415 | 0.0283728 | 2(Loss) | true |

----
### Twitter Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Twitter%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Twitter%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 16044.2 | 0.0522257 | 4284.37ms | 716365 | 4890 | 2.4183e+06 | 42581.1 | 0.000929371 | 1(Win) | true |
| Glaze | 4801.38 | 0.0981843 | 7325.84ms | 716365 | 320 | 6.24555e+06 | 142288 | 0.0218282 | 2(Loss) | true |

----
### Apache Builds Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1595.55 | 0.104511 | 166.81ms | 2632 | 160 | 432.506 | 1573.17 | 0.279305 | 1(Win) | true |
| Jsonifier (two-stage) | 1438.41 | 0.115413 | 179.601ms | 2632 | 2560 | 10383.9 | 1745.03 | 0.148723 | 2(Loss) | true |
| Glaze | 1193.95 | 0.117301 | 212.111ms | 2632 | 2560 | 15568.5 | 2102.32 | 0.0224133 | 3(Loss) | true |
| simdjson (ondemand) | 963.506 | 0.108293 | 265.237ms | 2632 | 2560 | 20375.3 | 2605.14 | 0.00520278 | 4(Loss) | true |

----
### Apache Builds Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2211.48 | 0.0646342 | 141.166ms | 2632 | 640 | 344.436 | 1135.02 | 0.0229845 | 1(Win) | true |
| Jsonifier (two-stage) | 1824.78 | 0.0890601 | 183.89ms | 2632 | 160 | 240.124 | 1375.54 | 0.152445 | 2(Loss) | true |
| Glaze | 1622.26 | 0.496897 | 196.744ms | 2632 | 30 | 1773.31 | 1547.27 | 1.00091 | 3(Loss) | true |
| simdjson (ondemand) | 1265.3 | 0.121549 | 224.136ms | 2632 | 4890 | 28431.3 | 1983.78 | 0.0522556 | 4(Loss) | true |

----
### Apache Builds Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 8381.13 | 0.217059 | 33.1505ms | 2632 | 640 | 270.46 | 299.491 | 0.188172 | 1(Win) | true |
| Glaze | 3122.66 | 0.0480886 | 83.7084ms | 2632 | 2560 | 382.514 | 803.826 | 0.0218729 | 2(Loss) | true |

----
### Apache Builds Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 9039.46 | 0.497964 | 32.1407ms | 2632 | 4890 | 9349.58 | 277.679 | 0.134427 | 1(Win) | true |
| Glaze | 3968.01 | 0.0558244 | 66.8312ms | 2632 | 2560 | 319.239 | 632.577 | 0.0711882 | 2(Loss) | true |

----
### Apache Builds Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1718.32 | 0.109759 | 189.432ms | 3370 | 4890 | 20608.5 | 1870.37 | 0.28634 | 1(Win) | true |
| Jsonifier (two-stage) | 1656.44 | 0.0466849 | 197.884ms | 3370 | 640 | 525.099 | 1940.23 | 0.0606035 | 2(Loss) | true |
| Glaze | 1395.66 | 0.192612 | 235.133ms | 3370 | 30 | 590.185 | 2302.77 | 0.425207 | 3(Loss) | true |
| simdjson (ondemand) | 1202.88 | 0.0934979 | 271.231ms | 3370 | 4890 | 30516.2 | 2671.83 | 0.0840766 | 4(Loss) | true |

----
### Apache Builds Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2181.63 | 0.10752 | 174.172ms | 3370 | 160 | 401.416 | 1473.16 | 0.0538519 | 1(Win) | true |
| Jsonifier (two-stage) | 2043.76 | 0.0728848 | 184.305ms | 3370 | 320 | 420.362 | 1572.53 | 0.00894337 | 2(Loss) | true |
| Glaze | 1909.28 | 0.192292 | 192.212ms | 3370 | 2560 | 26821.4 | 1683.29 | 0.148157 | 3(Loss) | true |
| simdjson (ondemand) | 1564.92 | 0.161689 | 230.77ms | 3370 | 2560 | 28227.5 | 2053.7 | 0.0235911 | 4(Loss) | true |

----
### Apache Builds Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 9709.65 | 0.238356 | 38.8684ms | 3643 | 640 | 465.523 | 357.812 | 0.0699178 | 1(Win) | true |
| Glaze | 3314.51 | 0.0588901 | 109.712ms | 3682 | 1280 | 498.224 | 1059.41 | 0.0643459 | 2(Loss) | true |

----
### Apache Builds Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 11052.9 | 0.133002 | 34.3718ms | 3643 | 2560 | 447.422 | 314.327 | 0.115085 | 1(Win) | true |
| Glaze | 3861.8 | 0.0866945 | 93.8343ms | 3682 | 2560 | 1590.78 | 909.272 | 0.0073027 | 2(Loss) | true |

----
### Canada Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Canada%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Canada%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 697.774 | 0.0975906 | 641.921ms | 4630 | 40 | 1525.49 | 6328 | 0.00316066 | 1(Win) | true |
| Jsonifier (two-stage) | 634.754 | 0.0638764 | 703.835ms | 4630 | 80 | 1579.51 | 6956.26 | 0.0152763 | 2(Loss) | true |
| Glaze | 491.145 | 0.0530929 | 907.027ms | 4630 | 30 | 683.495 | 8990.23 | 0.0615862 | 3(Loss) | true |
| simdjson (ondemand) | 452.857 | 0.0802337 | 979.704ms | 4630 | 2560 | 156673 | 9750.34 | 0.0265406 | 4(Loss) | true |

----
### Canada Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Canada%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Canada%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 846.277 | 0.0325298 | 677.433ms | 4630 | 320 | 921.831 | 5217.57 | 0.051775 | 1(Win) | true |
| Jsonifier (two-stage) | 752.844 | 0.0396133 | 733.396ms | 4630 | 160 | 863.68 | 5865.11 | 0.0182189 | 2(Loss) | true |
| Glaze | 559.028 | 0.0504555 | 902.046ms | 4630 | 80 | 1270.58 | 7898.55 | 0.0186708 | 3(Loss) | true |
| simdjson (ondemand) | 511.035 | 0.0543088 | 1044.32ms | 4630 | 30 | 660.575 | 8640.33 | 0.0973131 | 4(Loss) | true |

----
### Canada Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Canada%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Canada%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2112.08 | 0.105099 | 214.327ms | 4630 | 80 | 386.218 | 2090.6 | 0.00358736 | 1(Win) | true |
| Glaze | 1650.63 | 0.0994012 | 275.515ms | 4630 | 40 | 282.818 | 2675.05 | 0.104156 | 2(Loss) | true |

----
### Canada Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Canada%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Canada%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2196.75 | 0.0536459 | 205.675ms | 4630 | 320 | 372.069 | 2010.02 | 0.0326383 | 1(Win) | true |
| Glaze | 1892.47 | 0.0280661 | 237.467ms | 4630 | 320 | 137.22 | 2333.2 | 0.0182186 | 2(Loss) | true |

----
### Canada Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Canada%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Canada%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1486.61 | 0.0851005 | 753.61ms | 11579 | 40 | 1598.36 | 7428.05 | 0.00291696 | 1(Win) | true |
| Jsonifier (two-stage) | 1393.2 | 0.0396373 | 798.203ms | 11579 | 80 | 789.606 | 7926.04 | 0.0143494 | 2(Loss) | true |
| Glaze | 1060.22 | 0.0249401 | 1054.01ms | 11579 | 160 | 1079.61 | 10415.4 | 0.00774156 | 3(Loss) | true |
| simdjson (ondemand) | 1058.3 | 0.0701963 | 1048ms | 11579 | 4890 | 262341 | 10434.3 | 0.11345 | 4(Loss) | true |

----
### Canada Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Canada%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Canada%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1741.99 | 0.0286729 | 800.761ms | 11579 | 320 | 1057.17 | 6339.07 | 0.0118793 | 1(Win) | true |
| Jsonifier (two-stage) | 1615.99 | 0.0341933 | 840.138ms | 11579 | 160 | 873.51 | 6833.34 | 0.130322 | 2(Loss) | true |
| simdjson (ondemand) | 1183.4 | 0.0543566 | 1044.78ms | 11579 | 80 | 2058.15 | 9331.27 | 0.0439576 | 3(Loss) | true |
| Glaze | 1176.97 | 0.0999055 | 1047.48ms | 11579 | 2560 | 224920 | 9382.21 | 0.00218587 | 4(Loss) | true |

----
### Canada Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Canada%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Canada%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 6181.46 | 0.120538 | 232.522ms | 14795 | 2560 | 19379.1 | 2282.57 | 0.0539705 | 1(Win) | true |
| Glaze | 3395.24 | 0.0706031 | 424.39ms | 14795 | 80 | 688.694 | 4155.7 | 0.0873057 | 2(Loss) | true |

----
### Canada Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Canada%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Canada%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 6425.8 | 0.15496 | 224.232ms | 14795 | 40 | 463.102 | 2195.78 | 0.00417451 | 1(Win) | true |
| Glaze | 3896.75 | 0.101147 | 368.092ms | 14795 | 30 | 402.395 | 3620.87 | 0 | 2(Loss) | true |

----
### CitmCatalog Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1253.98 | 0.0234417 | 250.432ms | 3223 | 1280 | 422.596 | 2451.14 | 0.0214551 | 1(Win) | true |
| Jsonifier (two-stage) | 1027.01 | 0.0867287 | 305.443ms | 3223 | 4890 | 32946.5 | 2992.87 | 0.0913504 | 2(Loss) | true |
| Glaze | 874.17 | 0.0897135 | 358.566ms | 3223 | 320 | 3184.16 | 3516.13 | 0.125956 | 3(Loss) | true |
| simdjson (ondemand) | 602.755 | 0.544327 | 495.44ms | 3223 | 640 | 493105 | 5099.41 | 0.228761 | 4(Loss) | true |

----
### CitmCatalog Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1924.46 | 0.113362 | 212.924ms | 3223 | 4890 | 16030.4 | 1597.17 | 0.101626 | 1(Win) | true |
| Jsonifier (two-stage) | 1438.05 | 0.114781 | 269.464ms | 3223 | 2560 | 15408.2 | 2137.4 | 0.112488 | 2(Loss) | true |
| Glaze | 1175.38 | 0.0992985 | 311.277ms | 3223 | 4890 | 32973 | 2615.06 | 0.0938322 | 3(Loss) | true |
| simdjson (ondemand) | 894.028 | 0.0840968 | 392.757ms | 3223 | 320 | 2675.02 | 3438.03 | 0.0170003 | 4(Loss) | true |

----
### CitmCatalog Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 7605.33 | 0.531361 | 47.8211ms | 3223 | 80 | 368.939 | 404.15 | 0.279139 | 1(Win) | true |
| Glaze | 1967.2 | 0.0546634 | 161.067ms | 3223 | 2560 | 1867.49 | 1562.47 | 0.189643 | 2(Loss) | true |

----
### CitmCatalog Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 9259.94 | 0.0886338 | 37.0788ms | 3223 | 1280 | 110.793 | 331.934 | 0.148027 | 1(Win) | true |
| Glaze | 2189.16 | 0.0829142 | 144.456ms | 3223 | 320 | 433.684 | 1404.05 | 0.0882156 | 2(Loss) | true |

----
### CitmCatalog Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1794.37 | 0.106395 | 316.386ms | 5839 | 40 | 436.071 | 3103.32 | 0.0147713 | 1(Win) | true |
| Jsonifier (two-stage) | 1666.27 | 0.061632 | 340.522ms | 5839 | 160 | 678.762 | 3341.89 | 0.0244936 | 2(Loss) | true |
| Glaze | 1276.21 | 0.197496 | 447.741ms | 5839 | 1280 | 95052 | 4363.32 | 0.0458514 | 3(Loss) | true |
| simdjson (ondemand) | 1202.79 | 0.140612 | 469.399ms | 5839 | 80 | 3390.27 | 4629.68 | 0.37399 | 4(Loss) | true |

----
### CitmCatalog Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2503.5 | 0.0559997 | 278.511ms | 5839 | 320 | 496.481 | 2224.29 | 0.229322 | 1(Win) | true |
| Jsonifier (two-stage) | 2236.47 | 0.137882 | 303.519ms | 5839 | 2560 | 30172.1 | 2489.86 | 0.0373372 | 2(Loss) | true |
| Glaze | 1622.23 | 0.0527867 | 394.02ms | 5839 | 640 | 2101.27 | 3432.63 | 0.236276 | 3(Loss) | true |
| simdjson (ondemand) | 1515.61 | 0.188006 | 414.797ms | 5839 | 1280 | 61074.1 | 3674.11 | 0.00176485 | 4(Loss) | true |

----
### CitmCatalog Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 11788.1 | 0.106157 | 59.8658ms | 6938 | 1280 | 454.454 | 561.293 | 0.0413216 | 1(Win) | true |
| Glaze | 2930.15 | 0.207036 | 233.98ms | 6960 | 30 | 659.857 | 2265.27 | 0 | 2(Loss) | true |

----
### CitmCatalog Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 13318.1 | 0.129268 | 52.8007ms | 6938 | 640 | 263.965 | 496.812 | 0.0113209 | 1(Win) | true |
| Glaze | 3212.35 | 0.111161 | 210.415ms | 6960 | 2560 | 13505.6 | 2066.27 | 0.073329 | 2(Loss) | true |

----
### Discord Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Discord%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Discord%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2176.35 | 0.0500717 | 217.187ms | 4857 | 640 | 726.848 | 2128.33 | 0.169212 | 1(Win) | true |
| Jsonifier (two-stage) | 1413.51 | 0.754459 | 317.164ms | 4857 | 320 | 195596 | 3276.94 | 0.108025 | 2(Loss) | true |
| Glaze | 1369.61 | 0.179725 | 341.353ms | 4857 | 1280 | 47290.1 | 3381.98 | 0.0630113 | 3(Loss) | true |
| simdjson (ondemand) | 644.022 | 0.050369 | 725.916ms | 4857 | 320 | 4199.63 | 7192.29 | 0.146557 | 4(Loss) | true |

----
### Discord Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Discord%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Discord%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2680.84 | 0.0724846 | 189.015ms | 4857 | 320 | 501.921 | 1727.81 | 0.0123003 | 1(Win) | true |
| Jsonifier (two-stage) | 1947.73 | 0.0948774 | 252.497ms | 4857 | 4890 | 24894.9 | 2378.14 | 0.0341015 | 2(Loss) | true |
| Glaze | 1860.58 | 0.440172 | 266.723ms | 4857 | 40 | 4803.38 | 2489.55 | 0.0274405 | 3(Loss) | true |
| simdjson (ondemand) | 726.013 | 0.101557 | 681.636ms | 4857 | 4890 | 205295 | 6380.05 | 0.48531 | 4(Loss) | true |

----
### Discord Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Discord%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Discord%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 11235.5 | 0.0889481 | 44.297ms | 4857 | 2560 | 344.245 | 412.266 | 0.122835 | 1(Win) | true |
| Glaze | 3085.3 | 0.11099 | 155.477ms | 4857 | 160 | 444.254 | 1501.31 | 0.0191536 | 2(Loss) | true |

----
### Discord Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Discord%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Discord%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 13088.2 | 0.166633 | 38.5007ms | 4857 | 1280 | 445.152 | 353.905 | 0.148786 | 1(Win) | true |
| Glaze | 3979.65 | 0.0669837 | 119.965ms | 4857 | 640 | 389.014 | 1163.92 | 0.0340865 | 2(Loss) | true |

----
### Discord Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Discord%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Discord%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2228.02 | 0.0873279 | 290.532ms | 6701 | 80 | 501.923 | 2868.28 | 0.0540687 | 1(Win) | true |
| Jsonifier (two-stage) | 2070.22 | 0.0966531 | 315.426ms | 6701 | 80 | 712.142 | 3086.9 | 0.0477597 | 2(Loss) | true |
| Glaze | 1605.27 | 0.153203 | 404.179ms | 6701 | 160 | 5951.64 | 3980.99 | 0.00565218 | 3(Loss) | true |
| simdjson (ondemand) | 873.338 | 0.300467 | 739.281ms | 6701 | 320 | 154688 | 7317.41 | 0.142521 | 4(Loss) | true |

----
### Discord Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Discord%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Discord%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2612.8 | 0.052558 | 261.464ms | 6701 | 320 | 528.804 | 2445.87 | 0.0196799 | 1(Win) | true |
| Jsonifier (two-stage) | 2390.06 | 0.0350269 | 284.282ms | 6701 | 320 | 280.681 | 2673.81 | 0.0251217 | 2(Loss) | true |
| Glaze | 2140.81 | 0.0948868 | 318.575ms | 6701 | 320 | 2567.36 | 2985.12 | 0.137852 | 3(Loss) | true |
| simdjson (ondemand) | 988.152 | 0.0854037 | 667.997ms | 6701 | 160 | 4880.96 | 6467.19 | 0.161749 | 4(Loss) | true |

----
### Discord Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Discord%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Discord%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 12404.8 | 0.149129 | 60.2624ms | 7376 | 640 | 457.688 | 567.064 | 0.0239779 | 1(Win) | true |
| Glaze | 3063.56 | 0.0540498 | 234.238ms | 7376 | 320 | 492.864 | 2296.12 | 0.000272199 | 2(Loss) | true |

----
### Discord Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Discord%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Discord%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 13873.6 | 0.121713 | 54.1628ms | 7376 | 640 | 243.733 | 507.028 | 0.0265095 | 1(Win) | true |
| Glaze | 3565.61 | 0.12304 | 200.906ms | 7376 | 2560 | 15083.7 | 1972.82 | 0.0921647 | 2(Loss) | true |

----
### Github Events Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1609.52 | 0.0941624 | 102.322ms | 1691 | 320 | 284.838 | 1001.95 | 0.0124772 | 1(Win) | true |
| Jsonifier (two-stage) | 1404.41 | 0.0548341 | 117.883ms | 1691 | 1280 | 507.468 | 1148.28 | 0.172718 | 2(Loss) | true |
| Glaze | 1288.58 | 0.235959 | 137.011ms | 1691 | 160 | 1395.26 | 1251.5 | 1.56115 | 3(Loss) | true |
| simdjson (ondemand) | 1010.2 | 0.195812 | 164.676ms | 1691 | 4890 | 47781.3 | 1596.38 | 0.0743497 | 4(Loss) | true |

----
### Github Events Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2154.29 | 0.171921 | 92.8855ms | 1691 | 4890 | 8099.34 | 748.584 | 0.178631 | 1(Win) | true |
| Jsonifier (two-stage) | 1873.23 | 0.271736 | 113.576ms | 1691 | 80 | 437.813 | 860.9 | 0.0581125 | 2(Loss) | true |
| Glaze | 1791.67 | 0.213919 | 106.988ms | 1691 | 2560 | 9491 | 900.092 | 0.0859592 | 3(Loss) | true |
| simdjson (ondemand) | 1269.85 | 0.129431 | 142.621ms | 1691 | 4890 | 13212 | 1269.96 | 0.00550329 | 4(Loss) | true |

----
### Github Events Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 11121.2 | 0.161523 | 20.0502ms | 1996 | 2560 | 195.671 | 171.163 | 0.179015 | 1(Win) | true |
| Glaze | 3664.89 | 0.224024 | 55.0666ms | 1996 | 320 | 433.25 | 519.397 | 0.0234592 | 2(Loss) | true |

----
### Github Events Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 13591.2 | 0.205692 | 16.9213ms | 1996 | 4890 | 405.837 | 140.057 | 0.0242549 | 1(Win) | true |
| Glaze | 4951.53 | 0.0664405 | 41.587ms | 1996 | 4890 | 319.02 | 384.434 | 0.172872 | 2(Loss) | true |

----
### Github Events Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1737.67 | 0.205425 | 125.512ms | 2158 | 80 | 473.55 | 1184.36 | 0.0896303 | 1(Win) | true |
| Jsonifier (two-stage) | 1653.75 | 0.0483489 | 128.232ms | 2158 | 1280 | 463.388 | 1244.46 | 0.0787874 | 2(Loss) | true |
| Glaze | 1575.58 | 0.122532 | 138.105ms | 2158 | 320 | 819.738 | 1306.21 | 0.042567 | 3(Loss) | true |
| simdjson (ondemand) | 1303.23 | 0.310057 | 163.602ms | 2158 | 40 | 958.969 | 1579.17 | 0.0901556 | 4(Loss) | true |

----
### Github Events Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2350.37 | 0.11844 | 106.458ms | 2158 | 4890 | 5259.42 | 875.62 | 0.241026 | 1(Win) | true |
| Jsonifier (two-stage) | 2139.05 | 0.0553139 | 115.705ms | 2158 | 640 | 181.263 | 962.123 | 0.0667024 | 2(Loss) | true |
| Glaze | 1959.1 | 0.0511622 | 121.984ms | 2158 | 2560 | 739.484 | 1050.5 | 0.00751189 | 3(Loss) | true |
| simdjson (ondemand) | 1571.35 | 0.138419 | 147.015ms | 2158 | 4890 | 16071.5 | 1309.72 | 0.152715 | 4(Loss) | true |

----
### Github Events Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 10713.4 | 0.113961 | 28.5918ms | 2866 | 4890 | 413.349 | 255.123 | 0.0211509 | 1(Win) | true |
| Glaze | 3247.44 | 0.191484 | 87.2633ms | 2866 | 4890 | 12701.2 | 841.658 | 0.147524 | 2(Loss) | true |

----
### Github Events Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 14748.9 | 0.221116 | 21.6305ms | 2866 | 2560 | 429.846 | 185.318 | 0.332985 | 1(Win) | true |
| Glaze | 4403.03 | 0.104061 | 65.3862ms | 2866 | 640 | 267.055 | 620.761 | 0.0314535 | 2(Loss) | true |

----
### Google Maps Response Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1749.53 | 0.180558 | 244.402ms | 4390 | 30 | 560.069 | 2393 | 0.0570784 | 1(Win) | true |
| Jsonifier (two-stage) | 1362.78 | 0.0547173 | 314.158ms | 4390 | 160 | 452.115 | 3072.13 | 0.143632 | 2(Loss) | true |
| Glaze | 1007.46 | 0.129365 | 424.29ms | 4390 | 80 | 2312.06 | 4155.64 | 0.513678 | 3(Loss) | true |
| simdjson (ondemand) | 814.591 | 0.134719 | 522.956ms | 4390 | 40 | 1917.64 | 5139.55 | 0.0139461 | 4(Loss) | true |

----
### Google Maps Response Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1906.03 | 0.188179 | 236.252ms | 4390 | 1280 | 21868.6 | 2196.51 | 0.0927811 | 1(Win) | true |
| Jsonifier (two-stage) | 1460.97 | 0.0729537 | 338.883ms | 4390 | 80 | 349.648 | 2865.65 | 0.111792 | 2(Loss) | true |
| Glaze | 1109.02 | 0.214913 | 393.25ms | 4390 | 30 | 1974.69 | 3775.07 | 0.11315 | 3(Loss) | true |
| simdjson (ondemand) | 896.064 | 0.093745 | 482.271ms | 4390 | 4890 | 93811.6 | 4672.25 | 0.184878 | 4(Loss) | true |

----
### Google Maps Response Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 8844.4 | 0.120833 | 50.4596ms | 4390 | 1280 | 418.77 | 473.365 | 0.248758 | 1(Win) | true |
| Glaze | 2176.3 | 0.390306 | 208.174ms | 4390 | 30 | 1691.31 | 1923.73 | 0.368696 | 2(Loss) | true |

----
### Google Maps Response Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 9630.38 | 0.094371 | 46.5622ms | 4390 | 2560 | 430.883 | 434.732 | 0.000449269 | 1(Win) | true |
| Glaze | 2617.14 | 0.0776606 | 165.132ms | 4390 | 320 | 493.886 | 1599.7 | 0.0341745 | 2(Loss) | true |

----
### Google Maps Response Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2616.26 | 0.0486815 | 346.505ms | 9378 | 160 | 443.104 | 3418.45 | 0.00438815 | 1(Win) | true |
| Jsonifier (two-stage) | 2356.46 | 0.0523238 | 385.322ms | 9378 | 80 | 315.492 | 3795.34 | 0.0682223 | 2(Loss) | true |
| Glaze | 1672.47 | 0.0703489 | 541.269ms | 9378 | 320 | 4528.65 | 5347.52 | 0.0808717 | 3(Loss) | true |
| simdjson (ondemand) | 1620.2 | 0.0759251 | 560.087ms | 9378 | 4890 | 85893.8 | 5520.02 | 0.0683436 | 4(Loss) | true |

----
### Google Maps Response Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2794.72 | 0.0383197 | 338.226ms | 9378 | 320 | 481.213 | 3200.16 | 0.0606048 | 1(Win) | true |
| Jsonifier (two-stage) | 2227.65 | 0.424233 | 428.858ms | 9378 | 1280 | 371317 | 4014.79 | 1.21296 | 2(Loss) | true |
| Glaze | 1833.39 | 0.173669 | 509.107ms | 9378 | 80 | 5741.78 | 4878.16 | 0.318519 | 3(Loss) | true |
| simdjson (ondemand) | 1786.3 | 0.144514 | 518.862ms | 9378 | 80 | 4188.16 | 5006.76 | 0.13525 | 4(Loss) | true |

----
### Google Maps Response Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 14220.4 | 0.0550819 | 80.8178ms | 11521 | 2560 | 463.675 | 772.641 | 0.0731532 | 1(Win) | true |
| Glaze | 3588.91 | 0.0872805 | 311.325ms | 11521 | 80 | 571.187 | 3061.45 | 0.275135 | 2(Loss) | true |

----
### Google Maps Response Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 15013.4 | 0.0616499 | 76.4974ms | 11521 | 2560 | 521.105 | 731.83 | 0.227312 | 1(Win) | true |
| Glaze | 4317.54 | 0.0911556 | 260.144ms | 11521 | 80 | 430.491 | 2544.8 | 0.123629 | 2(Loss) | true |

----
### Instruments Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Instruments%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Instruments%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2836.74 | 0.0545445 | 160.811ms | 4669 | 640 | 469.127 | 1569.66 | 0.0240955 | 1(Win) | true |
| Jsonifier (two-stage) | 1833.98 | 0.0494399 | 263.558ms | 4669 | 320 | 461.066 | 2427.89 | 0.190902 | 2(Loss) | true |
| Glaze | 1394.18 | 0.165501 | 351.298ms | 4669 | 40 | 1117.56 | 3193.78 | 0.371102 | 3(Loss) | true |
| simdjson (ondemand) | 627.462 | 0.0468734 | 718.526ms | 4669 | 160 | 1770.3 | 7096.38 | 0.0211331 | 4(Loss) | true |

----
### Instruments Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Instruments%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Instruments%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 3205.68 | 0.0605831 | 151.507ms | 4669 | 640 | 453.2 | 1389 | 0.052786 | 1(Win) | true |
| Jsonifier (two-stage) | 1989.8 | 0.053522 | 237.628ms | 4669 | 320 | 459.033 | 2237.77 | 0.0700127 | 2(Loss) | true |
| Glaze | 1658.75 | 0.174922 | 286.713ms | 4669 | 40 | 881.933 | 2684.38 | 0.168284 | 3(Loss) | true |
| simdjson (ondemand) | 671.953 | 0.0653697 | 677.377ms | 4669 | 4890 | 91755.5 | 6626.51 | 0.0709651 | 4(Loss) | true |

----
### Instruments Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Instruments%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Instruments%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 13384.3 | 0.06703 | 36.4877ms | 4669 | 2560 | 127.301 | 332.68 | 0.0271308 | 1(Win) | true |
| Glaze | 2049.3 | 0.0668214 | 220.529ms | 4669 | 320 | 674.555 | 2172.79 | 0.0168246 | 2(Loss) | true |

----
### Instruments Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Instruments%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Instruments%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 15256.3 | 0.115832 | 32.2351ms | 4669 | 640 | 73.1445 | 291.859 | 0.021419 | 1(Win) | true |
| Glaze | 2343.97 | 0.101232 | 193.424ms | 4669 | 2560 | 9467.11 | 1899.64 | 0.0645275 | 2(Loss) | true |

----
### Instruments Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 3094.83 | 0.183184 | 249.197ms | 7932 | 2560 | 51322.1 | 2444.25 | 0.0457497 | 1(Win) | true |
| Jsonifier (two-stage) | 2681.3 | 0.0458026 | 289.566ms | 7932 | 320 | 534.324 | 2821.22 | 0.0961645 | 2(Loss) | true |
| Glaze | 1766.32 | 0.0372533 | 434.289ms | 7932 | 640 | 1629.06 | 4282.66 | 0.027611 | 3(Loss) | true |
| simdjson (ondemand) | 1033.5 | 0.0529068 | 739.695ms | 7932 | 160 | 2399.31 | 7319.34 | 0.0544493 | 4(Loss) | true |

----
### Instruments Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 3360.48 | 0.0590486 | 238.025ms | 7932 | 160 | 282.685 | 2251.03 | 0.0230503 | 1(Win) | true |
| Jsonifier (two-stage) | 2877.98 | 0.058081 | 276.332ms | 7932 | 160 | 372.886 | 2628.42 | 0.0662982 | 2(Loss) | true |
| Glaze | 2007.31 | 0.0566056 | 393.086ms | 7932 | 320 | 1456.14 | 3768.49 | 0.0275233 | 3(Loss) | true |
| simdjson (ondemand) | 1112.52 | 0.0593581 | 731.231ms | 7932 | 160 | 2606.34 | 6799.48 | 0.12247 | 4(Loss) | true |

----
### Instruments Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 15773.1 | 0.106129 | 59.1442ms | 9249 | 1280 | 450.853 | 559.214 | 0.0968614 | 1(Win) | true |
| Glaze | 3220.5 | 0.125185 | 280.554ms | 9249 | 30 | 352.671 | 2738.87 | 0.102337 | 2(Loss) | true |

----
### Instruments Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 17378.6 | 0.261264 | 62.5059ms | 9249 | 160 | 281.343 | 507.55 | 0.665427 | 1(Win) | true |
| Glaze | 3728.6 | 0.06786 | 241.11ms | 9249 | 160 | 412.331 | 2365.64 | 0.0245765 | 2(Loss) | true |

----
### Marine IK Reverse Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 628.877 | 0.0683946 | 717.106ms | 4604 | 30 | 684.075 | 6981.83 | 0.298929 | 1(Win) | true |
| Jsonifier (two-stage) | 533.01 | 0.108167 | 827.437ms | 4604 | 2560 | 203251 | 8237.59 | 0.196633 | 2(Loss) | true |
| Glaze | 384.848 | 0.0928373 | 1189.6ms | 4604 | 2560 | 287196 | 11409 | 0.00615569 | 3(Loss) | true |
| simdjson (ondemand) | 329.384 | 0.0901123 | 1339.87ms | 4604 | 2560 | 369381 | 13330.1 | 0.134176 | 4(Loss) | true |

----
### Marine IK Reverse Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 792.007 | 0.0706827 | 695.655ms | 4604 | 80 | 1228.37 | 5543.79 | 0.0941127 | 1(Win) | true |
| Jsonifier (two-stage) | 662.613 | 0.110613 | 804.518ms | 4604 | 30 | 1611.69 | 6626.37 | 0.0216354 | 2(Loss) | true |
| Glaze | 445.589 | 0.0875536 | 1121.2ms | 4604 | 2560 | 190541 | 9853.73 | 0.00319924 | 3(Loss) | true |
| simdjson (ondemand) | 373.163 | 0.0551192 | 1365.16ms | 4604 | 80 | 3364.89 | 11766.2 | 0.145756 | 4(Loss) | true |

----
### Marine IK Reverse Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2530.15 | 0.143808 | 189.464ms | 4918 | 80 | 568.511 | 1853.71 | 0.0330527 | 1(Win) | true |
| Glaze | 1066.95 | 0.0879221 | 413.69ms | 4604 | 4890 | 64015.6 | 4115.2 | 0.0811836 | 2(Loss) | true |

----
### Marine IK Reverse Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2632.55 | 0.111419 | 181.857ms | 4918 | 2560 | 10087.4 | 1781.6 | 0.0999459 | 1(Win) | true |
| Glaze | 1168.81 | 0.0806738 | 396.916ms | 4604 | 4890 | 44911.4 | 3756.57 | 0.10129 | 2(Loss) | true |

----
### Marine IK Reverse Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier (two-stage) | 1906.54 | 0.0860285 | 931.064ms | 18245 | 30 | 1849.27 | 9126.37 | 0.0456344 | 1(Win) | true |
| Jsonifier | 1747.69 | 0.0736004 | 999.643ms | 18245 | 4890 | 262560 | 9955.88 | 0.0335881 | 2(Loss) | true |
| simdjson (ondemand) | 1214.33 | 0.0432803 | 1484.81ms | 18245 | 80 | 3076.68 | 14328.7 | 0.0112549 | 3(Loss) | true |
| Glaze | 1206.05 | 0.251068 | 1457.68ms | 18245 | 320 | 419846 | 14427.1 | 0.106814 | 4(Loss) | true |

----
### Marine IK Reverse Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier (two-stage) | 2199.02 | 0.067427 | 958.662ms | 18245 | 40 | 1138.56 | 7912.52 | 0.207782 | 1(Win) | true |
| Jsonifier | 2092.92 | 0.0716816 | 981.723ms | 18245 | 40 | 1420.55 | 8313.62 | 0.165766 | 2(Loss) | true |
| simdjson (ondemand) STATISTICAL TIE | 1360.08 | 0.0544966 | 1420ms | 18245 | 80 | 3888.55 | 12793.2 | 0.0610303 | 3(Tie) | true |
| Glaze STATISTICAL TIE | 1359.69 | 0.0802128 | 1417.75ms | 18245 | 40 | 4214.61 | 12796.9 | 0.106389 | 3(Tie) | true |

----
### Marine IK Reverse Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 8269.12 | 0.145224 | 292.335ms | 24893 | 30 | 521.472 | 2870.9 | 0.48418 | 1(Win) | true |
| Glaze | 3232.68 | 0.0553668 | 732.727ms | 24579 | 160 | 2578.83 | 7251.07 | 0.0356109 | 2(Loss) | true |

----
### Marine IK Reverse Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 8874.45 | 0.13936 | 272.517ms | 24893 | 40 | 555.917 | 2675.07 | 0.00529608 | 1(Win) | true |
| Glaze | 3917.27 | 0.0566186 | 604.272ms | 24579 | 160 | 1836.54 | 5983.84 | 0.0362303 | 2(Loss) | true |

----
### Marine IK Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 712.669 | 0.053467 | 640.023ms | 4604 | 80 | 868.073 | 6160.95 | 0.0426252 | 1(Win) | true |
| Jsonifier (two-stage) | 593.781 | 0.0423869 | 768.819ms | 4604 | 160 | 1571.81 | 7394.5 | 0.0402164 | 2(Loss) | true |
| Glaze | 386.352 | 0.0685757 | 1155.93ms | 4604 | 80 | 4858.88 | 11364.6 | 0.0104502 | 3(Loss) | true |
| simdjson (ondemand) | 331.296 | 0.0916926 | 1342.54ms | 4604 | 40 | 5907 | 13253.1 | 0.0237736 | 4(Loss) | true |

----
### Marine IK Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 940.767 | 0.0927796 | 617.791ms | 4604 | 2560 | 48001.2 | 4667.17 | 0.0888724 | 1(Win) | true |
| Jsonifier (two-stage) | 755.194 | 0.0817107 | 729.476ms | 4604 | 4890 | 110362 | 5814.02 | 0.107942 | 2(Loss) | true |
| Glaze | 445.508 | 0.0694146 | 1125.33ms | 4604 | 30 | 1404.05 | 9855.53 | 0.000676434 | 3(Loss) | true |
| simdjson (ondemand) | 376.128 | 0.0547536 | 1312.87ms | 4604 | 80 | 3268.25 | 11673.5 | 0.0586074 | 4(Loss) | true |

----
### Marine IK Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2528.64 | 0.0404929 | 190.394ms | 4918 | 1280 | 722.057 | 1854.82 | 0.100355 | 1(Win) | true |
| Glaze | 1068.72 | 0.113371 | 420.33ms | 4604 | 40 | 867.785 | 4108.4 | 0.0730745 | 2(Loss) | true |

----
### Marine IK Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2605.46 | 0.0606357 | 183.627ms | 4918 | 320 | 381.253 | 1800.13 | 0.00711806 | 1(Win) | true |
| Glaze | 1166.93 | 0.0506304 | 386.389ms | 4604 | 320 | 1161.34 | 3762.64 | 0.0310716 | 2(Loss) | true |

----
### Marine IK Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier (two-stage) | 2055.1 | 0.0642479 | 856.65ms | 18245 | 30 | 887.689 | 8466.63 | 0.0303243 | 1(Win) | true |
| Jsonifier | 2001.42 | 0.159948 | 912.511ms | 18245 | 640 | 123750 | 8693.7 | 0.159944 | 2(Loss) | true |
| Glaze | 1211.48 | 0.0812883 | 1450.47ms | 18245 | 30 | 4089.15 | 14362.4 | 0.0788473 | 3(Loss) | true |
| simdjson (ondemand) | 1208.23 | 0.0798413 | 1448.87ms | 18245 | 40 | 5288.15 | 14401 | 0.00706017 | 4(Loss) | true |

----
### Marine IK Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier (two-stage) | 2476.43 | 0.0852631 | 843.927ms | 18245 | 4890 | 175496 | 7026.17 | 0.0251846 | 1(Win) | true |
| Jsonifier | 2412.44 | 0.0718932 | 862.069ms | 18245 | 4890 | 131480 | 7212.52 | 0.101512 | 2(Loss) | true |
| simdjson (ondemand) | 1371.13 | 0.0365525 | 1411.14ms | 18245 | 160 | 3442.61 | 12690.1 | 0.00886593 | 3(Loss) | true |
| Glaze | 1361.01 | 0.0648244 | 1471.47ms | 18245 | 80 | 5494.56 | 12784.5 | 0.213015 | 4(Loss) | true |

----
### Marine IK Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 7972.97 | 0.249153 | 313.805ms | 24893 | 80 | 4402.88 | 2977.54 | 0.119789 | 1(Win) | true |
| Glaze | 3305.09 | 0.108811 | 716.167ms | 24579 | 1280 | 76228.9 | 7092.2 | 0.0591227 | 2(Loss) | true |

----
### Marine IK Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 9063.12 | 0.0486482 | 266.224ms | 24893 | 320 | 519.617 | 2619.39 | 0.0147913 | 1(Win) | true |
| Glaze | 3932.29 | 0.0803374 | 604.929ms | 24579 | 2560 | 58710.2 | 5961 | 0.0862353 | 2(Loss) | true |

----
### Random Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Random%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Random%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1483.78 | 0.126507 | 330.141ms | 5094 | 4890 | 83891.3 | 3274.08 | 0.0498133 | 1(Win) | true |
| Jsonifier (two-stage) | 1183.04 | 0.0882601 | 416.401ms | 5094 | 40 | 525.42 | 4106.38 | 0.0501002 | 2(Loss) | true |
| Glaze | 904.13 | 0.230163 | 536.942ms | 5094 | 640 | 97882.8 | 5373.14 | 0.0544962 | 3(Loss) | true |
| simdjson (ondemand) | 661.133 | 0.11221 | 807.262ms | 5094 | 1280 | 87019 | 7348.02 | 0.0981776 | 4(Loss) | true |

----
### Random Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Random%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Random%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1908.27 | 0.031655 | 328.147ms | 5094 | 640 | 415.625 | 2545.77 | 0.0303721 | 1(Win) | true |
| Jsonifier (two-stage) | 1419.48 | 0.0785962 | 413.156ms | 5094 | 4890 | 35380.9 | 3422.38 | 0.0648588 | 2(Loss) | true |
| Glaze | 997.547 | 0.331199 | 531.153ms | 5094 | 1280 | 332997 | 4869.96 | 0.146471 | 3(Loss) | true |
| simdjson (ondemand) | 782.389 | 0.100215 | 693.576ms | 5094 | 2560 | 99123 | 6209.21 | 0.125293 | 4(Loss) | true |

----
### Random Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Random%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Random%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 10462.6 | 0.0469521 | 49.5728ms | 5094 | 4890 | 232.413 | 464.323 | 0.0180639 | 1(Win) | true |
| Glaze | 2756.32 | 0.100044 | 180.578ms | 5094 | 160 | 497.459 | 1762.5 | 0.05961 | 2(Loss) | true |

----
### Random Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Random%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Random%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 11436.8 | 0.0792207 | 45.5318ms | 5094 | 2560 | 289.885 | 424.77 | 0.0841235 | 1(Win) | true |
| Glaze | 3390.55 | 0.167877 | 147.889ms | 5094 | 80 | 462.863 | 1432.81 | 0.039243 | 2(Loss) | true |

----
### Random Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Random%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Random%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1875.24 | 0.0489713 | 415.333ms | 8051 | 320 | 1286.53 | 4094.43 | 0.00816725 | 1(Win) | true |
| Jsonifier (two-stage) | 1657.73 | 0.102135 | 466.559ms | 8051 | 2560 | 57288 | 4631.67 | 0.137271 | 2(Loss) | true |
| Glaze | 1265.2 | 0.0957737 | 612.522ms | 8051 | 2560 | 86479.6 | 6068.63 | 0.020542 | 3(Loss) | true |
| simdjson (ondemand) | 1002.07 | 0.0847252 | 770.545ms | 8051 | 2560 | 107887 | 7662.19 | 0.0298812 | 4(Loss) | true |

----
### Random Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Random%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Random%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2020.5 | 0.595247 | 441.304ms | 8051 | 640 | 327458 | 3800.06 | 2.65714 | 1(Win) | true |
| Jsonifier (two-stage) | 1967.14 | 0.0334311 | 480.962ms | 8051 | 320 | 544.855 | 3903.14 | 0.0402883 | 2(Loss) | true |
| Glaze | 1522.92 | 0.0994433 | 582.298ms | 8051 | 160 | 4021.78 | 5041.66 | 0.0205828 | 3(Loss) | true |
| simdjson (ondemand) | 1177.91 | 0.0730378 | 722.498ms | 8051 | 4890 | 110835 | 6518.33 | 0.0369049 | 4(Loss) | true |

----
### Random Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Random%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Random%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 11356.2 | 0.0723481 | 81.7827ms | 9255 | 1280 | 404.717 | 777.22 | 0.0262285 | 1(Win) | true |
| Glaze | 3103.17 | 0.0506413 | 287.255ms | 9255 | 320 | 663.896 | 2844.27 | 0.0532054 | 2(Loss) | true |

----
### Random Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Random%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Random%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 13769.1 | 0.261208 | 66.9362ms | 9255 | 4890 | 13709.6 | 641.018 | 0.202295 | 1(Win) | true |
| Glaze | 3892.48 | 0.0867571 | 230.25ms | 9255 | 4890 | 18924.2 | 2267.51 | 0.022481 | 2(Loss) | true |

----
### Twitter Partial Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier STATISTICAL TIE | 4048.13 | 0.121292 | 71.0972ms | 2889 | 640 | 436.146 | 680.602 | 0.000229577 | 1(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 4042.76 | 0.143293 | 71.0808ms | 2889 | 4890 | 4663.38 | 681.507 | 0.227165 | 1(Tie) | true |
| simdjson (ondemand) | 3571.25 | 0.0787269 | 80.2811ms | 2889 | 1280 | 472.184 | 771.485 | 0.00111394 | 3(Loss) | true |
| Glaze | 2233.43 | 0.137548 | 126.916ms | 2889 | 160 | 460.657 | 1233.6 | 0.104478 | 4(Loss) | true |

----
### Twitter Partial Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier (two-stage) | 4478.79 | 0.0572337 | 66.9919ms | 2889 | 2560 | 317.334 | 615.158 | 0.160777 | 1(Win) | true |
| Jsonifier | 4470.19 | 0.0414205 | 67.0272ms | 2889 | 4890 | 318.701 | 616.342 | 0.0786031 | 2(Loss) | true |
| simdjson (ondemand) | 3803.27 | 0.0792958 | 77.1619ms | 2889 | 1280 | 422.367 | 724.42 | 0.233164 | 3(Loss) | true |
| Glaze | 2307.28 | 0.0493109 | 125.375ms | 2889 | 1280 | 443.802 | 1194.12 | 0.0271439 | 4(Loss) | true |

----
### Twitter Partial Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier (two-stage) | 4550.61 | 0.0762022 | 83.3342ms | 3808 | 640 | 236.685 | 798.045 | 0.147214 | 1(Win) | true |
| Jsonifier | 4541.54 | 0.0615809 | 83.2498ms | 3808 | 1280 | 310.378 | 799.639 | 0.0277546 | 2(Loss) | true |
| simdjson (ondemand) | 4277.56 | 0.0693187 | 88.3192ms | 3808 | 1280 | 443.315 | 848.986 | 0.0233789 | 3(Loss) | true |
| Glaze | 2604.62 | 0.141166 | 144.63ms | 3808 | 2560 | 9917.66 | 1394.29 | 0.00389438 | 4(Loss) | true |

----
### Twitter Partial Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier (two-stage) STATISTICAL TIE | 4913.7 | 0.296141 | 79.4588ms | 3808 | 80 | 383.235 | 739.075 | 0.0710852 | 1(Tie) | true |
| Jsonifier STATISTICAL TIE | 4891.98 | 0.132863 | 79.7475ms | 3808 | 4890 | 4757.09 | 742.356 | 0.224972 | 1(Tie) | true |
| simdjson (ondemand) | 4507.18 | 0.0974432 | 86.0865ms | 3808 | 640 | 394.518 | 805.734 | 0.000387846 | 3(Loss) | true |
| Glaze | 2700.49 | 0.15571 | 141.353ms | 3808 | 80 | 350.777 | 1344.79 | 0.391645 | 4(Loss) | true |

----
### Twitter Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Twitter%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Twitter%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2248.8 | 0.169028 | 133.097ms | 2889 | 160 | 686.166 | 1225.17 | 0.117702 | 1(Win) | true |
| Jsonifier (two-stage) | 1902.55 | 0.144908 | 149.213ms | 2889 | 2560 | 11273.3 | 1448.15 | 0.333659 | 2(Loss) | true |
| Glaze | 1790.35 | 0.501019 | 169.224ms | 2889 | 30 | 1783.4 | 1538.9 | 0.184454 | 3(Loss) | true |
| simdjson (ondemand) | 850.879 | 0.0473416 | 328.65ms | 2889 | 640 | 1503.92 | 3238.02 | 0.109465 | 4(Loss) | true |

----
### Twitter Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Twitter%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Twitter%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2882.16 | 0.0663982 | 113.793ms | 2889 | 640 | 257.841 | 955.939 | 0.15962 | 1(Win) | true |
| Jsonifier (two-stage) | 2154.35 | 0.189351 | 153.924ms | 2889 | 160 | 938.251 | 1278.89 | 0.426282 | 2(Loss) | true |
| Glaze | 2090.95 | 0.160569 | 164.672ms | 2889 | 160 | 716.225 | 1317.66 | 0.0805702 | 3(Loss) | true |
| simdjson (ondemand) | 905.118 | 0.0705424 | 318.16ms | 2889 | 4890 | 22547.3 | 3043.98 | 0.115057 | 4(Loss) | true |

----
### Twitter Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Twitter%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Twitter%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 10516.9 | 0.15861 | 29.9791ms | 2963 | 2560 | 464.929 | 268.685 | 0.141839 | 1(Win) | true |
| Glaze | 3758.49 | 0.252256 | 79.007ms | 2963 | 320 | 1150.98 | 751.828 | 0.217025 | 2(Loss) | true |

----
### Twitter Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Twitter%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Twitter%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 13504.5 | 0.478326 | 24.1983ms | 2963 | 320 | 320.555 | 209.244 | 0.065756 | 1(Win) | true |
| Glaze | 4606.6 | 0.234301 | 65.7829ms | 2963 | 640 | 1322 | 613.411 | 0.0216468 | 2(Loss) | true |

----
### Twitter Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2581.99 | 0.0540304 | 144.671ms | 3808 | 640 | 369.609 | 1406.51 | 0.0917875 | 1(Win) | true |
| Jsonifier (two-stage) | 2240.55 | 0.123768 | 165.429ms | 3808 | 4890 | 19679.4 | 1620.85 | 0.0836505 | 2(Loss) | true |
| Glaze | 2068.41 | 0.127152 | 179.438ms | 3808 | 160 | 797.424 | 1755.74 | 0.00249188 | 3(Loss) | true |
| simdjson (ondemand) | 1108.71 | 0.0632779 | 334.902ms | 3808 | 320 | 1374.71 | 3275.51 | 0.260918 | 4(Loss) | true |

----
### Twitter Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 3072.19 | 0.142237 | 136.71ms | 3808 | 160 | 452.319 | 1182.09 | 0.383203 | 1(Win) | true |
| Jsonifier (two-stage) | 2663.35 | 0.0591977 | 155.539ms | 3808 | 640 | 416.993 | 1363.55 | 0.0574431 | 2(Loss) | true |
| Glaze | 2341.58 | 0.1261 | 171.13ms | 3808 | 4890 | 18703.3 | 1550.91 | 0.0607237 | 3(Loss) | true |
| simdjson (ondemand) | 1165.74 | 0.0999633 | 325.773ms | 3808 | 2560 | 24826.3 | 3115.27 | 0.0606522 | 4(Loss) | true |

----
### Twitter Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 12020.7 | 0.282717 | 39.4548ms | 4300 | 320 | 297.666 | 341.144 | 0.0696672 | 1(Win) | true |
| Glaze | 3276.91 | 0.105537 | 130.85ms | 4300 | 320 | 558.169 | 1251.42 | 0.0955498 | 2(Loss) | true |

----
### Twitter Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 14288.1 | 0.0687754 | 31.7184ms | 4300 | 4890 | 190.53 | 287.008 | 0.0190652 | 1(Win) | true |
| Glaze | 4433.62 | 0.0839675 | 95.8467ms | 4300 | 640 | 386.031 | 924.933 | 0.176845 | 2(Loss) | true |

----
### Minify Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Minify%20Test.json):

<p align="left"><a href="./graphs/macOS-Clang/Minify%20Test%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Minify%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 7778.43 | 0.0641771 | 5770.95ms | 466906 | 4890 | 6.6e+06 | 57245 | 0.046214 | 1(Win) | true |
| simdjson (ondemand) | 7336.62 | 0.0728377 | 6059.39ms | 466906 | 2560 | 5.00288e+06 | 60692.3 | 0.109529 | 2(Loss) | true |
| Glaze | 1750.97 | 0.257665 | 6605.41ms | 466906 | 40 | 1.71741e+07 | 254303 | 0.0734999 | 3(Loss) | true |

----
### Minify Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Minify%20Test.json):

<p align="left"><a href="./graphs/macOS-Clang/Minify%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Minify%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 7852.64 | 0.0887963 | 5794.74ms | 466906 | 1280 | 3.2451e+06 | 56704 | 0.385817 | 1(Win) | true |
| simdjson (ondemand) | 7546.51 | 0.0930434 | 6078.91ms | 466906 | 2560 | 7.71575e+06 | 59004.3 | 0.101459 | 2(Loss) | true |
| Glaze | 1759.53 | 0.200237 | 6543.54ms | 466906 | 30 | 7.70329e+06 | 253065 | 0.0114713 | 3(Loss) | true |

----
### Prettify Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Prettify%20Test.json):

<p align="left"><a href="./graphs/macOS-Clang/Prettify%20Test%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Prettify%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 3438.52 | 0.078368 | 10031.5ms | 699405 | 640 | 1.47902e+07 | 193980 | 0.0689833 | 1(Win) | true |
| Glaze | 2520.23 | 0.0653115 | 6835.68ms | 699405 | 1280 | 3.82444e+07 | 264661 | 0.0831823 | 2(Loss) | true |
| simdjson (ondemand) | 1636.66 | 0.0400085 | 5798.37ms | 767297 | 640 | 2.04783e+07 | 447100 | 0.555649 | 3(Loss) | true |

----
### Prettify Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Prettify%20Test.json):

<p align="left"><a href="./graphs/macOS-Clang/Prettify%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Prettify%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 3420.25 | 0.113109 | 10067.2ms | 699405 | 320 | 1.55698e+07 | 195016 | 0.0708717 | 1(Win) | true |
| Glaze | 2524.02 | 0.0604247 | 6766.78ms | 699405 | 640 | 1.63185e+07 | 264262 | 0.00830663 | 2(Loss) | true |
| simdjson (ondemand) | 1632.55 | 0.0609536 | 5660.98ms | 767297 | 640 | 4.77722e+07 | 448227 | 0.436939 | 3(Loss) | true |

----
### Validate Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Validate%20Test.json):

<p align="left"><a href="./graphs/macOS-Clang/Validate%20Test%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Validate%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2601.56 | 0.0545761 | 6073.41ms | 631514 | 1280 | 2.04321e+07 | 231499 | 0.217879 | 1(Win) | true |
| Glaze | 2000.27 | 0.118049 | 7794.25ms | 631514 | 160 | 2.02129e+07 | 301088 | 0.019017 | 2(Loss) | true |
