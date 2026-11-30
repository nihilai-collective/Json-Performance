# Json-Performance: Jsonifier (Fused vs Two-Stage) vs Glaze vs simdjson
Just a bit of performance profiling of some JSON libraries (compiled and run on Windows 10.0.26200 using the MSVC 19.52.37029.0 compiler).  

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

<p align="left"><a href="./graphs/Windows-MSVC/Bool%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Bool%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 664.243 | 0.102363 | 132.87ms | 905 | 2560 | 4528.67 | 1299.34 | 0.0811054 | 4.51003 | 1(Win) | true |
| Glaze | 642.214 | 0.430429 | 136.468ms | 905 | 4890 | 163625 | 1343.91 | 0.440813 | 4.67342 | 2(Loss) | true |
| simdjson (ondemand) | 176.86 | 0.131253 | 490.865ms | 905 | 40 | 1641.03 | 4880 | 0 | 17.1385 | 3(Loss) | true |

----
### Bool Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Bool%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Bool%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 766.247 | 0.143648 | 114.765ms | 905 | 2560 | 6701.92 | 1126.37 | 0.121233 | 3.89788 | 1(Win) | true |
| Glaze | 715.41 | 0.216493 | 120.765ms | 905 | 1280 | 8731.41 | 1206.41 | 0.390066 | 4.18753 | 2(Loss) | true |
| simdjson (ondemand) | 181.984 | 0.0507427 | 476.958ms | 905 | 2560 | 14825.7 | 4742.58 | 0.0510927 | 16.637 | 3(Loss) | true |

----
### Bool Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Bool%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Bool%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1223 | 0.102007 | 72.7284ms | 905 | 1280 | 663.305 | 705.703 | 0.0553833 | 2.42186 | 1(Win) | true |
| Glaze | 101.946 | 0.232277 | 902.357ms | 905 | 4890 | 1.89095e+06 | 8466.01 | 0.00142382 | 29.7428 | 2(Loss) | true |

----
### Bool Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Bool%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Bool%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1840.17 | 0.178605 | 54.4773ms | 905 | 4890 | 3431.44 | 469.018 | 0.107313 | 1.58676 | 1(Win) | true |
| Glaze | 561.464 | 0.159387 | 163.371ms | 905 | 640 | 3841.84 | 1537.19 | 0.142103 | 5.34379 | 2(Loss) | true |

----
### Double Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Double%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Double%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 897.015 | 0.1201 | 196.226ms | 1811 | 2560 | 13688.8 | 1925.39 | 0.33792 | 3.35295 | 1(Win) | true |
| Glaze | 498.218 | 0.123736 | 350.385ms | 1811 | 640 | 11775.3 | 3466.56 | 0.144443 | 6.06863 | 2(Loss) | true |
| simdjson (ondemand) | 336.34 | 0.148737 | 523.018ms | 1811 | 40 | 2333.33 | 5135 | 0.226684 | 9.01133 | 3(Loss) | true |

----
### Double Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Double%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Double%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1105.86 | 0.11681 | 157.572ms | 1811 | 4890 | 16274.6 | 1561.78 | 0.0611258 | 2.69682 | 1(Win) | true |
| Glaze | 574.699 | 0.0958187 | 302.322ms | 1811 | 1280 | 10613.7 | 3005.23 | 0.0337838 | 5.21749 | 2(Loss) | true |
| simdjson (ondemand) | 361.532 | 0.170389 | 484.191ms | 1811 | 320 | 21202.1 | 4777.19 | 0.0588389 | 8.37529 | 3(Loss) | true |

----
### Double Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Double%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Double%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 514.416 | 0.0667372 | 371.295ms | 1997 | 4890 | 29851.9 | 3702.23 | 0.220012 | 5.87939 | 1(Win) | true |
| Glaze | 162.184 | 0.247719 | 1058.6ms | 1798 | 2560 | 1.75599e+06 | 10572.6 | 0.195832 | 18.7001 | 2(Loss) | true |

----
### Double Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Double%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Double%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 796.31 | 0.120402 | 250.281ms | 1997 | 2560 | 21227.5 | 2391.64 | 0.0228609 | 3.7675 | 1(Win) | true |
| Glaze | 424.465 | 0.251608 | 426.08ms | 1798 | 320 | 33059.5 | 4039.69 | 0.00773635 | 7.12838 | 2(Loss) | true |

----
### Int64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Int64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Int64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 995.023 | 0.173771 | 127.94ms | 1313 | 1280 | 6121.09 | 1258.44 | 0 | 3.00933 | 1(Win) | true |
| Glaze | 354.975 | 0.0628345 | 355.271ms | 1313 | 2560 | 12576.8 | 3527.5 | 0.22319 | 8.5167 | 2(Loss) | true |
| simdjson (ondemand) | 320.82 | 0.108461 | 393.94ms | 1313 | 1280 | 22938.3 | 3903.05 | 0.0020016 | 9.42427 | 3(Loss) | true |

----
### Int64 Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Int64%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Int64%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1480.81 | 0.121391 | 87.8355ms | 1313 | 4890 | 5152.48 | 845.603 | 0.081035 | 2.00898 | 1(Win) | true |
| Glaze | 407.28 | 0.0592361 | 309.69ms | 1313 | 4890 | 16219 | 3074.48 | 0.136961 | 7.3399 | 2(Loss) | true |
| simdjson (ondemand) | 366.532 | 0.060753 | 343.645ms | 1313 | 4890 | 21064.5 | 3416.28 | 0.00311002 | 8.21537 | 3(Loss) | true |

----
### Int64 Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Int64%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Int64%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 607.405 | 0.0986998 | 207.894ms | 1313 | 4890 | 20244.8 | 2061.51 | 0.0667671 | 4.95748 | 1(Win) | true |
| Glaze | 150.722 | 0.213807 | 834.453ms | 1313 | 4890 | 1.54287e+06 | 8307.85 | 0.0211396 | 20.107 | 2(Loss) | true |

----
### Int64 Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Int64%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Int64%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1454.37 | 0.160127 | 99.1386ms | 1313 | 2560 | 4865.79 | 860.977 | 0.0589462 | 2.03532 | 1(Win) | true |
| Glaze | 673.665 | 0.172763 | 205.988ms | 1313 | 1280 | 13199.4 | 1858.75 | 0.100773 | 4.46456 | 2(Loss) | true |

----
### String Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/String%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/String%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 677.258 | 0.254495 | 606.431ms | 4215 | 320 | 73012.4 | 5935.31 | 0.341064 | 4.47141 | 1(Win) | true |
| Glaze | 526.488 | 0.178886 | 719.644ms | 4215 | 40 | 7461.54 | 7635 | 0.065445 | 5.75607 | 2(Loss) | true |
| simdjson (ondemand) | 473.205 | 0.0853565 | 854.567ms | 4215 | 4890 | 257086 | 8494.7 | 0.0604749 | 6.40614 | 3(Loss) | true |

----
### String Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/String%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/String%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1210.01 | 0.106214 | 429.771ms | 4215 | 2560 | 31873 | 3322.07 | 0.104541 | 2.49451 | 1(Win) | true |
| Glaze | 864.925 | 0.28814 | 557.326ms | 4215 | 40 | 7173.08 | 4647.5 | 0.0897344 | 3.48461 | 2(Loss) | true |
| simdjson (ondemand) | 707.856 | 0.115922 | 671.295ms | 4215 | 80 | 3466.77 | 5678.75 | 0.0660793 | 4.26423 | 3(Loss) | true |

----
### String Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/String%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/String%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 556.714 | 0.0722665 | 725.343ms | 4215 | 2560 | 69702 | 7220.47 | 0.140857 | 5.44023 | 1(Win) | true |
| Glaze | 460.859 | 0.222435 | 876.662ms | 4215 | 2560 | 963615 | 8722.27 | 0.151602 | 6.57564 | 2(Loss) | true |

----
### String Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/String%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/String%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 5009.99 | 0.253099 | 94.963ms | 4215 | 640 | 2639.26 | 802.344 | 0.0194704 | 0.591501 | 1(Win) | true |
| Glaze | 1646.51 | 0.0657072 | 260.866ms | 4215 | 4890 | 12583.5 | 2441.37 | 0.189281 | 1.82934 | 2(Loss) | true |

----
### Uint64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Uint64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Uint64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1002.24 | 0.199233 | 120.406ms | 1213 | 1280 | 6768.74 | 1154.22 | 0.216129 | 2.97709 | 1(Win) | true |
| Glaze | 346.301 | 0.103005 | 336.994ms | 1213 | 640 | 7577.24 | 3340.47 | 0.0514259 | 8.72721 | 2(Loss) | true |
| simdjson (ondemand) | 299.306 | 0.193208 | 388.23ms | 1213 | 4890 | 272679 | 3864.97 | 0.127726 | 10.103 | 3(Loss) | true |

----
### Uint64 Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Uint64%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Uint64%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1423.08 | 0.163518 | 82.89ms | 1213 | 2560 | 4523.1 | 812.891 | 0.134732 | 2.08727 | 1(Win) | true |
| Glaze | 396.803 | 0.0621019 | 293.318ms | 1213 | 4890 | 16028.4 | 2915.32 | 0.0159229 | 7.52247 | 2(Loss) | true |
| simdjson (ondemand) | 339.769 | 0.112345 | 344.216ms | 1213 | 1280 | 18727 | 3404.69 | 0.00917936 | 8.86095 | 3(Loss) | true |

----
### Uint64 Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Uint64%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Uint64%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 591.906 | 0.246193 | 200.319ms | 1213 | 640 | 14816.5 | 1954.38 | 0.207436 | 5.09834 | 1(Win) | true |
| Glaze | 137.717 | 0.177922 | 842.949ms | 1213 | 4890 | 1.09223e+06 | 8399.86 | 0.0802067 | 22.0063 | 2(Loss) | true |

----
### Uint64 Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Uint64%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Uint64%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1554.06 | 0.362625 | 87.2628ms | 1213 | 640 | 4663.15 | 744.375 | 0.0419639 | 1.89507 | 1(Win) | true |
| Glaze | 640.004 | 0.233341 | 199.595ms | 1213 | 40 | 711.538 | 1807.5 | 0.0461255 | 4.71645 | 2(Loss) | true |

----
### Apache Builds Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 911.258 | 0.346988 | 5072.43ms | 94653 | 1280 | 1.51226e+08 | 99058.8 | 0.170299 | 3.33446 | 1(Win) | true |
| Glaze | 869.505 | 0.291556 | 5309.33ms | 94653 | 2560 | 2.34535e+08 | 103816 | 0.0142962 | 3.49473 | 2(Loss) | true |
| Jsonifier (two-stage) | 825.622 | 0.408586 | 5593.59ms | 94653 | 640 | 1.27718e+08 | 109333 | 0.0639834 | 3.68024 | 3(Loss) | true |
| simdjson (ondemand) | 754.536 | 0.26271 | 6132.76ms | 94653 | 1280 | 1.26437e+08 | 119634 | 0.0394929 | 4.02731 | 4(Loss) | true |

----
### Apache Builds Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1471.91 | 0.0708334 | 7870.89ms | 94653 | 640 | 1.2077e+06 | 61327 | 0.0517474 | 2.06396 | 1(Win) | true |
| Glaze | 1399.53 | 0.035904 | 8212.87ms | 94653 | 4890 | 2.62239e+06 | 64498.7 | 0.111198 | 2.17086 | 2(Loss) | true |
| Jsonifier (two-stage) | 1240.89 | 0.0360912 | 8985.36ms | 94653 | 2560 | 1.76459e+06 | 72744.6 | 0.169813 | 2.4484 | 3(Loss) | true |
| simdjson (ondemand) | 1096.68 | 0.230246 | 5008.56ms | 94653 | 30 | 1.07748e+06 | 82310 | 0.0202528 | 2.77081 | 4(Loss) | true |

----
### Apache Builds Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 11837.4 | 0.197264 | 766.363ms | 94653 | 2560 | 579282 | 7625.66 | 0.0609207 | 0.255973 | 1(Win) | true |
| Glaze | 4135.82 | 0.208309 | 2206.95ms | 94653 | 4890 | 1.01082e+07 | 21825.9 | 0.0691616 | 0.734013 | 2(Loss) | true |

----
### Apache Builds Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 11779.7 | 0.0595554 | 769.078ms | 94653 | 2560 | 53319.4 | 7663.05 | 0.0428375 | 0.256611 | 1(Win) | true |
| Glaze | 4616.78 | 0.0691718 | 1948.28ms | 94653 | 1280 | 234131 | 19552.2 | 0.214508 | 0.657281 | 2(Loss) | true |

----
### Apache Builds Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1172.85 | 0.313484 | 5194.38ms | 124597 | 1280 | 1.29113e+08 | 101313 | 0.0705852 | 2.59076 | 1(Win) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 1037.95 | 0.212573 | 5847.91ms | 124597 | 2560 | 1.51606e+08 | 114480 | 0.119589 | 2.92765 | 2(Tie) | true |
| Glaze STATISTICAL TIE | 1035.75 | 0.180244 | 5857.97ms | 124597 | 2560 | 1.09463e+08 | 114724 | 0.0854685 | 2.93386 | 2(Tie) | true |
| simdjson (ondemand) | 970.566 | 0.209031 | 6276.74ms | 124597 | 2560 | 1.67658e+08 | 122428 | 0.239006 | 3.13095 | 4(Loss) | true |

----
### Apache Builds Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1816.64 | 0.0295069 | 8260.53ms | 124597 | 4890 | 1.82152e+06 | 65409.2 | 0.0195699 | 1.67248 | 1(Win) | true |
| Glaze | 1572.52 | 0.070004 | 9313.65ms | 124597 | 1280 | 3.58163e+06 | 75563.6 | 0.0663322 | 1.93215 | 2(Loss) | true |
| Jsonifier (two-stage) | 1521.94 | 0.0278003 | 9553.54ms | 124597 | 4890 | 2.30369e+06 | 78074.5 | 0.0475756 | 1.99644 | 3(Loss) | true |
| simdjson (ondemand) | 1419.18 | 0.0547932 | 5094.14ms | 124597 | 2560 | 5.38808e+06 | 83727.9 | 0.0831151 | 2.14099 | 4(Loss) | true |

----
### Apache Builds Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 13307 | 0.110931 | 984.033ms | 136037 | 320 | 37429.1 | 9749.38 | 0.0256361 | 0.227845 | 1(Win) | true |
| Glaze | 4623.96 | 0.173714 | 2816.71ms | 136076 | 4890 | 1.16228e+07 | 28065.1 | 0.378343 | 0.656707 | 2(Loss) | true |

----
### Apache Builds Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 13439 | 0.064709 | 969.114ms | 136037 | 1280 | 49948 | 9653.59 | 0.00161859 | 0.225133 | 1(Win) | true |
| Glaze | 5114.62 | 0.110726 | 2542.13ms | 136076 | 640 | 505144 | 25372.8 | 0.10335 | 0.593298 | 2(Loss) | true |

----
### Canada Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 698.211 | 0.375256 | 9597.49ms | 2251027 | 160 | 2.12992e+10 | 3.07464e+06 | 0.473716 | 4.35289 | 1(Win) | true |
| Jsonifier (two-stage) | 644.531 | 0.487317 | 5013.09ms | 2251027 | 80 | 2.1076e+10 | 3.33071e+06 | 0.608123 | 4.71536 | 2(Loss) | true |
| simdjson (ondemand) | 435.716 | 0.38243 | 7405.9ms | 2251027 | 30 | 1.06507e+10 | 4.92694e+06 | 0.0275433 | 6.97542 | 3(Loss) | true |
| Glaze | 410.134 | 0.419609 | 7901.83ms | 2251027 | 40 | 1.92956e+10 | 5.23426e+06 | 0.21095 | 7.41064 | 4(Loss) | true |

----
### Canada Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 834.765 | 0.514417 | 9626.35ms | 2251027 | 160 | 2.80017e+10 | 2.57168e+06 | 1.2851 | 3.6406 | 1(Win) | true |
| Jsonifier (two-stage) | 767.003 | 0.435265 | 10316.6ms | 2251027 | 160 | 2.37462e+10 | 2.79888e+06 | 0.265183 | 3.96231 | 2(Loss) | true |
| simdjson (ondemand) | 490.128 | 0.196957 | 7328.2ms | 2251027 | 80 | 5.95356e+09 | 4.37997e+06 | 0.0999865 | 6.20107 | 3(Loss) | true |
| Glaze | 452.624 | 0.436865 | 7877.61ms | 2251027 | 80 | 3.43456e+10 | 4.74289e+06 | 0.426207 | 6.71496 | 4(Loss) | true |

----
### Canada Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1263.62 | 0.0450884 | 9943.75ms | 2090326 | 320 | 1.6191e+08 | 1.5776e+06 | 0.00495189 | 2.40491 | 1(Win) | true |
| Glaze | 850.387 | 0.0856557 | 7272.33ms | 2090234 | 40 | 1.61261e+08 | 2.34411e+06 | 0.0221526 | 3.57379 | 2(Loss) | true |

----
### Canada Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1529.98 | 0.124842 | 8213.12ms | 2090326 | 30 | 7.93771e+07 | 1.30295e+06 | 0.0655353 | 1.98629 | 1(Win) | true |
| Glaze | 1149.03 | 0.110344 | 5382.13ms | 2090234 | 80 | 2.9317e+08 | 1.73486e+06 | 0.00857344 | 2.64504 | 2(Loss) | true |

----
### Canada Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1487.58 | 0.516211 | 5205.53ms | 5373214 | 40 | 1.2648e+10 | 3.44472e+06 | 0.0375313 | 2.04299 | 1(Win) | true |
| Jsonifier (two-stage) | 1459.89 | 0.708164 | 5230.68ms | 5373214 | 30 | 1.85362e+10 | 3.51007e+06 | 0.0462266 | 2.08164 | 2(Loss) | true |
| simdjson (ondemand) | 1006.47 | 0.204513 | 7654.54ms | 5373214 | 80 | 8.6737e+09 | 5.09138e+06 | 0.0614633 | 3.01978 | 3(Loss) | true |
| Glaze | 893.445 | 0.242715 | 8607.53ms | 5373214 | 80 | 1.5503e+10 | 5.73543e+06 | 0.258834 | 3.40174 | 4(Loss) | true |

----
### Canada Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier STATISTICAL TIE | 1743.5 | 0.508038 | 5200.85ms | 5373214 | 80 | 1.78364e+10 | 2.93909e+06 | 0.396759 | 1.74304 | 1(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 1739.37 | 0.392708 | 5210.24ms | 5373214 | 80 | 1.07082e+10 | 2.94607e+06 | 0.167665 | 1.74726 | 1(Tie) | true |
| simdjson (ondemand) | 1114.48 | 0.173545 | 7652.47ms | 5373214 | 80 | 5.09372e+09 | 4.59791e+06 | 0.184418 | 2.72706 | 3(Loss) | true |
| Glaze | 975.533 | 0.468789 | 8628.06ms | 5373214 | 30 | 1.81912e+10 | 5.25282e+06 | 0.287777 | 3.11542 | 4(Loss) | true |

----
### Canada Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2756.51 | 0.124974 | 7177.54ms | 6661989 | 40 | 3.31884e+08 | 2.30486e+06 | 0.102316 | 1.10251 | 1(Win) | true |
| Glaze | 1468.51 | 0.165313 | 6491.63ms | 6661897 | 30 | 1.53455e+09 | 4.32635e+06 | 0.0547506 | 2.06961 | 2(Loss) | true |

----
### Canada Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 4172.73 | 0.0489551 | 9595.24ms | 6661989 | 320 | 1.77793e+08 | 1.52259e+06 | 0.0558357 | 0.72823 | 1(Win) | true |
| Glaze | 3145.32 | 0.0541804 | 6260.37ms | 6661897 | 160 | 1.91633e+08 | 2.01992e+06 | 0.0627895 | 0.96618 | 2(Loss) | true |

----
### CitmCatalog Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1655.29 | 0.0328541 | 7356.82ms | 500299 | 1280 | 1.14789e+07 | 288240 | 0.0427886 | 1.83597 | 1(Win) | true |
| Jsonifier (two-stage) | 1293.7 | 0.111418 | 9406.28ms | 500299 | 160 | 2.70158e+07 | 368803 | 0.0659662 | 2.34902 | 2(Loss) | true |
| Glaze | 897.38 | 0.0834769 | 6754.86ms | 500299 | 640 | 1.26072e+08 | 531683 | 0.00952255 | 3.38683 | 3(Loss) | true |
| simdjson (ondemand) | 631.087 | 0.0534958 | 9605.31ms | 500299 | 640 | 1.04689e+08 | 756032 | 0.00448456 | 4.81591 | 4(Loss) | true |

----
### CitmCatalog Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1969.6 | 0.0362927 | 7077.44ms | 500299 | 640 | 4.94678e+06 | 242244 | 0.0141238 | 1.54302 | 1(Win) | true |
| Jsonifier (two-stage) | 1490.11 | 0.0848455 | 9078.72ms | 500299 | 640 | 4.72347e+07 | 320193 | 0.0142512 | 2.03944 | 2(Loss) | true |
| Glaze | 1005.62 | 0.132034 | 6507.77ms | 500299 | 160 | 6.27886e+07 | 474456 | 0.0276709 | 3.0223 | 3(Loss) | true |
| simdjson (ondemand) | 741.426 | 0.0859914 | 8564.75ms | 500299 | 40 | 1.22488e+07 | 643520 | 0.0191691 | 4.0992 | 4(Loss) | true |

----
### CitmCatalog Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 6421.74 | 0.0358105 | 7430.94ms | 500299 | 4890 | 3.46166e+06 | 74298 | 0.0574569 | 0.473091 | 1(Win) | true |
| Glaze | 4218.83 | 0.11214 | 5769.97ms | 500299 | 2560 | 4.11755e+07 | 113094 | 0.174558 | 0.720146 | 2(Loss) | true |

----
### CitmCatalog Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 6465.93 | 0.0554726 | 7370.91ms | 500299 | 640 | 1.07234e+06 | 73790.2 | 0.00275266 | 0.469848 | 1(Win) | true |
| Glaze | 4651.53 | 0.12564 | 5247.82ms | 500299 | 640 | 1.06293e+07 | 102573 | 0.0560262 | 0.653169 | 2(Loss) | true |

----
### CitmCatalog Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 2697.6 | 0.0661897 | 5184.49ms | 1151920 | 160 | 1.16249e+07 | 407235 | 0.0116654 | 1.12656 | 1(Win) | true |
| Jsonifier | 2659.7 | 0.121978 | 5244.38ms | 1151920 | 40 | 1.01532e+07 | 413038 | 0.0680385 | 1.14263 | 2(Loss) | true |
| Glaze | 1670.13 | 0.0839398 | 8350.75ms | 1151920 | 640 | 1.95102e+08 | 657768 | 0.107081 | 1.81975 | 3(Loss) | true |
| simdjson (ondemand) | 1366.28 | 0.102986 | 5065.06ms | 1151920 | 320 | 2.19418e+08 | 804047 | 0.0630008 | 2.22439 | 4(Loss) | true |

----
### CitmCatalog Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 3075.62 | 0.0678013 | 5024.69ms | 1151920 | 640 | 3.75349e+07 | 357182 | 0.0829595 | 0.988064 | 1(Win) | true |
| Jsonifier | 3018.82 | 0.108369 | 5075.85ms | 1151920 | 640 | 9.95319e+07 | 363903 | 0.0308814 | 1.00672 | 2(Loss) | true |
| Glaze | 1796.22 | 0.0522907 | 8248.31ms | 1151920 | 640 | 6.5457e+07 | 611594 | 0.00909591 | 1.69202 | 3(Loss) | true |
| simdjson (ondemand) | 1579.04 | 0.107003 | 9250.87ms | 1151920 | 320 | 1.77336e+08 | 695712 | 0.0044916 | 1.92468 | 4(Loss) | true |

----
### CitmCatalog Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 4146.37 | 0.10056 | 8463.1ms | 1439562 | 320 | 3.54753e+07 | 331103 | 0.269298 | 0.732484 | 1(Win) | true |
| Glaze | 2022.66 | 0.242304 | 8661.8ms | 1439584 | 40 | 1.08196e+08 | 678758 | 0.0391494 | 1.50218 | 2(Loss) | true |

----
### CitmCatalog Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 10088.2 | 0.0613598 | 6950.76ms | 1439562 | 1280 | 8.92504e+06 | 136087 | 0.0764666 | 0.301138 | 1(Win) | true |
| Glaze | 7204.81 | 0.111062 | 9728.65ms | 1439584 | 2560 | 1.14657e+08 | 190552 | 0.0694393 | 0.421679 | 2(Loss) | true |

----
### Discord Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1404.2 | 0.0362545 | 3826.2ms | 56369 | 4890 | 942007 | 38283.5 | 0.0189285 | 2.16313 | 1(Win) | true |
| Glaze | 1149.26 | 0.0683943 | 4681.17ms | 56369 | 1280 | 1.31006e+06 | 46775.8 | 0.233705 | 2.64317 | 2(Loss) | true |
| Jsonifier (two-stage) | 1047.69 | 0.0611963 | 5134.66ms | 56369 | 2560 | 2.52411e+06 | 51310.9 | 0.0177412 | 2.89969 | 3(Loss) | true |
| simdjson (ondemand) | 772.18 | 0.0249021 | 7034.9ms | 56369 | 4890 | 1.46968e+06 | 69618 | 0.139562 | 3.9347 | 4(Loss) | true |

----
### Discord Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2277.54 | 0.0532015 | 2817.56ms | 56369 | 4890 | 771089 | 23603.4 | 0.0641081 | 1.33307 | 1(Win) | true |
| Glaze | 1881.3 | 0.0548955 | 3330.8ms | 56369 | 4890 | 1.20322e+06 | 28574.7 | 0.123644 | 1.61419 | 2(Loss) | true |
| Jsonifier (two-stage) | 1501.6 | 0.0465384 | 4158.29ms | 56369 | 1280 | 355309 | 35800.3 | 0.128587 | 2.02264 | 3(Loss) | true |
| simdjson (ondemand) | 1030.12 | 0.0620806 | 5667.81ms | 56369 | 1280 | 1.34346e+06 | 52185.7 | 0.0600681 | 2.94895 | 4(Loss) | true |

----
### Discord Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 10465.5 | 0.255342 | 518.561ms | 56369 | 30 | 5160.92 | 5136.67 | 0 | 0.289226 | 1(Win) | true |
| Glaze | 4180.15 | 0.118715 | 1293.93ms | 56369 | 1280 | 298347 | 12860.2 | 0.263563 | 0.725608 | 2(Loss) | true |

----
### Discord Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 10997.8 | 0.0543819 | 492.955ms | 56369 | 4890 | 34553.1 | 4888.04 | 0.0768647 | 0.274582 | 1(Win) | true |
| Glaze | 4644.06 | 0.0793617 | 1164.95ms | 56369 | 2560 | 216047 | 11575.6 | 0.372925 | 0.652219 | 2(Loss) | true |

----
### Discord Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1580.76 | 0.0287225 | 5063.54ms | 83958 | 4890 | 1.03501e+06 | 50651.9 | 0.00449686 | 1.92156 | 1(Win) | true |
| Jsonifier (two-stage) | 1498.24 | 0.0325104 | 5338.66ms | 83958 | 4890 | 1.4761e+06 | 53441.8 | 0.156447 | 2.02765 | 2(Loss) | true |
| Glaze | 1455.15 | 0.0379939 | 5511.24ms | 83958 | 4890 | 2.1372e+06 | 55024.2 | 0.261921 | 2.0877 | 3(Loss) | true |
| simdjson (ondemand) | 1118.36 | 0.0661149 | 7148.1ms | 83958 | 4890 | 1.09565e+07 | 71594.9 | 0.0910524 | 2.71679 | 4(Loss) | true |

----
### Discord Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2266.93 | 0.0321618 | 4011.55ms | 83958 | 2560 | 330345 | 35320.2 | 0.113121 | 1.33981 | 1(Win) | true |
| Glaze | 2173.82 | 0.0687265 | 4149.28ms | 83958 | 1280 | 820234 | 36833.2 | 0.144652 | 1.39725 | 2(Loss) | true |
| Jsonifier (two-stage) | 2077.72 | 0.0609673 | 4321.39ms | 83958 | 2560 | 1.41314e+06 | 38536.8 | 0.00618359 | 1.46183 | 3(Loss) | true |
| simdjson (ondemand) | 1468.66 | 0.0578353 | 5883.32ms | 83958 | 2560 | 2.5451e+06 | 54518 | 0.0656033 | 2.06848 | 4(Loss) | true |

----
### Discord Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 11800.1 | 0.0675096 | 767.132ms | 94370 | 160 | 4241.75 | 7626.88 | 0.073698 | 0.25661 | 1(Win) | true |
| Glaze | 4039.53 | 0.270654 | 2279.54ms | 94370 | 160 | 581773 | 22279.4 | 0.232298 | 0.751391 | 2(Loss) | true |

----
### Discord Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 12356.6 | 0.0508403 | 731.549ms | 94370 | 4890 | 67049.5 | 7283.42 | 0.142557 | 0.244698 | 1(Win) | true |
| Glaze | 4406.89 | 0.0862311 | 2046.48ms | 94370 | 4890 | 1.51649e+06 | 20422.2 | 0.058759 | 0.688375 | 2(Loss) | true |

----
### Github Events Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1084.06 | 0.435021 | 4675.93ms | 53331 | 1280 | 5.33194e+07 | 46916.7 | 0.329456 | 2.80215 | 1(Win) | true |
| Glaze | 1031.05 | 0.227953 | 4969.02ms | 53331 | 320 | 4.04613e+06 | 49328.8 | 0.0633104 | 2.94657 | 2(Loss) | true |
| Jsonifier (two-stage) | 942.629 | 0.417389 | 5426.01ms | 53331 | 640 | 3.24594e+07 | 53955.9 | 0.107033 | 3.22296 | 3(Loss) | true |
| simdjson (ondemand) | 749.988 | 0.150648 | 6906.14ms | 53331 | 80 | 834962 | 67815 | 0.0737844 | 4.0508 | 4(Loss) | true |

----
### Github Events Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1716.94 | 0.0561912 | 3666.55ms | 53331 | 4890 | 1.35486e+06 | 29622.7 | 0.0494883 | 1.76842 | 1(Win) | true |
| Glaze | 1586.97 | 0.232201 | 3927.5ms | 53331 | 80 | 443036 | 32048.8 | 0.0194977 | 1.91371 | 2(Loss) | true |
| Jsonifier (two-stage) | 1368.26 | 0.0568888 | 4432.62ms | 53331 | 2560 | 1.14477e+06 | 37171.6 | 0.000420349 | 2.21986 | 3(Loss) | true |
| simdjson (ondemand) | 982.498 | 0.120322 | 5787.45ms | 53331 | 640 | 2.48292e+06 | 51766.4 | 0.052245 | 3.09205 | 4(Loss) | true |

----
### Github Events Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 11690.8 | 0.128541 | 482.202ms | 58581 | 640 | 24148.7 | 4778.75 | 0.111046 | 0.258584 | 1(Win) | true |
| Glaze | 5081.15 | 0.293953 | 1128.91ms | 58581 | 320 | 334270 | 10995 | 0.336508 | 0.596235 | 2(Loss) | true |

----
### Github Events Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 12365 | 0.125552 | 454.458ms | 58581 | 4890 | 157355 | 4518.16 | 0.177885 | 0.243376 | 1(Win) | true |
| Glaze | 6253.94 | 0.219795 | 884.45ms | 58581 | 2560 | 986921 | 8933.12 | 0.448021 | 0.483231 | 2(Loss) | true |

----
### Github Events Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1167.66 | 0.205024 | 5322.15ms | 65103 | 4890 | 5.81151e+07 | 53172.4 | 0.0298503 | 2.60178 | 1(Win) | true |
| Glaze | 1157.57 | 0.183407 | 5365.5ms | 65103 | 4890 | 4.73207e+07 | 53635.9 | 0.183462 | 2.62447 | 2(Loss) | true |
| Jsonifier (two-stage) | 1112 | 0.172466 | 5594.17ms | 65103 | 4890 | 4.53432e+07 | 55833.9 | 0.031909 | 2.73199 | 3(Loss) | true |
| simdjson (ondemand) | 888.97 | 0.131557 | 6975.3ms | 65103 | 4890 | 4.12826e+07 | 69841.5 | 0.126451 | 3.41736 | 4(Loss) | true |

----
### Github Events Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1735.58 | 0.0528573 | 4284.44ms | 65103 | 4890 | 1.74837e+06 | 35773.2 | 0.0588056 | 1.74971 | 1(Win) | true |
| Glaze | 1706.94 | 0.0809859 | 4340.48ms | 65103 | 1280 | 1.1107e+06 | 36373.4 | 0.203817 | 1.77949 | 2(Loss) | true |
| Jsonifier (two-stage) | 1617.86 | 0.0525429 | 4541.6ms | 65103 | 4890 | 1.98818e+06 | 38376 | 0.0279444 | 1.87679 | 3(Loss) | true |
| simdjson (ondemand) | 1184.78 | 0.105219 | 5824.94ms | 65103 | 1280 | 3.89157e+06 | 52404.1 | 0.0426556 | 2.56402 | 4(Loss) | true |

----
### Github Events Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 11090.5 | 0.160658 | 681.557ms | 78778 | 2560 | 303215 | 6774.14 | 0.120948 | 0.273029 | 1(Win) | true |
| Glaze | 3274.18 | 0.186846 | 2315.77ms | 78778 | 2560 | 4.70555e+06 | 22945.7 | 0.0862365 | 0.927069 | 2(Loss) | true |

----
### Github Events Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 11519.3 | 0.179964 | 653.574ms | 78778 | 2560 | 352674 | 6521.99 | 0.195034 | 0.261528 | 1(Win) | true |
| Glaze | 3661.83 | 0.694857 | 2125.95ms | 78778 | 30 | 609713 | 20516.7 | 0.194584 | 0.828794 | 2(Loss) | true |

----
### Google Maps Response Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1343.45 | 0.178891 | 854.266ms | 11812 | 40 | 9000 | 8385 | 0.0994827 | 2.25623 | 1(Win) | true |
| Jsonifier (two-stage) | 1107.51 | 0.173994 | 1030.46ms | 11812 | 160 | 50111.6 | 10171.2 | 0.0368822 | 2.73868 | 2(Loss) | true |
| Glaze | 944.326 | 0.0785357 | 1197.19ms | 11812 | 4890 | 429187 | 11928.9 | 0.0799093 | 3.2101 | 3(Loss) | true |
| simdjson (ondemand) | 602.693 | 0.134693 | 1874.84ms | 11812 | 1280 | 811252 | 18690.8 | 0.191905 | 5.03642 | 4(Loss) | true |

----
### Google Maps Response Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1510.78 | 0.0793249 | 843.522ms | 11812 | 2560 | 89557.9 | 7456.29 | 0.161619 | 2.00656 | 1(Win) | true |
| Jsonifier (two-stage) | 1262.87 | 0.135982 | 1019.79ms | 11812 | 30 | 4413.79 | 8920 | 0 | 2.40103 | 2(Loss) | true |
| Glaze | 1132 | 0.0790231 | 1099.59ms | 11812 | 1280 | 79154 | 9951.25 | 0.0737428 | 2.67872 | 3(Loss) | true |
| simdjson (ondemand) | 660.478 | 0.0853066 | 1809.85ms | 11812 | 4890 | 1.03515e+06 | 17055.5 | 0.193987 | 4.59563 | 4(Loss) | true |

----
### Google Maps Response Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 10269.2 | 0.219116 | 112.247ms | 11812 | 1280 | 7394.93 | 1096.95 | 0.26421 | 0.290308 | 1(Win) | true |
| Glaze | 3417.26 | 0.170512 | 333.017ms | 11812 | 4890 | 154493 | 3296.44 | 0.104279 | 0.880771 | 2(Loss) | true |

----
### Google Maps Response Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 10537.1 | 0.171045 | 107.165ms | 11812 | 640 | 2139.96 | 1069.06 | 0 | 0.281229 | 1(Win) | true |
| Glaze | 3929.72 | 0.185828 | 291.528ms | 11812 | 640 | 18160.3 | 2866.56 | 0.0762527 | 0.764418 | 2(Loss) | true |

----
### Google Maps Response Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2333.14 | 0.0662799 | 1045.88ms | 25388 | 2560 | 121110 | 10377.4 | 0.239955 | 1.30014 | 1(Win) | true |
| Jsonifier (two-stage) | 2151.69 | 0.250041 | 1135.44ms | 25388 | 160 | 126660 | 11252.5 | 0.0555124 | 1.40993 | 2(Loss) | true |
| Glaze | 1482.47 | 0.0988613 | 1627.5ms | 25388 | 4890 | 1.27481e+06 | 16332.1 | 0.509251 | 2.0475 | 3(Loss) | true |
| simdjson (ondemand) | 1237.28 | 0.106923 | 1959.8ms | 25388 | 2560 | 1.12073e+06 | 19568.6 | 0.136751 | 2.45348 | 4(Loss) | true |

----
### Google Maps Response Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2594.19 | 0.0933058 | 1033.9ms | 25388 | 4890 | 370835 | 9333.13 | 0.0576836 | 1.16894 | 1(Win) | true |
| Jsonifier (two-stage) | 2374.62 | 0.112491 | 1127.94ms | 25388 | 640 | 84194.4 | 10196.1 | 0.0321711 | 1.27684 | 2(Loss) | true |
| Glaze | 1699.91 | 0.0994939 | 1533.98ms | 25388 | 4890 | 981994 | 14243.1 | 0.489332 | 1.78514 | 3(Loss) | true |
| simdjson (ondemand) | 1361.98 | 0.105221 | 1889.3ms | 25388 | 2560 | 895688 | 17776.9 | 0.144159 | 2.22853 | 4(Loss) | true |

----
### Google Maps Response Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 14221.9 | 0.0683329 | 211.828ms | 31235 | 4890 | 10017 | 2094.52 | 0.0255519 | 0.211318 | 1(Win) | true |
| Glaze | 5335.37 | 0.168271 | 561.969ms | 31235 | 1280 | 112975 | 5583.12 | 0.588351 | 0.567116 | 2(Loss) | true |

----
### Google Maps Response Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 16134.3 | 0.303837 | 192.144ms | 31235 | 80 | 2517.41 | 1846.25 | 0.0677507 | 0.184623 | 1(Win) | true |
| Glaze | 6276.94 | 0.22974 | 486.284ms | 31235 | 320 | 38037.2 | 4745.62 | 0.32817 | 0.481406 | 2(Loss) | true |

----
### Instruments Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2189.1 | 0.0870173 | 4719.73ms | 108313 | 4890 | 8.24425e+06 | 47186.3 | 0.131393 | 1.38766 | 1(Win) | true |
| Jsonifier (two-stage) | 1441.92 | 0.0771507 | 7172.31ms | 108313 | 1280 | 3.90993e+06 | 71637.3 | 0.00785143 | 2.10719 | 2(Loss) | true |
| Glaze | 1423.55 | 0.0558696 | 7256.56ms | 108313 | 2560 | 4.20735e+06 | 72561.9 | 0.0407352 | 2.13432 | 3(Loss) | true |
| simdjson (ondemand) | 923.548 | 0.116507 | 5734.49ms | 108313 | 320 | 5.43372e+06 | 111846 | 0.0558491 | 3.29017 | 4(Loss) | true |

----
### Instruments Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2869.62 | 0.0812124 | 3852.94ms | 108313 | 2560 | 2.18775e+06 | 35996.2 | 0.0267969 | 1.05843 | 1(Win) | true |
| Glaze | 1753.52 | 0.0716006 | 6154.35ms | 108313 | 1280 | 2.27711e+06 | 58907.4 | 0.031952 | 1.73255 | 2(Loss) | true |
| Jsonifier (two-stage) | 1700.76 | 0.0339736 | 6341.28ms | 108313 | 4890 | 2.08194e+06 | 60734.9 | 0.00996029 | 1.78635 | 3(Loss) | true |
| simdjson (ondemand) | 1040.27 | 0.136867 | 5241.77ms | 108313 | 80 | 1.47758e+06 | 99296.2 | 0.0541017 | 2.92097 | 4(Loss) | true |

----
### Instruments Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 13042.8 | 0.105489 | 793.76ms | 108313 | 4890 | 341306 | 7919.73 | 0.0988394 | 0.232288 | 1(Win) | true |
| Glaze | 3970.58 | 0.11961 | 2599.99ms | 108313 | 4890 | 4.73473e+06 | 26015.2 | 0.488487 | 0.764729 | 2(Loss) | true |

----
### Instruments Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 13675.3 | 0.0636642 | 758.61ms | 108313 | 2560 | 59199.1 | 7553.4 | 0.177069 | 0.221251 | 1(Win) | true |
| Glaze | 4461.84 | 0.151187 | 2313.98ms | 108313 | 4890 | 5.99063e+06 | 23150.8 | 0.279568 | 0.680062 | 2(Loss) | true |

----
### Instruments Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2548.39 | 0.0536692 | 6871.59ms | 183677 | 2560 | 3.48391e+06 | 68736.6 | 0.0364977 | 1.19225 | 1(Win) | true |
| Jsonifier (two-stage) | 2329.19 | 0.0623446 | 7539.62ms | 183677 | 1280 | 2.8139e+06 | 75205.6 | 0.0116361 | 1.30447 | 2(Loss) | true |
| Glaze | 1858.41 | 0.0684704 | 9443.66ms | 183677 | 2560 | 1.06629e+07 | 94257 | 0.0617875 | 1.63504 | 3(Loss) | true |
| simdjson (ondemand) | 1502.5 | 0.0882811 | 5982.59ms | 183677 | 640 | 6.77945e+06 | 116584 | 0.192755 | 2.02239 | 4(Loss) | true |

----
### Instruments Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3060.84 | 0.0723401 | 5985.45ms | 183677 | 320 | 548450 | 57228.8 | 0.0327525 | 0.992558 | 1(Win) | true |
| Jsonifier (two-stage) | 2736.41 | 0.0337434 | 6666.53ms | 183677 | 4890 | 2.28157e+06 | 64013.8 | 0.112246 | 1.11032 | 2(Loss) | true |
| Glaze | 2191.67 | 0.0456146 | 8257.13ms | 183677 | 2560 | 3.40258e+06 | 79924.5 | 0.0754209 | 1.38637 | 3(Loss) | true |
| simdjson (ondemand) | 1674.69 | 0.0570239 | 5495.15ms | 183677 | 2560 | 9.10743e+06 | 104597 | 0.17838 | 1.81445 | 4(Loss) | true |

----
### Instruments Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 13953 | 0.0931653 | 1462.43ms | 213963 | 4890 | 907743 | 14624.2 | 0.0574197 | 0.217456 | 1(Win) | true |
| Glaze | 4381.72 | 0.336446 | 4701.64ms | 213963 | 320 | 7.85545e+06 | 46568.8 | 0.493634 | 0.693369 | 2(Loss) | true |

----
### Instruments Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 14257.5 | 0.136722 | 1433.88ms | 213963 | 2560 | 980187 | 14311.9 | 0.0714586 | 0.212496 | 1(Win) | true |
| Glaze | 5142.42 | 0.170865 | 4056.36ms | 213963 | 1280 | 5.88383e+06 | 39679.9 | 0.920948 | 0.590472 | 2(Loss) | true |

----
### Marine IK Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 698.014 | 0.358405 | 7761.93ms | 1834197 | 160 | 1.29072e+10 | 2.506e+06 | 0.0445481 | 4.354 | 1(Win) | true |
| Jsonifier (two-stage) | 605.016 | 0.231871 | 8974.49ms | 1834197 | 160 | 7.19071e+09 | 2.89121e+06 | 0.155171 | 5.02327 | 2(Loss) | true |
| Glaze | 317.288 | 0.248068 | 8340.97ms | 1834197 | 80 | 1.49629e+10 | 5.51306e+06 | 0.269201 | 9.5792 | 3(Loss) | true |
| simdjson (ondemand) | 204.378 | 0.364072 | 5992.67ms | 1834197 | 30 | 2.91286e+10 | 8.5588e+06 | 0.167281 | 14.8716 | 4(Loss) | true |

----
### Marine IK Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 793.633 | 0.226012 | 7715.74ms | 1834197 | 160 | 3.97041e+09 | 2.20408e+06 | 0.574502 | 3.8294 | 1(Win) | true |
| Jsonifier (two-stage) | 675.299 | 0.10308 | 8945.33ms | 1834197 | 30 | 2.13879e+08 | 2.5903e+06 | 0.0317752 | 4.50042 | 2(Loss) | true |
| Glaze | 335.34 | 0.0681171 | 8289.29ms | 1834197 | 40 | 5.05003e+08 | 5.21628e+06 | 0.537392 | 9.06355 | 3(Loss) | true |
| simdjson (ondemand) | 213.434 | 0.0946253 | 5957.83ms | 1834197 | 30 | 1.80428e+09 | 8.19565e+06 | 0.365076 | 14.2405 | 4(Loss) | true |

----
### Marine IK Reverse Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1426.4 | 0.050357 | 8089.06ms | 1922245 | 320 | 1.34031e+08 | 1.28519e+06 | 0.047101 | 2.13039 | 1(Win) | true |
| Glaze | 676.132 | 0.100608 | 8024.67ms | 1833577 | 40 | 2.70806e+08 | 2.58624e+06 | 0.122529 | 4.4949 | 2(Loss) | true |

----
### Marine IK Reverse Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1753.11 | 0.0466736 | 6583.5ms | 1922245 | 320 | 7.62239e+07 | 1.04568e+06 | 0.0654008 | 1.73341 | 1(Win) | true |
| Glaze | 734.477 | 0.0863128 | 7396.13ms | 1833577 | 160 | 6.75636e+08 | 2.38079e+06 | 0.0675126 | 4.1381 | 2(Loss) | true |

----
### Marine IK Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 2195.53 | 0.134272 | 9958.13ms | 7351818 | 30 | 5.51572e+08 | 3.19342e+06 | 0.0972735 | 1.38426 | 1(Win) | true |
| Jsonifier | 2060.34 | 0.113855 | 5150.4ms | 7351818 | 30 | 4.5034e+08 | 3.40295e+06 | 0.00597556 | 1.47511 | 2(Loss) | true |
| Glaze | 1110.9 | 0.419506 | 9457.01ms | 7351818 | 40 | 2.80398e+10 | 6.31131e+06 | 0.0443583 | 2.73593 | 3(Loss) | true |
| simdjson (ondemand) | 706.829 | 0.270935 | 6970.79ms | 7351818 | 40 | 2.88902e+10 | 9.91928e+06 | 0.015103 | 4.30005 | 4(Loss) | true |

----
### Marine IK Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 2429.58 | 0.0848857 | 9944.82ms | 7351818 | 40 | 2.40025e+08 | 2.88578e+06 | 0.41998 | 1.2509 | 1(Win) | true |
| Jsonifier | 2231.65 | 0.108597 | 5159.27ms | 7351818 | 40 | 4.65623e+08 | 3.14173e+06 | 0.00559701 | 1.36186 | 2(Loss) | true |
| Glaze | 1173.39 | 0.366875 | 9400.45ms | 7351818 | 30 | 1.44167e+10 | 5.97522e+06 | 0.0383103 | 2.59021 | 3(Loss) | true |
| simdjson (ondemand) | 715.631 | 0.397506 | 6894.58ms | 7351818 | 30 | 4.55009e+10 | 9.79728e+06 | 1.31002 | 4.24691 | 4(Loss) | true |

----
### Marine IK Reverse Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3543.95 | 0.112629 | 8393.33ms | 10018896 | 40 | 3.68827e+08 | 2.69608e+06 | 0.0209298 | 0.857563 | 1(Win) | true |
| Glaze | 1853.12 | 0.371613 | 7564.06ms | 9930228 | 40 | 1.44262e+10 | 5.1104e+06 | 0.0198328 | 1.64002 | 2(Loss) | true |

----
### Marine IK Reverse Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 6187.95 | 0.0638875 | 9755.73ms | 10018896 | 320 | 3.11407e+08 | 1.54409e+06 | 0.0714724 | 0.491062 | 1(Win) | true |
| Glaze | 3334.98 | 0.195344 | 8861ms | 9930228 | 40 | 1.23082e+09 | 2.83966e+06 | 0.0390458 | 0.911274 | 2(Loss) | true |

----
### Marine IK Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 733.588 | 0.162357 | 7424.57ms | 1834197 | 160 | 2.39802e+09 | 2.38448e+06 | 0.43005 | 4.14285 | 1(Win) | true |
| Jsonifier (two-stage) | 629.767 | 0.118093 | 8648.3ms | 1834197 | 30 | 3.22774e+08 | 2.77758e+06 | 0.00743999 | 4.82577 | 2(Loss) | true |
| simdjson (ondemand) | 361.232 | 0.402292 | 7251.97ms | 1834197 | 80 | 3.03594e+10 | 4.84239e+06 | 0.138993 | 8.41372 | 3(Loss) | true |
| Glaze | 321.318 | 0.091675 | 8222.04ms | 1834197 | 40 | 9.96284e+08 | 5.44391e+06 | 0.61564 | 9.45903 | 4(Loss) | true |

----
### Marine IK Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 831.468 | 0.129267 | 7409.25ms | 1834197 | 30 | 2.2187e+08 | 2.10378e+06 | 0.0739391 | 3.6551 | 1(Win) | true |
| Jsonifier (two-stage) | 699.499 | 0.0808368 | 8654.14ms | 1834197 | 40 | 1.63454e+08 | 2.50068e+06 | 0.32121 | 4.34471 | 2(Loss) | true |
| simdjson (ondemand) | 371.387 | 0.180107 | 7516.78ms | 1834197 | 80 | 5.75693e+09 | 4.70998e+06 | 0.222336 | 8.18368 | 3(Loss) | true |
| Glaze | 334.713 | 0.553377 | 8217.38ms | 1834197 | 30 | 2.50905e+10 | 5.22605e+06 | 0.197799 | 9.08042 | 4(Loss) | true |

----
### Marine IK Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1421.78 | 0.12918 | 8130.35ms | 1922245 | 40 | 1.1097e+08 | 1.28936e+06 | 0.0122815 | 2.1373 | 1(Win) | true |
| Glaze | 598.663 | 0.142149 | 9087.5ms | 1833577 | 30 | 5.17179e+08 | 2.9209e+06 | 0.0398121 | 5.07662 | 2(Loss) | true |

----
### Marine IK Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1765.33 | 0.115194 | 6539.11ms | 1922245 | 80 | 1.14476e+08 | 1.03844e+06 | 0.110021 | 1.7214 | 1(Win) | true |
| Glaze | 736.475 | 0.12492 | 7350.06ms | 1833577 | 160 | 1.40756e+09 | 2.37433e+06 | 0.185184 | 4.12673 | 2(Loss) | true |

----
### Marine IK Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 2256.25 | 0.0841357 | 9698.81ms | 7351818 | 40 | 2.73425e+08 | 3.10748e+06 | 0.200617 | 1.34699 | 1(Win) | true |
| Jsonifier | 2163.26 | 0.0804247 | 10093.8ms | 7351818 | 30 | 2.03833e+08 | 3.24106e+06 | 0.0391694 | 1.40491 | 2(Loss) | true |
| simdjson (ondemand) | 1314.23 | 0.423497 | 7983.94ms | 7351818 | 80 | 4.08352e+10 | 5.33484e+06 | 0.195639 | 2.31259 | 3(Loss) | true |
| Glaze | 1127.51 | 0.364763 | 9361.29ms | 7351818 | 40 | 2.05792e+10 | 6.21834e+06 | 0.0305723 | 2.6956 | 4(Loss) | true |

----
### Marine IK Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 2465.77 | 0.469517 | 9736.17ms | 7351818 | 40 | 7.12932e+09 | 2.84343e+06 | 0.0357714 | 1.23253 | 1(Win) | true |
| Jsonifier | 2356.68 | 0.319886 | 10080.6ms | 7351818 | 80 | 7.24553e+09 | 2.97505e+06 | 0.0338535 | 1.2896 | 2(Loss) | true |
| simdjson (ondemand) | 1415.32 | 0.151282 | 7858.05ms | 7351818 | 30 | 1.68491e+09 | 4.95381e+06 | 0.153316 | 2.1474 | 3(Loss) | true |
| Glaze | 1185.8 | 0.338965 | 9330.88ms | 7351818 | 40 | 1.6067e+10 | 5.91265e+06 | 0.537114 | 2.5631 | 4(Loss) | true |

----
### Marine IK Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3447.15 | 0.105264 | 8563.74ms | 10018896 | 160 | 1.36206e+09 | 2.77178e+06 | 1.13632 | 0.88158 | 1(Win) | true |
| Glaze | 1296.28 | 0.0841781 | 5111.94ms | 9930228 | 30 | 1.1346e+09 | 7.3057e+06 | 0.280429 | 2.34468 | 2(Loss) | true |

----
### Marine IK Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 6163.66 | 0.066688 | 5002.28ms | 10018896 | 30 | 3.20612e+07 | 1.55018e+06 | 0.32108 | 0.492977 | 1(Win) | true |
| Glaze | 3296.04 | 0.292037 | 8891.44ms | 9930228 | 80 | 5.63246e+09 | 2.8732e+06 | 0.074319 | 0.922039 | 2(Loss) | true |

----
### Random Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Random%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Random%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 948.481 | 0.11813 | 5965.59ms | 461466 | 40 | 1.20171e+07 | 463992 | 0.160281 | 3.20424 | 1(Win) | true |
| Jsonifier (two-stage) | 758.528 | 0.148198 | 7378.01ms | 461466 | 80 | 5.91439e+07 | 580188 | 0.0992042 | 4.00663 | 2(Loss) | true |
| Glaze | 729.099 | 0.388643 | 7624.74ms | 461466 | 160 | 8.805e+08 | 603606 | 0.0156328 | 4.16837 | 3(Loss) | true |
| simdjson (ondemand) | 591.728 | 0.103178 | 9444.05ms | 461466 | 640 | 3.76872e+08 | 743734 | 0.00245797 | 5.13605 | 4(Loss) | true |

----
### Random Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Random%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Random%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1411.78 | 0.0414415 | 10033.3ms | 461466 | 320 | 5.34033e+06 | 311727 | 0.0129337 | 2.15274 | 1(Win) | true |
| Jsonifier (two-stage) | 1036.49 | 0.0603441 | 6432.89ms | 461466 | 320 | 2.10071e+07 | 424593 | 0.0420432 | 2.93217 | 2(Loss) | true |
| Glaze | 982.211 | 0.0410201 | 6727.27ms | 461466 | 640 | 2.16194e+07 | 448059 | 0.212584 | 3.09429 | 3(Loss) | true |
| simdjson (ondemand) | 750.676 | 0.0706214 | 8452.07ms | 461466 | 640 | 1.09705e+08 | 586256 | 0.0417014 | 4.04863 | 4(Loss) | true |

----
### Random Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Random%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Random%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3893.03 | 0.0653391 | 5796.79ms | 461466 | 2560 | 1.39666e+07 | 113045 | 0.226442 | 0.779882 | 1(Win) | true |
| Glaze | 3025.45 | 0.098668 | 7451.07ms | 461466 | 1280 | 2.63671e+07 | 145462 | 0.0527672 | 1.00439 | 2(Loss) | true |

----
### Random Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Random%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Random%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 10684.4 | 0.0311022 | 4120.79ms | 461466 | 2560 | 420145 | 41189.8 | 0.0517534 | 0.284155 | 1(Win) | true |
| Glaze | 3248.92 | 0.0695813 | 6911.17ms | 461466 | 2560 | 2.27419e+07 | 135457 | 0.246852 | 0.935248 | 2(Loss) | true |

----
### Random Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Random%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Random%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1290.6 | 0.0744058 | 6876.42ms | 728486 | 160 | 2.5668e+07 | 538306 | 0.118451 | 2.35451 | 1(Win) | true |
| Jsonifier (two-stage) | 1125.5 | 0.133067 | 7853.98ms | 728486 | 320 | 2.15896e+08 | 617272 | 0.0152361 | 2.70023 | 2(Loss) | true |
| Glaze | 982.5 | 0.212627 | 8959.43ms | 728486 | 320 | 7.23379e+08 | 707113 | 0.0753819 | 3.09319 | 3(Loss) | true |
| simdjson (ondemand) | 900.146 | 0.0874109 | 9811.53ms | 728486 | 640 | 2.91292e+08 | 771807 | 0.225893 | 3.37622 | 4(Loss) | true |

----
### Random Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Random%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Random%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1811.66 | 0.0867644 | 5976.85ms | 728486 | 80 | 8.85648e+06 | 383481 | 0.25457 | 1.67747 | 1(Win) | true |
| Jsonifier (two-stage) | 1513.12 | 0.0294668 | 6888.78ms | 728486 | 640 | 1.17151e+07 | 459144 | 0.181869 | 2.00851 | 2(Loss) | true |
| Glaze | 1260.87 | 0.0468217 | 8056.64ms | 728486 | 320 | 2.12983e+07 | 550998 | 0.129031 | 2.41041 | 3(Loss) | true |
| simdjson (ondemand) | 1127.3 | 0.0468854 | 8866.77ms | 728486 | 640 | 5.34345e+07 | 616287 | 0.190462 | 2.69594 | 4(Loss) | true |

----
### Random Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Random%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Random%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 4289.92 | 0.0940201 | 9533.14ms | 837491 | 640 | 1.96103e+07 | 186179 | 0.183207 | 0.70787 | 1(Win) | true |
| Glaze | 2224.8 | 0.0703489 | 9208.82ms | 837491 | 1280 | 8.164e+07 | 358996 | 0.161019 | 1.3652 | 2(Loss) | true |

----
### Random Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Random%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Random%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 12761.4 | 0.0472503 | 6273.76ms | 837491 | 640 | 559694 | 62586.6 | 0.0808226 | 0.238029 | 1(Win) | true |
| Glaze | 4444.39 | 0.237248 | 9257.25ms | 837491 | 160 | 2.90844e+07 | 179708 | 0.0580466 | 0.68368 | 2(Loss) | true |

----
### Twitter Partial Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Partial%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Partial%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 7109.42 | 0.050551 | 6269.86ms | 466906 | 2560 | 2.5662e+06 | 62631.9 | 0.0506688 | 0.427363 | 1(Win) | true |
| Jsonifier (two-stage) | 7099.22 | 0.0444038 | 6278.27ms | 466906 | 4890 | 3.79303e+06 | 62721.8 | 0.0186107 | 0.427967 | 2(Loss) | true |
| simdjson (ondemand) | 4308.66 | 0.0378086 | 5283.2ms | 466906 | 2560 | 3.90838e+06 | 103345 | 0.0265652 | 0.705246 | 3(Loss) | true |
| Glaze | 2930.1 | 0.131492 | 7807.82ms | 466906 | 2560 | 1.0222e+08 | 151966 | 0.0480447 | 1.03716 | 4(Loss) | true |

----
### Twitter Partial Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Partial%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Partial%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier STATISTICAL TIE | 7392.82 | 0.0338402 | 6153.86ms | 466906 | 4890 | 2.03148e+06 | 60230.9 | 0.0161537 | 0.41096 | 1(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 7385.89 | 0.0555311 | 6164.43ms | 466906 | 2560 | 2.86923e+06 | 60287.5 | 0.00110151 | 0.411349 | 1(Tie) | true |
| simdjson (ondemand) | 4465.3 | 0.0335618 | 5161.18ms | 466906 | 1280 | 1.4337e+06 | 99719.1 | 0.0262525 | 0.680495 | 3(Loss) | true |
| Glaze | 3077.52 | 0.285549 | 7631.71ms | 466906 | 160 | 2.73112e+07 | 144687 | 0.285576 | 0.98737 | 4(Loss) | true |

----
### Twitter Partial Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Partial%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Partial%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier STATISTICAL TIE | 8196.22 | 0.0901016 | 7351.29ms | 631514 | 4890 | 2.14345e+07 | 73480.1 | 0.0500264 | 0.370707 | 1(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 8185.87 | 0.0841052 | 7361.47ms | 631514 | 2560 | 9.80218e+06 | 73573 | 0.0895417 | 0.371164 | 1(Tie) | true |
| simdjson (ondemand) | 5261.16 | 0.126901 | 5857.52ms | 631514 | 40 | 844096 | 114472 | 0.00800839 | 0.577624 | 3(Loss) | true |
| Glaze | 3637.85 | 0.0751799 | 8466.2ms | 631514 | 1280 | 1.98285e+07 | 165553 | 0.123697 | 0.835394 | 4(Loss) | true |

----
### Twitter Partial Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Partial%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Partial%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 8541.46 | 0.205843 | 7240.9ms | 631514 | 30 | 631966 | 70510 | 0.146337 | 0.355691 | 1(Win) | true |
| Jsonifier | 8502.52 | 0.0675733 | 7235.41ms | 631514 | 2560 | 5.8649e+06 | 70832.9 | 0.131368 | 0.357325 | 2(Loss) | true |
| simdjson (ondemand) | 5428.28 | 0.111603 | 5744.12ms | 631514 | 640 | 9.81242e+06 | 110948 | 0.0442406 | 0.559778 | 3(Loss) | true |
| Glaze | 3748.13 | 0.150668 | 8316.27ms | 631514 | 320 | 1.87556e+07 | 160682 | 0.0439725 | 0.810754 | 4(Loss) | true |

----
### Twitter Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1459.25 | 0.317901 | 7796.96ms | 466906 | 1280 | 1.20447e+09 | 305141 | 0.14169 | 2.0824 | 1(Win) | true |
| Glaze | 1248.32 | 0.171348 | 9329.06ms | 466906 | 30 | 1.12069e+07 | 356700 | 0.216333 | 2.43445 | 2(Loss) | true |
| Jsonifier (two-stage) | 1130.36 | 0.365187 | 5010.7ms | 466906 | 640 | 1.32445e+09 | 393925 | 0.178135 | 2.68841 | 3(Loss) | true |
| simdjson (ondemand) | 960.787 | 0.267927 | 5902ms | 466906 | 640 | 9.86773e+08 | 463450 | 0.0349068 | 3.16305 | 4(Loss) | true |

----
### Twitter Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2286.02 | 0.0720885 | 5883.3ms | 466906 | 1280 | 2.52372e+07 | 194782 | 0.0334797 | 1.32937 | 1(Win) | true |
| Glaze | 1765.54 | 0.0460207 | 7360.21ms | 466906 | 1280 | 1.72433e+07 | 252205 | 0.0591388 | 1.72136 | 2(Loss) | true |
| Jsonifier (two-stage) | 1598.72 | 0.0607418 | 8057.26ms | 466906 | 320 | 9.15886e+06 | 278521 | 0.0797253 | 1.90095 | 3(Loss) | true |
| simdjson (ondemand) | 1272.93 | 0.108923 | 9673.55ms | 466906 | 1280 | 1.85825e+08 | 349805 | 0.179103 | 2.38753 | 4(Loss) | true |

----
### Twitter Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Glaze | 4797.82 | 0.716923 | 9460.45ms | 475954 | 640 | 2.9442e+08 | 94606.6 | 0.425931 | 0.633282 | 1(Win) | true |
| Jsonifier | 3878.15 | 0.279587 | 5925.1ms | 475954 | 640 | 6.8532e+07 | 117042 | 1.38735 | 0.782767 | 2(Loss) | true |

----
### Twitter Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 14241.1 | 0.0516696 | 3188.14ms | 475954 | 2560 | 694305 | 31872.8 | 0.0844932 | 0.213042 | 1(Win) | true |
| Glaze | 5929.33 | 0.725015 | 8338.11ms | 475954 | 80 | 2.46435e+07 | 76552.5 | 1.39117 | 0.512377 | 2(Loss) | true |

----
### Twitter Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1581.55 | 0.241145 | 9733.2ms | 631514 | 1280 | 1.07937e+09 | 380804 | 0.12544 | 1.92144 | 1(Win) | true |
| Glaze STATISTICAL TIE | 1443.43 | 0.167863 | 5300.56ms | 631514 | 80 | 3.92445e+07 | 417242 | 0.267344 | 2.10548 | 2(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 1434.05 | 0.440944 | 5351.14ms | 631514 | 320 | 1.09737e+09 | 419969 | 0.259463 | 2.11908 | 2(Tie) | true |
| simdjson (ondemand) | 1246.39 | 0.2939 | 6142.76ms | 631514 | 640 | 1.29074e+09 | 483203 | 0.114375 | 2.43815 | 4(Loss) | true |

----
### Twitter Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2238.25 | 0.0376146 | 7791.87ms | 631514 | 1280 | 1.31121e+07 | 269076 | 0.133728 | 1.35779 | 1(Win) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 1970.86 | 0.0565535 | 8751.77ms | 631514 | 1280 | 3.82281e+07 | 305581 | 0.00120162 | 1.54201 | 2(Tie) | true |
| Glaze STATISTICAL TIE | 1969.16 | 0.0442972 | 8736.26ms | 631514 | 1280 | 2.34946e+07 | 305846 | 0.149835 | 1.54339 | 2(Tie) | true |
| simdjson (ondemand) | 1635.87 | 0.1274 | 5055.47ms | 631514 | 640 | 1.40796e+08 | 368159 | 0.0678594 | 1.85772 | 4(Loss) | true |

----
### Twitter Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 4326.71 | 0.318687 | 8299.64ms | 716365 | 160 | 4.05138e+07 | 157898 | 0.0471254 | 0.701873 | 1(Win) | true |
| Glaze | 1748.68 | 0.225067 | 9960.48ms | 716365 | 320 | 2.47411e+08 | 390682 | 0.185548 | 1.73704 | 2(Loss) | true |

----
### Twitter Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 13581.6 | 0.0411764 | 5046.28ms | 716365 | 4890 | 2.09783e+06 | 50301.6 | 0.077683 | 0.223668 | 1(Win) | true |
| Glaze | 3271.56 | 0.297047 | 5301.08ms | 716365 | 1280 | 4.92516e+08 | 208824 | 0.26731 | 0.928937 | 2(Loss) | true |

----
### Apache Builds Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1469.58 | 0.0844712 | 172.578ms | 2632 | 4890 | 10179.1 | 1708.02 | 0.495599 | 2.04686 | 1(Win) | true |
| Jsonifier (two-stage) | 1241.49 | 0.0879663 | 205.08ms | 2632 | 4890 | 15467.7 | 2021.82 | 0.0436699 | 2.42735 | 2(Loss) | true |
| Glaze | 1054.1 | 0.316361 | 243.468ms | 2632 | 160 | 9080.19 | 2381.25 | 0.052521 | 2.86686 | 3(Loss) | true |
| simdjson (ondemand) | 863.854 | 0.0933235 | 293.134ms | 2632 | 4890 | 35956.9 | 2905.66 | 0.456486 | 3.49451 | 4(Loss) | true |

----
### Apache Builds Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1974.37 | 0.21187 | 153.911ms | 2632 | 1280 | 9286.74 | 1271.33 | 0.0429975 | 1.50995 | 1(Win) | true |
| Glaze | 1819.36 | 0.144869 | 164.738ms | 2632 | 2560 | 10226.5 | 1379.65 | 0.258317 | 1.64673 | 2(Loss) | true |
| Jsonifier (two-stage) | 1595.67 | 0.207011 | 185.873ms | 2632 | 1280 | 13573.2 | 1573.05 | 0.194068 | 1.8832 | 3(Loss) | true |
| simdjson (ondemand) | 1175.12 | 0.110808 | 245.706ms | 2632 | 2560 | 14341.3 | 2136.02 | 0.190553 | 2.55629 | 4(Loss) | true |

----
### Apache Builds Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 8631.07 | 0.27506 | 31.1179ms | 2632 | 4890 | 3129.01 | 290.818 | 0.174121 | 0.329745 | 1(Win) | true |
| Glaze | 3632.08 | 0.11827 | 71.0814ms | 2632 | 4890 | 3266.77 | 691.084 | 0.215756 | 0.81354 | 2(Loss) | true |

----
### Apache Builds Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 11056.9 | 0.366189 | 25.5023ms | 2632 | 4890 | 3379.3 | 227.014 | 0.0246609 | 0.25278 | 1(Win) | true |
| Glaze | 4214.62 | 0.112822 | 62.0058ms | 2632 | 4890 | 2207.75 | 595.562 | 0.0222839 | 0.699084 | 2(Loss) | true |

----
### Apache Builds Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1620.87 | 0.183778 | 201.775ms | 3370 | 320 | 4249.12 | 1982.81 | 0.173666 | 1.85969 | 1(Win) | true |
| Jsonifier (two-stage) | 1503.96 | 0.157317 | 217.2ms | 3370 | 1280 | 14466.1 | 2136.95 | 0.0182762 | 2.00192 | 2(Loss) | true |
| Glaze | 1185.4 | 0.457805 | 271.754ms | 3370 | 2560 | 394392 | 2711.21 | 0.232504 | 2.54559 | 3(Loss) | true |
| simdjson (ondemand) | 1064.1 | 0.137437 | 304.802ms | 3370 | 2560 | 44110.1 | 3020.27 | 0.0271528 | 2.83712 | 4(Loss) | true |

----
### Apache Builds Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2077.58 | 0.128454 | 183.336ms | 3370 | 4890 | 19308.4 | 1546.93 | 0.226444 | 1.44543 | 1(Win) | true |
| Glaze | 1959.59 | 0.144253 | 190.834ms | 3370 | 2560 | 14329 | 1640.08 | 0.0381225 | 1.53189 | 2(Loss) | true |
| Jsonifier (two-stage) | 1890.31 | 0.0858471 | 199.595ms | 3370 | 4890 | 10417.2 | 1700.18 | 0.2093 | 1.5906 | 3(Loss) | true |
| simdjson (ondemand) | 1509.75 | 0.239207 | 248.729ms | 3370 | 80 | 2074.37 | 2128.75 | 0.0587544 | 1.99597 | 4(Loss) | true |

----
### Apache Builds Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 9895.46 | 0.461523 | 37.0919ms | 3643 | 1280 | 3360.8 | 351.094 | 0.177699 | 0.291843 | 1(Win) | true |
| Glaze | 3720.72 | 0.424865 | 96.4998ms | 3682 | 640 | 10289.5 | 943.75 | 0.0662691 | 0.800111 | 2(Loss) | true |

----
### Apache Builds Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 11590.3 | 0.249197 | 32.6908ms | 3643 | 4890 | 2728.51 | 299.755 | 0.0948081 | 0.245912 | 1(Win) | true |
| Glaze | 4435.63 | 0.366492 | 82.3589ms | 3682 | 1280 | 10774.5 | 791.641 | 1.57378 | 0.671096 | 2(Loss) | true |

----
### Canada Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 622.76 | 0.0844723 | 711.589ms | 4630 | 2560 | 91831.1 | 7090.23 | 0.00550903 | 4.86749 | 1(Win) | true |
| Jsonifier (two-stage) | 575.106 | 0.092755 | 769.565ms | 4630 | 4890 | 247999 | 7677.73 | 0.219197 | 5.27112 | 2(Loss) | true |
| simdjson (ondemand) | 355.428 | 0.0573182 | 1245.41ms | 4630 | 2560 | 129803 | 12423.1 | 0.132829 | 8.53558 | 3(Loss) | true |
| Glaze | 338.018 | 0.0813124 | 1311.15ms | 4630 | 1280 | 144413 | 13063 | 0.0550522 | 8.97688 | 4(Loss) | true |

----
### Canada Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 781.869 | 0.0897944 | 702.736ms | 4630 | 2560 | 65831.4 | 5647.38 | 0.0573775 | 3.87531 | 1(Win) | true |
| Jsonifier (two-stage) | 706.623 | 0.112033 | 764.692ms | 4630 | 4890 | 239656 | 6248.75 | 0.0143349 | 4.28732 | 2(Loss) | true |
| simdjson (ondemand) | 392.4 | 0.108448 | 1265.16ms | 4630 | 4890 | 728205 | 11252.6 | 0.00658337 | 7.72925 | 3(Loss) | true |
| Glaze | 374.559 | 0.0402845 | 1314.38ms | 4630 | 4890 | 110282 | 11788.6 | 0.0306116 | 8.10136 | 4(Loss) | true |

----
### Canada Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1634.62 | 0.133722 | 273.733ms | 4630 | 2560 | 33402.1 | 2701.25 | 0.0346941 | 1.84462 | 1(Win) | true |
| Glaze | 1150.55 | 0.099277 | 385.515ms | 4630 | 2560 | 37160.9 | 3837.73 | 0.0814946 | 2.62925 | 2(Loss) | true |

----
### Canada Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1664.46 | 0.200137 | 272.305ms | 4630 | 320 | 9020.28 | 2652.81 | 0.105907 | 1.80178 | 1(Win) | true |
| Glaze | 1251.02 | 0.191029 | 356.088ms | 4630 | 1280 | 58189 | 3529.53 | 0.0221298 | 2.41184 | 2(Loss) | true |

----
### Canada Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 1383.65 | 0.138758 | 802.579ms | 11579 | 2560 | 313941 | 7980.78 | 0.214898 | 2.19104 | 1(Win) | true |
| Jsonifier | 1353.61 | 0.11576 | 818.215ms | 11579 | 4890 | 436093 | 8157.89 | 0.0215893 | 2.23998 | 2(Loss) | true |
| simdjson (ondemand) | 855.683 | 0.0802598 | 1299.3ms | 11579 | 80 | 8582.28 | 12905 | 0.0775494 | 3.54537 | 3(Loss) | true |
| Glaze | 749.874 | 0.116784 | 1473.13ms | 11579 | 2560 | 757131 | 14725.9 | 0.196681 | 4.04754 | 4(Loss) | true |

----
### Canada Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1653.84 | 0.0597191 | 810.571ms | 11579 | 4890 | 77748.5 | 6676.95 | 0.0175504 | 1.83268 | 1(Win) | true |
| Jsonifier (two-stage) | 1644.89 | 0.128802 | 807.782ms | 11579 | 640 | 47851.5 | 6713.28 | 0.0861908 | 1.84211 | 2(Loss) | true |
| simdjson (ondemand) | 943.825 | 0.0777121 | 1313.02ms | 11579 | 4890 | 404246 | 11699.8 | 0.0224272 | 3.21442 | 3(Loss) | true |
| Glaze | 833.768 | 0.0662444 | 1456.88ms | 11579 | 4890 | 376409 | 13244.2 | 0.189665 | 3.63962 | 4(Loss) | true |

----
### Canada Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 4146.08 | 0.378838 | 351.631ms | 14795 | 160 | 26593.9 | 3403.12 | 0.0551268 | 0.727692 | 1(Win) | true |
| Glaze | 2917.26 | 0.254938 | 484.877ms | 14795 | 2560 | 389215 | 4836.6 | 0.0234271 | 1.03706 | 2(Loss) | true |

----
### Canada Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3959.03 | 0.485428 | 357.544ms | 14795 | 2560 | 766200 | 3563.91 | 0.0284894 | 0.758644 | 1(Win) | true |
| Glaze | 3225.98 | 0.0847747 | 440.322ms | 14795 | 160 | 2199.69 | 4373.75 | 0.0856653 | 0.937827 | 2(Loss) | true |

----
### CitmCatalog Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 836.418 | 0.0774677 | 370.199ms | 3223 | 4890 | 39630 | 3674.83 | 0.25071 | 3.60982 | 1(Win) | true |
| Jsonifier (two-stage) | 697.415 | 0.110305 | 442.099ms | 3223 | 2560 | 60502.1 | 4407.27 | 0.00531821 | 4.33588 | 2(Loss) | true |
| Glaze | 656.58 | 0.098856 | 471.063ms | 3223 | 2560 | 54826.6 | 4681.37 | 0.0459144 | 4.61061 | 3(Loss) | true |
| simdjson (ondemand) | 538.811 | 0.173962 | 572.98ms | 3223 | 4890 | 481579 | 5704.58 | 0.117457 | 5.61958 | 4(Loss) | true |

----
### CitmCatalog Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1155.52 | 0.42139 | 339.732ms | 3223 | 40 | 5025.64 | 2660 | 0 | 2.61253 | 1(Win) | true |
| Jsonifier (two-stage) | 893.637 | 0.0809658 | 417.473ms | 3223 | 4890 | 37923.7 | 3439.53 | 0.0135837 | 3.37809 | 2(Loss) | true |
| Glaze | 838.35 | 0.0681912 | 427.157ms | 3223 | 4890 | 30565.8 | 3666.36 | 0.0278917 | 3.60562 | 3(Loss) | true |
| simdjson (ondemand) | 714.455 | 0.0982395 | 486.356ms | 3223 | 2560 | 45728.1 | 4302.15 | 0.129672 | 4.23486 | 4(Loss) | true |

----
### CitmCatalog Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 6688.18 | 0.203921 | 48.696ms | 3223 | 4890 | 4294.76 | 459.571 | 0.486899 | 0.436379 | 1(Win) | true |
| Glaze | 3100.82 | 0.320718 | 94.4022ms | 3223 | 80 | 808.544 | 991.25 | 0.626566 | 0.948181 | 2(Loss) | true |

----
### CitmCatalog Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 6973.35 | 0.205259 | 46.1697ms | 3223 | 4890 | 4002.67 | 440.777 | 0.00980363 | 0.41699 | 1(Win) | true |
| Glaze | 3999.99 | 0.181932 | 77.9128ms | 3223 | 4890 | 9557.14 | 768.425 | 0.0777713 | 0.741148 | 2(Loss) | true |

----
### CitmCatalog Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 1212.04 | 0.0985977 | 462.805ms | 5839 | 2560 | 52531.4 | 4594.34 | 0.029767 | 2.49485 | 1(Win) | true |
| Jsonifier | 1203.98 | 0.0601795 | 465.508ms | 5839 | 4890 | 37883.2 | 4625.09 | 0.0247994 | 2.51129 | 2(Loss) | true |
| Glaze | 991.989 | 0.0848228 | 565.343ms | 5839 | 2560 | 58040.3 | 5613.48 | 0.158212 | 3.05292 | 3(Loss) | true |
| simdjson (ondemand) | 949.554 | 0.102265 | 591.326ms | 5839 | 2560 | 92072.6 | 5864.34 | 0.0605786 | 3.18839 | 4(Loss) | true |

----
### CitmCatalog Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1556.2 | 0.113403 | 430.508ms | 5839 | 2560 | 42154.1 | 3578.28 | 0.00655036 | 1.94017 | 1(Win) | true |
| Jsonifier (two-stage) | 1547.39 | 0.156863 | 432.489ms | 5839 | 4890 | 155821 | 3598.65 | 0.23235 | 1.95047 | 2(Loss) | true |
| simdjson (ondemand) | 1248.54 | 0.270778 | 504.767ms | 5839 | 320 | 46670.8 | 4460 | 0.0140154 | 2.42225 | 3(Loss) | true |
| Glaze | 1218.45 | 0.0675346 | 519.9ms | 5839 | 4890 | 46582.3 | 4570.14 | 0.243047 | 2.48433 | 4(Loss) | true |

----
### CitmCatalog Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 8165.48 | 0.223886 | 83.3669ms | 6938 | 320 | 1053.19 | 810.312 | 0.0385505 | 0.363431 | 1(Win) | true |
| Glaze | 4187.5 | 0.149751 | 161.146ms | 6960 | 4890 | 27552.3 | 1585.09 | 0.0699281 | 0.716313 | 2(Loss) | true |

----
### CitmCatalog Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 8706.75 | 0.146722 | 78.8345ms | 6938 | 4890 | 6079.36 | 759.939 | 0.136392 | 0.33776 | 1(Win) | true |
| Glaze | 4857.96 | 0.220974 | 139.025ms | 6960 | 2560 | 23336.3 | 1366.33 | 0.373049 | 0.61464 | 2(Loss) | true |

----
### Discord Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1371.4 | 0.112718 | 340.522ms | 4857 | 2560 | 37105.5 | 3377.58 | 0.157535 | 2.20335 | 1(Win) | true |
| Jsonifier (two-stage) | 1028.98 | 0.0764882 | 452.97ms | 4857 | 4890 | 57972.6 | 4501.55 | 0.123254 | 2.93857 | 2(Loss) | true |
| Glaze | 980.422 | 0.0997294 | 478.156ms | 4857 | 2560 | 56832.5 | 4724.49 | 0.0619722 | 3.08544 | 3(Loss) | true |
| simdjson (ondemand) | 758.731 | 0.0906553 | 614.451ms | 4857 | 2560 | 78412.7 | 6104.92 | 0.31382 | 3.99043 | 4(Loss) | true |

----
### Discord Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2124.77 | 0.206438 | 268.786ms | 4857 | 80 | 1620.25 | 2180 | 0 | 1.41888 | 1(Win) | true |
| Glaze | 1773 | 0.0710081 | 304.975ms | 4857 | 4890 | 16828.4 | 2612.52 | 0.654487 | 1.70235 | 2(Loss) | true |
| Jsonifier (two-stage) | 1389.6 | 0.262613 | 378.84ms | 4857 | 30 | 2298.85 | 3333.33 | 0.0999001 | 2.17638 | 3(Loss) | true |
| simdjson (ondemand) | 1090.78 | 0.0970687 | 465.899ms | 4857 | 2560 | 43496.8 | 4246.48 | 0.057065 | 2.77329 | 4(Loss) | true |

----
### Discord Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 9438.87 | 0.187266 | 51.2341ms | 4857 | 4890 | 4129.75 | 490.736 | 0.849696 | 0.30986 | 1(Win) | true |
| Glaze | 3526.9 | 0.705389 | 135.976ms | 4857 | 30 | 2574.71 | 1313.33 | 0.253165 | 0.851822 | 2(Loss) | true |

----
### Discord Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 10611.6 | 0.173514 | 46.1791ms | 4857 | 4890 | 2805.11 | 436.503 | 0.794757 | 0.274342 | 1(Win) | true |
| Glaze | 4375.72 | 0.164786 | 109.77ms | 4857 | 4890 | 14879.5 | 1058.57 | 0.167642 | 0.67992 | 2(Loss) | true |

----
### Discord Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1430.9 | 0.142248 | 448.594ms | 6701 | 4890 | 197360 | 4466.11 | 0.108747 | 2.11495 | 1(Win) | true |
| Jsonifier (two-stage) | 1384.74 | 0.221768 | 473.453ms | 6701 | 80 | 8379.75 | 4615 | 0.16225 | 2.18649 | 2(Loss) | true |
| Glaze | 1194.88 | 0.16775 | 543.544ms | 6701 | 640 | 51515 | 5348.28 | 0.231332 | 2.53266 | 3(Loss) | true |
| simdjson (ondemand) | 1024.05 | 0.0572566 | 628.095ms | 6701 | 4890 | 62430.9 | 6240.51 | 0.0643764 | 2.95663 | 4(Loss) | true |

----
### Discord Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1987.76 | 0.133157 | 371.262ms | 6701 | 2560 | 46915.6 | 3214.96 | 0.16186 | 1.52035 | 1(Win) | true |
| Glaze | 1957.58 | 0.105746 | 374.942ms | 6701 | 1280 | 15253.9 | 3264.53 | 0.0143609 | 1.54265 | 2(Loss) | true |
| Jsonifier (two-stage) | 1848.55 | 0.0908137 | 392.236ms | 6701 | 4890 | 48198 | 3457.08 | 0.239943 | 1.63426 | 3(Loss) | true |
| simdjson (ondemand) | 1458.61 | 0.077104 | 477.8ms | 6701 | 4890 | 55803.7 | 4381.27 | 0.112875 | 2.07333 | 4(Loss) | true |

----
### Discord Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 7794.24 | 0.483876 | 84.4521ms | 7376 | 40 | 762.821 | 902.5 | 0.0922509 | 0.379732 | 1(Win) | true |
| Glaze | 3668.77 | 0.281538 | 196.871ms | 7376 | 2560 | 74595.5 | 1917.34 | 0.663806 | 0.820466 | 2(Loss) | true |

----
### Discord Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 9442.51 | 0.193233 | 76.7468ms | 7376 | 2560 | 5304.81 | 744.961 | 0.109994 | 0.314009 | 1(Win) | true |
| Glaze | 3731.3 | 0.329381 | 182.614ms | 7376 | 4890 | 188550 | 1885.21 | 0.216992 | 0.800915 | 2(Loss) | true |

----
### Github Events Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1211.53 | 0.226922 | 137.201ms | 1691 | 640 | 5839.18 | 1331.09 | 0.294325 | 2.47857 | 1(Win) | true |
| Jsonifier (two-stage) | 987.53 | 0.121319 | 165.914ms | 1691 | 4890 | 19193.3 | 1633.03 | 0.0107188 | 3.04371 | 2(Loss) | true |
| Glaze | 948.625 | 0.398861 | 135.97ms | 1691 | 30 | 1379.31 | 1700 | 0.195695 | 3.14784 | 3(Loss) | true |
| simdjson (ondemand) | 785.707 | 0.167194 | 208.346ms | 1691 | 640 | 7536.78 | 2052.5 | 0.0456969 | 3.82999 | 4(Loss) | true |

----
### Github Events Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1730.89 | 0.124266 | 117.574ms | 1691 | 4890 | 6554.9 | 931.697 | 0.537228 | 1.71941 | 1(Win) | true |
| Glaze | 1708.87 | 0.134316 | 116.916ms | 1691 | 4890 | 7856.62 | 943.701 | 0.15653 | 1.74389 | 2(Loss) | true |
| Jsonifier (two-stage) | 1351.39 | 0.388161 | 148.589ms | 1691 | 30 | 643.678 | 1193.33 | 0.280112 | 2.22358 | 3(Loss) | true |
| simdjson (ondemand) | 877.637 | 0.333776 | 211.533ms | 1691 | 4890 | 183940 | 1837.51 | 0.089644 | 3.42287 | 4(Loss) | true |

----
### Github Events Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 10260.5 | 0.353371 | 20.942ms | 1996 | 4890 | 2101.64 | 185.521 | 0.724296 | 0.267559 | 1(Win) | true |
| Glaze | 4212.84 | 0.211767 | 47.1968ms | 1996 | 4890 | 4477.08 | 451.84 | 0.377947 | 0.691004 | 2(Loss) | true |

----
### Github Events Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 13611.9 | 0.978909 | 16.2733ms | 1996 | 1280 | 2398.72 | 139.844 | 0.334076 | 0.195062 | 1(Win) | true |
| Glaze | 5575.57 | 0.407293 | 37.801ms | 1996 | 1280 | 2474.96 | 341.406 | 0.636653 | 0.501706 | 2(Loss) | true |

----
### Github Events Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Glaze | 1297.31 | 0.128427 | 160.845ms | 2158 | 4890 | 20297.2 | 1586.38 | 0.0846229 | 2.3155 | 1(Win) | true |
| Jsonifier (two-stage) | 1247.29 | 0.485237 | 170.683ms | 2158 | 40 | 2564.1 | 1650 | 0.40568 | 2.40884 | 2(Loss) | true |
| Jsonifier | 1217.77 | 0.290186 | 162.397ms | 2158 | 80 | 1924.05 | 1690 | 0.148148 | 2.45232 | 3(Loss) | true |
| simdjson (ondemand) | 984.85 | 0.126632 | 210.781ms | 2158 | 1280 | 8963.15 | 2089.69 | 0.134771 | 3.05889 | 4(Loss) | true |

----
### Github Events Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Glaze | 1762.76 | 0.162156 | 141.373ms | 2158 | 4890 | 17526.4 | 1167.51 | 0.299784 | 1.69858 | 1(Win) | true |
| Jsonifier | 1755.87 | 0.115824 | 144.194ms | 2158 | 4890 | 9012.01 | 1172.09 | 0.111433 | 1.70315 | 2(Loss) | true |
| Jsonifier (two-stage) | 1601.58 | 0.341915 | 153.8ms | 2158 | 80 | 1544.3 | 1285 | 0 | 1.8601 | 3(Loss) | true |
| simdjson (ondemand) | 1103.2 | 0.094316 | 214.441ms | 2158 | 4890 | 15138.1 | 1865.5 | 0.211571 | 2.72796 | 4(Loss) | true |

----
### Github Events Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 10256.6 | 0.546306 | 28.9642ms | 2866 | 2560 | 5425.7 | 266.484 | 0.20564 | 0.275968 | 1(Win) | true |
| Glaze | 3989.66 | 0.372214 | 72.3565ms | 2866 | 1280 | 8322.9 | 685.078 | 0.49278 | 0.735529 | 2(Loss) | true |

----
### Github Events Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 12573.4 | 0.24932 | 23.8757ms | 2866 | 4890 | 1436.39 | 217.382 | 1.08973 | 0.22092 | 1(Win) | true |
| Glaze | 5036.76 | 0.329402 | 60.4579ms | 2866 | 1280 | 4089.89 | 542.656 | 0.346721 | 0.574901 | 2(Loss) | true |

----
### Google Maps Response Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1177.6 | 0.104492 | 358.7ms | 4390 | 2560 | 35330.2 | 3555.23 | 0 | 2.56398 | 1(Win) | true |
| Jsonifier (two-stage) | 970.8 | 0.066612 | 433.396ms | 4390 | 4890 | 40353.7 | 4312.56 | 0.296561 | 3.11636 | 2(Loss) | true |
| Glaze | 902.418 | 0.0791976 | 466.259ms | 4390 | 4890 | 66015.5 | 4639.35 | 0.164549 | 3.34793 | 3(Loss) | true |
| simdjson (ondemand) | 615.457 | 0.0564752 | 680.801ms | 4390 | 4890 | 72170.2 | 6802.47 | 0.169489 | 4.92054 | 4(Loss) | true |

----
### Google Maps Response Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1403.88 | 0.255749 | 347.843ms | 4390 | 4890 | 284451 | 2982.19 | 0.0642458 | 2.15098 | 1(Win) | true |
| Glaze | 1155.98 | 0.175426 | 411.802ms | 4390 | 640 | 25834.3 | 3621.72 | 0.0388433 | 2.61101 | 2(Loss) | true |
| Jsonifier (two-stage) | 1125.83 | 0.0841254 | 423.471ms | 4390 | 4890 | 47856.7 | 3718.69 | 0.0834454 | 2.68572 | 3(Loss) | true |
| simdjson (ondemand) | 723.882 | 0.0631778 | 625.873ms | 4390 | 4890 | 65287.7 | 5783.58 | 0.00244201 | 4.18308 | 4(Loss) | true |

----
### Google Maps Response Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 9733.57 | 0.219103 | 45.4586ms | 4390 | 4890 | 4343 | 430.123 | 0.274484 | 0.298144 | 1(Win) | true |
| Glaze | 3488.4 | 0.124291 | 123.888ms | 4390 | 640 | 1424.08 | 1200.16 | 0.117035 | 0.855903 | 2(Loss) | true |

----
### Google Maps Response Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 10031.6 | 0.358893 | 43.408ms | 4390 | 640 | 1435.81 | 417.344 | 0.338092 | 0.287772 | 1(Win) | true |
| Glaze | 3945.31 | 0.160321 | 108.387ms | 4390 | 4890 | 14153.3 | 1061.17 | 0.495119 | 0.750557 | 2(Loss) | true |

----
### Google Maps Response Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2056.14 | 0.184175 | 439.24ms | 9378 | 4890 | 313824 | 4349.69 | 0.0207917 | 1.47196 | 1(Win) | true |
| Jsonifier (two-stage) | 1928.72 | 0.165935 | 467.045ms | 9378 | 640 | 37891 | 4637.03 | 0.118076 | 1.56803 | 2(Loss) | true |
| Glaze | 1510.94 | 0.204449 | 600.61ms | 9378 | 640 | 93730.2 | 5919.22 | 0.448109 | 2.00368 | 3(Loss) | true |
| simdjson (ondemand) | 1244.08 | 0.0660202 | 722.018ms | 9378 | 4890 | 110151 | 7188.9 | 0.0237674 | 2.43489 | 4(Loss) | true |

----
### Google Maps Response Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2394.83 | 0.17012 | 427.121ms | 9378 | 640 | 25832.3 | 3734.53 | 0.020924 | 1.26302 | 1(Win) | true |
| Jsonifier (two-stage) | 2198.97 | 0.164657 | 457.784ms | 9378 | 4890 | 219306 | 4067.16 | 0.165691 | 1.37563 | 2(Loss) | true |
| Glaze | 1784.55 | 0.0657688 | 548.466ms | 9378 | 4890 | 53126.5 | 5011.66 | 0.0985751 | 1.69615 | 3(Loss) | true |
| simdjson (ondemand) | 1456.31 | 0.137992 | 665.899ms | 9378 | 80 | 5745.25 | 6141.25 | 0.0610998 | 2.07942 | 4(Loss) | true |

----
### Google Maps Response Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 13097.2 | 0.197245 | 86.3798ms | 11521 | 1280 | 3504.67 | 838.906 | 0.449018 | 0.226287 | 1(Win) | true |
| Glaze | 4627.28 | 0.162557 | 238.365ms | 11521 | 4890 | 72853.3 | 2374.46 | 0.198455 | 0.650361 | 2(Loss) | true |

----
### Google Maps Response Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 15982.4 | 0.15696 | 71.0209ms | 11521 | 2560 | 2980.65 | 687.461 | 0.19848 | 0.184759 | 1(Win) | true |
| Glaze | 6057.77 | 0.278636 | 184.796ms | 11521 | 160 | 4086.48 | 1813.75 | 0.0688705 | 0.494766 | 2(Loss) | true |

----
### Instruments Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2223.47 | 0.0961284 | 203.743ms | 4669 | 4890 | 18121.7 | 2002.6 | 0.0731196 | 1.35403 | 1(Win) | true |
| Jsonifier (two-stage) | 1405.09 | 0.0769017 | 320.821ms | 4669 | 4890 | 29041.5 | 3168.98 | 0.424902 | 2.14986 | 2(Loss) | true |
| Glaze | 1333.33 | 0.128823 | 336.961ms | 4669 | 1280 | 23690.2 | 3339.53 | 0.144833 | 2.26594 | 3(Loss) | true |
| simdjson (ondemand) | 907.613 | 0.0651505 | 492.884ms | 4669 | 4890 | 49956.4 | 4905.95 | 0.0672017 | 3.33504 | 4(Loss) | true |

----
### Instruments Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2585.65 | 0.349687 | 189.366ms | 4669 | 4890 | 177328 | 1722.09 | 0.14406 | 1.1631 | 1(Win) | true |
| Glaze | 1587.17 | 0.0798111 | 296.034ms | 4669 | 4890 | 24515.3 | 2805.44 | 0.398769 | 1.90191 | 2(Loss) | true |
| Jsonifier (two-stage) | 1574.07 | 0.0860653 | 300.862ms | 4669 | 4890 | 28984.6 | 2828.79 | 0.0388353 | 1.91747 | 3(Loss) | true |
| simdjson (ondemand) | 984.795 | 0.067892 | 473.562ms | 4669 | 4890 | 46078.9 | 4521.45 | 0.160231 | 3.07254 | 4(Loss) | true |

----
### Instruments Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 11878.8 | 0.391737 | 40.5744ms | 4669 | 1280 | 2759.94 | 374.844 | 0.0417014 | 0.244045 | 1(Win) | true |
| Glaze | 2777.16 | 3.19965 | 138.088ms | 4669 | 30 | 78954 | 1603.33 | 1.69133 | 1.07715 | 2(Loss) | true |

----
### Instruments Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 13391.8 | 0.272781 | 36.5875ms | 4669 | 4890 | 4022.61 | 332.495 | 0.457618 | 0.214851 | 1(Win) | true |
| Glaze | 4532.02 | 0.619272 | 122.279ms | 4669 | 40 | 1480.77 | 982.5 | 0.255102 | 0.645117 | 2(Loss) | true |

----
### Instruments Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2503.84 | 0.119885 | 306ms | 7932 | 1280 | 16791.4 | 3021.17 | 0.188416 | 1.20717 | 1(Win) | true |
| Jsonifier (two-stage) | 2300.29 | 0.108955 | 331.12ms | 7932 | 2560 | 32865.3 | 3288.52 | 0.0522379 | 1.31366 | 2(Loss) | true |
| Glaze | 1749.45 | 0.193664 | 434.022ms | 7932 | 4890 | 342902 | 4323.95 | 0.19283 | 1.72952 | 3(Loss) | true |
| simdjson (ondemand) | 1470.27 | 0.138387 | 518.187ms | 7932 | 4890 | 247896 | 5145.01 | 0.304839 | 2.05938 | 4(Loss) | true |

----
### Instruments Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2713.24 | 0.100388 | 296.522ms | 7932 | 4890 | 38305.9 | 2788.02 | 0.0199257 | 1.11247 | 1(Win) | true |
| Jsonifier (two-stage) | 2511.65 | 0.201915 | 318.678ms | 7932 | 4890 | 180839 | 3011.78 | 0.366291 | 1.20262 | 2(Loss) | true |
| Glaze | 1988.71 | 0.219184 | 397.811ms | 7932 | 320 | 22242.9 | 3803.75 | 0.0822233 | 1.52187 | 3(Loss) | true |
| simdjson (ondemand) | 1589.53 | 0.130791 | 499.115ms | 7932 | 4890 | 189448 | 4758.98 | 0.0425562 | 1.90348 | 4(Loss) | true |

----
### Instruments Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 11311 | 0.145878 | 81.0499ms | 9249 | 4890 | 6328.05 | 779.816 | 1.17673 | 0.262458 | 1(Win) | true |
| Glaze | 3513.28 | 1.83631 | 262.163ms | 9249 | 160 | 340075 | 2510.62 | 0.828313 | 0.858279 | 2(Loss) | true |

----
### Instruments Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 12027.6 | 0.23167 | 75.2807ms | 9249 | 1280 | 3694.73 | 733.359 | 0.267037 | 0.245933 | 1(Win) | true |
| Glaze | 4192.61 | 0.478505 | 222.404ms | 9249 | 2560 | 259438 | 2103.83 | 0.733176 | 0.715385 | 2(Loss) | true |

----
### Marine IK Reverse Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 490.218 | 0.157744 | 901.337ms | 4604 | 30 | 5988.51 | 8956.67 | 0.111524 | 6.17493 | 1(Win) | true |
| Jsonifier (two-stage) | 441.424 | 0.0936406 | 999.919ms | 4604 | 1280 | 111045 | 9946.72 | 0.0109949 | 6.86925 | 2(Loss) | true |
| Glaze | 284.208 | 0.0724033 | 1546.6ms | 4604 | 4890 | 611818 | 15448.9 | 0.0264998 | 10.6789 | 3(Loss) | true |
| simdjson (ondemand) | 163.12 | 0.0785499 | 2699.41ms | 4604 | 2560 | 1.14443e+06 | 26917.1 | 0.236567 | 18.6069 | 4(Loss) | true |

----
### Marine IK Reverse Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 610.299 | 0.128114 | 849.977ms | 4604 | 1280 | 108741 | 7194.38 | 0.0195427 | 4.96571 | 1(Win) | true |
| Jsonifier (two-stage) | 538.181 | 0.113972 | 948.398ms | 4604 | 4890 | 422789 | 8158.45 | 0.0782071 | 5.63328 | 2(Loss) | true |
| Glaze | 322.917 | 0.0779925 | 1485.69ms | 4604 | 1280 | 143947 | 13597 | 0.00689441 | 9.39863 | 3(Loss) | true |
| simdjson (ondemand) | 170.988 | 0.0854837 | 2707.98ms | 4604 | 2560 | 1.23352e+06 | 25678.5 | 0.250069 | 17.7581 | 4(Loss) | true |

----
### Marine IK Reverse Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2315.79 | 0.0764945 | 205.364ms | 4918 | 4890 | 11736.7 | 2025.3 | 0.0971309 | 1.29752 | 1(Win) | true |
| Glaze | 908.728 | 0.195122 | 484.701ms | 4604 | 4890 | 434635 | 4831.72 | 0.311918 | 3.33053 | 2(Loss) | true |

----
### Marine IK Reverse Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2466.78 | 0.0748199 | 193.768ms | 4918 | 4890 | 9895.96 | 1901.33 | 0.204969 | 1.20655 | 1(Win) | true |
| Glaze | 955.023 | 0.264175 | 464.032ms | 4604 | 320 | 47203.8 | 4597.5 | 0.176415 | 3.16863 | 2(Loss) | true |

----
### Marine IK Reverse Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 1644.93 | 0.0920851 | 1060.63ms | 18245 | 4890 | 463962 | 10577.9 | 0.0221409 | 1.84319 | 1(Win) | true |
| Jsonifier | 1374.03 | 0.122591 | 1263.65ms | 18245 | 30 | 7229.89 | 12663.3 | 0 | 2.20607 | 2(Loss) | true |
| Glaze | 969.689 | 0.0724257 | 1796.57ms | 18245 | 4890 | 825880 | 17943.7 | 0.152321 | 3.13025 | 3(Loss) | true |
| simdjson (ondemand) | 616.673 | 0.0666157 | 2825.21ms | 18245 | 4890 | 1.72759e+06 | 28215.6 | 0.433252 | 4.92366 | 4(Loss) | true |

----
### Marine IK Reverse Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 1973.85 | 0.0527632 | 1010.76ms | 18245 | 4890 | 105787 | 8815.17 | 0.140959 | 1.53602 | 1(Win) | true |
| Jsonifier | 1611 | 0.104962 | 1214.57ms | 18245 | 2560 | 329003 | 10800.6 | 0.0274944 | 1.88247 | 2(Loss) | true |
| Glaze | 1076.45 | 0.0889636 | 1739.79ms | 18245 | 4890 | 1.01119e+06 | 16164 | 0.0992012 | 2.81945 | 3(Loss) | true |
| simdjson (ondemand) | 647.858 | 0.109405 | 2820.81ms | 18245 | 2560 | 2.21026e+06 | 26857.4 | 0.0963767 | 4.68719 | 4(Loss) | true |

----
### Marine IK Reverse Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 6261.42 | 0.431416 | 380.065ms | 24893 | 2560 | 684925 | 3791.45 | 0.0835224 | 0.482714 | 1(Win) | true |
| Glaze | 3146.85 | 0.16986 | 751.066ms | 24579 | 2560 | 409823 | 7448.83 | 0.150803 | 0.962419 | 2(Loss) | true |

----
### Marine IK Reverse Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 6644.28 | 0.104824 | 362.561ms | 24893 | 1280 | 17955.2 | 3572.97 | 0.346674 | 0.455202 | 1(Win) | true |
| Glaze | 3462.32 | 0.135098 | 674.19ms | 24579 | 4890 | 409074 | 6770.12 | 1.00833 | 0.875165 | 2(Loss) | true |

----
### Marine IK Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 558.313 | 0.119971 | 788.026ms | 4604 | 4890 | 435286 | 7864.25 | 0.00839093 | 5.42889 | 1(Win) | true |
| Jsonifier (two-stage) | 484.199 | 0.110766 | 909.719ms | 4604 | 4890 | 493340 | 9068 | 0.0418987 | 6.26107 | 2(Loss) | true |
| simdjson (ondemand) | 316.537 | 0.0997763 | 1392.38ms | 4604 | 640 | 122590 | 13871.1 | 0.0529709 | 9.58848 | 3(Loss) | true |
| Glaze | 286.442 | 0.0418967 | 1539.99ms | 4604 | 4890 | 201682 | 15328.5 | 0.128969 | 10.5956 | 4(Loss) | true |

----
### Marine IK Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 718.575 | 0.143021 | 741.471ms | 4604 | 320 | 24438.8 | 6110.31 | 0.0255781 | 4.21596 | 1(Win) | true |
| Jsonifier (two-stage) | 601.133 | 0.149857 | 862.959ms | 4604 | 2560 | 306705 | 7304.06 | 0.0845707 | 5.04159 | 2(Loss) | true |
| simdjson (ondemand) | 360.338 | 0.0701676 | 1330.32ms | 4604 | 80 | 5848.1 | 12185 | 0.0205128 | 8.415 | 3(Loss) | true |
| Glaze | 322.597 | 0.121462 | 1485.08ms | 4604 | 4890 | 1.33641e+06 | 13610.5 | 0.0103584 | 9.40695 | 4(Loss) | true |

----
### Marine IK Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2250.83 | 0.12486 | 211.094ms | 4918 | 1280 | 8664.58 | 2083.75 | 0.0525171 | 1.33559 | 1(Win) | true |
| Glaze | 914.286 | 0.123914 | 483.955ms | 4604 | 1280 | 45326.8 | 4802.34 | 0.123791 | 3.3094 | 2(Loss) | true |

----
### Marine IK Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2460.77 | 0.104118 | 193.687ms | 4918 | 2560 | 10081.5 | 1905.98 | 0.0512106 | 1.21578 | 1(Win) | true |
| Glaze | 1009.36 | 0.173502 | 454.439ms | 4604 | 80 | 4556.96 | 4350 | 0.0574383 | 3.00364 | 2(Loss) | true |

----
### Marine IK Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 1766.95 | 0.108023 | 990.293ms | 18245 | 640 | 72418.6 | 9847.34 | 0.0650133 | 1.71629 | 1(Win) | true |
| Jsonifier | 1550.97 | 0.076202 | 1124.61ms | 18245 | 4890 | 357374 | 11218.7 | 0.0280398 | 1.95428 | 2(Loss) | true |
| simdjson (ondemand) | 1176.01 | 0.0925044 | 1489.16ms | 18245 | 640 | 119887 | 14795.6 | 0.0126743 | 2.58046 | 3(Loss) | true |
| Glaze | 971.854 | 0.0518029 | 1793.7ms | 18245 | 2560 | 220209 | 17903.7 | 0.07783 | 3.1232 | 4(Loss) | true |

----
### Marine IK Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 2170.14 | 0.11587 | 932.22ms | 18245 | 640 | 55237.8 | 8017.81 | 0.0506941 | 1.39672 | 1(Win) | true |
| Jsonifier | 1832.12 | 0.0894762 | 1081.16ms | 18245 | 4890 | 353105 | 9497.08 | 0.0262606 | 1.65514 | 2(Loss) | true |
| simdjson (ondemand) | 1323.42 | 0.0678109 | 1423.67ms | 18245 | 4890 | 388688 | 13147.6 | 0.087351 | 2.29206 | 3(Loss) | true |
| Glaze | 1081.59 | 0.0678766 | 1734.1ms | 18245 | 1280 | 152621 | 16087.3 | 0.0626859 | 2.80613 | 4(Loss) | true |

----
### Marine IK Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 6443.1 | 0.12298 | 369.567ms | 24893 | 1280 | 26281.2 | 3684.53 | 0.118881 | 0.468991 | 1(Win) | true |
| Glaze | 3091.38 | 0.165608 | 770.018ms | 24579 | 1280 | 201836 | 7582.5 | 0.0453141 | 0.979903 | 2(Loss) | true |

----
### Marine IK Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 6748.76 | 0.0800326 | 354.463ms | 24893 | 2560 | 20289.9 | 3517.66 | 0.0466615 | 0.44769 | 1(Win) | true |
| Glaze | 3634.84 | 0.146421 | 646.386ms | 24579 | 4890 | 435986 | 6448.79 | 0.022339 | 0.833531 | 2(Loss) | true |

----
### Random Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Random%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Random%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1071.21 | 0.128497 | 457.777ms | 5094 | 1280 | 43467.5 | 4535.08 | 0.143187 | 2.82609 | 1(Win) | true |
| Jsonifier (two-stage) | 842.395 | 0.133417 | 579.419ms | 5094 | 4890 | 289480 | 5766.91 | 0.018997 | 3.59604 | 2(Loss) | true |
| Glaze | 700.799 | 0.079207 | 693.238ms | 5094 | 2560 | 77178.8 | 6932.11 | 0.282547 | 4.32194 | 3(Loss) | true |
| simdjson (ondemand) | 562.79 | 0.1224 | 869.783ms | 5094 | 640 | 71445 | 8632.03 | 0.193308 | 5.3852 | 4(Loss) | true |

----
### Random Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Random%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Random%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1370.07 | 0.0759966 | 449.654ms | 5094 | 4890 | 35508.1 | 3545.81 | 0.294726 | 2.20671 | 1(Win) | true |
| Jsonifier (two-stage) | 1028.42 | 0.111282 | 573.161ms | 5094 | 1280 | 35369.8 | 4723.75 | 0.165115 | 2.94393 | 2(Loss) | true |
| Glaze | 974.033 | 0.0586432 | 594.679ms | 5094 | 4890 | 41832.5 | 4987.53 | 0.270525 | 3.10725 | 3(Loss) | true |
| simdjson (ondemand) | 724.266 | 0.172047 | 777.023ms | 5094 | 40 | 5326.92 | 6707.5 | 0.0621581 | 4.17497 | 4(Loss) | true |

----
### Random Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Random%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Random%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 9336.73 | 0.430924 | 54.1356ms | 5094 | 640 | 3217.43 | 520.312 | 0.422195 | 0.314122 | 1(Win) | true |
| Glaze | 3385.38 | 0.186099 | 147.819ms | 5094 | 320 | 2282.13 | 1435 | 0.260643 | 0.884147 | 2(Loss) | true |

----
### Random Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Random%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Random%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 12211.2 | 0.17079 | 42.1336ms | 5094 | 4890 | 2257.52 | 397.832 | 0.044095 | 0.237237 | 1(Win) | true |
| Glaze | 3971.81 | 0.273378 | 126.422ms | 5094 | 160 | 1788.92 | 1223.12 | 0.254842 | 0.747471 | 2(Loss) | true |

----
### Random Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Random%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Random%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1429.29 | 0.0606571 | 539.603ms | 8051 | 4890 | 51919.6 | 5371.92 | 0.0408909 | 2.11877 | 1(Win) | true |
| Jsonifier (two-stage) | 1263 | 0.148687 | 612.498ms | 8051 | 640 | 52290.5 | 6079.22 | 0.0693481 | 2.39754 | 2(Loss) | true |
| Glaze | 955.48 | 0.0692599 | 805.96ms | 8051 | 2560 | 79297.6 | 8035.78 | 0.045715 | 3.17217 | 3(Loss) | true |
| simdjson (ondemand) | 868.794 | 0.143686 | 888.582ms | 8051 | 1280 | 206398 | 8837.58 | 0.0114934 | 3.48849 | 4(Loss) | true |

----
### Random Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Random%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Random%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1762.25 | 0.131786 | 535.384ms | 8051 | 4890 | 161217 | 4356.95 | 0.0403324 | 1.71721 | 1(Win) | true |
| Jsonifier (two-stage) | 1508.61 | 0.120494 | 607.925ms | 8051 | 4890 | 183900 | 5089.47 | 0.0456025 | 2.00718 | 2(Loss) | true |
| Glaze | 1258.2 | 0.181013 | 707.011ms | 8051 | 2560 | 312362 | 6102.38 | 0.0837853 | 2.40683 | 3(Loss) | true |
| simdjson (ondemand) | 1110.14 | 0.12182 | 796.341ms | 8051 | 640 | 45431.9 | 6916.25 | 0.171992 | 2.72672 | 4(Loss) | true |

----
### Random Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Random%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Random%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 11461.1 | 0.139393 | 79.407ms | 9255 | 4890 | 5634.88 | 770.102 | 0.0577026 | 0.257844 | 1(Win) | true |
| Glaze | 4095.12 | 0.297038 | 223.519ms | 9255 | 640 | 26231.5 | 2155.31 | 0.173686 | 0.734982 | 2(Loss) | true |

----
### Random Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Random%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Random%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 13868.9 | 0.21141 | 65.7176ms | 9255 | 1280 | 2317.02 | 636.406 | 0.464321 | 0.212688 | 1(Win) | true |
| Glaze | 5343.93 | 0.159832 | 170.413ms | 9255 | 2560 | 17840.2 | 1651.64 | 0.137363 | 0.559167 | 2(Loss) | true |

----
### Twitter Partial Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier STATISTICAL TIE | 5031.19 | 0.192309 | 57.3844ms | 2889 | 2560 | 2839.18 | 547.617 | 0.489779 | 0.584069 | 1(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 5017.94 | 0.364658 | 57.3245ms | 2889 | 640 | 2565.63 | 549.062 | 0.227144 | 0.585816 | 1(Tie) | true |
| simdjson (ondemand) | 3942.99 | 0.310497 | 72.3361ms | 2889 | 160 | 753.145 | 698.75 | 0 | 0.75212 | 3(Loss) | true |
| Glaze | 2972.53 | 0.135322 | 97.5146ms | 2889 | 1280 | 2013.68 | 926.875 | 0.252228 | 1.00259 | 4(Loss) | true |

----
### Twitter Partial Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) STATISTICAL TIE | 5629.07 | 0.379473 | 52.5712ms | 2889 | 1280 | 4415.65 | 489.453 | 0.111607 | 0.520656 | 1(Tie) | true |
| Jsonifier STATISTICAL TIE | 5606.7 | 0.324942 | 52.455ms | 2889 | 640 | 1631.82 | 491.406 | 0.479233 | 0.519198 | 1(Tie) | true |
| simdjson (ondemand) | 4410.47 | 0.386468 | 66.3684ms | 2889 | 320 | 1865.11 | 624.688 | 0.249501 | 0.666402 | 3(Loss) | true |
| Glaze | 3102.23 | 0.215774 | 93.7006ms | 2889 | 320 | 1175.16 | 888.125 | 0.140548 | 0.948421 | 4(Loss) | true |

----
### Twitter Partial Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) STATISTICAL TIE | 5882.83 | 0.134506 | 64.0628ms | 3808 | 4890 | 3371.43 | 617.321 | 0.0542675 | 0.502314 | 1(Tie) | true |
| Jsonifier STATISTICAL TIE | 5859.62 | 0.216549 | 64.2582ms | 3808 | 2560 | 4611.12 | 619.766 | 0.0504477 | 0.503335 | 1(Tie) | true |
| simdjson (ondemand) | 4939.37 | 0.292295 | 76.0008ms | 3808 | 1280 | 5911.59 | 735.234 | 0.010627 | 0.599965 | 3(Loss) | true |
| Glaze | 3527.42 | 0.183013 | 107.136ms | 3808 | 640 | 2272.08 | 1029.53 | 0.438199 | 0.849684 | 4(Loss) | true |

----
### Twitter Partial Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 6519.99 | 0.186311 | 59.3118ms | 3808 | 4890 | 5266.07 | 556.994 | 0.635493 | 0.45086 | 1(Win) | true |
| Jsonifier (two-stage) | 6458.85 | 0.278597 | 59.5524ms | 3808 | 2560 | 6281.7 | 562.266 | 0.0695217 | 0.453606 | 2(Loss) | true |
| simdjson (ondemand) | 5345.88 | 0.16078 | 71.4363ms | 3808 | 4890 | 5833.46 | 679.325 | 0.0732186 | 0.553747 | 3(Loss) | true |
| Glaze | 3600.09 | 0.315154 | 103.678ms | 3808 | 80 | 808.544 | 1008.75 | 0.124069 | 0.818875 | 4(Loss) | true |

----
### Twitter Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1802.92 | 0.189123 | 155.44ms | 2889 | 2560 | 21383.1 | 1528.16 | 0.485857 | 1.66355 | 1(Win) | true |
| Glaze | 1651.42 | 0.123867 | 169.781ms | 2889 | 2560 | 10932.8 | 1668.36 | 0.234687 | 1.82186 | 2(Loss) | true |
| simdjson (ondemand) | 1416.54 | 0.101185 | 198.455ms | 2889 | 640 | 2478.87 | 1945 | 0.144393 | 2.1263 | 3(Loss) | true |
| Jsonifier (two-stage) | 1367.02 | 0.269152 | 205.072ms | 2889 | 4890 | 143897 | 2015.46 | 0.236584 | 2.20239 | 4(Loss) | true |

----
### Twitter Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2297.42 | 0.0922611 | 140.415ms | 2889 | 4890 | 5986.34 | 1199.24 | 0.43717 | 1.30215 | 1(Win) | true |
| Glaze | 2025.62 | 0.144235 | 157.077ms | 2889 | 640 | 2463.2 | 1360.16 | 0.673209 | 1.47927 | 2(Loss) | true |
| Jsonifier (two-stage) | 1679.18 | 0.191904 | 185.373ms | 2889 | 1280 | 12690.6 | 1640.78 | 0.143048 | 1.78997 | 3(Loss) | true |
| simdjson (ondemand) | 1588.56 | 0.108333 | 190.084ms | 2889 | 640 | 2259.39 | 1734.38 | 0.21575 | 1.89391 | 4(Loss) | true |

----
### Twitter Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 9806 | 0.254064 | 31.3222ms | 2963 | 2560 | 1372.17 | 288.164 | 0.283861 | 0.290465 | 1(Win) | true |
| Glaze | 4949.29 | 0.471492 | 61.7115ms | 2963 | 320 | 2318.87 | 570.938 | 0.605727 | 0.590489 | 2(Loss) | true |

----
### Twitter Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 11484.3 | 0.290431 | 27.1761ms | 2963 | 4890 | 2497.2 | 246.053 | 0.647301 | 0.240789 | 1(Win) | true |
| Glaze DID NOT CONVERGE | 5748.48 | 0.453311 | 55.2251ms | 2963 | 1280 | 6355.65 | 491.562 | 7.11544 | 0.507307 | -(Loss) | false |

----
### Twitter Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1819.49 | 0.143811 | 203.059ms | 3808 | 640 | 5272.99 | 1995.94 | 0.140713 | 1.65607 | 1(Win) | true |
| simdjson (ondemand) STATISTICAL TIE | 1809.01 | 0.17622 | 203.969ms | 3808 | 1280 | 16018.8 | 2007.5 | 0.27316 | 1.66431 | 2(Tie) | true |
| Glaze STATISTICAL TIE | 1807.46 | 0.214775 | 204.164ms | 3808 | 640 | 11918 | 2009.22 | 0.364172 | 1.66522 | 2(Tie) | true |
| Jsonifier (two-stage) | 1713.59 | 0.0764223 | 215.268ms | 3808 | 4890 | 12827.1 | 2119.28 | 0.232297 | 1.75781 | 4(Loss) | true |

----
### Twitter Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Glaze | 2151.97 | 0.116486 | 188.768ms | 3808 | 4890 | 18896.3 | 1687.57 | 0.73849 | 1.39659 | 1(Win) | true |
| Jsonifier | 2140.76 | 0.152408 | 190.309ms | 3808 | 1280 | 8556.27 | 1696.41 | 0.0460745 | 1.40405 | 2(Loss) | true |
| simdjson (ondemand) STATISTICAL TIE | 2040.58 | 0.155177 | 195.51ms | 3808 | 2560 | 19524.7 | 1779.69 | 0.371747 | 1.47272 | 3(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 2033.42 | 0.105258 | 199.931ms | 3808 | 4890 | 17280.6 | 1785.95 | 0.369563 | 1.47896 | 3(Tie) | true |

----
### Twitter Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 8027.91 | 0.131075 | 53.1535ms | 4300 | 4890 | 2192.21 | 510.818 | 0.176025 | 0.365257 | 1(Win) | true |
| Glaze | 2875.23 | 1.671 | 137.986ms | 4300 | 160 | 90878.9 | 1426.25 | 0.175593 | 1.0405 | 2(Loss) | true |

----
### Twitter Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 9457.7 | 0.30459 | 45.4128ms | 4300 | 1280 | 2232.58 | 433.594 | 0.0721241 | 0.30838 | 1(Win) | true |
| Glaze | 5094.16 | 0.989599 | 90.353ms | 4300 | 40 | 2538.46 | 805 | 0.207469 | 0.576186 | 2(Loss) | true |

----
### Minify Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Minify%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Minify%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Minify%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 12455.9 | 0.0869562 | 3577.75ms | 466906 | 320 | 309213 | 35748.1 | 0.0332296 | 0.243843 | 1(Win) | true |
| simdjson (ondemand) | 8932.02 | 0.0676386 | 4974.12ms | 466906 | 4890 | 5.55979e+06 | 49851.7 | 0.219368 | 0.340102 | 2(Loss) | true |
| Glaze | 1895.83 | 0.0512824 | 5988.45ms | 466906 | 320 | 4.64247e+06 | 234872 | 0.102288 | 1.60308 | 3(Loss) | true |

----
### Minify Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Minify%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Minify%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Minify%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 12584.1 | 0.0325422 | 3542.23ms | 466906 | 4890 | 648362 | 35384.1 | 0.00338965 | 0.241117 | 1(Win) | true |
| simdjson (ondemand) | 9014.5 | 0.0481386 | 4939.17ms | 466906 | 4890 | 2.76485e+06 | 49395.6 | 0.0096425 | 0.336972 | 2(Loss) | true |
| Glaze | 1904.99 | 0.0454112 | 5960.04ms | 466906 | 640 | 7.21073e+06 | 233742 | 0.0973016 | 1.59535 | 3(Loss) | true |

----
### Prettify Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Prettify%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Prettify%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Prettify%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Glaze | 2805.27 | 0.0520119 | 6089.85ms | 699405 | 1280 | 1.9576e+07 | 237769 | 0.0660658 | 1.08336 | 1(Win) | true |
| Jsonifier | 2319.48 | 0.21177 | 7360.37ms | 699405 | 640 | 2.37348e+08 | 287567 | 0.341198 | 1.30977 | 2(Loss) | true |
| simdjson (ondemand) | 1473.41 | 0.204244 | 6539.24ms | 767297 | 640 | 6.58506e+08 | 496638 | 0.100952 | 2.0618 | 3(Loss) | true |

----
### Prettify Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Prettify%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Prettify%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Prettify%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3728.15 | 0.0496223 | 9093.31ms | 699405 | 1280 | 1.00887e+07 | 178911 | 0.167832 | 0.81514 | 1(Win) | true |
| Glaze | 2782.83 | 0.0446588 | 6092.27ms | 699405 | 1280 | 1.46659e+07 | 239685 | 0.0983373 | 1.0921 | 2(Loss) | true |
| simdjson (ondemand) | 1467.69 | 0.158931 | 6347.7ms | 767297 | 160 | 1.00459e+08 | 498572 | 0.0181736 | 2.06993 | 3(Loss) | true |

----
### Validate Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Validate%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Validate%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Validate%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3034.53 | 0.0702799 | 5073.38ms | 631514 | 1280 | 2.49033e+07 | 198469 | 0.289507 | 1.00147 | 1(Win) | true |
| Glaze | 2401.84 | 0.0532169 | 6419.81ms | 631514 | 1280 | 2.27923e+07 | 250749 | 0.0210663 | 1.2653 | 2(Loss) | true |
