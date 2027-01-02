# Json-Performance: Jsonifier (Fused vs Two-Stage) vs Glaze vs simdjson (SVE2, Pixel 10)
Just a bit of performance profiling of some JSON libraries (compiled and run on Android 16 using the GCC 16.2.0 compiler).  

Latest results: (Jan 01, 2027)
#### Here are the commits we used:
----
| Jsonifier: [951e1d3](https://github.com/nihilai-collective/Jsonifier/commit/951e1d3)  
| Glaze: [5f35c55](https://github.com/stephenberry/glaze/commit/5f35c55)  
| simdjson: [e14847559](https://github.com/simdjson/simdjson/commit/e14847559)  

#### How We Benchmarked & What We Tested

| Library | Active Implementation / Backends |
| :--- | :--- |
| **Jsonifier** | `SVE2` |
| **simdjson (ondemand)** | `arm64` |
| **simdjson (reflection)** | `arm64` |
| **Glaze** | utf8: `NEON64`, escape: `NEON`, float: `NEON`, struct-skip: `NEON64` |

> **How the sampling/convergence works (Google Tensor G5 (Cortex-X4)-SVE2):**  
> The iterations grow geometrically (100 → 200 → 400 ...) up to a max of 100000.  
> Scores come from a trailing window of `max(iterations/10, 30)` (capped at 100000) over at most 5s.  
> The epoch that counts is whichever one has the lowest (RSE + epoch-over-epoch mean shift).  
> Converged means RSE ≤ 5% and mean shift ≤ 2.5%. Ties get called using Welch's t-test with Bessel-corrected variance.

---

##### The Test Variants
* **Standard vs. (Reused):** Standard builds, parses/serializes, and tears everything down every iteration. `(Reused)` keeps the buffer/object around across iterations and clears it outside the timed region, so you just see the raw parse/format throughput.
* **Document Sizes:** "Small" tests cap minified payloads at 5 KiB (via `GenerateSmallJson.py`), so dispatch/setup/small-alloc latency dominates instead of bulk SIMD throughput.
* **Sparse:** Same doc, only a few fields per record of the main arrays. Read only.

##### A Few Details
* **simdjson (ondemand):** Includes the harness mapping layer (`include/common.hpp`). On MSVC it uses `find_field` / `find_field_unordered` instead, because of some pretty severe compiler overhead when instantiating `object::for_each`.
* **simdjson (reflection):** The C++26 static reflection API (P2996). Minified serialization only, for now.
* **Jsonifier:** We test both the fused scalar structural iteration and the two-stage indexing. On the Sparse tests that means skipping unwanted values straight from the bytes vs. walking the structural index.
* **Summary Rows:** `*(combined)` rows are the best rank across each library's variants, they don't sum with the per-test rows.

---
*Generated with BenchmarkSuite commit: [32342cd](https://github.com/nihilai-collective/benchmarksuite/commit/32342cd)*

----
### Bool Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Android-GCC/Bool%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Bool%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1379.31 | 0.177857 | 8399.95ms | 477723 | 1280 | 4.41756e+08 | 330305 | 0.31461 | 1(Win) | true |
| Glaze | 1051.39 | 0.20791 | 5519.26ms | 477723 | 640 | 5.19463e+08 | 433323 | 0.368548 | 2(Loss) | true |
| simdjson (reflection) | 637.569 | 0.21273 | 9005.37ms | 477723 | 640 | 1.47889e+09 | 714577 | 0.891076 | 3(Loss) | true |
| simdjson (ondemand) | 445.986 | 0.240788 | 6389.49ms | 477723 | 320 | 1.93611e+09 | 1.02154e+06 | 0.176171 | 4(Loss) | true |

----
### Bool Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Android-GCC/Bool%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Android-GCC/Bool%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1455.7 | 0.0617709 | 8002.47ms | 477723 | 1280 | 4.78393e+07 | 312970 | 0.0159265 | 1(Win) | true |
| simdjson (reflection) | 181.832 | 0.136415 | 7776.86ms | 477723 | 80 | 9.34612e+08 | 2.50557e+06 | 0.0408841 | 2(Loss) | true |
| Glaze | 22.2764 | 0.285885 | 6124.02ms | 477723 | 30 | 1.02557e+11 | 2.04518e+07 | 0.291764 | 3(Loss) | true |

----
### Bool Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Android-GCC/Bool%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Bool%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2013.79 | 0.292754 | 7242.2ms | 477723 | 40 | 1.75465e+07 | 226236 | 0.202988 | 1(Win) | true |
| simdjson (reflection) | 1461.22 | 0.104906 | 6553.23ms | 477723 | 320 | 3.4235e+07 | 311789 | 0.374203 | 2(Loss) | true |
| Glaze | 478.756 | 0.284008 | 8714.48ms | 477723 | 320 | 2.33741e+09 | 951617 | 1.54025 | 3(Loss) | true |

----
### Double Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Android-GCC/Double%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Double%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 768.687 | 0.176315 | 5486.45ms | 1427089 | 160 | 1.5592e+09 | 1.77052e+06 | 0.125077 | 1(Win) | true |
| Glaze | 709.508 | 0.303545 | 5915.81ms | 1427089 | 40 | 1.35611e+09 | 1.9182e+06 | 0.103862 | 2(Loss) | true |
| simdjson (ondemand) | 348.318 | 0.136565 | 5868.53ms | 1427089 | 40 | 1.1389e+09 | 3.90729e+06 | 0.0668645 | 3(Loss) | true |
| simdjson (reflection) | 346.223 | 0.0891081 | 5893.53ms | 1427089 | 80 | 9.81553e+08 | 3.93092e+06 | 0.287738 | 4(Loss) | true |

----
### Double Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Android-GCC/Double%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Android-GCC/Double%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 312.902 | 0.11529 | 6172.07ms | 1350860 | 80 | 1.80252e+09 | 4.11719e+06 | 0.133503 | 1(Win) | true |
| simdjson (reflection) | 292.774 | 0.229609 | 6595.47ms | 1350860 | 40 | 4.08311e+09 | 4.40025e+06 | 0.154551 | 2(Loss) | true |
| Glaze | 56.1543 | 0.294127 | 6916.26ms | 1350784 | 30 | 1.36583e+11 | 2.29405e+07 | 0.463564 | 3(Loss) | true |

----
### Double Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Android-GCC/Double%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Double%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 741.532 | 0.134872 | 5900.51ms | 1350860 | 80 | 4.39234e+08 | 1.73732e+06 | 0.140632 | 1(Win) | true |
| Glaze | 711.423 | 0.26466 | 6608.64ms | 1350784 | 80 | 1.83732e+09 | 1.81075e+06 | 0.0139285 | 2(Loss) | true |
| simdjson (reflection) | 666.174 | 0.0695651 | 6713.52ms | 1350860 | 160 | 2.89566e+08 | 1.93385e+06 | 0.148657 | 3(Loss) | true |

----
### Int64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Android-GCC/Int64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Int64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 611.996 | 0.407095 | 9864.92ms | 501648 | 160 | 1.62037e+09 | 781719 | 0.0744812 | 1(Win) | true |
| Glaze | 428.937 | 0.570735 | 7068.97ms | 501648 | 30 | 1.21563e+09 | 1.11534e+06 | 0.210333 | 2(Loss) | true |
| simdjson (reflection) | 418.079 | 0.362493 | 7211.79ms | 501648 | 160 | 2.75297e+09 | 1.1443e+06 | 0.0982299 | 3(Loss) | true |
| simdjson (ondemand) | 212.95 | 0.159541 | 6955.97ms | 501648 | 160 | 2.05544e+09 | 2.24657e+06 | 0.18733 | 4(Loss) | true |

----
### Int64 Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Android-GCC/Int64%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Android-GCC/Int64%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 933.801 | 0.053971 | 6532.39ms | 501648 | 640 | 4.89317e+07 | 512324 | 0.103958 | 1(Win) | true |
| simdjson (reflection) | 176.092 | 0.12706 | 8418.22ms | 501648 | 160 | 1.90659e+09 | 2.71681e+06 | 0.0272454 | 2(Loss) | true |
| Glaze | 27.4028 | 0.283845 | 5252.7ms | 501648 | 30 | 7.367e+10 | 1.74584e+07 | 0.488412 | 3(Loss) | true |

----
### Int64 Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Android-GCC/Int64%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Int64%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1366.54 | 0.0591523 | 5390.99ms | 501648 | 640 | 2.74458e+07 | 350087 | 0.358361 | 1(Win) | true |
| simdjson (reflection) | 1018.66 | 0.116038 | 8540.3ms | 501648 | 320 | 9.50369e+07 | 469644 | 0.0922148 | 2(Loss) | true |
| Glaze | 424.42 | 0.192238 | 9621.94ms | 501648 | 320 | 1.50257e+09 | 1.1272e+06 | 0.31708 | 3(Loss) | true |

----
### String Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Android-GCC/String%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/String%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1217.34 | 0.266009 | 7218.09ms | 6127099 | 80 | 1.30427e+10 | 4.80001e+06 | 0.0809874 | 1(Win) | true |
| simdjson (reflection) | 1078.05 | 0.230291 | 8134.59ms | 6127099 | 80 | 1.24644e+10 | 5.4202e+06 | 0.127014 | 2(Loss) | true |
| Glaze | 1011.85 | 0.301857 | 8690.26ms | 6127099 | 30 | 9.11594e+09 | 5.77482e+06 | 0.175443 | 3(Loss) | true |
| simdjson (ondemand) | 935.368 | 0.0835991 | 9389.81ms | 6127099 | 40 | 1.09096e+09 | 6.24701e+06 | 0.0153909 | 4(Loss) | true |

----
### String Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Android-GCC/String%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/String%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2272.85 | 0.109507 | 7979.97ms | 6127099 | 160 | 1.26815e+09 | 2.5709e+06 | 0.00184278 | 1(Win) | true |
| Glaze | 1765.96 | 0.0766037 | 10267.5ms | 6127099 | 160 | 1.02793e+09 | 3.30882e+06 | 0.00631572 | 2(Loss) | true |
| simdjson (reflection) | 1235 | 0.23146 | 7013.01ms | 6127099 | 80 | 9.59437e+09 | 4.73137e+06 | 0.180666 | 3(Loss) | true |
| simdjson (ondemand) | 952.293 | 0.315205 | 9206.11ms | 6127099 | 40 | 1.49629e+10 | 6.13599e+06 | 0.61809 | 4(Loss) | true |

----
### String Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Android-GCC/String%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Android-GCC/String%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1080.13 | 0.206805 | 8169.24ms | 6127099 | 80 | 1.00131e+10 | 5.40977e+06 | 0.0152735 | 1(Win) | true |
| Glaze | 1015.29 | 0.383965 | 8628.1ms | 6127095 | 40 | 1.95332e+10 | 5.75526e+06 | 0.174346 | 2(Loss) | true |
| simdjson (reflection) | 853.226 | 0.199238 | 10485.6ms | 6127099 | 80 | 1.48942e+10 | 6.84843e+06 | 0.110228 | 3(Loss) | true |

----
### String Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Android-GCC/String%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/String%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3606.53 | 0.511335 | 6022.6ms | 6127099 | 40 | 2.74537e+09 | 1.62019e+06 | 0.128113 | 1(Win) | true |
| simdjson (reflection) | 2682.5 | 0.217982 | 8168.12ms | 6127099 | 80 | 1.80368e+09 | 2.17829e+06 | 0.0816197 | 2(Loss) | true |
| Glaze | 2008.89 | 0.362829 | 5106.84ms | 6127095 | 40 | 4.45512e+09 | 2.90869e+06 | 0.481719 | 3(Loss) | true |

----
### Uint64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Android-GCC/Uint64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Uint64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 649.244 | 0.186605 | 9378.61ms | 501973 | 640 | 1.21164e+09 | 737348 | 0.00384726 | 1(Win) | true |
| simdjson (reflection) | 476.602 | 0.391838 | 6358.94ms | 501973 | 80 | 1.23923e+09 | 1.00444e+06 | 0.289851 | 2(Loss) | true |
| Glaze | 465.248 | 0.261111 | 6471.73ms | 501973 | 320 | 2.30989e+09 | 1.02895e+06 | 0.0517982 | 3(Loss) | true |
| simdjson (ondemand) | 223.705 | 0.362706 | 6621.07ms | 501973 | 40 | 2.40979e+09 | 2.13996e+06 | 0.158092 | 4(Loss) | true |

----
### Uint64 Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Android-GCC/Uint64%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Android-GCC/Uint64%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1003.79 | 0.109341 | 6057.83ms | 501973 | 320 | 8.70152e+07 | 476914 | 0.0124907 | 1(Win) | true |
| simdjson (reflection) | 182.807 | 0.120046 | 8139.04ms | 501973 | 160 | 1.58121e+09 | 2.61871e+06 | 0.143935 | 2(Loss) | true |
| Glaze | 151.05 | 0.106669 | 9817ms | 501973 | 160 | 1.82859e+09 | 3.16927e+06 | 0.108498 | 3(Loss) | true |

----
### Uint64 Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Android-GCC/Uint64%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Uint64%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1555.52 | 0.122585 | 9501.81ms | 501973 | 320 | 4.55446e+07 | 307756 | 0.0829541 | 1(Win) | true |
| simdjson (reflection) | 1128.44 | 0.10706 | 7991.05ms | 501973 | 320 | 6.60098e+07 | 424232 | 0.154124 | 2(Loss) | true |
| Glaze | 421.413 | 0.220192 | 9492.67ms | 501973 | 320 | 2.00215e+09 | 1.13598e+06 | 0.831449 | 3(Loss) | true |

----
### Apache Builds Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1181.09 | 0.0603249 | 7668.2ms | 94653 | 4890 | 1.03946e+07 | 76428 | 0.00797584 | 1(Win) | true |
| Glaze | 1173.19 | 0.059824 | 7702.98ms | 94653 | 4890 | 1.03607e+07 | 76942.4 | 0.223903 | 2(Loss) | true |
| Jsonifier (two-stage) | 1132.2 | 0.0580084 | 7970.29ms | 94653 | 4890 | 1.04595e+07 | 79728 | 0.00519313 | 3(Loss) | true |
| simdjson (reflection) | 911.182 | 0.135708 | 5050.51ms | 94653 | 640 | 1.15678e+07 | 99067.1 | 0.0454128 | 4(Loss) | true |
| simdjson (ondemand) | 883.65 | 0.0651029 | 5218.38ms | 94653 | 2560 | 1.13227e+07 | 102154 | 0.0784996 | 5(Loss) | true |

----
### Apache Builds Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Apache%20Builds%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Apache%20Builds%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1827.78 | 0.0300423 | 6727.91ms | 94653 | 4890 | 1.07646e+06 | 49386.8 | 0.0230586 | 1(Win) | true |
| Glaze | 1696.71 | 0.0679231 | 7132.31ms | 94653 | 2560 | 3.34295e+06 | 53201.9 | 0.0343744 | 2(Loss) | true |
| Jsonifier (two-stage) | 1687.27 | 0.0669601 | 7151.65ms | 94653 | 1280 | 1.64264e+06 | 53499.6 | 0.0287507 | 3(Loss) | true |
| simdjson (reflection) | 1220.77 | 0.140668 | 9182.39ms | 94653 | 320 | 3.46213e+06 | 73943.7 | 0.011188 | 4(Loss) | true |
| simdjson (ondemand) | 1203.04 | 0.0330884 | 9257.85ms | 94653 | 2560 | 1.57797e+06 | 75033.1 | 0.000157222 | 5(Loss) | true |

----
### Apache Builds Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Apache%20Builds%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Android-GCC/Apache%20Builds%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 13394.1 | 0.154942 | 682.891ms | 94653 | 1280 | 139570 | 6739.4 | 0.215943 | 1(Win) | true |
| simdjson (reflection) | 12457 | 0.0365728 | 737.936ms | 94653 | 80 | 561.889 | 7246.4 | 0.0403812 | 2(Loss) | true |
| Glaze | 2871.8 | 0.135197 | 3110.7ms | 94653 | 4890 | 8.83082e+06 | 31432.6 | 0.144171 | 3(Loss) | true |

----
### Apache Builds Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Apache%20Builds%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Apache%20Builds%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 12976.4 | 0.168451 | 682.129ms | 94653 | 4890 | 671454 | 6956.33 | 0.220786 | 1(Win) | true |
| simdjson (reflection) | 12629.9 | 0.0431165 | 752.995ms | 94653 | 40 | 379.856 | 7147.2 | 0.0307908 | 2(Loss) | true |
| Glaze | 3077.1 | 0.167672 | 2905.1ms | 94653 | 4890 | 1.18308e+07 | 29335.4 | 0.1318 | 3(Loss) | true |

----
### Apache Builds Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1417.65 | 0.0539795 | 8561.65ms | 124597 | 4890 | 1.00102e+07 | 83818.4 | 0.104119 | 1(Win) | true |
| Glaze | 1315.11 | 0.052253 | 9022.1ms | 124597 | 4890 | 1.08999e+07 | 90353.7 | 0.0178287 | 2(Loss) | true |
| Jsonifier (two-stage) | 1234.23 | 0.10162 | 9186.38ms | 124597 | 1280 | 1.22516e+07 | 96274.9 | 0.0190004 | 3(Loss) | true |
| simdjson (reflection) | 1152.31 | 0.139385 | 5254.77ms | 124597 | 640 | 1.32217e+07 | 103119 | 0.175312 | 4(Loss) | true |
| simdjson (ondemand) | 1118.47 | 0.0471131 | 5452.47ms | 124597 | 2560 | 6.41343e+06 | 106239 | 0.186933 | 5(Loss) | true |

----
### Apache Builds Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2097.27 | 0.041051 | 7467.79ms | 124597 | 2560 | 1.38482e+06 | 56656.9 | 0.0325035 | 1(Win) | true |
| Glaze | 1885.29 | 0.0320855 | 8110.41ms | 124597 | 4890 | 1.9998e+06 | 63027.5 | 0.0247005 | 2(Loss) | true |
| Jsonifier (two-stage) | 1756.39 | 0.0442623 | 8690.25ms | 124597 | 4890 | 4.38482e+06 | 67653.1 | 0.127755 | 3(Loss) | true |
| simdjson (reflection) | 1524.37 | 0.0505628 | 9574.49ms | 124597 | 2560 | 3.97683e+06 | 77950.2 | 0.00814188 | 4(Loss) | true |
| simdjson (ondemand) | 1494.53 | 0.0324699 | 9711.49ms | 124597 | 2560 | 1.7061e+06 | 79506.3 | 0.00409886 | 5(Loss) | true |

----
### Apache Builds Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Android-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 14512.9 | 0.220879 | 940.426ms | 136037 | 30 | 11695.9 | 8939.27 | 0.0972288 | 1(Win) | true |
| Glaze | 2893.09 | 0.0995973 | 4462.06ms | 136076 | 4890 | 9.75986e+06 | 44855.9 | 0.0966646 | 2(Loss) | true |
| simdjson (reflection) | 427.385 | 0.0467851 | 7742.96ms | 136037 | 1280 | 2.58167e+07 | 303555 | 0.00620395 | 3(Loss) | true |

----
### Apache Builds Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 14229.2 | 0.060713 | 957.453ms | 136037 | 80 | 2451.34 | 9117.49 | 0.0736765 | 1(Win) | true |
| Glaze | 3131.3 | 0.0437112 | 4256.66ms | 136076 | 30 | 9845.14 | 41443.6 | 0.0252616 | 2(Loss) | true |
| simdjson (reflection) | 424.416 | 0.0564655 | 7793.87ms | 136037 | 1280 | 3.81335e+07 | 305679 | 0.0192089 | 3(Loss) | true |

----
### Apache Builds Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Apache%20Builds%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Apache%20Builds%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1928.05 | 0.0185578 | 4763.94ms | 94653 | 80 | 6039.13 | 46818.4 | 0.0123334 | 1(Win) | true |
| Jsonifier | 1765.8 | 0.0927942 | 5089.63ms | 94653 | 4890 | 1.10036e+07 | 51120.1 | 0.1875 | 2(Loss) | true |
| Glaze | 1653.33 | 0.120765 | 5429.76ms | 94653 | 2560 | 1.11295e+07 | 54597.7 | 0.221875 | 3(Loss) | true |
| simdjson (reflection) | 1500.06 | 0.0818269 | 5997.79ms | 94653 | 4890 | 1.18564e+07 | 60176.3 | 0.0546157 | 4(Loss) | true |
| simdjson (ondemand) | 1295.29 | 0.0665891 | 6949.42ms | 94653 | 4890 | 1.05306e+07 | 69689.8 | 0.121198 | 5(Loss) | true |

----
### Apache Builds Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Apache%20Builds%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Apache%20Builds%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2518.87 | 0.0632546 | 4342.31ms | 94653 | 2560 | 1.31547e+06 | 35836.8 | 0.011622 | 1(Win) | true |
| Jsonifier | 2280.43 | 0.0438589 | 4723.64ms | 94653 | 4890 | 1.47387e+06 | 39583.8 | 0.0410007 | 2(Loss) | true |
| Glaze | 2174.28 | 0.0427321 | 4908.22ms | 94653 | 2560 | 805725 | 41516.3 | 0.0394428 | 3(Loss) | true |
| simdjson (reflection) | 1743.91 | 0.0519267 | 5965.68ms | 94653 | 4890 | 3.53272e+06 | 51761.9 | 0.103977 | 4(Loss) | true |
| simdjson (ondemand) | 1676.38 | 0.0337571 | 6130.95ms | 94653 | 4890 | 1.61572e+06 | 53847.2 | 0.0566689 | 5(Loss) | true |

----
### Apache Builds Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Apache%20Builds%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Apache%20Builds%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2199.23 | 0.0444472 | 5503.55ms | 124597 | 30 | 17301.6 | 54030.4 | 0.104338 | 1(Win) | true |
| Jsonifier | 2044.17 | 0.0779177 | 5800.14ms | 124597 | 4890 | 1.00315e+07 | 58128.8 | 0.137444 | 2(Loss) | true |
| simdjson (reflection) | 1860.62 | 0.107131 | 6369.63ms | 124597 | 2560 | 1.19833e+07 | 63863.2 | 0.00249551 | 3(Loss) | true |
| Glaze | 1819.42 | 0.0709301 | 6512.68ms | 124597 | 4890 | 1.04935e+07 | 65309.4 | 0.198374 | 4(Loss) | true |
| simdjson (ondemand) | 1577.74 | 0.0636636 | 7509.62ms | 124597 | 4890 | 1.12418e+07 | 75313.6 | 0.0499347 | 5(Loss) | true |

----
### Apache Builds Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Apache%20Builds%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Apache%20Builds%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2751.47 | 0.0309717 | 5086.98ms | 124597 | 4890 | 874836 | 43186 | 0.0318699 | 1(Win) | true |
| Jsonifier | 2641.77 | 0.0330302 | 5259.38ms | 124597 | 2560 | 565050 | 44979.3 | 0.0484493 | 2(Loss) | true |
| Glaze | 2202.6 | 0.0506629 | 6160.44ms | 124597 | 2560 | 1.91233e+06 | 53947.5 | 0.0314054 | 3(Loss) | true |
| simdjson (reflection) | 2135.37 | 0.0630276 | 6339.64ms | 124597 | 2560 | 3.149e+06 | 55646.2 | 0.0972274 | 4(Loss) | true |
| simdjson (ondemand) | 2052 | 0.0334522 | 6538.18ms | 124597 | 4890 | 1.83492e+06 | 57906.8 | 0.0397585 | 5(Loss) | true |

----
### Canada Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Canada%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Canada%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 742.868 | 0.131614 | 8990.77ms | 2251027 | 160 | 2.31454e+09 | 2.88981e+06 | 0.493142 | 1(Win) | true |
| Jsonifier (two-stage) | 695.6 | 0.197737 | 9549.81ms | 2251027 | 30 | 1.11722e+09 | 3.08618e+06 | 0.0672041 | 2(Loss) | true |
| Glaze | 628.101 | 0.165356 | 10361.2ms | 2251027 | 160 | 5.11047e+09 | 3.41784e+06 | 0.0832947 | 3(Loss) | true |
| simdjson (reflection) | 548.814 | 0.215126 | 5873.64ms | 2251027 | 40 | 2.8324e+09 | 3.91161e+06 | 0.128041 | 4(Loss) | true |
| simdjson (ondemand) | 540.338 | 0.133152 | 5961.41ms | 2251027 | 80 | 2.23882e+09 | 3.97297e+06 | 0.0393198 | 5(Loss) | true |

----
### Canada Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Canada%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Canada%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 958.947 | 0.170876 | 8970.81ms | 2251027 | 160 | 2.34129e+09 | 2.23865e+06 | 0.372514 | 1(Win) | true |
| Jsonifier (two-stage) | 886.835 | 0.120869 | 9510.9ms | 2251027 | 160 | 1.3697e+09 | 2.42068e+06 | 0.0435323 | 2(Loss) | true |
| Glaze | 797.665 | 0.256343 | 5014.57ms | 2251027 | 80 | 3.80762e+09 | 2.69129e+06 | 0.411646 | 3(Loss) | true |
| simdjson (ondemand) | 674.554 | 0.229752 | 5739.6ms | 2251027 | 30 | 1.60386e+09 | 3.18247e+06 | 0.100334 | 4(Loss) | true |
| simdjson (reflection) | 661.48 | 0.295236 | 5822.94ms | 2251027 | 30 | 2.75415e+09 | 3.24537e+06 | 0.0286111 | 5(Loss) | true |

----
### Canada Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Canada%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Android-GCC/Canada%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (reflection) | 1530.92 | 0.0963967 | 8201.93ms | 2090326 | 320 | 5.04196e+08 | 1.30216e+06 | 0.0189458 | 1(Win) | true |
| Glaze | 1167.86 | 0.120723 | 5293.36ms | 2090234 | 160 | 6.79372e+08 | 1.70688e+06 | 0.0475864 | 2(Loss) | true |
| Jsonifier | 1132.87 | 0.150126 | 5455.78ms | 2090326 | 160 | 1.1166e+09 | 1.75968e+06 | 0.0274411 | 3(Loss) | true |

----
### Canada Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Canada%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Canada%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (reflection) | 1527.94 | 0.0922811 | 8222.46ms | 2090326 | 320 | 4.63867e+08 | 1.30469e+06 | 0.0675418 | 1(Win) | true |
| Glaze | 1236.8 | 0.139973 | 5002.95ms | 2090234 | 160 | 8.14327e+08 | 1.61175e+06 | 0.0608798 | 2(Loss) | true |
| Jsonifier | 1132.15 | 0.188642 | 5461.9ms | 2090326 | 80 | 8.82648e+08 | 1.7608e+06 | 0.175689 | 3(Loss) | true |

----
### Canada Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Canada%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Canada%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1504.75 | 0.216021 | 5097.03ms | 5373214 | 80 | 4.32934e+09 | 3.40542e+06 | 0.00636812 | 1(Win) | true |
| Jsonifier (two-stage) | 1398.41 | 0.434793 | 5500.79ms | 5373214 | 40 | 1.01537e+10 | 3.66437e+06 | 0.247878 | 2(Loss) | true |
| Glaze | 1179.31 | 0.0945068 | 6516.82ms | 5373214 | 80 | 1.34905e+09 | 4.34516e+06 | 0.0262614 | 3(Loss) | true |
| simdjson (reflection) | 1137.69 | 0.283007 | 6761.71ms | 5373214 | 40 | 6.49937e+09 | 4.50411e+06 | 0.0172169 | 4(Loss) | true |
| simdjson (ondemand) | 1121.46 | 0.203499 | 6850.41ms | 5373214 | 80 | 6.91699e+09 | 4.56932e+06 | 0.0648997 | 5(Loss) | true |

----
### Canada Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Canada%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Canada%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1869.61 | 0.374193 | 5083.1ms | 5373214 | 30 | 3.15559e+09 | 2.74084e+06 | 0.0614788 | 1(Win) | true |
| Jsonifier (two-stage) | 1713.03 | 0.610797 | 5464.41ms | 5373214 | 40 | 1.33534e+10 | 2.99136e+06 | 0.0846053 | 2(Loss) | true |
| Glaze | 1427.02 | 0.0965535 | 6409.51ms | 5373214 | 80 | 9.61694e+08 | 3.59092e+06 | 0.26451 | 3(Loss) | true |
| simdjson (ondemand) | 1349.92 | 0.259694 | 6663.23ms | 5373214 | 80 | 7.77435e+09 | 3.79599e+06 | 0.122741 | 4(Loss) | true |
| simdjson (reflection) | 1338.41 | 0.244428 | 6706.73ms | 5373214 | 80 | 7.0062e+09 | 3.82864e+06 | 0.1427 | 5(Loss) | true |

----
### Canada Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Canada%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Android-GCC/Canada%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2979.83 | 0.647586 | 6895.83ms | 6661989 | 80 | 1.52514e+10 | 2.13213e+06 | 1.16155 | 1(Win) | true |
| Glaze | 2232.69 | 0.101042 | 8831.33ms | 6661897 | 160 | 1.32269e+09 | 2.84557e+06 | 0.193364 | 2(Loss) | true |
| simdjson (reflection) | 196.549 | 0.203215 | 9728.32ms | 6661989 | 30 | 1.29449e+11 | 3.23246e+07 | 0.210141 | 3(Loss) | true |

----
### Canada Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Canada%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Canada%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | 2788.64 | 0.577705 | 6775.93ms | 6661989 | 80 | 1.38588e+10 | 2.2783e+06 | 2.71939 | -(Win) | false |
| Glaze | 2625.7 | 0.108091 | 7502.5ms | 6661897 | 80 | 5.47238e+08 | 2.41965e+06 | 0.0167779 | 2(Loss) | true |
| simdjson (reflection) | 256.81 | 0.203549 | 7450.74ms | 6661989 | 30 | 7.60755e+10 | 2.47396e+07 | 0.324034 | 3(Loss) | true |

----
### Canada Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Canada%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Canada%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Glaze | 9780.04 | 0.148225 | 5613.66ms | 2251027 | 160 | 1.69373e+07 | 219503 | 0.204609 | 1(Win) | true |
| Jsonifier (two-stage) | 5336.15 | 0.0671677 | 5121.12ms | 2251027 | 640 | 4.67311e+07 | 402302 | 0.0846593 | 2(Loss) | true |
| simdjson (reflection) | 4396.45 | 0.0665172 | 6204.14ms | 2251027 | 640 | 6.75158e+07 | 488291 | 0.0850527 | 3(Loss) | true |
| simdjson (ondemand) | 4067.51 | 0.0884367 | 6700.52ms | 2251027 | 640 | 1.39428e+08 | 527779 | 0.0284907 | 4(Loss) | true |
| Jsonifier | 730.599 | 0.0909345 | 9115.92ms | 2251027 | 40 | 2.85575e+08 | 2.93834e+06 | 0.0821869 | 5(Loss) | true |

----
### Canada Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Canada%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Canada%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Glaze | 9736.24 | 0.0588171 | 5614.46ms | 2251027 | 1280 | 2.15277e+07 | 220490 | 0.100191 | 1(Win) | true |
| Jsonifier (two-stage) | 5344.72 | 0.0605061 | 5106.29ms | 2251027 | 640 | 3.77999e+07 | 401658 | 0.0337314 | 2(Loss) | true |
| simdjson (reflection) | 4389.41 | 0.0694017 | 6217.65ms | 2251027 | 640 | 7.37342e+07 | 489074 | 0.0286232 | 3(Loss) | true |
| simdjson (ondemand) | 4086.2 | 0.0860131 | 6659.51ms | 2251027 | 640 | 1.30687e+08 | 525365 | 0.534149 | 4(Loss) | true |
| Jsonifier | 730.582 | 0.0412386 | 9113.69ms | 2251027 | 160 | 2.34937e+08 | 2.93841e+06 | 0.181477 | 5(Loss) | true |

----
### Canada Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Canada%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Canada%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Glaze | 9305.13 | 0.198146 | 6984.19ms | 5373214 | 320 | 3.81019e+08 | 550696 | 0.0695363 | 1(Win) | true |
| Jsonifier (two-stage) | 7098.32 | 0.134189 | 9193.54ms | 5373214 | 640 | 6.00579e+08 | 721903 | 0.256368 | 2(Loss) | true |
| simdjson (reflection) | 5267.17 | 0.171531 | 6168.04ms | 5373214 | 320 | 8.91143e+08 | 972875 | 0.143111 | 3(Loss) | true |
| simdjson (ondemand) | 5030.32 | 0.262738 | 6416.87ms | 5373214 | 160 | 1.14615e+09 | 1.01868e+06 | 1.07015 | 4(Loss) | true |
| Jsonifier | 1264.16 | 0.215353 | 6109.7ms | 5373214 | 80 | 6.0962e+09 | 4.05353e+06 | 0.0255468 | 5(Loss) | true |

----
### Canada Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Canada%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Canada%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Glaze | 9351.09 | 0.188222 | 6961.33ms | 5373214 | 320 | 3.40435e+08 | 547989 | 0.0428355 | 1(Win) | true |
| Jsonifier (two-stage) | 7080.97 | 0.291109 | 9179.12ms | 5373214 | 160 | 7.1009e+08 | 723671 | 0.199009 | 2(Loss) | true |
| simdjson (reflection) | 5188.91 | 0.547385 | 6172.15ms | 5373214 | 40 | 1.16886e+09 | 987548 | 0.153153 | 3(Loss) | true |
| simdjson (ondemand) | 5067.42 | 0.303477 | 6418.27ms | 5373214 | 80 | 7.5342e+08 | 1.01122e+06 | 0.180106 | 4(Loss) | true |
| Jsonifier | 1259.02 | 0.381844 | 6086.58ms | 5373214 | 30 | 7.24597e+09 | 4.07007e+06 | 0.081938 | 5(Loss) | true |

----
### CitmCatalog Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1874.57 | 0.115368 | 6495.38ms | 500299 | 160 | 1.3796e+07 | 254524 | 0.203189 | 1(Win) | true |
| Jsonifier (two-stage) | 1291.89 | 0.0501275 | 9427.04ms | 500299 | 1280 | 4.387e+07 | 369320 | 0.0514505 | 2(Loss) | true |
| Glaze | 1280.79 | 0.0462807 | 9503.22ms | 500299 | 1280 | 3.80467e+07 | 372523 | 0.034193 | 3(Loss) | true |
| simdjson (reflection) | 1081.71 | 0.130403 | 5607.58ms | 500299 | 160 | 5.29345e+07 | 441083 | 0.000732577 | 4(Loss) | true |
| simdjson (ondemand) | 983.792 | 0.0571598 | 6167.32ms | 500299 | 640 | 4.91829e+07 | 484983 | 0.0589593 | 5(Loss) | true |

----
### CitmCatalog Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/CitmCatalog%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/CitmCatalog%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2382.19 | 0.0601002 | 6163.26ms | 500299 | 640 | 9.27335e+06 | 200287 | 0.0556649 | 1(Win) | true |
| Jsonifier (two-stage) | 1535.93 | 0.127111 | 9067.64ms | 500299 | 160 | 2.4946e+07 | 310641 | 0.10048 | 2(Loss) | true |
| Glaze | 1499.18 | 0.0378742 | 9214.8ms | 500299 | 1280 | 1.85973e+07 | 318256 | 0.0273518 | 3(Loss) | true |
| simdjson (reflection) | 1253.59 | 0.0864692 | 5366.2ms | 500299 | 320 | 3.46594e+07 | 380605 | 0.0628145 | 4(Loss) | true |
| simdjson (ondemand) | 1149.45 | 0.0792058 | 5822.75ms | 500299 | 320 | 3.45896e+07 | 415088 | 0.00366099 | 5(Loss) | true |

----
### CitmCatalog Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/CitmCatalog%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Android-GCC/CitmCatalog%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (reflection) | 8673.62 | 0.0517768 | 5505.71ms | 500299 | 4890 | 3.96678e+06 | 55008.4 | 0.0425063 | 1(Win) | true |
| Jsonifier | 8105.89 | 0.068145 | 5893.48ms | 500299 | 2560 | 4.11876e+06 | 58861.2 | 0.0366363 | 2(Loss) | true |
| Glaze | 2290.77 | 0.0805234 | 5316.83ms | 500299 | 640 | 1.8002e+07 | 208280 | 0.0290585 | 3(Loss) | true |

----
### CitmCatalog Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/CitmCatalog%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/CitmCatalog%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (reflection) | 8468.5 | 0.125582 | 5596.77ms | 500299 | 2560 | 1.28158e+07 | 56340.9 | 0.0407169 | 1(Win) | true |
| Jsonifier | 7885.92 | 0.112766 | 6051.48ms | 500299 | 2560 | 1.19165e+07 | 60503.1 | 0.0886249 | 2(Loss) | true |
| Glaze | 2386.94 | 0.177393 | 5096.36ms | 500299 | 80 | 1.00586e+07 | 199889 | 0.0491703 | 3(Loss) | true |

----
### CitmCatalog Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3130.61 | 0.107537 | 8921.27ms | 1151920 | 320 | 4.55667e+07 | 350908 | 0.127636 | 1(Win) | true |
| Jsonifier (two-stage) | 2567.65 | 0.199176 | 5412.51ms | 1151920 | 40 | 2.90474e+07 | 427844 | 0.0366935 | 2(Loss) | true |
| simdjson (reflection) | 2183.68 | 0.196991 | 6406.74ms | 1151920 | 80 | 7.85688e+07 | 503075 | 0.031325 | 3(Loss) | true |
| Glaze | 2001.95 | 0.0750409 | 6980.13ms | 1151920 | 320 | 5.42606e+07 | 548743 | 0.0660306 | 4(Loss) | true |
| simdjson (ondemand) | 1995.48 | 0.0701905 | 6991.25ms | 1151920 | 640 | 9.55625e+07 | 550523 | 0.0120575 | 5(Loss) | true |

----
### CitmCatalog Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/CitmCatalog%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/CitmCatalog%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3719.56 | 0.0537036 | 8622.79ms | 1151920 | 1280 | 3.22017e+07 | 295346 | 0.0677699 | 1(Win) | true |
| Jsonifier (two-stage) | 2985.47 | 0.110883 | 5272.63ms | 1151920 | 320 | 5.3272e+07 | 367967 | 0.141054 | 2(Loss) | true |
| simdjson (reflection) | 2491.47 | 0.0603637 | 6160.83ms | 1151920 | 640 | 4.53381e+07 | 440926 | 0.0852083 | 3(Loss) | true |
| simdjson (ondemand) | 2313.2 | 0.0612014 | 6614.95ms | 1151920 | 640 | 5.40657e+07 | 474908 | 0.019138 | 4(Loss) | true |
| Glaze | 2218.8 | 0.0755615 | 6844.89ms | 1151920 | 320 | 4.47876e+07 | 495112 | 0.0306919 | 5(Loss) | true |

----
### CitmCatalog Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/CitmCatalog%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Android-GCC/CitmCatalog%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 11675.8 | 0.136446 | 6002.82ms | 1439562 | 640 | 1.64738e+07 | 117583 | 0.00665309 | 1(Win) | true |
| Glaze | 3104.94 | 0.0802673 | 5620.36ms | 1439584 | 640 | 8.06168e+07 | 442165 | 0.155334 | 2(Loss) | true |
| simdjson (reflection) | 320.307 | 0.305664 | 6461.36ms | 1439562 | 30 | 5.14918e+09 | 4.28612e+06 | 0.153061 | 3(Loss) | true |

----
### CitmCatalog Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/CitmCatalog%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/CitmCatalog%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 12686.6 | 0.0475469 | 5518.28ms | 1439562 | 2560 | 6.77725e+06 | 108214 | 0.081106 | 1(Win) | true |
| Glaze | 3574.56 | 0.151326 | 9784.27ms | 1439584 | 160 | 5.40474e+07 | 384073 | 0.0685463 | 2(Loss) | true |
| simdjson (reflection) | 314.28 | 0.271342 | 6556.96ms | 1439562 | 40 | 5.61982e+09 | 4.36831e+06 | 0.0485176 | 3(Loss) | true |

----
### CitmCatalog Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/CitmCatalog%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/CitmCatalog%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Glaze | 4605.71 | 0.0662943 | 5276.43ms | 500299 | 2560 | 1.20742e+07 | 103594 | 0.0718711 | 1(Win) | true |
| Jsonifier (two-stage) | 3023.02 | 0.0486669 | 8068.84ms | 500299 | 1280 | 7.55186e+06 | 157830 | 0.0335829 | 2(Loss) | true |
| simdjson (reflection) | 2741.65 | 0.0432894 | 8885.9ms | 500299 | 2560 | 1.45291e+07 | 174028 | 0.0026568 | 3(Loss) | true |
| simdjson (ondemand) | 2691.9 | 0.0338729 | 9051.34ms | 500299 | 2560 | 9.22755e+06 | 177244 | 0.0532587 | 4(Loss) | true |
| Jsonifier | 1387.33 | 0.0329264 | 8782.7ms | 500299 | 1280 | 1.64134e+07 | 343914 | 0.182326 | 5(Loss) | true |

----
### CitmCatalog Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/CitmCatalog%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/CitmCatalog%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Glaze | 4682.68 | 0.0509844 | 5206.54ms | 500299 | 2560 | 6.90852e+06 | 101891 | 0.000732637 | 1(Win) | true |
| Jsonifier (two-stage) | 3042.65 | 0.0414868 | 8014.41ms | 500299 | 2560 | 1.08346e+07 | 156811 | 0.0134287 | 2(Loss) | true |
| simdjson (reflection) | 2740.54 | 0.0424541 | 8893.44ms | 500299 | 2560 | 1.39851e+07 | 174098 | 0.00827478 | 3(Loss) | true |
| simdjson (ondemand) | 2721.08 | 0.0313465 | 8974.65ms | 500299 | 2560 | 7.73382e+06 | 175343 | 0.0064314 | 4(Loss) | true |
| Jsonifier | 1386.89 | 0.0301578 | 8725.55ms | 500299 | 1280 | 1.37779e+07 | 344024 | 0.0156927 | 5(Loss) | true |

----
### CitmCatalog Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/CitmCatalog%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/CitmCatalog%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Glaze | 6632.71 | 0.0323606 | 8473.27ms | 1151920 | 2560 | 7.35422e+06 | 165627 | 0.0444488 | 1(Win) | true |
| Jsonifier (two-stage) | 5410.25 | 0.048248 | 5181.37ms | 1151920 | 1280 | 1.22851e+07 | 203051 | 0.124779 | 2(Loss) | true |
| simdjson (reflection) | 4700.85 | 0.0486361 | 5965.55ms | 1151920 | 1280 | 1.65356e+07 | 233693 | 0.0630765 | 3(Loss) | true |
| simdjson (ondemand) | 4636.09 | 0.0454639 | 6042.11ms | 1151920 | 1280 | 1.48554e+07 | 236958 | 0.0376722 | 4(Loss) | true |
| Jsonifier | 1638.02 | 0.0415875 | 8502.34ms | 1151920 | 320 | 2.48934e+07 | 670662 | 0.106365 | 5(Loss) | true |

----
### CitmCatalog Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/CitmCatalog%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/CitmCatalog%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Glaze | 6664.62 | 0.0338251 | 8430.06ms | 1151920 | 2560 | 7.95812e+06 | 164834 | 0.0376428 | 1(Win) | true |
| Jsonifier (two-stage) | 5440.92 | 0.0501525 | 5148.29ms | 1151920 | 1280 | 1.31249e+07 | 201906 | 0.0412083 | 2(Loss) | true |
| simdjson (reflection) | 4706.36 | 0.0443784 | 5954.6ms | 1151920 | 1280 | 1.3735e+07 | 233419 | 0.048505 | 3(Loss) | true |
| simdjson (ondemand) | 4681.91 | 0.133023 | 5995.72ms | 1151920 | 80 | 7.79363e+06 | 234639 | 0.00777319 | 4(Loss) | true |
| Jsonifier | 1651.7 | 0.0729476 | 8459.98ms | 1151920 | 80 | 1.8832e+07 | 665108 | 0.029325 | 5(Loss) | true |

----
### Discord Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Discord%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Discord%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1753.01 | 0.129843 | 3049.61ms | 56369 | 4890 | 7.75284e+06 | 30666 | 0.317839 | 1(Win) | true |
| Glaze | 1375.48 | 0.105932 | 3889.73ms | 56369 | 4890 | 8.38173e+06 | 39082.7 | 0.0598914 | 2(Loss) | true |
| Jsonifier (two-stage) | 1351.6 | 0.109911 | 3951.08ms | 56369 | 4890 | 9.34502e+06 | 39773.4 | 0.114775 | 3(Loss) | true |
| simdjson (ondemand) | 1000.38 | 0.114165 | 5352.2ms | 56369 | 2560 | 9.63523e+06 | 53737.4 | 0.000980598 | 4(Loss) | true |
| simdjson (reflection) | 901.574 | 0.0975222 | 5961.09ms | 56369 | 4890 | 1.65346e+07 | 59626.5 | 0.0213319 | 5(Loss) | true |

----
### Discord Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Discord%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Discord%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2474.91 | 0.0445016 | 2726.07ms | 56369 | 4890 | 456901 | 21721.1 | 0.0310295 | 1(Win) | true |
| Glaze | 1861.73 | 0.0355252 | 3431.86ms | 56369 | 2560 | 269376 | 28875 | 0.0580492 | 2(Loss) | true |
| Jsonifier (two-stage) | 1778.79 | 0.0460731 | 3594.73ms | 56369 | 4890 | 948064 | 30221.5 | 0.0440079 | 3(Loss) | true |
| simdjson (ondemand) | 1225.46 | 0.0394182 | 4965.87ms | 56369 | 4890 | 1.46213e+06 | 43867.4 | 0.0331674 | 4(Loss) | true |
| simdjson (reflection) | 1018.36 | 0.085816 | 5895.03ms | 56369 | 4890 | 1.00352e+07 | 52788.6 | 0.0153815 | 5(Loss) | true |

----
### Discord Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Discord%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Android-GCC/Discord%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 11294.9 | 0.0691001 | 493.586ms | 56369 | 80 | 865.289 | 4759.45 | 0.103896 | 1(Win) | true |
| simdjson (reflection) | 10252.7 | 0.166585 | 519.809ms | 56369 | 4890 | 373069 | 5243.29 | 0.375603 | 2(Loss) | true |
| Glaze | 2648.27 | 0.347645 | 2048.29ms | 56369 | 640 | 3.18719e+06 | 20299.2 | 0.825559 | 3(Loss) | true |

----
### Discord Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Discord%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Discord%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 11685.7 | 0.0676801 | 503.188ms | 56369 | 80 | 775.504 | 4600.3 | 0.154642 | 1(Win) | true |
| simdjson (reflection) | 10896.7 | 0.0553411 | 541.305ms | 56369 | 80 | 596.313 | 4933.38 | 0.0735331 | 2(Loss) | true |
| Glaze | 2743.6 | 0.403559 | 1946.16ms | 56369 | 1280 | 8.00319e+06 | 19593.8 | 0.372598 | 3(Loss) | true |

----
### Discord Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Discord%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Discord%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2191.74 | 0.119846 | 3624.81ms | 83958 | 4890 | 9.37343e+06 | 36531.9 | 0.0607794 | 1(Win) | true |
| Jsonifier (two-stage) | 1885.44 | 0.0939046 | 4314.09ms | 83958 | 40 | 63611 | 42466.8 | 0.0566253 | 2(Loss) | true |
| Glaze | 1720.66 | 0.0947162 | 4626.24ms | 83958 | 4890 | 9.49925e+06 | 46533.5 | 0.0522539 | 3(Loss) | true |
| simdjson (ondemand) | 1437.31 | 0.152622 | 5550.83ms | 83958 | 1280 | 9.25277e+06 | 55707.4 | 0.0855139 | 4(Loss) | true |
| simdjson (reflection) | 1294.38 | 0.190895 | 6169.65ms | 83958 | 1280 | 1.78484e+07 | 61858.7 | 0.382247 | 5(Loss) | true |

----
### Discord Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Discord%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Discord%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2902.83 | 0.0419026 | 3320.36ms | 83958 | 4890 | 653242 | 27583 | 0.0114599 | 1(Win) | true |
| Jsonifier (two-stage) | 2354.49 | 0.0425632 | 3976.75ms | 83958 | 2560 | 536337 | 34006.7 | 0.0365307 | 2(Loss) | true |
| Glaze | 2217.81 | 0.0343534 | 4168.99ms | 83958 | 4890 | 752185 | 36102.6 | 0.00606454 | 3(Loss) | true |
| simdjson (ondemand) | 1738.97 | 0.0381647 | 5171.6ms | 83958 | 4890 | 1.50999e+06 | 46043.8 | 0.0510074 | 4(Loss) | true |
| simdjson (reflection) | 1459.28 | 0.113712 | 6094.5ms | 83958 | 2560 | 9.96548e+06 | 54868.5 | 0.0102486 | 5(Loss) | true |

----
### Discord Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Discord%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Android-GCC/Discord%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 12190.2 | 0.288097 | 737.968ms | 94370 | 2560 | 1.15815e+06 | 7382.83 | 0.272345 | 1(Win) | true |
| Glaze | 2590 | 0.253254 | 3466.09ms | 94370 | 640 | 4.95633e+06 | 34748.3 | 0.0518054 | 2(Loss) | true |
| simdjson (reflection) | 390.793 | 0.0951594 | 5874ms | 94370 | 320 | 1.53683e+07 | 230296 | 0.0065952 | 3(Loss) | true |

----
### Discord Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Discord%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Discord%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 12920.6 | 0.0626546 | 743.028ms | 94370 | 40 | 761.846 | 6965.48 | 0.0283622 | 1(Win) | true |
| Glaze | 2807.93 | 0.0455126 | 3306.91ms | 94370 | 40 | 8511.74 | 32051.5 | 0.0966 | 2(Loss) | true |
| simdjson (reflection) | 393.226 | 0.0740083 | 5837.64ms | 94370 | 640 | 1.83622e+07 | 228871 | 0.00766474 | 3(Loss) | true |

----
### Discord Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Discord%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Discord%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1710.11 | 0.132361 | 3200.84ms | 56369 | 160 | 276994 | 31435.2 | 0.220285 | 1(Win) | true |
| simdjson (reflection) | 1486.23 | 0.138426 | 3676.13ms | 56369 | 160 | 401114 | 36170.6 | 0.00919171 | 2(Loss) | true |
| simdjson (ondemand) | 1374.51 | 0.113729 | 3880.11ms | 56369 | 4890 | 9.67467e+06 | 39110.4 | 0.134463 | 3(Loss) | true |
| Jsonifier | 1302.43 | 0.0325921 | 4215.15ms | 56369 | 40 | 7238.59 | 41274.8 | 0.140497 | 4(Loss) | true |
| Glaze | 1120.19 | 0.170184 | 4788.44ms | 56369 | 1280 | 8.53773e+06 | 47989.7 | 0.136612 | 5(Loss) | true |

----
### Discord Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Discord%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Discord%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2062.39 | 0.0538592 | 3125.43ms | 56369 | 640 | 126136 | 26065.7 | 0.0170933 | 1(Win) | true |
| simdjson (ondemand) | 1753.24 | 0.0482246 | 3579.51ms | 56369 | 4890 | 1.06917e+06 | 30662 | 0.0726611 | 2(Loss) | true |
| simdjson (reflection) | 1713 | 0.0363747 | 3663.54ms | 56369 | 4890 | 637196 | 31382.1 | 0.00629174 | 3(Loss) | true |
| Jsonifier | 1475.86 | 0.0664445 | 4165.15ms | 56369 | 1280 | 749757 | 36424.7 | 0.00638129 | 4(Loss) | true |
| Glaze | 1306.51 | 0.0274322 | 4761.75ms | 56369 | 4890 | 622998 | 41146.1 | 0.0493128 | 5(Loss) | true |

----
### Discord Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Discord%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Discord%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2233.65 | 0.122887 | 3550.12ms | 83958 | 4890 | 9.4889e+06 | 35846.5 | 0.195435 | 1(Win) | true |
| simdjson (reflection) | 2047.71 | 0.114133 | 3866.93ms | 83958 | 4890 | 9.73898e+06 | 39101.5 | 0.018826 | 2(Loss) | true |
| simdjson (ondemand) | 2001.81 | 0.125311 | 4068.85ms | 83958 | 160 | 401955 | 39998 | 0.0853219 | 3(Loss) | true |
| Jsonifier | 1717.59 | 0.12374 | 4742.01ms | 83958 | 80 | 266193 | 46616.9 | 0.199305 | 4(Loss) | true |
| Glaze | 1470.8 | 0.160113 | 5510.97ms | 83958 | 160 | 1.21559e+06 | 54438.7 | 0.059575 | 5(Loss) | true |

----
### Discord Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Discord%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Discord%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2715.35 | 0.0370893 | 3472.33ms | 83958 | 2560 | 306204 | 29487.4 | 0.0214611 | 1(Win) | true |
| simdjson (ondemand) | 2443.79 | 0.0702871 | 3777.79ms | 83958 | 1280 | 678824 | 32764.1 | 0.0034433 | 2(Loss) | true |
| simdjson (reflection) | 2396.96 | 0.0533924 | 3855.68ms | 83958 | 2560 | 814330 | 33404.2 | 0.027356 | 3(Loss) | true |
| Jsonifier | 1932.47 | 0.030407 | 4661.66ms | 83958 | 4890 | 776171 | 41433.4 | 0.0881116 | 4(Loss) | true |
| Glaze | 1649.03 | 0.0272454 | 5531.52ms | 83958 | 4890 | 855782 | 48555 | 0.0118206 | 5(Loss) | true |

----
### Github Events Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Github%20Events%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Github%20Events%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1453.04 | 0.118005 | 3523.67ms | 53331 | 4890 | 8.34285e+06 | 35002.7 | 0.151752 | 1(Win) | true |
| Glaze | 1340.42 | 0.0982197 | 3794.31ms | 53331 | 4890 | 6.79178e+06 | 37943.6 | 0.11781 | 2(Loss) | true |
| Jsonifier (two-stage) | 1273.34 | 0.0666652 | 4007.51ms | 53331 | 4890 | 3.46722e+06 | 39942.6 | 0.06388 | 3(Loss) | true |
| simdjson (ondemand) | 1150.1 | 0.209998 | 4413.07ms | 53331 | 640 | 5.51952e+06 | 44222.8 | 0.00394679 | 4(Loss) | true |
| simdjson (reflection) | 1079.86 | 0.0847879 | 4700.71ms | 53331 | 4890 | 7.7983e+06 | 47099 | 0.00335733 | 5(Loss) | true |

----
### Github Events Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Github%20Events%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Github%20Events%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2010.61 | 0.0405033 | 3239.6ms | 53331 | 4890 | 513325 | 25296 | 0.0339128 | 1(Win) | true |
| Glaze | 1833.29 | 0.0440351 | 3538.1ms | 53331 | 4890 | 729800 | 27742.7 | 0.022278 | 2(Loss) | true |
| Jsonifier (two-stage) | 1680.67 | 0.0375239 | 3721.28ms | 53331 | 4890 | 630552 | 30262.1 | 0.0231269 | 3(Loss) | true |
| simdjson (ondemand) | 1427.49 | 0.0713669 | 4350.54ms | 53331 | 2560 | 1.65518e+06 | 35629.2 | 0.000285053 | 4(Loss) | true |
| simdjson (reflection) | 1315.29 | 0.0396278 | 4671.14ms | 53331 | 4890 | 1.14823e+06 | 38668.7 | 0.0710934 | 5(Loss) | true |

----
### Github Events Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Github%20Events%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Android-GCC/Github%20Events%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 13731 | 0.266623 | 418.351ms | 58581 | 640 | 75314.8 | 4068.68 | 0.0800065 | 1(Win) | true |
| simdjson (reflection) | 12210.1 | 0.0867713 | 470.592ms | 58581 | 30 | 472.879 | 4575.5 | 0.0946177 | 2(Loss) | true |
| Glaze | 4221.58 | 0.195678 | 1306.76ms | 58581 | 4890 | 3.27911e+06 | 13233.7 | 0.293018 | 3(Loss) | true |

----
### Github Events Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Github%20Events%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Github%20Events%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 12866 | 0.244289 | 420.184ms | 58581 | 4890 | 550230 | 4342.24 | 0.0132351 | 1(Win) | true |
| simdjson (reflection) | 12545.6 | 0.108707 | 480.267ms | 58581 | 30 | 703.016 | 4453.13 | 0.425595 | 2(Loss) | true |
| Glaze | 4817.91 | 0.0564526 | 1211.63ms | 58581 | 40 | 1714.05 | 11595.7 | 0.054288 | 3(Loss) | true |

----
### Github Events Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1539.57 | 0.174665 | 4034.25ms | 65103 | 1280 | 6.35073e+06 | 40327.5 | 0.00370198 | 1(Win) | true |
| Glaze | 1485.13 | 0.0935826 | 4170.7ms | 65103 | 4890 | 7.48461e+06 | 41805.7 | 0.227589 | 2(Loss) | true |
| Jsonifier (two-stage) | 1395.09 | 0.0931814 | 4455.6ms | 65103 | 2560 | 4.4025e+06 | 44504.1 | 0.138992 | 3(Loss) | true |
| simdjson (ondemand) | 1353.05 | 0.0931189 | 4571.34ms | 65103 | 4890 | 8.92807e+06 | 45886.7 | 0.134735 | 4(Loss) | true |
| simdjson (reflection) | 1308.47 | 0.0920872 | 4724.83ms | 65103 | 4890 | 9.33642e+06 | 47450 | 0.0164716 | 5(Loss) | true |

----
### Github Events Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Github%20Events%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Github%20Events%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2024.33 | 0.0594369 | 3760.9ms | 65103 | 2560 | 850730 | 30670.4 | 0.0967067 | 1(Win) | true |
| Glaze | 1975.59 | 0.0766128 | 3891.29ms | 65103 | 1280 | 742030 | 31427.1 | 0.0414797 | 2(Loss) | true |
| Jsonifier (two-stage) | 1791.26 | 0.0391242 | 4139.56ms | 65103 | 4890 | 899255 | 34661.1 | 0.0305185 | 3(Loss) | true |
| simdjson (ondemand) | 1674.66 | 0.034729 | 4512.83ms | 65103 | 4890 | 810672 | 37074.5 | 0.0228682 | 4(Loss) | true |
| simdjson (reflection) | 1550.6 | 0.0512668 | 4816.1ms | 65103 | 2560 | 1.07873e+06 | 40040.5 | 0.0726538 | 5(Loss) | true |

----
### Github Events Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Github%20Events%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Android-GCC/Github%20Events%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 12285.4 | 0.189666 | 597.116ms | 78778 | 4890 | 657836 | 6115.26 | 0.133272 | 1(Win) | true |
| Glaze | 3762.79 | 0.0752586 | 2052.58ms | 78778 | 30 | 6773.66 | 19966.2 | 0.266156 | 2(Loss) | true |
| simdjson (reflection) | 510.153 | 0.0546518 | 7535.91ms | 78778 | 1280 | 8.29141e+06 | 147267 | 0.0335911 | 3(Loss) | true |

----
### Github Events Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Github%20Events%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Github%20Events%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 13681.4 | 0.0983744 | 585.173ms | 78778 | 30 | 875.459 | 5491.3 | 0.0771511 | 1(Win) | true |
| Glaze | 4083.84 | 0.304573 | 1805.8ms | 78778 | 2560 | 8.03702e+06 | 18396.6 | 0.233406 | 2(Loss) | true |
| simdjson (reflection) | 506.69 | 0.0484236 | 7574.93ms | 78778 | 2560 | 1.31971e+07 | 148273 | 0.10175 | 3(Loss) | true |

----
### Github Events Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Github%20Events%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Github%20Events%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 5843.54 | 0.0297201 | 884.717ms | 53331 | 80 | 535.301 | 8703.7 | 0.0754856 | 1(Win) | true |
| Glaze | 4661.76 | 0.0588978 | 1125.33ms | 53331 | 40 | 1651.65 | 10910.1 | 0.186336 | 2(Loss) | true |
| simdjson (reflection) | 4203.82 | 0.114773 | 1204.29ms | 53331 | 4890 | 942886 | 12098.6 | 0.0976854 | 3(Loss) | true |
| simdjson (ondemand) | 4041.88 | 0.051969 | 1292.95ms | 53331 | 30 | 1282.93 | 12583.4 | 0.371067 | 4(Loss) | true |
| Jsonifier | 3491.63 | 0.0262027 | 1481.55ms | 53331 | 80 | 1165.42 | 14566.4 | 0.161161 | 5(Loss) | true |

----
### Github Events Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Github%20Events%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Github%20Events%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 6017.31 | 0.0469311 | 883.441ms | 53331 | 40 | 629.413 | 8452.35 | 0.0388603 | 1(Win) | true |
| Glaze | 4934.85 | 0.0355772 | 1080.45ms | 53331 | 30 | 403.344 | 10306.4 | 0.00840975 | 2(Loss) | true |
| simdjson (reflection) | 4428.37 | 0.0511018 | 1187.14ms | 53331 | 40 | 1377.86 | 11485.1 | 0.0316976 | 3(Loss) | true |
| simdjson (ondemand) | 4244.38 | 0.0624265 | 1235.57ms | 53331 | 40 | 2238.36 | 11983 | 0.032 | 4(Loss) | true |
| Jsonifier | 3496.79 | 0.196693 | 1471.7ms | 53331 | 2560 | 2.09527e+06 | 14544.9 | 0.0332379 | 5(Loss) | true |

----
### Github Events Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Github%20Events%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Github%20Events%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 5871.91 | 0.0398941 | 1078.61ms | 65103 | 40 | 711.738 | 10573.6 | 0.017257 | 1(Win) | true |
| Glaze | 4735.36 | 0.171342 | 1331.78ms | 65103 | 640 | 323000 | 13111.4 | 0.104181 | 2(Loss) | true |
| simdjson (reflection) | 4587.85 | 0.0808743 | 1349.67ms | 65103 | 4890 | 585752 | 13532.9 | 0.177039 | 3(Loss) | true |
| simdjson (ondemand) | 4420.54 | 0.0533152 | 1434.43ms | 65103 | 30 | 1682.19 | 14045.1 | 0.0501017 | 4(Loss) | true |
| Jsonifier | 3287.51 | 0.0568914 | 1897.68ms | 65103 | 80 | 9235.3 | 18885.8 | 0.0842518 | 5(Loss) | true |

----
### Github Events Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Github%20Events%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Github%20Events%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 6015.7 | 0.0590285 | 1071.59ms | 65103 | 80 | 2969.23 | 10320.8 | 0.132444 | 1(Win) | true |
| Glaze | 4934.67 | 0.128556 | 1282.58ms | 65103 | 4890 | 1.27932e+06 | 12581.8 | 0.345217 | 2(Loss) | true |
| simdjson (reflection) | 4810.15 | 0.0319586 | 1333.18ms | 65103 | 80 | 1361.29 | 12907.5 | 0.0919884 | 3(Loss) | true |
| simdjson (ondemand) | 4635.43 | 0.059794 | 1393.22ms | 65103 | 30 | 1924.24 | 13394 | 0.0385893 | 4(Loss) | true |
| Jsonifier | 3301.21 | 0.187434 | 1894.59ms | 65103 | 2560 | 3.18121e+06 | 18807.4 | 0.043962 | 5(Loss) | true |

----
### Google Maps Response Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1813.13 | 0.0560086 | 643.519ms | 11812 | 40 | 484.349 | 6212.9 | 0.198368 | 1(Win) | true |
| Jsonifier (two-stage) | 1380.28 | 0.17232 | 813.703ms | 11812 | 4890 | 967152 | 8161.26 | 0.113174 | 2(Loss) | true |
| Glaze | 1289.23 | 0.175326 | 863.712ms | 11812 | 4890 | 1.14759e+06 | 8737.6 | 0.155392 | 3(Loss) | true |
| simdjson (reflection) | 997.738 | 0.330063 | 1157.04ms | 11812 | 80 | 111096 | 11290.3 | 0.410546 | 4(Loss) | true |
| simdjson (ondemand) | 714.265 | 0.226882 | 1546.26ms | 11812 | 4890 | 6.2609e+06 | 15771.2 | 0.201743 | 5(Loss) | true |

----
### Google Maps Response Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1999.74 | 0.0607246 | 640.348ms | 11812 | 80 | 936.095 | 5633.14 | 0.00599169 | 1(Win) | true |
| Jsonifier (two-stage) | 1510.9 | 0.0771306 | 807.086ms | 11812 | 4890 | 161710 | 7455.68 | 0.0210568 | 2(Loss) | true |
| Glaze | 1482.15 | 0.11356 | 853.976ms | 11812 | 40 | 2979.71 | 7600.32 | 0.0728604 | 3(Loss) | true |
| simdjson (reflection) | 1037.04 | 0.170429 | 1162.01ms | 11812 | 2560 | 877380 | 10862.5 | 0.107146 | 4(Loss) | true |
| simdjson (ondemand) | 711.798 | 0.0697017 | 1725.36ms | 11812 | 80 | 9734.43 | 15825.9 | 0.138256 | 5(Loss) | true |

----
### Google Maps Response Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Android-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (reflection) | 9039.51 | 0.0508414 | 135.388ms | 11812 | 640 | 256.904 | 1246.17 | 0.131105 | 1(Win) | true |
| Jsonifier | 8937.3 | 0.16222 | 136.038ms | 11812 | 40 | 167.225 | 1260.42 | 0.139698 | 2(Loss) | true |
| Glaze | 1880.53 | 0.217219 | 619.63ms | 11812 | 40 | 6772.38 | 5990.23 | 0.243068 | 3(Loss) | true |

----
### Google Maps Response Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (reflection) | 9455.1 | 0.170348 | 128.038ms | 11812 | 40 | 164.759 | 1191.4 | 0.0279861 | 1(Win) | true |
| Jsonifier | 9236.22 | 0.180428 | 134.289ms | 11812 | 30 | 145.275 | 1219.63 | 0.280715 | 2(Loss) | true |
| Glaze | 1970.81 | 0.0180954 | 606.693ms | 11812 | 160 | 171.164 | 5715.82 | 0.0231759 | 3(Loss) | true |

----
### Google Maps Response Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3022.8 | 0.0315266 | 818.286ms | 25388 | 80 | 510.133 | 8009.76 | 0.23605 | 1(Win) | true |
| Jsonifier (two-stage) | 2450.3 | 0.0569681 | 1011.4ms | 25388 | 80 | 2534.96 | 9881.17 | 0.397154 | 2(Loss) | true |
| Glaze STATISTICAL TIE | 1905.45 | 0.0695353 | 1300.33ms | 25388 | 30 | 2342.03 | 12706.6 | 0.109796 | 3(Tie) | true |
| simdjson (reflection) STATISTICAL TIE | 1898.36 | 0.282849 | 1279.74ms | 25388 | 1280 | 1.66578e+06 | 12754.1 | 0.221471 | 3(Tie) | true |
| simdjson (ondemand) | 1497.09 | 0.119865 | 1682ms | 25388 | 40 | 15031.7 | 16172.6 | 0.220308 | 5(Loss) | true |

----
### Google Maps Response Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3280.8 | 0.152738 | 815.222ms | 25388 | 160 | 20328.8 | 7379.88 | 0.0746673 | 1(Win) | true |
| Jsonifier (two-stage) | 2600.43 | 0.0438697 | 1001.52ms | 25388 | 160 | 2669.41 | 9310.72 | 0.117408 | 2(Loss) | true |
| simdjson (reflection) | 2010.2 | 0.103854 | 1285.94ms | 25388 | 4890 | 765132 | 12044.5 | 0.0971148 | 3(Loss) | true |
| Glaze | 1975.8 | 0.0495405 | 1334.17ms | 25388 | 160 | 5896.76 | 12254.2 | 0.0961816 | 4(Loss) | true |
| simdjson (ondemand) | 1419.74 | 0.0834934 | 1815.07ms | 25388 | 80 | 16219.3 | 17053.7 | 0.078294 | 5(Loss) | true |

----
### Google Maps Response Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Android-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 13023.2 | 0.0958801 | 245.936ms | 31235 | 30 | 144.286 | 2287.3 | 0.114996 | 1(Win) | true |
| Glaze | 2983.33 | 0.165545 | 996.064ms | 31235 | 2560 | 699443 | 9984.81 | 0.0790498 | 2(Loss) | true |
| simdjson (reflection) | 351.921 | 0.112126 | 8438.75ms | 31235 | 1280 | 1.15297e+07 | 84644 | 0.0131579 | 3(Loss) | true |

----
### Google Maps Response Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 13588.5 | 0.332517 | 227.182ms | 31235 | 1280 | 68010.8 | 2192.15 | 0.439169 | 1(Win) | true |
| Glaze | 3272.37 | 0.0966201 | 990.991ms | 31235 | 40 | 3094.25 | 9102.9 | 0.536132 | 2(Loss) | true |
| simdjson (reflection) | 348.596 | 0.0642317 | 8511.18ms | 31235 | 4890 | 1.47315e+07 | 85451.5 | 0.0659802 | 3(Loss) | true |

----
### Google Maps Response Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Google%20Maps%20Response%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Google%20Maps%20Response%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2157.44 | 0.0523776 | 570.366ms | 11812 | 30 | 224.378 | 5221.37 | 0.0829235 | 1(Win) | true |
| simdjson (reflection) | 1746.87 | 0.0608497 | 693.749ms | 11812 | 40 | 615.892 | 6448.57 | 0.159073 | 2(Loss) | true |
| Glaze | 1647.45 | 0.0506091 | 746.149ms | 11812 | 30 | 359.252 | 6837.7 | 0.0126764 | 3(Loss) | true |
| simdjson (ondemand) | 1618.9 | 0.0523638 | 752.504ms | 11812 | 40 | 531.046 | 6958.32 | 0.435105 | 4(Loss) | true |
| Jsonifier | 1613.84 | 0.145871 | 752.169ms | 11812 | 80 | 8293.86 | 6980.12 | 0.369549 | 5(Loss) | true |

----
### Google Maps Response Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Google%20Maps%20Response%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Google%20Maps%20Response%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2206.12 | 0.0464272 | 565.428ms | 11812 | 40 | 224.797 | 5106.15 | 0.0629563 | 1(Win) | true |
| simdjson (reflection) | 1793.14 | 0.0587777 | 691.368ms | 11812 | 30 | 409.04 | 6282.17 | 0.0980652 | 2(Loss) | true |
| Glaze | 1686.35 | 0.0294854 | 738.964ms | 11812 | 80 | 310.354 | 6680 | 0.00411694 | 3(Loss) | true |
| simdjson (ondemand) | 1669.13 | 0.0862309 | 734.984ms | 11812 | 80 | 2709.44 | 6748.89 | 0.107355 | 4(Loss) | true |
| Jsonifier | 1648.52 | 0.0432083 | 748.104ms | 11812 | 30 | 261.528 | 6833.3 | 0.0380345 | 5(Loss) | true |

----
### Google Maps Response Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Google%20Maps%20Response%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Google%20Maps%20Response%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3767.35 | 0.024708 | 682.013ms | 25388 | 80 | 201.721 | 6426.77 | 0.0252912 | 1(Win) | true |
| simdjson (reflection) | 3183.77 | 0.0690049 | 800.192ms | 25388 | 160 | 4406.1 | 7604.79 | 0.187981 | 2(Loss) | true |
| simdjson (ondemand) | 2962.23 | 0.339888 | 853.863ms | 25388 | 160 | 123484 | 8173.53 | 0.0156731 | 3(Loss) | true |
| Jsonifier | 2492.75 | 0.0295082 | 1036.84ms | 25388 | 40 | 328.584 | 9712.92 | 0.35292 | 4(Loss) | true |
| Glaze | 2310.29 | 0.0390596 | 1105.27ms | 25388 | 30 | 502.69 | 10480 | 0.016224 | 5(Loss) | true |

----
### Google Maps Response Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Google%20Maps%20Response%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Google%20Maps%20Response%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3839.8 | 0.0396764 | 678.426ms | 25388 | 40 | 250.359 | 6305.5 | 0.0142753 | 1(Win) | true |
| simdjson (reflection) | 3238.35 | 0.0299872 | 792.567ms | 25388 | 40 | 201.067 | 7476.6 | 0.000445837 | 2(Loss) | true |
| simdjson (ondemand) | 3018.65 | 0.312445 | 818.483ms | 25388 | 1280 | 803873 | 8020.76 | 0.122684 | 3(Loss) | true |
| Jsonifier | 2526.91 | 0.0345292 | 1040.6ms | 25388 | 30 | 328.378 | 9581.63 | 0.171215 | 4(Loss) | true |
| Glaze | 2361.24 | 0.0271018 | 1098.89ms | 25388 | 40 | 308.913 | 10253.9 | 0.0383741 | 5(Loss) | true |

----
### Instruments Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Instruments%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Instruments%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2271.27 | 0.0287379 | 4614.33ms | 108313 | 30 | 5124.53 | 45479.1 | 0.228665 | 1(Win) | true |
| Jsonifier (two-stage) | 1638.53 | 0.141075 | 6286.42ms | 108313 | 1280 | 1.01243e+07 | 63041.6 | 0.00630124 | 2(Loss) | true |
| Glaze | 1618.32 | 0.0956699 | 6367.73ms | 108313 | 2560 | 9.54609e+06 | 63828.9 | 0.00723378 | 3(Loss) | true |
| simdjson (ondemand) | 1119 | 0.0520131 | 9215.52ms | 108313 | 4890 | 1.12729e+07 | 92310.6 | 0.0303198 | 4(Loss) | true |
| simdjson (reflection) | 1107.1 | 0.106669 | 9316.85ms | 108313 | 1280 | 1.26786e+07 | 93302.4 | 0.0308191 | 5(Loss) | true |

----
### Instruments Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Instruments%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Instruments%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2683.3 | 0.0488953 | 4150.43ms | 108313 | 2560 | 906978 | 38495.6 | 0.0644139 | 1(Win) | true |
| Jsonifier (two-stage) | 1861.98 | 0.0747702 | 5874.22ms | 108313 | 320 | 550576 | 55476 | 0.0332292 | 2(Loss) | true |
| Glaze | 1826.82 | 0.0269449 | 5981.99ms | 108313 | 4890 | 1.13509e+06 | 56543.8 | 0.0139666 | 3(Loss) | true |
| simdjson (ondemand) | 1217.04 | 0.033291 | 8810.91ms | 108313 | 2560 | 2.04385e+06 | 84874.5 | 0.00266103 | 4(Loss) | true |
| simdjson (reflection) | 1149.72 | 0.0493063 | 9306.38ms | 108313 | 2560 | 5.02366e+06 | 89843.7 | 0.00200344 | 5(Loss) | true |

----
### Instruments Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Instruments%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Android-GCC/Instruments%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (reflection) | 13896.3 | 0.109894 | 769.356ms | 108313 | 80 | 5338.31 | 7433.29 | 0.491466 | 1(Win) | true |
| Jsonifier | 13630.7 | 0.0547553 | 775.065ms | 108313 | 30 | 516.533 | 7578.13 | 0.138365 | 2(Loss) | true |
| Glaze | 2383.57 | 0.146033 | 4300.83ms | 108313 | 2560 | 1.02529e+07 | 43336.4 | 0.0136749 | 3(Loss) | true |

----
### Instruments Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Instruments%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Instruments%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 13873.8 | 0.0515354 | 787.578ms | 108313 | 40 | 588.9 | 7445.35 | 0.0820867 | 1(Win) | true |
| simdjson (reflection) | 12765.7 | 0.230713 | 783.077ms | 108313 | 2560 | 892185 | 8091.63 | 0.0890263 | 2(Loss) | true |
| Glaze | 2594.76 | 0.021135 | 4099.89ms | 108313 | 40 | 2831.6 | 39809.2 | 0.191047 | 3(Loss) | true |

----
### Instruments Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Instruments%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Instruments%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3142.35 | 0.117198 | 5544.74ms | 183677 | 2560 | 1.09265e+07 | 55744.4 | 0.0458209 | 1(Win) | true |
| Jsonifier (two-stage) | 2485.39 | 0.0637249 | 7032.01ms | 183677 | 4890 | 9.86387e+06 | 70479 | 0.0101475 | 2(Loss) | true |
| Glaze | 2025.81 | 0.0523044 | 8634.93ms | 183677 | 4890 | 1.00023e+07 | 86468.2 | 0.0615485 | 3(Loss) | true |
| simdjson (ondemand) | 1809.64 | 0.0591445 | 9677.62ms | 183677 | 2560 | 8.39065e+06 | 96797.3 | 0.000686837 | 4(Loss) | true |
| simdjson (reflection) | 1780.56 | 0.0762305 | 5010.57ms | 183677 | 2560 | 1.43977e+07 | 98377.8 | 0.0457693 | 5(Loss) | true |

----
### Instruments Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Instruments%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Instruments%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3644.73 | 0.0440257 | 5123.58ms | 183677 | 640 | 286530 | 48060.6 | 0.0337904 | 1(Win) | true |
| Jsonifier (two-stage) | 2782.33 | 0.0398371 | 6615.69ms | 183677 | 2560 | 1.6103e+06 | 62957.3 | 0.0439199 | 2(Loss) | true |
| Glaze | 2212.01 | 0.031864 | 8253.69ms | 183677 | 2560 | 1.62996e+06 | 79189.5 | 0.00589355 | 3(Loss) | true |
| simdjson (ondemand) | 1946.46 | 0.021804 | 9327.54ms | 183677 | 4890 | 1.88279e+06 | 89993.1 | 0.0182681 | 4(Loss) | true |
| simdjson (reflection) | 1846.73 | 0.0470306 | 5008.19ms | 183677 | 2560 | 5.09454e+06 | 94853.2 | 0.043092 | 5(Loss) | true |

----
### Instruments Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Instruments%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Android-GCC/Instruments%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 15249.8 | 0.0409635 | 1369.01ms | 213963 | 80 | 2403.44 | 13380.6 | 0.0223222 | 1(Win) | true |
| Glaze | 2675.57 | 0.0808766 | 7600.81ms | 213963 | 2560 | 9.73937e+06 | 76264.5 | 0.0250299 | 2(Loss) | true |
| simdjson (reflection) | 353.348 | 0.0905961 | 7347.02ms | 213963 | 320 | 8.75872e+07 | 577479 | 0.011129 | 3(Loss) | true |

----
### Instruments Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Instruments%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Instruments%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 15523.7 | 0.0387374 | 1378.65ms | 213963 | 40 | 1037.08 | 13144.5 | 0.47631 | 1(Win) | true |
| Glaze | 2932.32 | 0.0894946 | 7082.95ms | 213963 | 30 | 116351 | 69586.8 | 0.0759624 | 2(Loss) | true |
| simdjson (reflection) | 347.897 | 0.100245 | 7473.32ms | 213963 | 320 | 1.10624e+08 | 586527 | 0.110055 | 3(Loss) | true |

----
### Instruments Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Instruments%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Instruments%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2884.34 | 0.0266844 | 3641.34ms | 108313 | 30 | 2739.71 | 35812.5 | 0.0847723 | 1(Win) | true |
| simdjson (ondemand) | 2662.31 | 0.184849 | 3942.51ms | 108313 | 80 | 411500 | 38799.1 | 0.054251 | 2(Loss) | true |
| simdjson (reflection) | 2532.1 | 0.0578527 | 4148.96ms | 108313 | 40 | 22279.6 | 40794.3 | 0.203881 | 3(Loss) | true |
| Glaze | 2263.85 | 0.145686 | 4516.05ms | 108313 | 2560 | 1.13121e+07 | 45628.2 | 0.0905798 | 4(Loss) | true |
| Jsonifier | 1873.93 | 0.0191115 | 5583.47ms | 108313 | 30 | 3329.42 | 55122.4 | 0.0218859 | 5(Loss) | true |

----
### Instruments Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Instruments%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Instruments%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3013.4 | 0.0223071 | 3512.28ms | 108313 | 40 | 2338.8 | 34278.7 | 0.0455373 | 1(Win) | true |
| simdjson (ondemand) | 2764.04 | 0.106264 | 3735.95ms | 108313 | 4890 | 7.71185e+06 | 37371.2 | 0.198231 | 2(Loss) | true |
| simdjson (reflection) | 2484.07 | 0.104407 | 4150.39ms | 108313 | 4890 | 9.21729e+06 | 41583 | 0.0970519 | 3(Loss) | true |
| Glaze | 2408.1 | 0.030511 | 4346.5ms | 108313 | 30 | 5138.65 | 42895 | 0.02455 | 4(Loss) | true |
| Jsonifier | 1908.05 | 0.0517556 | 5434.1ms | 108313 | 4890 | 3.83889e+06 | 54136.6 | 0.0191321 | 5(Loss) | true |

----
### Instruments Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Instruments%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Instruments%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 4132.39 | 0.104434 | 4205.64ms | 183677 | 4890 | 9.58303e+06 | 42389 | 0.141605 | 1(Win) | true |
| simdjson (ondemand) | 3887.45 | 0.0970262 | 4478.01ms | 183677 | 4890 | 9.34688e+06 | 45059.9 | 0.0907763 | 2(Loss) | true |
| simdjson (reflection) | 3713.6 | 0.0891459 | 4694.76ms | 183677 | 4890 | 8.64632e+06 | 47169.4 | 0.0881505 | 3(Loss) | true |
| Glaze | 2982.66 | 0.0641676 | 5953.86ms | 183677 | 160 | 227223 | 58728.7 | 0.062356 | 4(Loss) | true |
| Jsonifier | 2276.22 | 0.0418369 | 7784.37ms | 183677 | 40 | 41463.1 | 76955.8 | 0.0304272 | 5(Loss) | true |

----
### Instruments Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Instruments%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Instruments%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 4383.4 | 0.0362711 | 4094.55ms | 183677 | 40 | 8403.67 | 39961.7 | 0.182633 | 1(Win) | true |
| simdjson (ondemand) | 4100.41 | 0.0900697 | 4277ms | 183677 | 4890 | 7.23973e+06 | 42719.7 | 0.194302 | 2(Loss) | true |
| simdjson (reflection) | 3813.9 | 0.0795425 | 4691.28ms | 183677 | 30 | 40039.7 | 45928.8 | 0.12786 | 3(Loss) | true |
| Glaze | 3049.6 | 0.0805889 | 5799.14ms | 183677 | 160 | 342843 | 57439.8 | 0.027891 | 4(Loss) | true |
| Jsonifier | 2309.33 | 0.0438026 | 7613.9ms | 183677 | 4890 | 5.39818e+06 | 75852.4 | 0.0423351 | 5(Loss) | true |

----
### Marine IK Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 700.657 | 0.208646 | 7731.89ms | 1834197 | 80 | 2.17065e+09 | 2.49655e+06 | 0.013232 | 1(Win) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 550.799 | 0.121949 | 9854.37ms | 1834197 | 80 | 1.19992e+09 | 3.1758e+06 | 0.0395622 | 2(Tie) | true |
| Glaze STATISTICAL TIE | 550.016 | 0.182184 | 9873.58ms | 1834197 | 80 | 2.68566e+09 | 3.18032e+06 | 0.209431 | 2(Tie) | true |
| simdjson (reflection) | 506.99 | 0.225266 | 5185.8ms | 1834197 | 30 | 1.81219e+09 | 3.45022e+06 | 0.209165 | 4(Loss) | true |
| simdjson (ondemand) | 461.478 | 0.104015 | 5687.69ms | 1834197 | 80 | 1.24359e+09 | 3.79049e+06 | 0.0828865 | 5(Loss) | true |

----
### Marine IK Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Marine%20IK%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Marine%20IK%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 814.771 | 0.164755 | 7728.43ms | 1834197 | 160 | 2.00178e+09 | 2.14689e+06 | 0.0759006 | 1(Win) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 621.91 | 0.103093 | 9831.69ms | 1834197 | 160 | 1.34528e+09 | 2.81267e+06 | 0.199876 | 2(Tie) | true |
| Glaze STATISTICAL TIE | 620.479 | 0.220805 | 9845.4ms | 1834197 | 80 | 3.09989e+09 | 2.81915e+06 | 0.0684989 | 2(Tie) | true |
| simdjson (reflection) | 566.483 | 0.171463 | 5108.88ms | 1834197 | 80 | 2.24258e+09 | 3.08787e+06 | 0.232326 | 4(Loss) | true |
| simdjson (ondemand) | 520.313 | 0.236212 | 5564.92ms | 1834197 | 30 | 1.89185e+09 | 3.36187e+06 | 0.093891 | 5(Loss) | true |

----
### Marine IK Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Marine%20IK%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Android-GCC/Marine%20IK%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1686.15 | 0.0828605 | 6867.22ms | 1922245 | 320 | 2.59701e+08 | 1.08721e+06 | 0.0533151 | 1(Win) | true |
| simdjson (reflection) | 1043.49 | 0.0961334 | 5460.79ms | 1922245 | 160 | 4.56361e+08 | 1.75679e+06 | 0.0159267 | 2(Loss) | true |
| Glaze | 653.857 | 0.160622 | 8279.02ms | 1833577 | 40 | 7.38079e+08 | 2.67434e+06 | 0.00838253 | 3(Loss) | true |

----
### Marine IK Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Marine%20IK%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Marine%20IK%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1681.91 | 0.122759 | 6865.49ms | 1922245 | 160 | 2.86443e+08 | 1.08995e+06 | 0.0274353 | 1(Win) | true |
| simdjson (reflection) | 1042.42 | 0.103595 | 5445.44ms | 1922245 | 160 | 5.3105e+08 | 1.7586e+06 | 0.146575 | 2(Loss) | true |
| Glaze | 679.627 | 0.103522 | 7988.28ms | 1833577 | 160 | 1.13511e+09 | 2.57293e+06 | 0.491722 | 3(Loss) | true |

----
### Marine IK Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1922.3 | 0.3234 | 5469.44ms | 7351818 | 80 | 1.11305e+10 | 3.64732e+06 | 0.043964 | 1(Win) | true |
| Jsonifier (two-stage) | 1869.19 | 0.108696 | 5642.92ms | 7351818 | 30 | 4.98694e+08 | 3.75095e+06 | 0.0737217 | 2(Loss) | true |
| simdjson (reflection) | 1671.77 | 0.0700721 | 6296.72ms | 7351818 | 80 | 6.90899e+08 | 4.19389e+06 | 0.0166246 | 3(Loss) | true |
| Glaze | 1621.66 | 0.104746 | 6482.03ms | 7351818 | 80 | 1.64072e+09 | 4.32349e+06 | 0.151127 | 4(Loss) | true |
| simdjson (ondemand) | 1501.73 | 0.12292 | 7024.08ms | 7351818 | 40 | 1.31739e+09 | 4.66877e+06 | 0.0144998 | 5(Loss) | true |

----
### Marine IK Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Marine%20IK%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Marine%20IK%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2170.83 | 0.325477 | 5417.14ms | 7351818 | 80 | 8.84034e+09 | 3.22976e+06 | 1.18364 | 1(Win) | true |
| Jsonifier (two-stage) | 2096.36 | 0.107954 | 5647.23ms | 7351818 | 40 | 5.21432e+08 | 3.34449e+06 | 0.00892408 | 2(Loss) | true |
| simdjson (reflection) | 1853.14 | 0.149135 | 6186.89ms | 7351818 | 80 | 2.54697e+09 | 3.78344e+06 | 0.201801 | 3(Loss) | true |
| Glaze | 1766.56 | 0.223843 | 6512.34ms | 7351818 | 30 | 2.36779e+09 | 3.96888e+06 | 0.100536 | 4(Loss) | true |
| simdjson (ondemand) | 1657.41 | 0.0952043 | 6931.49ms | 7351818 | 80 | 1.29757e+09 | 4.23023e+06 | 0.028309 | 5(Loss) | true |

----
### Marine IK Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Marine%20IK%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Android-GCC/Marine%20IK%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 5465.18 | 0.1481 | 5456.09ms | 10018896 | 160 | 1.07265e+09 | 1.7483e+06 | 0.0694218 | 1(Win) | true |
| Glaze | 1867.68 | 0.16703 | 7603.15ms | 9930228 | 40 | 2.86922e+09 | 5.07058e+06 | 0.210342 | 2(Loss) | true |
| simdjson (reflection) DID NOT CONVERGE | 178.445 | 0.14863 | 5362.46ms | 10018896 | 30 | 1.90005e+11 | 5.35444e+07 | inf | -(Loss) | false |

----
### Marine IK Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Marine%20IK%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Marine%20IK%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 5608.46 | 0.225195 | 5305.79ms | 10018896 | 80 | 1.1775e+09 | 1.70363e+06 | 0.0352335 | 1(Win) | true |
| Glaze | 2460.54 | 0.187775 | 5782.33ms | 9930228 | 30 | 1.56696e+09 | 3.84884e+06 | 0.0375635 | 2(Loss) | true |
| simdjson (reflection) | 227.326 | 0.142943 | 12589.1ms | 10018896 | 30 | 1.0829e+11 | 4.20312e+07 | 0.408345 | 3(Loss) | true |

----
### Marine IK Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Marine%20IK%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Marine%20IK%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Glaze | 9772.26 | 0.088781 | 9145.44ms | 1834197 | 640 | 1.6163e+07 | 178999 | 0.0019152 | 1(Win) | true |
| Jsonifier (two-stage) | 2493.85 | 0.0525505 | 8917.4ms | 1834197 | 640 | 8.6953e+07 | 701416 | 0.089214 | 2(Loss) | true |
| simdjson (reflection) | 2242.05 | 0.115055 | 9900.28ms | 1834197 | 320 | 2.57847e+08 | 780190 | 0.102757 | 3(Loss) | true |
| simdjson (ondemand) | 2192.06 | 0.186678 | 5018.75ms | 1834197 | 320 | 7.10103e+08 | 797983 | 0.321807 | 4(Loss) | true |
| Jsonifier | 787.799 | 0.110578 | 6880.24ms | 1834197 | 40 | 2.41134e+08 | 2.2204e+06 | 0.0457936 | 5(Loss) | true |

----
### Marine IK Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Marine%20IK%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Marine%20IK%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Glaze | 9765.72 | 0.0604287 | 9166.13ms | 1834197 | 1280 | 1.49962e+07 | 179119 | 0.15761 | 1(Win) | true |
| Jsonifier (two-stage) | 2494.72 | 0.0585705 | 8908.18ms | 1834197 | 640 | 1.07941e+08 | 701170 | 0.0648959 | 2(Loss) | true |
| simdjson (reflection) | 2242.7 | 0.0793002 | 9900.34ms | 1834197 | 640 | 2.44838e+08 | 779965 | 0.0490598 | 3(Loss) | true |
| simdjson (ondemand) | 2178.56 | 0.185799 | 5065.08ms | 1834197 | 320 | 7.12185e+08 | 802929 | 0.168491 | 4(Loss) | true |
| Jsonifier | 787.86 | 0.0876961 | 6875.73ms | 1834197 | 40 | 1.5164e+08 | 2.22022e+06 | 0.0536925 | 5(Loss) | true |

----
### Marine IK Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Marine%20IK%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Marine%20IK%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Glaze | 8625.04 | 0.278371 | 5084.99ms | 7351818 | 320 | 1.63857e+09 | 812893 | 0.393677 | 1(Win) | true |
| Jsonifier (two-stage) | 5139.93 | 0.357091 | 8598.1ms | 7351818 | 320 | 7.59247e+09 | 1.36407e+06 | 0.129952 | 2(Loss) | true |
| simdjson (reflection) STATISTICAL TIE | 4175.89 | 0.382836 | 5201.75ms | 7351818 | 160 | 6.61053e+09 | 1.67898e+06 | 0.36353 | 3(Tie) | true |
| simdjson (ondemand) STATISTICAL TIE | 4147.13 | 0.392852 | 5257.86ms | 7351818 | 160 | 7.05785e+09 | 1.69063e+06 | 1.10584 | 3(Tie) | true |
| Jsonifier | 1569.05 | 0.54023 | 6656.09ms | 7351818 | 30 | 1.74822e+10 | 4.46847e+06 | 0.186337 | 5(Loss) | true |

----
### Marine IK Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Marine%20IK%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Marine%20IK%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Glaze | 8609.02 | 0.431294 | 5102.78ms | 7351818 | 160 | 1.97401e+09 | 814406 | 0.0795468 | 1(Win) | true |
| Jsonifier (two-stage) | 5131.68 | 0.348854 | 8580.65ms | 7351818 | 320 | 7.26955e+09 | 1.36627e+06 | 0.781048 | 2(Loss) | true |
| simdjson (reflection) STATISTICAL TIE | 4172.47 | 0.528872 | 5194.93ms | 7351818 | 80 | 6.31823e+09 | 1.68036e+06 | 0.334376 | 3(Tie) | true |
| simdjson (ondemand) STATISTICAL TIE | 4141.98 | 0.406143 | 5225.74ms | 7351818 | 160 | 7.56228e+09 | 1.69273e+06 | 0.116147 | 3(Tie) | true |
| Jsonifier | 1601.08 | 0.458703 | 6616.84ms | 7351818 | 30 | 1.21046e+10 | 4.37907e+06 | 0.768288 | 5(Loss) | true |

----
### Mesh Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Mesh%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Mesh%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1306.87 | 0.0573863 | 6035.6ms | 650573 | 640 | 4.75036e+07 | 474750 | 0.0625756 | 1(Win) | true |
| Glaze | 1067.59 | 0.0482487 | 7386.9ms | 650573 | 640 | 5.03191e+07 | 581153 | 0.0665571 | 2(Loss) | true |
| Jsonifier (two-stage) | 983.32 | 0.0770101 | 8025.67ms | 650573 | 320 | 7.55524e+07 | 630959 | 0.13584 | 3(Loss) | true |
| simdjson (ondemand) | 761.731 | 0.0933456 | 5137.46ms | 650573 | 160 | 9.24906e+07 | 814507 | 0.091261 | 4(Loss) | true |
| simdjson (reflection) | 740.723 | 0.13052 | 5281.7ms | 650573 | 80 | 9.56146e+07 | 837607 | 0.03048 | 5(Loss) | true |

----
### Mesh Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Mesh%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Mesh%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1445.69 | 0.0523278 | 6014.83ms | 650573 | 640 | 3.22767e+07 | 429163 | 0.0264278 | 1(Win) | true |
| Glaze | 1197.75 | 0.0528264 | 7125.35ms | 650573 | 320 | 2.39614e+07 | 518000 | 0.0854048 | 2(Loss) | true |
| Jsonifier (two-stage) | 1062.69 | 0.0475565 | 7997.87ms | 650573 | 640 | 4.93372e+07 | 583831 | 0.0191181 | 3(Loss) | true |
| simdjson (ondemand) | 835.095 | 0.0446362 | 9986.37ms | 650573 | 640 | 7.03842e+07 | 742951 | 0.0288717 | 4(Loss) | true |
| simdjson (reflection) | 787.452 | 0.0578646 | 5236.27ms | 650573 | 320 | 6.6515e+07 | 787902 | 0.0112158 | 5(Loss) | true |

----
### Mesh Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Mesh%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Android-GCC/Mesh%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (reflection) | 1605.76 | 0.0326805 | 9964.83ms | 657773 | 1280 | 2.0863e+07 | 390656 | 0.0366874 | 1(Win) | true |
| Jsonifier | 1261.59 | 0.0854369 | 6279.98ms | 657773 | 320 | 5.77503e+07 | 497229 | 0.110747 | 2(Loss) | true |
| Glaze | 942.112 | 0.215032 | 8219.13ms | 642692 | 30 | 5.87125e+07 | 650580 | 0.0592848 | 3(Loss) | true |

----
### Mesh Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Mesh%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Mesh%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (reflection) | 1594.36 | 0.0622829 | 10007.1ms | 657773 | 640 | 3.84324e+07 | 393450 | 0.0381478 | 1(Win) | true |
| Jsonifier | 1262.52 | 0.107833 | 6288.47ms | 657773 | 160 | 4.59301e+07 | 496864 | 0.00189938 | 2(Loss) | true |
| Glaze | 961.188 | 0.0413273 | 8081.34ms | 642692 | 640 | 4.44471e+07 | 637668 | 0.0863132 | 3(Loss) | true |

----
### Mesh Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Mesh%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Mesh%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1606.41 | 0.0803443 | 8039.79ms | 1066167 | 320 | 8.27556e+07 | 632949 | 0.00567663 | 1(Win) | true |
| Jsonifier (two-stage) | 1526.02 | 0.0894928 | 8442.75ms | 1066167 | 320 | 1.13778e+08 | 666294 | 0.0692668 | 2(Loss) | true |
| Glaze | 1521.6 | 0.070709 | 8487.92ms | 1066167 | 320 | 7.14409e+07 | 668227 | 0.0891355 | 3(Loss) | true |
| simdjson (ondemand) | 1203.56 | 0.0770198 | 5321.44ms | 1066167 | 320 | 1.35478e+08 | 844805 | 0.133491 | 4(Loss) | true |
| simdjson (reflection) | 1173.18 | 0.0699444 | 5465.23ms | 1066167 | 320 | 1.17591e+08 | 866681 | 0.0281148 | 5(Loss) | true |

----
### Mesh Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Mesh%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Mesh%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1730.33 | 0.0517963 | 8028.42ms | 1066167 | 640 | 5.92888e+07 | 587621 | 0.10015 | 1(Win) | true |
| Glaze | 1706.37 | 0.0407015 | 8128.85ms | 1066167 | 640 | 3.76447e+07 | 595870 | 0.122143 | 2(Loss) | true |
| Jsonifier (two-stage) | 1651.96 | 0.0512431 | 8396.52ms | 1066167 | 640 | 6.36648e+07 | 615495 | 0.049504 | 3(Loss) | true |
| simdjson (ondemand) | 1331.42 | 0.0943001 | 5098.74ms | 1066167 | 160 | 8.29777e+07 | 763675 | 0.039171 | 4(Loss) | true |
| simdjson (reflection) | 1247.88 | 0.0832854 | 5409.19ms | 1066167 | 160 | 7.36821e+07 | 814802 | 0.00488438 | 5(Loss) | true |

----
### Mesh Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Mesh%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Android-GCC/Mesh%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2264.83 | 0.0574699 | 6633.75ms | 1241040 | 640 | 5.77245e+07 | 522576 | 0.123874 | 1(Win) | true |
| Glaze | 1463.7 | 0.0889981 | 5042.21ms | 1225970 | 80 | 4.04301e+07 | 798779 | 0.0541181 | 2(Loss) | true |
| simdjson (reflection) | 169.152 | 0.128338 | 10519.2ms | 1241040 | 40 | 3.22545e+09 | 6.99697e+06 | 0.532538 | 3(Loss) | true |

----
### Mesh Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Mesh%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Mesh%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2290.76 | 0.114044 | 6602.38ms | 1241040 | 30 | 1.04155e+07 | 516661 | 0.00703928 | 1(Win) | true |
| Glaze | 1492.16 | 0.0399781 | 9954.11ms | 1225970 | 640 | 6.27989e+07 | 783545 | 0.0715506 | 2(Loss) | true |
| simdjson (reflection) | 172.493 | 0.103772 | 10312.6ms | 1241040 | 40 | 2.02793e+09 | 6.86144e+06 | 0.0853747 | 3(Loss) | true |

----
### Mesh Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Mesh%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Mesh%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Glaze | 2402.57 | 0.0545946 | 6587.96ms | 650573 | 640 | 1.2721e+07 | 258238 | 0.0135885 | 1(Win) | true |
| Jsonifier (two-stage) | 1818.36 | 0.0650899 | 8698.47ms | 650573 | 640 | 3.15674e+07 | 341206 | 0.00130785 | 2(Loss) | true |
| simdjson (reflection) STATISTICAL TIE | 1357.65 | 0.0507527 | 5803.18ms | 650573 | 640 | 3.44283e+07 | 456992 | 0.0889305 | 3(Tie) | true |
| simdjson (ondemand) STATISTICAL TIE | 1357.59 | 0.0624833 | 5812.72ms | 650573 | 320 | 2.60935e+07 | 457011 | 0.0568474 | 3(Tie) | true |
| Jsonifier | 1020.54 | 0.0630112 | 7711.83ms | 650573 | 320 | 4.69592e+07 | 607949 | 0.0302853 | 5(Loss) | true |

----
### Mesh Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Mesh%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Mesh%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Glaze | 2491.77 | 0.0573136 | 6338.95ms | 650573 | 640 | 1.30339e+07 | 248994 | 0.029012 | 1(Win) | true |
| Jsonifier (two-stage) | 1821.12 | 0.0678591 | 8679.49ms | 650573 | 640 | 3.42066e+07 | 340688 | 0.0120958 | 2(Loss) | true |
| simdjson (ondemand) | 1390.57 | 0.180372 | 5678.9ms | 650573 | 30 | 1.94297e+07 | 446175 | 0.0490482 | 3(Loss) | true |
| simdjson (reflection) | 1359.18 | 0.185685 | 5812.37ms | 650573 | 30 | 2.15532e+07 | 456477 | 0.0127555 | 4(Loss) | true |
| Jsonifier | 1021.96 | 0.0528771 | 7716.02ms | 650573 | 320 | 3.29771e+07 | 607104 | 0.161121 | 5(Loss) | true |

----
### Mesh Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Mesh%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Mesh%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Glaze | 3279.89 | 0.0721127 | 7902.59ms | 1066167 | 1280 | 6.39685e+07 | 310003 | 0.0970593 | 1(Win) | true |
| Jsonifier (two-stage) | 2716.43 | 0.0445389 | 9554.53ms | 1066167 | 1280 | 3.55747e+07 | 374306 | 0.101613 | 2(Loss) | true |
| simdjson (ondemand) | 2094.48 | 0.0551157 | 6166.25ms | 1066167 | 640 | 4.58172e+07 | 485454 | 0.0327661 | 3(Loss) | true |
| simdjson (reflection) | 2088.12 | 0.0549289 | 6179.24ms | 1066167 | 640 | 4.57847e+07 | 486933 | 0.114715 | 4(Loss) | true |
| Jsonifier | 1175.34 | 0.0594266 | 5457.18ms | 1066167 | 320 | 8.45743e+07 | 865094 | 0.0563104 | 5(Loss) | true |

----
### Mesh Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Mesh%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Mesh%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Glaze | 3373.83 | 0.0758269 | 7675.01ms | 1066167 | 1280 | 6.68438e+07 | 301372 | 0.00768744 | 1(Win) | true |
| Jsonifier (two-stage) | 2711.46 | 0.0700351 | 9546.48ms | 1066167 | 640 | 4.41424e+07 | 374992 | 0.0698941 | 2(Loss) | true |
| simdjson (ondemand) | 2142.91 | 0.0591494 | 6033.14ms | 1066167 | 320 | 2.52054e+07 | 474484 | 0.0570959 | 3(Loss) | true |
| simdjson (reflection) | 2084.24 | 0.0557934 | 6186.11ms | 1066167 | 640 | 4.74136e+07 | 487841 | 0.0371186 | 4(Loss) | true |
| Jsonifier | 1181.67 | 0.0945254 | 5428.06ms | 1066167 | 160 | 1.05846e+08 | 860458 | 0.169262 | 5(Loss) | true |

----
### Semantic Scholar Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Semantic%20Scholar%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Semantic%20Scholar%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 881.439 | 0.20106 | 6513.33ms | 8588350 | 30 | 1.04715e+10 | 9.29218e+06 | 0.044299 | 1(Win) | true |
| Glaze | 835.697 | 0.167754 | 6933.12ms | 8588350 | 40 | 1.08125e+10 | 9.80079e+06 | 0.193838 | 2(Loss) | true |
| Jsonifier (two-stage) | 789.489 | 0.122616 | 7265.21ms | 8588350 | 40 | 6.47266e+09 | 1.03744e+07 | 0.077625 | 3(Loss) | true |
| simdjson (ondemand) DID NOT CONVERGE | 706.903 | 0.158162 | 8179.27ms | 8588350 | 40 | 1.34327e+10 | 1.15864e+07 | 2.77886 | -(Loss) | false |
| simdjson (reflection) | 682.302 | 0.101425 | 8435.39ms | 8588350 | 30 | 4.44715e+09 | 1.20042e+07 | 0.374589 | 5(Loss) | true |

----
### Semantic Scholar Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Semantic%20Scholar%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Semantic%20Scholar%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1437.15 | 0.0831961 | 5825.04ms | 8588350 | 30 | 6.74439e+08 | 5.69912e+06 | 0.0678551 | 1(Win) | true |
| Glaze | 1347.33 | 0.0785824 | 5997.71ms | 8588350 | 40 | 9.12813e+08 | 6.07905e+06 | 0.0349099 | 2(Loss) | true |
| Jsonifier (two-stage) | 1204.35 | 0.101089 | 6722.35ms | 8588350 | 40 | 1.89052e+09 | 6.80078e+06 | 0.0986192 | 3(Loss) | true |
| simdjson (ondemand) | 1071.49 | 0.173333 | 7196.43ms | 8588350 | 30 | 5.26654e+09 | 7.64399e+06 | 0.0222313 | 4(Loss) | true |
| simdjson (reflection) | 838.288 | 0.202652 | 8498.43ms | 8588350 | 30 | 1.17613e+10 | 9.77049e+06 | 0.383443 | 5(Loss) | true |

----
### Semantic Scholar Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Semantic%20Scholar%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Android-GCC/Semantic%20Scholar%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 4938.42 | 0.471752 | 5264.92ms | 8588566 | 30 | 1.8366e+09 | 1.65856e+06 | 0.461257 | 1(Win) | true |
| Glaze | 2601.65 | 0.172812 | 9801.51ms | 8588562 | 160 | 4.73597e+09 | 3.14827e+06 | 0.853185 | 2(Loss) | true |
| simdjson (reflection) | 1782.91 | 0.503184 | 6901.01ms | 8588566 | 40 | 2.13744e+10 | 4.59399e+06 | 0.137881 | 3(Loss) | true |

----
### Semantic Scholar Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Semantic%20Scholar%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Semantic%20Scholar%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 4823.23 | 0.258723 | 5267.25ms | 8588566 | 80 | 1.54428e+09 | 1.69818e+06 | 0.497247 | 1(Win) | true |
| simdjson (reflection) | 4417.99 | 0.226599 | 5814.98ms | 8588566 | 80 | 1.41188e+09 | 1.85394e+06 | 0.481038 | 2(Loss) | true |
| Glaze | 3541.45 | 0.186868 | 7162.12ms | 8588562 | 160 | 2.98862e+09 | 2.31281e+06 | 0.0331866 | 3(Loss) | true |

----
### Semantic Scholar Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Semantic%20Scholar%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Semantic%20Scholar%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1022.78 | 0.121042 | 6802.27ms | 10377903 | 40 | 5.48769e+09 | 9.67671e+06 | 0.109791 | 1(Win) | true |
| Glaze | 928.415 | 0.156932 | 7465.56ms | 10377903 | 40 | 1.11948e+10 | 1.06603e+07 | 0.0410736 | 2(Loss) | true |
| Jsonifier (two-stage) | 887.193 | 0.191582 | 7822.19ms | 10377903 | 40 | 1.82707e+10 | 1.11556e+07 | 0.043884 | 3(Loss) | true |
| simdjson (ondemand) | 833.127 | 0.275938 | 8383.39ms | 10377903 | 40 | 4.29813e+10 | 1.18795e+07 | 0.556278 | 4(Loss) | true |
| simdjson (reflection) | 795.142 | 0.175715 | 8759.58ms | 10377903 | 30 | 1.43505e+10 | 1.2447e+07 | 0.346948 | 5(Loss) | true |

----
### Semantic Scholar Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Semantic%20Scholar%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Semantic%20Scholar%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1609.3 | 0.104117 | 6151.34ms | 10377903 | 40 | 1.64001e+09 | 6.14997e+06 | 0.16074 | 1(Win) | true |
| Glaze | 1420.92 | 0.151591 | 6658.64ms | 10377903 | 30 | 3.34463e+09 | 6.96529e+06 | 0.142628 | 2(Loss) | true |
| Jsonifier (two-stage) | 1314.81 | 0.14344 | 7254.13ms | 10377903 | 40 | 4.66334e+09 | 7.52746e+06 | 0.186075 | 3(Loss) | true |
| simdjson (ondemand) | 1240.66 | 0.176402 | 7454.9ms | 10377903 | 30 | 5.94076e+09 | 7.97731e+06 | 0.213047 | 4(Loss) | true |
| simdjson (reflection) | 978.835 | 0.181632 | 8746.31ms | 10377903 | 40 | 1.3491e+10 | 1.01111e+07 | 0.0311984 | 5(Loss) | true |

----
### Semantic Scholar Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Semantic%20Scholar%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Android-GCC/Semantic%20Scholar%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Glaze | 2447.25 | 0.277806 | 6497.15ms | 11078526 | 40 | 5.75372e+09 | 4.31721e+06 | 0.145275 | 1(Win) | true |
| Jsonifier | 2156.45 | 0.20696 | 7362.07ms | 11078530 | 80 | 8.22519e+09 | 4.89939e+06 | 0.212014 | 2(Loss) | true |
| simdjson (reflection) DID NOT CONVERGE | 179.948 | 0.122561 | 5861.68ms | 11078530 | 30 | 1.55343e+11 | 5.8713e+07 | inf | -(Loss) | false |

----
### Semantic Scholar Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Semantic%20Scholar%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Semantic%20Scholar%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3369.79 | 0.24173 | 9758.96ms | 11078530 | 80 | 4.59525e+09 | 3.13531e+06 | 0.14469 | 1(Win) | true |
| Glaze | 3146.76 | 0.151928 | 5029.64ms | 11078526 | 80 | 2.08163e+09 | 3.35752e+06 | 0.0436608 | 2(Loss) | true |
| simdjson (reflection) | 221.567 | 0.917778 | 14274.8ms | 11078530 | 30 | 5.74583e+12 | 4.76846e+07 | 0.35278 | 3(Loss) | true |

----
### Semantic Scholar Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Semantic%20Scholar%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Semantic%20Scholar%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3153.25 | 0.0949754 | 8073.99ms | 8588350 | 160 | 9.73745e+08 | 2.59748e+06 | 0.165109 | 1(Win) | true |
| Jsonifier | 2883.58 | 0.159256 | 8793.37ms | 8588350 | 80 | 1.63695e+09 | 2.84039e+06 | 0.186361 | 2(Loss) | true |
| simdjson (ondemand) | 2715.2 | 0.113366 | 9362.92ms | 8588350 | 160 | 1.87112e+09 | 3.01653e+06 | 0.137852 | 3(Loss) | true |
| simdjson (reflection) | 2700.35 | 0.177179 | 9393.04ms | 8588350 | 80 | 2.31042e+09 | 3.03312e+06 | 0.0650005 | 4(Loss) | true |
| Glaze | 2386.08 | 0.142349 | 5155.49ms | 8588350 | 80 | 1.91006e+09 | 3.43261e+06 | 0.0891833 | 5(Loss) | true |

----
### Semantic Scholar Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Semantic%20Scholar%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Semantic%20Scholar%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3432.36 | 0.255827 | 7906.71ms | 8588350 | 40 | 1.49069e+09 | 2.38626e+06 | 0.1881 | 1(Win) | true |
| Jsonifier | 3074.87 | 0.123633 | 8688.82ms | 8588350 | 160 | 1.73523e+09 | 2.66368e+06 | 0.0524531 | 2(Loss) | true |
| simdjson (ondemand) | 3003.53 | 0.176321 | 8872.89ms | 8588350 | 80 | 1.8495e+09 | 2.72696e+06 | 0.0513203 | 3(Loss) | true |
| simdjson (reflection) | 2897.25 | 0.230362 | 9169.58ms | 8588350 | 40 | 1.6964e+09 | 2.82699e+06 | 0.0210964 | 4(Loss) | true |
| Glaze | 2504.08 | 0.166887 | 5113.01ms | 8588350 | 80 | 2.38372e+09 | 3.27086e+06 | 0.118313 | 5(Loss) | true |

----
### Semantic Scholar Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Semantic%20Scholar%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Semantic%20Scholar%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3145.42 | 0.237888 | 9784.7ms | 10377903 | 80 | 4.48226e+09 | 3.14652e+06 | 0.206576 | 1(Win) | true |
| Jsonifier | 2933.16 | 0.120684 | 5064.34ms | 10377903 | 40 | 6.63296e+08 | 3.37422e+06 | 0.165863 | 2(Loss) | true |
| simdjson (reflection) | 2881.55 | 0.338045 | 5150.61ms | 10377903 | 40 | 5.39231e+09 | 3.43465e+06 | 0.0596044 | 3(Loss) | true |
| simdjson (ondemand) | 2847.53 | 0.282966 | 5218.5ms | 10377903 | 30 | 2.90183e+09 | 3.47569e+06 | 0.0658907 | 4(Loss) | true |
| Glaze | 2705.62 | 0.0818082 | 5491.26ms | 10377903 | 80 | 7.16424e+08 | 3.658e+06 | 0.123967 | 5(Loss) | true |

----
### Semantic Scholar Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Semantic%20Scholar%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Semantic%20Scholar%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3424.6 | 0.18203 | 9560.33ms | 10377903 | 160 | 4.42797e+09 | 2.89002e+06 | 0.309413 | 1(Win) | true |
| simdjson (ondemand) | 3197.25 | 0.129109 | 10036.4ms | 10377903 | 160 | 2.55566e+09 | 3.09552e+06 | 0.058505 | 2(Loss) | true |
| simdjson (reflection) | 3101.58 | 0.350025 | 10317.3ms | 10377903 | 40 | 4.99014e+09 | 3.191e+06 | 0.0305755 | 3(Loss) | true |
| Jsonifier | 3061.31 | 0.172449 | 5051.2ms | 10377903 | 30 | 9.32492e+08 | 3.23297e+06 | 0.087776 | 4(Loss) | true |
| Glaze | 2819.37 | 0.118947 | 5482.41ms | 10377903 | 80 | 1.39479e+09 | 3.51041e+06 | 0.0466934 | 5(Loss) | true |

----
### Twitter Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Twitter%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Twitter%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1709.04 | 0.0595568 | 6651.64ms | 466906 | 1280 | 3.08197e+07 | 260542 | 0.0244257 | 1(Win) | true |
| Glaze | 1498.67 | 0.0837247 | 7573.31ms | 466906 | 640 | 3.96036e+07 | 297115 | 0.0341336 | 2(Loss) | true |
| Jsonifier (two-stage) | 1423.81 | 0.0687173 | 7980.52ms | 466906 | 640 | 2.95577e+07 | 312737 | 0.00955467 | 3(Loss) | true |
| simdjson (reflection) | 1144.55 | 0.11867 | 9934.94ms | 466906 | 320 | 6.82062e+07 | 389040 | 0.243374 | 4(Loss) | true |
| simdjson (ondemand) | 1127.82 | 0.0806955 | 5015.86ms | 466906 | 320 | 3.24807e+07 | 394810 | 0.045972 | 5(Loss) | true |

----
### Twitter Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Twitter%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Twitter%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2270.37 | 0.0744413 | 5865.41ms | 466906 | 640 | 1.36418e+07 | 196125 | 0.00428201 | 1(Win) | true |
| Glaze | 1912.75 | 0.0424089 | 6912.42ms | 466906 | 1280 | 1.24758e+07 | 232794 | 0.00400083 | 2(Loss) | true |
| Jsonifier (two-stage) | 1833.72 | 0.0513725 | 7223.7ms | 466906 | 1280 | 1.9919e+07 | 242827 | 0.0188724 | 3(Loss) | true |
| simdjson (ondemand) | 1393.91 | 0.0637183 | 9139.75ms | 466906 | 640 | 2.65153e+07 | 319443 | 0.00272488 | 4(Loss) | true |
| simdjson (reflection) | 1306.15 | 0.0877869 | 9682.55ms | 466906 | 640 | 5.73209e+07 | 340908 | 0.0659663 | 5(Loss) | true |

----
### Twitter Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Twitter%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Android-GCC/Twitter%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 14608.5 | 0.18672 | 3116.28ms | 475954 | 640 | 2.15418e+06 | 31071.3 | 0.0159538 | 1(Win) | true |
| simdjson (reflection) | 11866 | 0.11104 | 3825.09ms | 475954 | 4890 | 8.8225e+06 | 38252.5 | 0.417575 | 2(Loss) | true |
| Glaze | 4535.74 | 0.0592629 | 5112.12ms | 475954 | 2560 | 9.00411e+06 | 100073 | 0.0517784 | 3(Loss) | true |

----
### Twitter Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Twitter%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Twitter%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 14158.1 | 0.108607 | 3197.16ms | 475954 | 4890 | 5.92852e+06 | 32059.7 | 0.579773 | 1(Win) | true |
| simdjson (reflection) | 11704.6 | 0.154821 | 3841.99ms | 475954 | 2560 | 9.22818e+06 | 38779.9 | 0.159379 | 2(Loss) | true |
| Glaze | 4865.46 | 0.0758009 | 9314.76ms | 475954 | 2560 | 1.28018e+07 | 93291.2 | 0.0250894 | 3(Loss) | true |

----
### Twitter Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Twitter%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Twitter%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1968.44 | 0.0534377 | 7821.83ms | 631514 | 1280 | 3.42157e+07 | 305957 | 0.0823977 | 1(Win) | true |
| Jsonifier (two-stage) | 1732.41 | 0.0474303 | 8876.86ms | 631514 | 1280 | 3.48005e+07 | 347641 | 0.169789 | 2(Loss) | true |
| Glaze | 1728.69 | 0.078343 | 8891.48ms | 631514 | 640 | 4.76775e+07 | 348391 | 0.0595277 | 3(Loss) | true |
| simdjson (reflection) | 1471.98 | 0.078196 | 5205.91ms | 631514 | 640 | 6.55106e+07 | 409149 | 0.131969 | 4(Loss) | true |
| simdjson (ondemand) | 1452.7 | 0.0716039 | 5279.78ms | 631514 | 640 | 5.63982e+07 | 414578 | 0.117119 | 5(Loss) | true |

----
### Twitter Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Twitter%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Twitter%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2486.78 | 0.051003 | 7160.27ms | 631514 | 1280 | 1.95296e+07 | 242185 | 0.0317719 | 1(Win) | true |
| Jsonifier (two-stage) | 2169.58 | 0.0512686 | 8138.46ms | 631514 | 1280 | 2.59255e+07 | 277592 | 0.0581746 | 2(Loss) | true |
| Glaze | 2120.09 | 0.0532307 | 8232.71ms | 631514 | 640 | 1.4634e+07 | 284072 | 0.00615563 | 3(Loss) | true |
| simdjson (ondemand) | 1767.1 | 0.0685139 | 9694.25ms | 631514 | 640 | 3.48965e+07 | 340818 | 0.0423329 | 4(Loss) | true |
| simdjson (reflection) | 1662.65 | 0.264233 | 5084.99ms | 631514 | 80 | 7.32876e+07 | 362229 | 0.102184 | 5(Loss) | true |

----
### Twitter Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Twitter%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Android-GCC/Twitter%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 8799.11 | 0.0426769 | 7775.32ms | 716365 | 4890 | 5.36892e+06 | 77641.9 | 0.0717449 | 1(Win) | true |
| Glaze | 3842.27 | 0.0686234 | 9084.26ms | 716365 | 1280 | 1.90567e+07 | 177806 | 0.0174365 | 2(Loss) | true |
| simdjson (reflection) | 417.573 | 0.126891 | 5089.93ms | 716365 | 160 | 6.89583e+08 | 1.63607e+06 | 0.0266665 | 3(Loss) | true |

----
### Twitter Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Twitter%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Twitter%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 8700.04 | 0.0533167 | 7850.41ms | 716365 | 4890 | 8.5716e+06 | 78525.9 | 0.0227408 | 1(Win) | true |
| Glaze | 4347.26 | 0.052723 | 8026.77ms | 716365 | 2560 | 1.75743e+07 | 157152 | 0.0636331 | 2(Loss) | true |
| simdjson (reflection) | 417.638 | 0.161926 | 5069.55ms | 716365 | 80 | 5.61292e+08 | 1.63582e+06 | 0.276797 | 3(Loss) | true |

----
### Twitter Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Twitter%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Twitter%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 5019.94 | 0.048462 | 8873.47ms | 466906 | 4890 | 9.03591e+06 | 88701.4 | 0.0360961 | 1(Win) | true |
| simdjson (ondemand) | 3707.21 | 0.0447146 | 6135.9ms | 466906 | 2560 | 7.38422e+06 | 120111 | 0.0314191 | 2(Loss) | true |
| simdjson (reflection) | 3679.28 | 0.0594689 | 6227.8ms | 466906 | 160 | 828770 | 121023 | 0.0223049 | 3(Loss) | true |
| Jsonifier | 2684 | 0.0705881 | 8521.7ms | 466906 | 80 | 1.0971e+06 | 165900 | 0.00962268 | 4(Loss) | true |
| Glaze | 2212.97 | 0.0726101 | 5140.4ms | 466906 | 80 | 1.70761e+06 | 201212 | 0.0641092 | 5(Loss) | true |

----
### Twitter Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Twitter%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Twitter%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 5133.62 | 0.0779487 | 8835.44ms | 466906 | 640 | 2.92556e+06 | 86737.3 | 0.0109628 | 1(Win) | true |
| simdjson (ondemand) | 3780.5 | 0.0259697 | 6096.94ms | 466906 | 2560 | 2.39516e+06 | 117782 | 0.014597 | 2(Loss) | true |
| simdjson (reflection) | 3695.22 | 0.0305884 | 6237.28ms | 466906 | 2560 | 3.47802e+06 | 120501 | 0.0398555 | 3(Loss) | true |
| Jsonifier | 2698.68 | 0.021522 | 8513.22ms | 466906 | 2560 | 3.2282e+06 | 164998 | 0.0179828 | 4(Loss) | true |
| Glaze | 2231.26 | 0.0287838 | 5127.05ms | 466906 | 1280 | 4.22343e+06 | 199563 | 0.0207712 | 5(Loss) | true |

----
### Twitter Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Twitter%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Twitter%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 5671.18 | 0.0489113 | 5430.04ms | 631514 | 1280 | 3.45341e+06 | 106196 | 0.0360127 | 1(Win) | true |
| simdjson (ondemand) | 4351.69 | 0.0395544 | 7071.94ms | 631514 | 2560 | 7.67148e+06 | 138396 | 0.00543306 | 2(Loss) | true |
| simdjson (reflection) | 4293.6 | 0.0470455 | 7158.47ms | 631514 | 2560 | 1.11481e+07 | 140269 | 0.00480044 | 3(Loss) | true |
| Jsonifier | 2734.12 | 0.0497969 | 5609.26ms | 631514 | 1280 | 1.54009e+07 | 220275 | 0.0224585 | 4(Loss) | true |
| Glaze | 2680.96 | 0.0979426 | 5748.03ms | 631514 | 80 | 3.87274e+06 | 224643 | 0.00651547 | 5(Loss) | true |

----
### Twitter Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Twitter%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Twitter%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 5749.32 | 0.0263569 | 5411.56ms | 631514 | 2560 | 1.95147e+06 | 104753 | 0.00998168 | 1(Win) | true |
| simdjson (ondemand) | 4415.53 | 0.0332047 | 7030.2ms | 631514 | 2560 | 5.25098e+06 | 136396 | 0.055922 | 2(Loss) | true |
| simdjson (reflection) | 4337.52 | 0.0277937 | 7172.78ms | 631514 | 2560 | 3.81257e+06 | 138849 | 0.00556864 | 3(Loss) | true |
| Jsonifier | 2762.53 | 0.035649 | 5594.6ms | 631514 | 1280 | 7.73136e+06 | 218010 | 0.0627785 | 4(Loss) | true |
| Glaze | 2696.95 | 0.0270637 | 5734.53ms | 631514 | 1280 | 4.67523e+06 | 223311 | 0.00485567 | 5(Loss) | true |

----
### Update Center Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Update%20Center%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Update%20Center%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 906.29 | 0.0737657 | 7122.55ms | 532959 | 640 | 1.09532e+08 | 560824 | 0.066683 | 1(Win) | true |
| Glaze | 840.744 | 0.061859 | 7689.01ms | 532959 | 640 | 8.95047e+07 | 604547 | 0.140465 | 2(Loss) | true |
| Jsonifier (two-stage) | 804.479 | 0.0630799 | 8010.62ms | 532959 | 640 | 1.01653e+08 | 631800 | 0.0549141 | 3(Loss) | true |
| simdjson (ondemand) | 735.574 | 0.147665 | 8748.55ms | 532959 | 160 | 1.66574e+08 | 690983 | 0.0335794 | 4(Loss) | true |
| simdjson (reflection) | 694.502 | 0.149638 | 9287.47ms | 532959 | 80 | 9.59428e+07 | 731847 | 0.0188155 | 5(Loss) | true |

----
### Update Center Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Update%20Center%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Update%20Center%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1258.67 | 0.108677 | 6894.81ms | 532959 | 320 | 6.16299e+07 | 403814 | 0.0272034 | 1(Win) | true |
| Glaze | 1135.73 | 0.0638314 | 7439.43ms | 532959 | 640 | 5.22263e+07 | 447528 | 0.0730952 | 2(Loss) | true |
| Jsonifier (two-stage) | 1095.9 | 0.140096 | 7765.73ms | 532959 | 160 | 6.75491e+07 | 463791 | 0.0160685 | 3(Loss) | true |
| simdjson (ondemand) | 1003.54 | 0.0881916 | 8142.02ms | 532959 | 320 | 6.38439e+07 | 506475 | 0.181816 | 4(Loss) | true |
| simdjson (reflection) | 920.41 | 0.0874647 | 8665.97ms | 532959 | 320 | 7.46519e+07 | 552220 | 0.193307 | 5(Loss) | true |

----
### Update Center Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Update%20Center%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Android-GCC/Update%20Center%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 10953.9 | 0.0570973 | 4921.09ms | 565748 | 4890 | 3.86766e+06 | 49255.4 | 0.114317 | 1(Win) | true |
| simdjson (reflection) | 10260.3 | 0.0978404 | 5270.01ms | 565748 | 1280 | 3.38819e+06 | 52584.9 | 0.0355103 | 2(Loss) | true |
| Glaze | 3292.68 | 0.0926129 | 8398.14ms | 565748 | 1280 | 2.94781e+07 | 163860 | 0.117644 | 3(Loss) | true |

----
### Update Center Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Update%20Center%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Update%20Center%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 10936 | 0.148152 | 4950.4ms | 565748 | 640 | 3.41922e+06 | 49336.2 | 0.125135 | 1(Win) | true |
| simdjson (reflection) | 10220.1 | 0.0541698 | 5268.21ms | 565748 | 4890 | 3.99909e+06 | 52792.1 | 0.033272 | 2(Loss) | true |
| Glaze | 3786.83 | 0.059703 | 7314ms | 565748 | 2560 | 1.85236e+07 | 142478 | 0.162132 | 3(Loss) | true |

----
### Update Center Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Update%20Center%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Update%20Center%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1107.3 | 0.133928 | 7710.13ms | 704785 | 160 | 1.05742e+08 | 607005 | 0.0377593 | 1(Win) | true |
| Glaze | 992.025 | 0.0561895 | 8603.19ms | 704785 | 640 | 9.27595e+07 | 677539 | 0.0696318 | 2(Loss) | true |
| Jsonifier (two-stage) | 980.92 | 0.0837085 | 8700.23ms | 704785 | 320 | 1.05278e+08 | 685209 | 0.00177315 | 3(Loss) | true |
| simdjson (ondemand) | 942.786 | 0.0580019 | 9070.26ms | 704785 | 640 | 1.09434e+08 | 712925 | 0.122015 | 4(Loss) | true |
| simdjson (reflection) | 889.035 | 0.0880527 | 9621.7ms | 704785 | 320 | 1.41812e+08 | 756028 | 0.00254076 | 5(Loss) | true |

----
### Update Center Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Update%20Center%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Update%20Center%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1500.43 | 0.0738783 | 7460.4ms | 704785 | 640 | 7.00961e+07 | 447961 | 0.0324034 | 1(Win) | true |
| Glaze STATISTICAL TIE | 1297.99 | 0.0891108 | 8348.5ms | 704785 | 320 | 6.81373e+07 | 517830 | 0.0642606 | 2(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 1295.96 | 0.244926 | 8464.67ms | 704785 | 80 | 1.2909e+08 | 518641 | 0.0305947 | 2(Tie) | true |
| simdjson (ondemand) | 1261.56 | 0.0902592 | 8481.82ms | 704785 | 320 | 7.39997e+07 | 532781 | 0.0995013 | 4(Loss) | true |
| simdjson (reflection) | 1165 | 0.0858961 | 8994.97ms | 704785 | 320 | 7.85887e+07 | 576942 | 0.0498116 | 5(Loss) | true |

----
### Update Center Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Update%20Center%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Android-GCC/Update%20Center%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 5861.32 | 0.148141 | 6850.12ms | 824646 | 320 | 1.26429e+07 | 134175 | 0.0110852 | 1(Win) | true |
| Glaze | 3268.5 | 0.102415 | 6153.02ms | 824646 | 320 | 1.94318e+07 | 240613 | 0.0934679 | 2(Loss) | true |
| simdjson (reflection) | 366.262 | 0.0789998 | 6659.61ms | 824646 | 160 | 4.60387e+08 | 2.14722e+06 | 0.00012196 | 3(Loss) | true |

----
### Update Center Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Update%20Center%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Update%20Center%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 5915.89 | 0.0540395 | 6804.72ms | 824646 | 2560 | 1.32117e+07 | 132938 | 0.0187206 | 1(Win) | true |
| Glaze | 3588.73 | 0.0605132 | 5592.44ms | 824646 | 1280 | 2.25093e+07 | 219142 | 0.018384 | 2(Loss) | true |
| simdjson (reflection) | 366.141 | 0.161078 | 6663.11ms | 824646 | 40 | 4.78818e+08 | 2.14793e+06 | 0.20597 | 3(Loss) | true |

----
### Update Center Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Update%20Center%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Update%20Center%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2660.32 | 0.0840971 | 9756.29ms | 532959 | 640 | 1.6522e+07 | 191056 | 0.0174452 | 1(Win) | true |
| simdjson (ondemand) | 2314.73 | 0.0509453 | 5605.66ms | 532959 | 1280 | 1.60179e+07 | 219580 | 0.0123057 | 2(Loss) | true |
| simdjson (reflection) | 2276.26 | 0.0498037 | 5701.6ms | 532959 | 1280 | 1.58298e+07 | 223291 | 0.015399 | 3(Loss) | true |
| Jsonifier | 1826.97 | 0.0408021 | 7097.91ms | 532959 | 1280 | 1.6493e+07 | 278203 | 0.105982 | 4(Loss) | true |
| Glaze | 1779.11 | 0.0663166 | 7281.73ms | 532959 | 640 | 2.29723e+07 | 285687 | 0.00455296 | 5(Loss) | true |

----
### Update Center Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Update%20Center%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Update%20Center%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3177.63 | 0.0283619 | 9087.06ms | 532959 | 2560 | 5.26856e+06 | 159953 | 0.0153218 | 1(Win) | true |
| simdjson (ondemand) | 2754.61 | 0.0379077 | 5088.88ms | 532959 | 1280 | 6.26229e+06 | 184516 | 0.0763883 | 2(Loss) | true |
| simdjson (reflection) | 2659.08 | 0.06434 | 5261.75ms | 532959 | 640 | 9.67978e+06 | 191145 | 0.0189873 | 3(Loss) | true |
| Jsonifier | 2039.92 | 0.0382785 | 6800.25ms | 532959 | 640 | 5.82174e+06 | 249162 | 0.0194672 | 4(Loss) | true |
| Glaze | 1984.51 | 0.0435328 | 7004ms | 532959 | 640 | 7.95603e+06 | 256119 | 0.0548258 | 5(Loss) | true |

----
### Update Center Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Update%20Center%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Update%20Center%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3111.15 | 0.054426 | 5516.25ms | 704785 | 1280 | 1.76968e+07 | 216041 | 0.133438 | 1(Win) | true |
| simdjson (ondemand) | 2768.81 | 0.0483543 | 6194.53ms | 704785 | 1280 | 1.76363e+07 | 242753 | 0.0519304 | 2(Loss) | true |
| simdjson (reflection) | 2738.93 | 0.0895621 | 6267.64ms | 704785 | 320 | 1.54579e+07 | 245401 | 0.0369353 | 3(Loss) | true |
| Jsonifier | 2080.59 | 0.0731708 | 8241.88ms | 704785 | 320 | 1.788e+07 | 323051 | 0.0294188 | 4(Loss) | true |
| Glaze | 2033.27 | 0.034831 | 8446.95ms | 704785 | 1280 | 1.69694e+07 | 330569 | 0.136695 | 5(Loss) | true |

----
### Update Center Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Update%20Center%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Update%20Center%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3615.36 | 0.0388503 | 5210.87ms | 704785 | 1280 | 6.67741e+06 | 185911 | 0.0768771 | 1(Win) | true |
| simdjson (ondemand) | 3204.76 | 0.0382316 | 5785.31ms | 704785 | 1280 | 8.22959e+06 | 209731 | 0.100172 | 2(Loss) | true |
| simdjson (reflection) | 3135.34 | 0.0360297 | 5916.27ms | 704785 | 1280 | 7.63618e+06 | 214374 | 0.0470611 | 3(Loss) | true |
| Jsonifier | 2293.97 | 0.0322824 | 7894.75ms | 704785 | 1280 | 1.14519e+07 | 293001 | 0.00249445 | 4(Loss) | true |
| Glaze | 2236.89 | 0.0381054 | 8133.72ms | 704785 | 640 | 8.39031e+06 | 300478 | 0.0173834 | 5(Loss) | true |

----
### Apache Builds Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1787.78 | 0.124165 | 153.588ms | 2632 | 80 | 243.126 | 1404.01 | 0.0222527 | 1(Win) | true |
| Jsonifier (two-stage) | 1606.88 | 0.554627 | 167.444ms | 2632 | 80 | 6004.75 | 1562.08 | 0.0929115 | 2(Loss) | true |
| Glaze | 1572.05 | 0.0942746 | 173.782ms | 2632 | 320 | 725.068 | 1596.69 | 0.38486 | 3(Loss) | true |
| simdjson (reflection) | 1132.94 | 0.368967 | 223.446ms | 2632 | 2560 | 171070 | 2215.54 | 1.31176 | 4(Loss) | true |
| simdjson (ondemand) | 1051.97 | 0.155556 | 254.727ms | 2632 | 80 | 1102.11 | 2386.06 | 0.00261931 | 5(Loss) | true |

----
### Apache Builds Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2024.96 | 0.191443 | 146.76ms | 2632 | 30 | 168.944 | 1239.57 | 0 | 1(Win) | true |
| Glaze | 1948.66 | 0.152157 | 153.267ms | 2632 | 80 | 307.306 | 1288.1 | 0.0213447 | 2(Loss) | true |
| Jsonifier (two-stage) | 1881.72 | 0.130604 | 159.032ms | 2632 | 40 | 121.404 | 1333.92 | 0.30014 | 3(Loss) | true |
| simdjson (reflection) | 1232.39 | 0.510457 | 224.543ms | 2632 | 1280 | 138357 | 2036.74 | 0.11809 | 4(Loss) | true |
| simdjson (ondemand) | 1175.78 | 0.15869 | 237.362ms | 2632 | 2560 | 29380.3 | 2134.81 | 0.0165203 | 5(Loss) | true |

----
### Apache Builds Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Android-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 7755.32 | 0.177642 | 40.5075ms | 2632 | 640 | 211.565 | 323.658 | 0.07188 | 1(Win) | true |
| simdjson (reflection) | 7195.97 | 0.103164 | 43.0604ms | 2632 | 1280 | 165.753 | 348.816 | 0.157651 | 2(Loss) | true |
| Glaze | 2596.17 | 0.250403 | 108.736ms | 2632 | 640 | 3751.14 | 966.834 | 0.271919 | 3(Loss) | true |

----
### Apache Builds Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 9087.46 | 0.366599 | 35.1767ms | 2632 | 160 | 164.055 | 276.212 | 0.0633972 | 1(Win) | true |
| simdjson (reflection) | 8324.44 | 0.144522 | 37.4277ms | 2632 | 1280 | 243.073 | 301.53 | 0.169936 | 2(Loss) | true |
| Glaze | 2787.24 | 0.113126 | 101.284ms | 2632 | 160 | 166.06 | 900.556 | 0.747448 | 3(Loss) | true |

----
### Apache Builds Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2085.9 | 0.141159 | 175.342ms | 3370 | 30 | 141.909 | 1540.77 | 0.228798 | 1(Win) | true |
| Jsonifier (two-stage) | 1858.12 | 0.0672621 | 187.114ms | 3370 | 160 | 216.558 | 1729.64 | 0.0480821 | 2(Loss) | true |
| Glaze | 1698 | 0.089109 | 198.374ms | 3370 | 160 | 455.145 | 1892.75 | 0.00924666 | 3(Loss) | true |
| simdjson (reflection) | 1457.18 | 0.337409 | 228.89ms | 3370 | 1280 | 70885.1 | 2205.55 | 0.214123 | 4(Loss) | true |
| simdjson (ondemand) | 1305.08 | 0.254661 | 261.399ms | 3370 | 640 | 25170.4 | 2462.59 | 0.74907 | 5(Loss) | true |

----
### Apache Builds Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2185.52 | 0.165089 | 170.04ms | 3370 | 30 | 176.809 | 1470.53 | 0.122555 | 1(Win) | true |
| Jsonifier (two-stage) | 2046.65 | 0.0899495 | 182.019ms | 3370 | 80 | 159.61 | 1570.31 | 0.0406135 | 2(Loss) | true |
| Glaze | 1862.64 | 0.30575 | 180.587ms | 3370 | 4890 | 136095 | 1725.44 | 0.271258 | 3(Loss) | true |
| simdjson (reflection) | 1521.16 | 0.787152 | 228.946ms | 3370 | 640 | 177013 | 2112.78 | 0.398198 | 4(Loss) | true |
| simdjson (ondemand) | 1477.67 | 0.11027 | 246.101ms | 3370 | 160 | 920.332 | 2174.97 | 0.0698774 | 5(Loss) | true |

----
### Apache Builds Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Android-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 9575.37 | 0.687516 | 43.212ms | 3643 | 1280 | 7964.95 | 362.83 | 0.944225 | 1(Win) | true |
| Glaze | 2541.1 | 0.0908528 | 152.191ms | 3682 | 160 | 252.187 | 1381.86 | 0.401373 | 2(Loss) | true |
| simdjson (reflection) | 411.952 | 0.0960247 | 870.07ms | 3643 | 40 | 2623.32 | 8433.6 | 0.0872728 | 3(Loss) | true |

----
### Apache Builds Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 10353 | 0.109356 | 41.621ms | 3643 | 1280 | 172.376 | 335.577 | 0.0716536 | 1(Win) | true |
| Glaze | 2787.35 | 0.160416 | 140.399ms | 3682 | 40 | 163.358 | 1259.78 | 0.118267 | 2(Loss) | true |
| simdjson (reflection) | 386.347 | 0.363662 | 895.85ms | 3643 | 1280 | 1.36889e+06 | 8992.52 | 0.0823845 | 3(Loss) | true |

----
### Apache Builds Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Apache%20Builds%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Apache%20Builds%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2883.32 | 0.17514 | 98.244ms | 2632 | 80 | 185.972 | 870.55 | 0.0688745 | 1(Win) | true |
| Jsonifier | 2416.87 | 0.0958419 | 115.868ms | 2632 | 160 | 158.524 | 1038.56 | 0.0493714 | 2(Loss) | true |
| simdjson (reflection) | 2132.95 | 0.32665 | 128.74ms | 2632 | 160 | 2364.26 | 1176.81 | 0.294949 | 3(Loss) | true |
| Glaze | 2030.77 | 0.132167 | 137.027ms | 2632 | 160 | 426.987 | 1236.02 | 0.293634 | 4(Loss) | true |
| simdjson (ondemand) | 1648.84 | 0.152334 | 166.136ms | 2632 | 160 | 860.46 | 1522.33 | 0.0508831 | 5(Loss) | true |

----
### Apache Builds Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Apache%20Builds%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Apache%20Builds%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3076.19 | 0.280729 | 94.6907ms | 2632 | 30 | 157.413 | 815.967 | 0.207909 | 1(Win) | true |
| Jsonifier | 2497.09 | 0.203543 | 113.869ms | 2632 | 40 | 167.446 | 1005.2 | 0.0861441 | 2(Loss) | true |
| Glaze | 2311.51 | 0.230384 | 123.111ms | 2632 | 40 | 250.349 | 1085.9 | 0.150639 | 3(Loss) | true |
| simdjson (reflection) | 2264.33 | 0.247948 | 126.242ms | 2632 | 320 | 2417.48 | 1108.53 | 0.0569126 | 4(Loss) | true |
| simdjson (ondemand) | 2045.03 | 0.243437 | 139.17ms | 2632 | 30 | 267.834 | 1227.4 | 0.135973 | 5(Loss) | true |

----
### Apache Builds Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Apache%20Builds%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Apache%20Builds%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3121.43 | 0.101983 | 114.281ms | 3370 | 160 | 176.413 | 1029.62 | 0.222055 | 1(Win) | true |
| Jsonifier | 2755.53 | 0.133042 | 129.364ms | 3370 | 320 | 770.507 | 1166.34 | 0.0286605 | 2(Loss) | true |
| simdjson (reflection) | 2609.54 | 0.151937 | 136.306ms | 3370 | 160 | 560.244 | 1231.59 | 0.038583 | 3(Loss) | true |
| Glaze | 2132.39 | 0.26167 | 164.456ms | 3370 | 80 | 1244.3 | 1507.17 | 0.0448058 | 4(Loss) | true |
| simdjson (ondemand) | 2002.45 | 0.0909463 | 175.416ms | 3370 | 320 | 681.802 | 1604.98 | 0.0706286 | 5(Loss) | true |

----
### Apache Builds Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Apache%20Builds%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Apache%20Builds%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3280.06 | 0.208067 | 110.679ms | 3370 | 40 | 166.251 | 979.825 | 0.289179 | 1(Win) | true |
| Jsonifier | 2846.95 | 0.164036 | 125.164ms | 3370 | 160 | 548.654 | 1128.89 | 0.0575457 | 2(Loss) | true |
| simdjson (ondemand) | 2449.23 | 0.191709 | 148.204ms | 3370 | 80 | 506.263 | 1312.2 | 0.0247614 | 3(Loss) | true |
| simdjson (reflection) | 2387.82 | 0.351478 | 133.696ms | 3370 | 4890 | 109436 | 1345.95 | 0.781309 | 4(Loss) | true |
| Glaze | 2350.59 | 0.21798 | 153.079ms | 3370 | 30 | 266.478 | 1367.27 | 0.144046 | 5(Loss) | true |

----
### Canada Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Canada%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Canada%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 796.77 | 0.0797236 | 637.532ms | 4953 | 40 | 893.522 | 5928.38 | 0.445989 | 1(Win) | true |
| Jsonifier (two-stage) | 741.411 | 0.0608438 | 682.258ms | 4953 | 80 | 1202.1 | 6371.02 | 0.0600735 | 2(Loss) | true |
| Glaze | 648.846 | 0.0570863 | 776.724ms | 4953 | 40 | 690.84 | 7279.93 | 0.148918 | 3(Loss) | true |
| simdjson (reflection) | 586.733 | 0.0747099 | 867.66ms | 4953 | 40 | 1447.02 | 8050.6 | 0.0837077 | 4(Loss) | true |
| simdjson (ondemand) | 569.94 | 0.0869155 | 869.233ms | 4953 | 40 | 2075.55 | 8287.8 | 0.19464 | 5(Loss) | true |

----
### Canada Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Canada%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Canada%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 992.175 | 0.0833215 | 655.708ms | 4953 | 2560 | 40282.3 | 4760.8 | 0.0480338 | 1(Win) | true |
| Jsonifier (two-stage) | 913.394 | 0.0564646 | 691.393ms | 4953 | 4890 | 41694.8 | 5171.42 | 0.149391 | 2(Loss) | true |
| Glaze | 774.318 | 0.0679654 | 812.784ms | 4953 | 160 | 2750.39 | 6100.27 | 0.0534073 | 3(Loss) | true |
| simdjson (reflection) | 678.274 | 0.0517625 | 895.76ms | 4953 | 4890 | 63542.6 | 6964.07 | 0.0405257 | 4(Loss) | true |
| simdjson (ondemand) | 652.17 | 0.0523431 | 916.576ms | 4953 | 4890 | 70281.9 | 7242.81 | 0.0384916 | 5(Loss) | true |

----
### Canada Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Canada%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Android-GCC/Canada%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (reflection) | 1553.63 | 0.0728929 | 298.052ms | 4630 | 30 | 128.754 | 2842.07 | 0.0304849 | 1(Win) | true |
| Jsonifier | 1200.99 | 0.0499253 | 390.294ms | 4630 | 40 | 134.767 | 3676.55 | 0.0104275 | 2(Loss) | true |
| Glaze | 1156.85 | 0.0847627 | 407.997ms | 4630 | 30 | 314.006 | 3816.83 | 0.0445594 | 3(Loss) | true |

----
### Canada Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Canada%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Canada%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (reflection) | 1567.53 | 0.0892067 | 292.518ms | 4630 | 30 | 189.43 | 2816.87 | 0.0626781 | 1(Win) | true |
| Glaze | 1270.28 | 0.0601206 | 375.077ms | 4630 | 40 | 174.692 | 3476.03 | 0.162995 | 2(Loss) | true |
| Jsonifier | 1224.22 | 0.0581844 | 391.324ms | 4630 | 40 | 176.164 | 3606.8 | 0.0461877 | 3(Loss) | true |

----
### Canada Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Canada%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Canada%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1698.29 | 0.23724 | 709.334ms | 11902 | 160 | 40226.6 | 6683.57 | 0.0438383 | 1(Win) | true |
| Jsonifier (two-stage) | 1563.72 | 0.0595614 | 747.737ms | 11902 | 30 | 560.754 | 7258.73 | 0.408528 | 2(Loss) | true |
| simdjson (reflection) | 1254.65 | 0.0675199 | 953.881ms | 11902 | 40 | 1492.52 | 9046.88 | 0.114443 | 3(Loss) | true |
| simdjson (ondemand) | 1225.84 | 0.0570458 | 945.328ms | 11902 | 80 | 2232.07 | 9259.45 | 0.0666442 | 4(Loss) | true |
| Glaze | 1209.98 | 0.0520585 | 986.124ms | 11902 | 40 | 953.958 | 9380.88 | 0.389609 | 5(Loss) | true |

----
### Canada Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Canada%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Canada%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2065.05 | 0.0680044 | 725.729ms | 11902 | 30 | 419.154 | 5496.53 | 0.0782924 | 1(Win) | true |
| Jsonifier (two-stage) | 1869.29 | 0.0491919 | 796.894ms | 11902 | 4890 | 43629.7 | 6072.16 | 0.0943654 | 2(Loss) | true |
| simdjson (reflection) | 1448.23 | 0.0286984 | 990.796ms | 11902 | 160 | 809.467 | 7837.57 | 0.0458319 | 3(Loss) | true |
| simdjson (ondemand) | 1389.27 | 0.0554627 | 1020.69ms | 11902 | 4890 | 100410 | 8170.22 | 0.00627258 | 4(Loss) | true |
| Glaze | 1359.71 | 0.0555755 | 1046.86ms | 11902 | 4890 | 105250 | 8347.83 | 0.165481 | 5(Loss) | true |

----
### Canada Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Canada%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Android-GCC/Canada%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3400.48 | 0.14534 | 457.583ms | 14795 | 30 | 1091.04 | 4149.3 | 0.0866864 | 1(Win) | true |
| Glaze | 2337.38 | 0.0711859 | 627.27ms | 14795 | 40 | 738.615 | 6036.5 | 0.0569086 | 2(Loss) | true |
| simdjson (reflection) | 303.666 | 0.147086 | 4706.75ms | 14795 | 160 | 747308 | 46464.2 | 0.00223285 | 3(Loss) | true |

----
### Canada Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Canada%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Canada%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3086.78 | 0.0455442 | 462.716ms | 14795 | 40 | 173.358 | 4570.98 | 0.0716991 | 1(Win) | true |
| Glaze | 2570.88 | 0.0628677 | 607.356ms | 14795 | 40 | 476.192 | 5488.25 | 0.0866235 | 2(Loss) | true |
| simdjson (reflection) | 295.737 | 0.103761 | 4734.8ms | 14795 | 4890 | 1.19838e+07 | 47709.9 | 0.0499682 | 3(Loss) | true |

----
### Canada Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Canada%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Canada%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Glaze | 7577.41 | 0.0384841 | 71.9111ms | 4953 | 1280 | 73.6663 | 623.373 | 0.0261863 | 1(Win) | true |
| Jsonifier (two-stage) | 4835.8 | 0.156842 | 109.12ms | 4953 | 80 | 187.764 | 976.788 | 0.0140787 | 2(Loss) | true |
| simdjson (reflection) | 4111.92 | 0.168548 | 125.453ms | 4953 | 1280 | 4798.47 | 1148.74 | 0.0560028 | 3(Loss) | true |
| simdjson (ondemand) | 3800.62 | 0.0742119 | 136.491ms | 4953 | 160 | 136.112 | 1242.84 | 0.0281693 | 4(Loss) | true |
| Jsonifier | 737.524 | 0.00941102 | 651.703ms | 4953 | 160 | 58.127 | 6404.61 | 0.0252684 | 5(Loss) | true |

----
### Canada Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Canada%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Canada%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Glaze | 7711.37 | 0.163887 | 70.5615ms | 4953 | 320 | 322.487 | 612.544 | 0.0397772 | 1(Win) | true |
| Jsonifier (two-stage) | 4905.42 | 0.204595 | 108.082ms | 4953 | 40 | 155.251 | 962.925 | 0.21074 | 2(Loss) | true |
| simdjson (reflection) | 4176.37 | 0.0900975 | 124.189ms | 4953 | 160 | 166.144 | 1131.02 | 0.35955 | 3(Loss) | true |
| simdjson (ondemand) | 3851.01 | 0.166364 | 134.705ms | 4953 | 40 | 166.558 | 1226.58 | 0.144922 | 4(Loss) | true |
| Jsonifier | 741.026 | 0.0193005 | 650.045ms | 4953 | 80 | 121.087 | 6374.34 | 0.01 | 5(Loss) | true |

----
### Canada Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Canada%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Canada%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Glaze | 8691.47 | 0.13412 | 143.9ms | 11902 | 40 | 122.715 | 1305.95 | 0.0344458 | 1(Win) | true |
| Jsonifier (two-stage) | 7323.82 | 0.095046 | 169.331ms | 11902 | 80 | 173.589 | 1549.83 | 0.0645651 | 2(Loss) | true |
| simdjson (reflection) | 5512.54 | 0.0419959 | 221.532ms | 11902 | 160 | 119.638 | 2059.06 | 0.0367145 | 3(Loss) | true |
| simdjson (ondemand) | 5252.16 | 0.0624923 | 232.313ms | 11902 | 80 | 145.918 | 2161.14 | 0.0156192 | 4(Loss) | true |
| Jsonifier | 1311.36 | 0.0232823 | 876.083ms | 11902 | 40 | 162.446 | 8655.62 | 0.0274313 | 5(Loss) | true |

----
### Canada Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Canada%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Canada%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Glaze | 8756.68 | 0.13466 | 142.378ms | 11902 | 40 | 121.871 | 1296.22 | 0.116228 | 1(Win) | true |
| Jsonifier (two-stage) | 7368.75 | 0.0986881 | 168.143ms | 11902 | 160 | 369.745 | 1540.38 | 0.149538 | 2(Loss) | true |
| simdjson (reflection) | 5552.4 | 0.102085 | 221.174ms | 11902 | 40 | 174.204 | 2044.28 | 0.0435987 | 3(Loss) | true |
| simdjson (ondemand) | 5306.13 | 0.0428542 | 230.231ms | 11902 | 160 | 134.46 | 2139.16 | 0.00730482 | 4(Loss) | true |
| Jsonifier | 1319.01 | 0.0240355 | 874.068ms | 11902 | 40 | 171.126 | 8605.45 | 0.0455345 | 5(Loss) | true |

----
### CitmCatalog Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1180.72 | 0.127476 | 278.955ms | 3223 | 80 | 880.994 | 2603.24 | 0.214134 | 1(Win) | true |
| Jsonifier (two-stage) | 953.203 | 0.093379 | 348.243ms | 3223 | 160 | 1450.67 | 3224.59 | 0.193641 | 2(Loss) | true |
| Glaze | 884.239 | 0.100752 | 371.632ms | 3223 | 160 | 1962.51 | 3476.09 | 0.194201 | 3(Loss) | true |
| simdjson (ondemand) | 746.876 | 0.290068 | 454.533ms | 3223 | 30 | 4275.08 | 4115.4 | 0.627007 | 4(Loss) | true |
| simdjson (reflection) | 737.287 | 0.189092 | 457.844ms | 3223 | 80 | 4971.49 | 4168.93 | 0.0383939 | 5(Loss) | true |

----
### CitmCatalog Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1438.89 | 0.119768 | 251.667ms | 3223 | 40 | 261.823 | 2136.15 | 0.0351222 | 1(Win) | true |
| Jsonifier (two-stage) | 1104.63 | 0.109044 | 320.415ms | 3223 | 40 | 368.254 | 2782.55 | 0.0173671 | 2(Loss) | true |
| Glaze | 1019.25 | 0.227746 | 348.799ms | 3223 | 40 | 1886.8 | 3015.65 | 0.230997 | 3(Loss) | true |
| simdjson (ondemand) | 850.667 | 0.194085 | 411.403ms | 3223 | 40 | 1967.18 | 3613.28 | 0.0385006 | 4(Loss) | true |
| simdjson (reflection) | 818.873 | 0.18167 | 418.702ms | 3223 | 80 | 3720.02 | 3753.56 | 0.02497 | 5(Loss) | true |

----
### CitmCatalog Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Android-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (reflection) | 7488.14 | 0.300598 | 48.8141ms | 3223 | 80 | 121.797 | 410.475 | 0.238095 | 1(Win) | true |
| Jsonifier | 7107.01 | 0.373821 | 54.0854ms | 3223 | 320 | 836.42 | 432.488 | 0.0375592 | 2(Loss) | true |
| Glaze | 2018.03 | 0.164088 | 165.893ms | 3223 | 80 | 499.696 | 1523.11 | 0.321493 | 3(Loss) | true |

----
### CitmCatalog Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (reflection) | 8034.22 | 0.903483 | 45.0821ms | 3223 | 320 | 3823.17 | 382.575 | 0.841831 | 1(Win) | true |
| Jsonifier | 7881.74 | 0.0896693 | 46.9046ms | 3223 | 640 | 78.2608 | 389.977 | 0.0661535 | 2(Loss) | true |
| Glaze | 2362.2 | 0.151094 | 144.489ms | 3223 | 30 | 115.959 | 1301.2 | 0.268261 | 3(Loss) | true |

----
### CitmCatalog Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1782.83 | 0.122634 | 327.718ms | 5839 | 80 | 1173.74 | 3123.41 | 0.0707858 | 1(Win) | true |
| Jsonifier (two-stage) | 1598.47 | 0.121091 | 371.315ms | 5839 | 80 | 1423.57 | 3483.65 | 0.00215287 | 2(Loss) | true |
| Glaze | 1311.85 | 0.0732408 | 473.959ms | 5839 | 160 | 1546.44 | 4244.77 | 0.246313 | 3(Loss) | true |
| simdjson (reflection) | 1284.26 | 0.301168 | 478.818ms | 5839 | 30 | 5115.76 | 4335.97 | 0.16093 | 4(Loss) | true |
| simdjson (ondemand) | 1269.54 | 0.286852 | 486.521ms | 5839 | 160 | 25329.2 | 4386.25 | 0.167278 | 5(Loss) | true |

----
### CitmCatalog Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2104.14 | 0.109949 | 307.089ms | 5839 | 40 | 338.664 | 2646.45 | 0.140243 | 1(Win) | true |
| Jsonifier (two-stage) | 1831.47 | 0.113781 | 340.162ms | 5839 | 40 | 478.715 | 3040.45 | 0.134481 | 2(Loss) | true |
| Glaze | 1496.36 | 0.151908 | 430.82ms | 5839 | 40 | 1278.29 | 3721.38 | 0.116086 | 3(Loss) | true |
| simdjson (ondemand) | 1452.65 | 0.224099 | 440.946ms | 5839 | 30 | 2213.89 | 3833.33 | 0.497512 | 4(Loss) | true |
| simdjson (reflection) | 1403.38 | 0.119145 | 454.012ms | 5839 | 160 | 3576 | 3967.92 | 0.0791665 | 5(Loss) | true |

----
### CitmCatalog Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Android-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 10465.9 | 0.0767852 | 72.5323ms | 6938 | 640 | 150.817 | 632.205 | 0.0328819 | 1(Win) | true |
| Glaze | 2638.21 | 0.195994 | 266.653ms | 6960 | 80 | 1945.25 | 2515.94 | 0.247306 | 2(Loss) | true |
| simdjson (reflection) | 345.015 | 0.248382 | 1961.19ms | 6938 | 320 | 726077 | 19177.7 | 0.0456467 | 3(Loss) | true |

----
### CitmCatalog Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 11143.7 | 0.320792 | 68.2125ms | 6938 | 40 | 145.115 | 593.75 | 0.00842176 | 1(Win) | true |
| Glaze | 2989.6 | 0.200699 | 237.518ms | 6960 | 640 | 12707.6 | 2220.22 | 0.0187165 | 2(Loss) | true |
| simdjson (reflection) | 347.101 | 0.35627 | 1979.32ms | 6938 | 160 | 737962 | 19062.4 | 0.171281 | 3(Loss) | true |

----
### CitmCatalog Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/CitmCatalog%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/CitmCatalog%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3195.66 | 0.180704 | 107.099ms | 3223 | 30 | 90.6264 | 961.833 | 0.00693169 | 1(Win) | true |
| simdjson (reflection) | 2806.77 | 0.146507 | 120.913ms | 3223 | 40 | 102.964 | 1095.1 | 0.286944 | 2(Loss) | true |
| Glaze | 2721.89 | 0.124863 | 123.963ms | 3223 | 80 | 159.051 | 1129.25 | 0.0886328 | 3(Loss) | true |
| simdjson (ondemand) | 2660.99 | 0.285225 | 122.312ms | 3223 | 2560 | 27787.6 | 1155.1 | 0.00155558 | 4(Loss) | true |
| Jsonifier | 1557.82 | 0.104235 | 213.906ms | 3223 | 30 | 126.892 | 1973.07 | 0.0911454 | 5(Loss) | true |

----
### CitmCatalog Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/CitmCatalog%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/CitmCatalog%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3236.96 | 0.154926 | 106.765ms | 3223 | 80 | 173.135 | 949.562 | 0.235081 | 1(Win) | true |
| simdjson (ondemand) | 2859.58 | 0.1943 | 119.22ms | 3223 | 40 | 174.471 | 1074.88 | 0.265073 | 2(Loss) | true |
| Glaze STATISTICAL TIE | 2842.46 | 0.191866 | 120.57ms | 3223 | 40 | 172.182 | 1081.35 | 0.109311 | 3(Tie) | true |
| simdjson (reflection) STATISTICAL TIE | 2842.29 | 0.135667 | 119.655ms | 3223 | 80 | 172.195 | 1081.41 | 0.304928 | 3(Tie) | true |
| Jsonifier | 1554.75 | 0.040856 | 213.051ms | 3223 | 320 | 208.767 | 1976.97 | 0.0857584 | 5(Loss) | true |

----
### CitmCatalog Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/CitmCatalog%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/CitmCatalog%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 4767.12 | 0.0762223 | 128.916ms | 5839 | 160 | 126.838 | 1168.11 | 0.0101671 | 1(Win) | true |
| simdjson (reflection) | 4207.73 | 0.0967014 | 145.551ms | 5839 | 160 | 262.04 | 1323.4 | 0.058527 | 2(Loss) | true |
| simdjson (ondemand) | 4173.46 | 0.153804 | 146.624ms | 5839 | 30 | 126.34 | 1334.27 | 0.316274 | 3(Loss) | true |
| Glaze | 3845.92 | 0.103988 | 157.284ms | 5839 | 80 | 181.357 | 1447.9 | 0.0414565 | 4(Loss) | true |
| Jsonifier | 1690.81 | 0.0725232 | 354.295ms | 5839 | 30 | 171.145 | 3293.4 | 0.0273199 | 5(Loss) | true |

----
### CitmCatalog Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/CitmCatalog%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/CitmCatalog%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 4804.99 | 0.208893 | 127.587ms | 5839 | 30 | 175.817 | 1158.9 | 0.227744 | 1(Win) | true |
| simdjson (ondemand) | 4255.84 | 0.0702883 | 142.597ms | 5839 | 160 | 135.329 | 1308.44 | 0.16024 | 2(Loss) | true |
| simdjson (reflection) | 4238.47 | 0.110885 | 144.331ms | 5839 | 80 | 169.782 | 1313.8 | 0.0988518 | 3(Loss) | true |
| Glaze | 3947.52 | 0.155776 | 154.148ms | 5839 | 30 | 144.861 | 1410.63 | 0.242799 | 4(Loss) | true |
| Jsonifier | 1702.02 | 0.0705895 | 351.77ms | 5839 | 30 | 160.01 | 3271.7 | 0.00101885 | 5(Loss) | true |

----
### Discord Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Discord%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Discord%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1736.79 | 0.512706 | 278.606ms | 4857 | 640 | 119663 | 2666.99 | 0.469244 | 1(Win) | true |
| Jsonifier (two-stage) | 1422.15 | 0.418452 | 348.621ms | 4857 | 30 | 5572.59 | 3257.03 | 0.103259 | 2(Loss) | true |
| Glaze | 1389.6 | 0.15619 | 347.718ms | 4857 | 40 | 1084.22 | 3333.32 | 0.000750008 | 3(Loss) | true |
| simdjson (ondemand) | 952.831 | 0.0844314 | 501.096ms | 4857 | 160 | 2695.46 | 4861.3 | 0.0539688 | 4(Loss) | true |
| simdjson (reflection) | 900.133 | 0.246826 | 503.307ms | 4857 | 4890 | 788887 | 5145.9 | 0.307532 | 5(Loss) | true |

----
### Discord Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Discord%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Discord%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2289.16 | 0.106714 | 247.655ms | 4857 | 80 | 373.01 | 2023.45 | 0.0989389 | 1(Win) | true |
| Glaze | 1926.32 | 0.155069 | 282.655ms | 4857 | 80 | 1112.3 | 2404.59 | 0.177988 | 2(Loss) | true |
| Jsonifier (two-stage) | 1763.95 | 0.218352 | 308.718ms | 4857 | 80 | 2630.07 | 2625.93 | 0.116015 | 3(Loss) | true |
| simdjson (ondemand) | 1135.84 | 0.21406 | 487.42ms | 4857 | 30 | 2286.1 | 4078.03 | 0.106963 | 4(Loss) | true |
| simdjson (reflection) | 1076.75 | 0.367138 | 500.026ms | 4857 | 320 | 79821.1 | 4301.85 | 0.325992 | 5(Loss) | true |

----
### Discord Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Discord%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Android-GCC/Discord%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 6521.35 | 0.129868 | 82.0455ms | 4857 | 160 | 136.141 | 710.281 | 0.00967833 | 1(Win) | true |
| simdjson (reflection) | 6363.72 | 0.218902 | 81.729ms | 4857 | 40 | 101.548 | 727.875 | 0.177143 | 2(Loss) | true |
| Glaze | 2529.35 | 0.148251 | 198.529ms | 4857 | 40 | 294.831 | 1831.3 | 0.0218376 | 3(Loss) | true |

----
### Discord Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Discord%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Discord%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 10113.1 | 0.222863 | 53.2201ms | 4857 | 160 | 166.71 | 458.019 | 0.428943 | 1(Win) | true |
| simdjson (reflection) | 9648.65 | 0.500163 | 56.8054ms | 4857 | 30 | 172.961 | 480.067 | 0 | 2(Loss) | true |
| Glaze | 2935.13 | 0.128511 | 175.113ms | 4857 | 40 | 164.522 | 1578.12 | 0.381378 | 3(Loss) | true |

----
### Discord Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Discord%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Discord%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2042.15 | 0.106022 | 335.507ms | 6701 | 30 | 330.23 | 3129.33 | 0.0553592 | 1(Win) | true |
| Jsonifier (two-stage) | 1777.45 | 0.0583343 | 383.734ms | 6701 | 80 | 351.901 | 3595.35 | 0.0653195 | 2(Loss) | true |
| Glaze | 1644.77 | 0.110673 | 406.89ms | 6701 | 40 | 739.631 | 3885.4 | 0.112513 | 3(Loss) | true |
| simdjson (ondemand) | 1285.11 | 0.0885905 | 525.753ms | 6701 | 160 | 3105.22 | 4972.77 | 0.178034 | 4(Loss) | true |
| simdjson (reflection) | 1268.7 | 0.359687 | 520.162ms | 6701 | 640 | 210085 | 5037.12 | 0.102229 | 5(Loss) | true |

----
### Discord Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Discord%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Discord%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2506.62 | 0.0801143 | 302.245ms | 6701 | 40 | 166.871 | 2549.47 | 0.0696707 | 1(Win) | true |
| Jsonifier (two-stage) | 2166.39 | 0.0707992 | 347.521ms | 6701 | 40 | 174.471 | 2949.88 | 0.492219 | 2(Loss) | true |
| Glaze | 2143.66 | 0.12545 | 352.007ms | 6701 | 40 | 559.464 | 2981.15 | 0.165768 | 3(Loss) | true |
| simdjson (ondemand) | 1495.19 | 0.169349 | 509.74ms | 6701 | 40 | 2095.63 | 4274.1 | 0.328809 | 4(Loss) | true |
| simdjson (reflection) | 1299.68 | 0.709401 | 526.755ms | 6701 | 1280 | 1.55739e+06 | 4917.03 | 0.354533 | 5(Loss) | true |

----
### Discord Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Discord%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Android-GCC/Discord%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 10962.4 | 0.108981 | 73.498ms | 7376 | 320 | 156.49 | 641.675 | 0.0885567 | 1(Win) | true |
| Glaze | 2435.18 | 0.29745 | 301.301ms | 7376 | 640 | 47248.7 | 2888.62 | 0.345809 | 2(Loss) | true |
| simdjson (reflection) | 390.533 | 0.0615009 | 1856ms | 7376 | 160 | 19634.1 | 18012.1 | 0.020052 | 3(Loss) | true |

----
### Discord Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Discord%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Discord%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 11256.3 | 0.0341507 | 71.4048ms | 7376 | 1280 | 58.2983 | 624.919 | 0.150496 | 1(Win) | true |
| Glaze | 2732.26 | 0.221145 | 273.859ms | 7376 | 80 | 2593.24 | 2574.54 | 0.0625934 | 2(Loss) | true |
| simdjson (reflection) | 392.429 | 0.082173 | 1870.41ms | 7376 | 80 | 17356.8 | 17925 | 0.160133 | 3(Loss) | true |

----
### Discord Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Discord%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Discord%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2978.13 | 0.168368 | 169.155ms | 4857 | 80 | 548.606 | 1555.34 | 0.0410047 | 1(Win) | true |
| simdjson (reflection) | 2663.21 | 0.151204 | 187.165ms | 4857 | 640 | 4426.24 | 1739.26 | 0.220226 | 2(Loss) | true |
| simdjson (ondemand) | 2345 | 0.0964494 | 210.078ms | 4857 | 160 | 580.726 | 1975.27 | 0.16521 | 3(Loss) | true |
| Glaze | 1864.7 | 0.133674 | 263.47ms | 4857 | 80 | 882.062 | 2484.04 | 0.0649566 | 4(Loss) | true |
| Jsonifier | 1850.51 | 0.0473662 | 267.706ms | 4857 | 160 | 224.911 | 2503.09 | 0.0189802 | 5(Loss) | true |

----
### Discord Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Discord%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Discord%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3143.96 | 0.156774 | 167.613ms | 4857 | 80 | 426.795 | 1473.3 | 0.618064 | 1(Win) | true |
| simdjson (reflection) | 2805.49 | 0.167913 | 186.014ms | 4857 | 40 | 307.433 | 1651.05 | 0.156222 | 2(Loss) | true |
| simdjson (ondemand) | 2739.26 | 0.19332 | 190.803ms | 4857 | 30 | 320.585 | 1690.97 | 0.203453 | 3(Loss) | true |
| Glaze | 1996.29 | 0.0977806 | 254.82ms | 4857 | 30 | 154.424 | 2320.3 | 0.0733201 | 4(Loss) | true |
| Jsonifier | 1904.82 | 0.0473199 | 267.004ms | 4857 | 320 | 423.71 | 2431.73 | 0.0443554 | 5(Loss) | true |

----
### Discord Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Discord%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Discord%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3622.77 | 0.085873 | 191.355ms | 6701 | 80 | 183.57 | 1764 | 0.0198452 | 1(Win) | true |
| simdjson (reflection) | 3401.25 | 0.172571 | 202.047ms | 6701 | 80 | 841.063 | 1878.89 | 0.138852 | 2(Loss) | true |
| simdjson (ondemand) | 3019.19 | 0.117575 | 228.722ms | 6701 | 80 | 495.471 | 2116.65 | 0.00826847 | 3(Loss) | true |
| Glaze | 2192.26 | 0.0487756 | 309.255ms | 6701 | 80 | 161.73 | 2915.06 | 0.0338873 | 4(Loss) | true |
| Jsonifier | 2180.09 | 0.110867 | 312.802ms | 6701 | 30 | 316.851 | 2931.33 | 0.00568537 | 5(Loss) | true |

----
### Discord Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Discord%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Discord%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3787.12 | 0.113257 | 189.797ms | 6701 | 40 | 146.1 | 1687.45 | 0.0978764 | 1(Win) | true |
| simdjson (reflection) | 3561.79 | 0.192837 | 201.902ms | 6701 | 40 | 478.831 | 1794.2 | 0.246483 | 2(Loss) | true |
| simdjson (ondemand) | 3474.69 | 0.139968 | 207.188ms | 6701 | 40 | 265.071 | 1839.17 | 0.295903 | 3(Loss) | true |
| Glaze | 2336.03 | 0.0586296 | 298.038ms | 6701 | 40 | 102.9 | 2735.65 | 0.144182 | 4(Loss) | true |
| Jsonifier | 2231.53 | 0.0920784 | 312.382ms | 6701 | 30 | 208.599 | 2863.77 | 0.117423 | 5(Loss) | true |

----
### Github Events Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1698.78 | 0.132839 | 107.625ms | 1691 | 320 | 508.885 | 949.309 | 0.143648 | 1(Win) | true |
| Glaze | 1498.15 | 0.446404 | 111.443ms | 1691 | 2560 | 59111.2 | 1076.43 | 0.992861 | 2(Loss) | true |
| Jsonifier (two-stage) | 1479.75 | 0.200194 | 121.28ms | 1691 | 40 | 190.404 | 1089.83 | 1.06291 | 3(Loss) | true |
| simdjson (ondemand) | 1203.59 | 0.319174 | 145.105ms | 1691 | 40 | 731.548 | 1339.88 | 0.355146 | 4(Loss) | true |
| simdjson (reflection) | 1128.35 | 0.348715 | 157.924ms | 1691 | 160 | 3974.29 | 1429.22 | 0.443634 | 5(Loss) | true |

----
### Github Events Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2057.86 | 0.066907 | 97.4196ms | 1691 | 640 | 175.946 | 783.661 | 0.149116 | 1(Win) | true |
| Glaze | 1971.65 | 0.163908 | 99.9322ms | 1691 | 1280 | 2300.59 | 817.927 | 0.200987 | 2(Loss) | true |
| Jsonifier (two-stage) | 1791.05 | 0.266814 | 111.294ms | 1691 | 30 | 173.145 | 900.4 | 1.03319 | 3(Loss) | true |
| simdjson (ondemand) | 1410.66 | 0.293667 | 136.095ms | 1691 | 40 | 450.831 | 1143.2 | 0.232721 | 4(Loss) | true |
| simdjson (reflection) | 1230.92 | 0.261854 | 151.41ms | 1691 | 1280 | 15064.6 | 1310.13 | 0.0618762 | 5(Loss) | true |

----
### Github Events Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Android-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 8708.28 | 0.29032 | 28.7558ms | 1996 | 640 | 257.745 | 218.589 | 0.147747 | 1(Win) | true |
| simdjson (reflection) | 8131.5 | 0.131525 | 30.7049ms | 1996 | 640 | 60.6704 | 234.094 | 0.0146821 | 2(Loss) | true |
| Glaze | 3021.14 | 0.559035 | 70.8238ms | 1996 | 1280 | 15880.6 | 630.071 | 0.133969 | 3(Loss) | true |

----
### Github Events Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 9815.73 | 0.218671 | 26.4198ms | 1996 | 2560 | 460.359 | 193.927 | 0.312585 | 1(Win) | true |
| simdjson (reflection) | 9264.56 | 0.163573 | 27.5428ms | 1996 | 4890 | 552.337 | 205.464 | 0.225757 | 2(Loss) | true |
| Glaze | 3587.26 | 0.265525 | 63.022ms | 1996 | 80 | 158.816 | 530.638 | 0.0164923 | 3(Loss) | true |

----
### Github Events Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1916.13 | 0.0931791 | 119.992ms | 2158 | 160 | 160.255 | 1074.06 | 0.164951 | 1(Win) | true |
| Glaze | 1763.67 | 0.247722 | 125.792ms | 2158 | 1280 | 10695.7 | 1166.9 | 0.0586163 | 2(Loss) | true |
| Jsonifier (two-stage) | 1689.06 | 0.129938 | 136.338ms | 2158 | 80 | 200.529 | 1218.45 | 0.0841941 | 3(Loss) | true |
| simdjson (ondemand) | 1496.1 | 0.287193 | 150.996ms | 2158 | 40 | 624.297 | 1375.6 | 0.296505 | 4(Loss) | true |
| simdjson (reflection) | 1400.5 | 0.322014 | 162.403ms | 2158 | 320 | 7165.29 | 1469.49 | 0.311211 | 5(Loss) | true |

----
### Github Events Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2227.67 | 0.24633 | 111.545ms | 2158 | 40 | 207.156 | 923.85 | 0.016239 | 1(Win) | true |
| Glaze | 2120.51 | 0.223335 | 116.393ms | 2158 | 30 | 140.947 | 970.533 | 0.0928186 | 2(Loss) | true |
| Jsonifier (two-stage) | 1951.29 | 0.230779 | 125.336ms | 2158 | 30 | 177.734 | 1054.7 | 0.00316036 | 3(Loss) | true |
| simdjson (ondemand) | 1619.91 | 0.406457 | 142.405ms | 2158 | 2560 | 68263.7 | 1270.46 | 0.364257 | 4(Loss) | true |
| simdjson (reflection) | 1494.64 | 0.524689 | 159.363ms | 2158 | 160 | 8351.35 | 1376.94 | 0.0974942 | 5(Loss) | true |

----
### Github Events Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Android-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 9661.5 | 0.280577 | 35.9274ms | 2866 | 1280 | 806.449 | 282.899 | 0.0494568 | 1(Win) | true |
| Glaze | 2767.92 | 0.145979 | 109.96ms | 2866 | 160 | 332.464 | 987.469 | 0.114429 | 2(Loss) | true |
| simdjson (reflection) | 426.301 | 0.18289 | 665.984ms | 2866 | 40 | 5499.95 | 6411.5 | 0.0275622 | 3(Loss) | true |

----
### Github Events Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 10929.1 | 0.189154 | 32.1387ms | 2866 | 4890 | 1094.26 | 250.087 | 0.400832 | 1(Win) | true |
| Glaze | 3152.24 | 0.30174 | 96.5662ms | 2866 | 1280 | 8761.7 | 867.075 | 0.0543919 | 2(Loss) | true |
| simdjson (reflection) | 422.865 | 0.108857 | 693.946ms | 2866 | 40 | 1980.25 | 6463.6 | 0.106123 | 3(Loss) | true |

----
### Github Events Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Github%20Events%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Github%20Events%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3683.46 | 0.262135 | 52.3729ms | 1691 | 80 | 105.369 | 437.812 | 0.0542764 | 1(Win) | true |
| simdjson (reflection) | 3002.54 | 0.144765 | 62.6598ms | 1691 | 320 | 193.457 | 537.1 | 0.302795 | 2(Loss) | true |
| simdjson (ondemand) | 2783.21 | 0.258946 | 68.098ms | 1691 | 80 | 180.096 | 579.425 | 0.00431444 | 3(Loss) | true |
| Glaze | 2667.01 | 0.23884 | 69.4072ms | 1691 | 1280 | 2669.7 | 604.671 | 0.0169284 | 4(Loss) | true |
| Jsonifier | 2569.52 | 0.189832 | 72.9804ms | 1691 | 80 | 113.557 | 627.612 | 0.30776 | 5(Loss) | true |

----
### Github Events Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Github%20Events%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Github%20Events%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3729.44 | 0.213223 | 51.2725ms | 1691 | 2560 | 2176.24 | 432.415 | 0.632836 | 1(Win) | true |
| simdjson (reflection) | 3107.03 | 0.161248 | 61.1969ms | 1691 | 160 | 112.074 | 519.038 | 0.285769 | 2(Loss) | true |
| simdjson (ondemand) | 2947.49 | 0.18853 | 64.9014ms | 1691 | 160 | 170.241 | 547.131 | 0.08332 | 3(Loss) | true |
| Glaze | 2893.19 | 0.365915 | 65.9724ms | 1691 | 40 | 166.4 | 557.4 | 0.311938 | 4(Loss) | true |
| Jsonifier | 2621.15 | 0.327601 | 71.7405ms | 1691 | 40 | 162.5 | 615.25 | 0.111189 | 5(Loss) | true |

----
### Github Events Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Github%20Events%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Github%20Events%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 4078.94 | 0.402942 | 59.8411ms | 2158 | 40 | 165.331 | 504.55 | 0.990973 | 1(Win) | true |
| simdjson (reflection) | 3526.32 | 0.124633 | 67.5481ms | 2158 | 640 | 338.615 | 583.619 | 0.216792 | 2(Loss) | true |
| simdjson (ondemand) | 3246.29 | 0.174964 | 73.602ms | 2158 | 160 | 196.854 | 633.962 | 0.0789313 | 3(Loss) | true |
| Glaze | 3114.48 | 0.261429 | 75.8386ms | 2158 | 160 | 477.485 | 660.794 | 0.0538834 | 4(Loss) | true |
| Jsonifier | 2690.41 | 0.186361 | 87.1154ms | 2158 | 80 | 162.58 | 764.95 | 0.0719519 | 5(Loss) | true |

----
### Github Events Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Github%20Events%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Github%20Events%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 4185.59 | 0.111599 | 58.3568ms | 2158 | 320 | 96.3511 | 491.694 | 0.132022 | 1(Win) | true |
| simdjson (reflection) | 3600.55 | 0.227273 | 67.4044ms | 2158 | 80 | 135.005 | 571.587 | 0.00656024 | 2(Loss) | true |
| simdjson (ondemand) | 3439.79 | 0.245382 | 70.7203ms | 2158 | 40 | 86.2154 | 598.3 | 0.0390146 | 3(Loss) | true |
| Glaze | 3291.14 | 0.188483 | 72.9347ms | 2158 | 80 | 111.134 | 625.325 | 0.155676 | 4(Loss) | true |
| Jsonifier | 2761.95 | 0.219349 | 85.2763ms | 2158 | 80 | 213.715 | 745.138 | 0.125658 | 5(Loss) | true |

----
### Google Maps Response Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1739.41 | 0.121433 | 256.98ms | 4390 | 40 | 341.712 | 2406.93 | 0.170285 | 1(Win) | true |
| Glaze STATISTICAL TIE | 1325.93 | 0.101071 | 335.318ms | 4390 | 80 | 814.759 | 3157.51 | 0.0423414 | 2(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 1319.51 | 0.342634 | 321.161ms | 4390 | 1280 | 151277 | 3172.86 | 0.139313 | 2(Tie) | true |
| simdjson (reflection) | 978.05 | 0.244834 | 455.091ms | 4390 | 160 | 17574 | 4280.59 | 0.113431 | 4(Loss) | true |
| simdjson (ondemand) | 750.166 | 0.144401 | 586.072ms | 4390 | 80 | 5195.68 | 5580.94 | 0.00380775 | 5(Loss) | true |

----
### Google Maps Response Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1959.96 | 0.103077 | 253.141ms | 4390 | 40 | 193.917 | 2136.07 | 0.172527 | 1(Win) | true |
| Glaze | 1508.57 | 0.117667 | 322.572ms | 4390 | 30 | 319.909 | 2775.23 | 0.0925703 | 2(Loss) | true |
| Jsonifier (two-stage) | 1501.84 | 0.161414 | 322.729ms | 4390 | 80 | 1619.77 | 2787.66 | 0.0902106 | 3(Loss) | true |
| simdjson (reflection) | 899.395 | 0.288542 | 463.727ms | 4390 | 4890 | 882176 | 4654.94 | 0.045824 | 4(Loss) | true |
| simdjson (ondemand) | 718 | 0.153426 | 644.172ms | 4390 | 1280 | 102445 | 5830.96 | 0.123014 | 5(Loss) | true |

----
### Google Maps Response Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Android-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 7961.27 | 0.15484 | 60.7109ms | 4390 | 160 | 106.085 | 525.875 | 0.0356676 | 1(Win) | true |
| simdjson (reflection) | 7881.46 | 0.385992 | 61.6306ms | 4390 | 40 | 168.164 | 531.2 | 0.666958 | 2(Loss) | true |
| Glaze | 1809.17 | 0.223537 | 242.569ms | 4390 | 80 | 2140.71 | 2314.11 | 0.152633 | 3(Loss) | true |

----
### Google Maps Response Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 8597.66 | 0.397402 | 57.6688ms | 4390 | 40 | 149.792 | 486.95 | 0.533343 | 1(Win) | true |
| simdjson (reflection) | 8389.41 | 0.270951 | 58.3185ms | 4390 | 80 | 146.264 | 499.038 | 0.0626598 | 2(Loss) | true |
| Glaze | 1940.47 | 0.0651624 | 234.906ms | 4390 | 80 | 158.125 | 2157.54 | 0.0597101 | 3(Loss) | true |

----
### Google Maps Response Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2923.35 | 0.0744594 | 322.834ms | 9378 | 40 | 207.567 | 3059.35 | 0.0354231 | 1(Win) | true |
| Jsonifier (two-stage) | 2375.05 | 0.128023 | 391.464ms | 9378 | 40 | 929.625 | 3765.62 | 0.0002213 | 2(Loss) | true |
| Glaze STATISTICAL TIE | 1897.42 | 0.0916374 | 505.952ms | 9378 | 30 | 559.706 | 4713.53 | 0.166465 | 3(Tie) | true |
| simdjson (reflection) STATISTICAL TIE | 1888.16 | 0.315294 | 489.199ms | 9378 | 80 | 17842.8 | 4736.65 | 0.088749 | 3(Tie) | true |
| simdjson (ondemand) | 1501.59 | 0.154746 | 634.957ms | 9378 | 80 | 6795.87 | 5956.05 | 0.236874 | 5(Loss) | true |

----
### Google Maps Response Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3221.7 | 0.0956425 | 319.136ms | 9378 | 30 | 211.482 | 2776.03 | 0.0624002 | 1(Win) | true |
| Jsonifier (two-stage) | 2564.39 | 0.126499 | 395.132ms | 9378 | 40 | 778.554 | 3487.6 | 0.0315304 | 2(Loss) | true |
| Glaze | 2044.86 | 0.0825082 | 506.393ms | 9378 | 40 | 520.892 | 4373.68 | 0.00933703 | 3(Loss) | true |
| simdjson (reflection) | 1998.82 | 0.226675 | 515.653ms | 9378 | 160 | 16458.9 | 4474.43 | 0.417854 | 4(Loss) | true |
| simdjson (ondemand) | 1452.36 | 0.0958373 | 670.874ms | 9378 | 320 | 11145.3 | 6157.96 | 0.292957 | 5(Loss) | true |

----
### Google Maps Response Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Android-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 12501.2 | 0.0829832 | 96.5835ms | 11521 | 320 | 170.218 | 878.897 | 0.148049 | 1(Win) | true |
| Glaze | 2786.25 | 0.268664 | 413.55ms | 11521 | 40 | 4489.73 | 3943.4 | 0.0829075 | 2(Loss) | true |
| simdjson (reflection) | 351.938 | 0.333754 | 3178.97ms | 11521 | 40 | 434272 | 31219.4 | 0.00213547 | 3(Loss) | true |

----
### Google Maps Response Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 13362.5 | 0.25252 | 90.8596ms | 11521 | 40 | 172.449 | 822.25 | 0.301107 | 1(Win) | true |
| Glaze | 3136.52 | 0.429382 | 375.789ms | 11521 | 320 | 72397.5 | 3503.02 | 0.339248 | 2(Loss) | true |
| simdjson (reflection) | 335.775 | 0.301805 | 3221.07ms | 11521 | 1280 | 1.24838e+07 | 32722.1 | 0.0253046 | 3(Loss) | true |

----
### Google Maps Response Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2148.23 | 0.0690314 | 210.435ms | 4390 | 80 | 144.794 | 1948.88 | 0.0512853 | 1(Win) | true |
| Jsonifier STATISTICAL TIE | 1662.09 | 0.07401 | 267.568ms | 4390 | 40 | 139.015 | 2518.9 | 0.00793934 | 2(Tie) | true |
| simdjson (reflection) STATISTICAL TIE | 1656.54 | 0.362056 | 259.992ms | 4390 | 1280 | 107173 | 2527.33 | 0.910889 | 2(Tie) | true |
| Glaze | 1635.47 | 0.0905154 | 273.046ms | 4390 | 40 | 214.759 | 2559.9 | 0.033867 | 4(Loss) | true |
| simdjson (ondemand) | 1552.81 | 0.100724 | 284.789ms | 4390 | 30 | 221.247 | 2696.17 | 0.0333919 | 5(Loss) | true |

----
### Google Maps Response Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2218.2 | 0.110615 | 208.044ms | 4390 | 40 | 174.349 | 1887.4 | 0.0105977 | 1(Win) | true |
| simdjson (reflection) | 1767.16 | 0.217504 | 255.295ms | 4390 | 40 | 1062.11 | 2369.12 | 0.338467 | 2(Loss) | true |
| Glaze | 1688.28 | 0.0880163 | 267.968ms | 4390 | 40 | 190.558 | 2479.82 | 0.041988 | 3(Loss) | true |
| Jsonifier | 1682.97 | 0.0989231 | 267.189ms | 4390 | 40 | 242.233 | 2487.65 | 0.113098 | 4(Loss) | true |
| simdjson (ondemand) | 1516.16 | 0.223061 | 274.521ms | 4390 | 4890 | 185521 | 2761.33 | 0.42167 | 5(Loss) | true |

----
### Google Maps Response Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3716.8 | 0.155437 | 254.728ms | 9378 | 320 | 4476.5 | 2406.25 | 0.00623338 | 1(Win) | true |
| simdjson (reflection) | 3130.85 | 0.16813 | 302.506ms | 9378 | 160 | 3690.67 | 2856.59 | 0.851877 | 2(Loss) | true |
| simdjson (ondemand) | 2887.21 | 0.0900902 | 330.89ms | 9378 | 40 | 311.515 | 3097.65 | 0.264879 | 3(Loss) | true |
| Jsonifier | 2532.63 | 0.0665893 | 378.524ms | 9378 | 30 | 165.885 | 3531.33 | 0.0765169 | 4(Loss) | true |
| Glaze | 2135.83 | 0.394168 | 419.096ms | 9378 | 2560 | 697415 | 4187.39 | 1.34416 | 5(Loss) | true |

----
### Google Maps Response Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3845.33 | 0.0422549 | 252.181ms | 9378 | 160 | 154.535 | 2325.82 | 0.0548493 | 1(Win) | true |
| simdjson (reflection) | 3071.59 | 0.262834 | 298.214ms | 9378 | 2560 | 149933 | 2911.7 | 0.143405 | 2(Loss) | true |
| simdjson (ondemand) | 3002.76 | 0.154775 | 319.603ms | 9378 | 40 | 850.049 | 2978.45 | 0.85842 | 3(Loss) | true |
| Jsonifier STATISTICAL TIE | 2373.83 | 0.292208 | 377.039ms | 9378 | 2560 | 310275 | 3767.57 | 0.158104 | 4(Tie) | true |
| Glaze STATISTICAL TIE | 2371.21 | 0.0669035 | 410.632ms | 9378 | 30 | 191.03 | 3771.73 | 0.0477462 | 4(Tie) | true |

----
### Instruments Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Instruments%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Instruments%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2605.23 | 0.0667584 | 181.774ms | 4669 | 160 | 208.3 | 1709.14 | 0.0479271 | 1(Win) | true |
| Jsonifier (two-stage) | 1776.92 | 0.069379 | 267.372ms | 4669 | 40 | 120.9 | 2505.85 | 0.0592299 | 2(Loss) | true |
| Glaze | 1704.1 | 0.268438 | 273.108ms | 4669 | 30 | 1475.93 | 2612.93 | 0.358459 | 3(Loss) | true |
| simdjson (ondemand) STATISTICAL TIE | 1130.81 | 0.113257 | 398.417ms | 4669 | 4890 | 97253.4 | 3937.61 | 0.152555 | 4(Tie) | true |
| simdjson (reflection) STATISTICAL TIE | 1129.08 | 0.269868 | 395.986ms | 4669 | 2560 | 289964 | 3943.68 | 0.159909 | 4(Tie) | true |

----
### Instruments Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Instruments%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Instruments%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2782.55 | 0.129806 | 178.346ms | 4669 | 40 | 172.589 | 1600.22 | 0.13297 | 1(Win) | true |
| Glaze | 1919.56 | 0.135902 | 253.857ms | 4669 | 40 | 397.515 | 2319.65 | 0.0280136 | 2(Loss) | true |
| Jsonifier (two-stage) | 1847.54 | 0.0863018 | 261.329ms | 4669 | 40 | 173.046 | 2410.07 | 0.22491 | 3(Loss) | true |
| simdjson (ondemand) | 1244.65 | 0.11861 | 387.025ms | 4669 | 40 | 720.204 | 3577.47 | 0.13469 | 4(Loss) | true |
| simdjson (reflection) | 1207.62 | 0.256937 | 398.714ms | 4669 | 160 | 14360.2 | 3687.18 | 0.274334 | 5(Loss) | true |

----
### Instruments Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Instruments%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Android-GCC/Instruments%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 11373.4 | 0.216928 | 48.9291ms | 4669 | 30 | 21.6379 | 391.5 | 0.43235 | 1(Win) | true |
| simdjson (reflection) | 10936.7 | 0.576058 | 48.3112ms | 4669 | 30 | 165.016 | 407.133 | 0.0163773 | 2(Loss) | true |
| Glaze | 2266.89 | 0.0937352 | 210.745ms | 4669 | 80 | 271.196 | 1964.24 | 0.068139 | 3(Loss) | true |

----
### Instruments Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Instruments%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Instruments%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 12281.7 | 0.181347 | 43.7529ms | 4669 | 320 | 138.324 | 362.547 | 0.159717 | 1(Win) | true |
| simdjson (reflection) | 11615.5 | 1.13852 | 45.2666ms | 4669 | 640 | 12190.8 | 383.342 | 0.0549956 | 2(Loss) | true |
| Glaze | 2586.83 | 0.185592 | 189.814ms | 4669 | 40 | 408.215 | 1721.3 | 1.34686 | 3(Loss) | true |

----
### Instruments Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3372.78 | 0.0942976 | 239.378ms | 7932 | 40 | 178.917 | 2242.82 | 0.10675 | 1(Win) | true |
| Jsonifier (two-stage) | 2705.46 | 0.0938526 | 297.267ms | 7932 | 30 | 206.585 | 2796.03 | 0.0309867 | 2(Loss) | true |
| Glaze | 2067.55 | 0.261832 | 376.773ms | 7932 | 640 | 58732.7 | 3658.7 | 0.368328 | 3(Loss) | true |
| simdjson (ondemand) | 1845.88 | 0.156802 | 446.583ms | 7932 | 30 | 1238.75 | 4098.07 | 0.0195176 | 4(Loss) | true |
| simdjson (reflection) | 1759 | 0.722387 | 440.519ms | 7932 | 640 | 617666 | 4300.48 | 0.0886831 | 5(Loss) | true |

----
### Instruments Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3544.05 | 0.0706205 | 233.082ms | 7932 | 80 | 181.768 | 2134.44 | 0.0462437 | 1(Win) | true |
| Jsonifier (two-stage) | 2766.47 | 0.0645574 | 289.809ms | 7932 | 30 | 93.4816 | 2734.37 | 0.126942 | 2(Loss) | true |
| Glaze | 2270.7 | 0.102269 | 363.088ms | 7932 | 40 | 464.292 | 3331.38 | 0.0162622 | 3(Loss) | true |
| simdjson (ondemand) | 1993.85 | 0.106012 | 414.525ms | 7932 | 80 | 1294.14 | 3793.94 | 0.299907 | 4(Loss) | true |
| simdjson (reflection) | 1943.31 | 0.489592 | 425.131ms | 7932 | 40 | 14528.1 | 3892.6 | 0.504388 | 5(Loss) | true |

----
### Instruments Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Android-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 13777.4 | 0.470772 | 72.7444ms | 9249 | 320 | 2906.85 | 640.216 | 0.474247 | 1(Win) | true |
| Glaze | 2323.75 | 0.226543 | 365.875ms | 9249 | 4890 | 361595 | 3795.82 | 0.558422 | 2(Loss) | true |
| simdjson (reflection) | 352.299 | 0.222562 | 2479.23ms | 9249 | 2560 | 7.94893e+06 | 25037.1 | 0.0134797 | 3(Loss) | true |

----
### Instruments Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 14557.3 | 0.0758273 | 69.7389ms | 9249 | 640 | 135.101 | 605.919 | 0.181355 | 1(Win) | true |
| Glaze | 2930 | 0.119478 | 322.277ms | 9249 | 40 | 517.481 | 3010.43 | 0.115299 | 2(Loss) | true |
| simdjson (reflection) | 362.402 | 0.0716509 | 2520.92ms | 9249 | 40 | 12165 | 24339.1 | 0.00575239 | 3(Loss) | true |

----
### Instruments Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Instruments%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Instruments%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3064.28 | 0.179103 | 159.185ms | 4669 | 30 | 203.197 | 1453.1 | 0 | 1(Win) | true |
| simdjson (ondemand) | 2733.84 | 0.189521 | 177.236ms | 4669 | 160 | 1524.53 | 1628.74 | 0.0299222 | 2(Loss) | true |
| simdjson (reflection) | 2696.87 | 0.141817 | 179.195ms | 4669 | 30 | 164.478 | 1651.07 | 0.0565611 | 3(Loss) | true |
| Glaze | 2487.95 | 0.0560759 | 192.732ms | 4669 | 160 | 161.152 | 1789.71 | 0.000349221 | 4(Loss) | true |
| Jsonifier | 1915.54 | 0.0463726 | 250.179ms | 4669 | 160 | 185.912 | 2324.51 | 0.0263566 | 5(Loss) | true |

----
### Instruments Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Instruments%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Instruments%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3128.7 | 0.0732426 | 156.915ms | 4669 | 160 | 173.847 | 1423.18 | 0.0443352 | 1(Win) | true |
| simdjson (ondemand) | 2881.82 | 0.0560896 | 167.073ms | 4669 | 320 | 240.341 | 1545.1 | 0.0323708 | 2(Loss) | true |
| simdjson (reflection) | 2740 | 0.126195 | 176.081ms | 4669 | 40 | 168.225 | 1625.08 | 0.157181 | 3(Loss) | true |
| Glaze | 2586.73 | 0.0851011 | 186.32ms | 4669 | 30 | 64.3782 | 1721.37 | 0.202914 | 4(Loss) | true |
| Jsonifier | 1943.54 | 0.0860216 | 246.094ms | 4669 | 40 | 155.358 | 2291.03 | 0.0309082 | 5(Loss) | true |

----
### Instruments Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Instruments%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Instruments%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 4448.42 | 0.131548 | 184.82ms | 7932 | 30 | 150.121 | 1700.5 | 0.0509394 | 1(Win) | true |
| simdjson (ondemand) | 4066.89 | 0.0602111 | 202.311ms | 7932 | 160 | 200.685 | 1860.03 | 0.0695069 | 2(Loss) | true |
| simdjson (reflection) | 4021.85 | 0.0737951 | 202.258ms | 7932 | 80 | 154.12 | 1880.86 | 0.104449 | 3(Loss) | true |
| Glaze | 3172.88 | 0.0955433 | 253.569ms | 7932 | 40 | 207.548 | 2384.12 | 0.0534502 | 4(Loss) | true |
| Jsonifier | 2285.43 | 0.087696 | 354.707ms | 7932 | 40 | 337.015 | 3309.9 | 0.0765967 | 5(Loss) | true |

----
### Instruments Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Instruments%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Instruments%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 4528.11 | 0.105064 | 181.175ms | 7932 | 40 | 123.225 | 1670.58 | 0.0294223 | 1(Win) | true |
| simdjson (ondemand) | 4290.64 | 0.143762 | 191.388ms | 7932 | 30 | 192.723 | 1763.03 | 0.0963318 | 2(Loss) | true |
| simdjson (reflection) | 4085.5 | 0.0307398 | 200.329ms | 7932 | 320 | 103.664 | 1851.56 | 0.0885293 | 3(Loss) | true |
| Glaze | 3267.45 | 0.0776108 | 248.613ms | 7932 | 40 | 129.138 | 2315.12 | 0.114957 | 4(Loss) | true |
| Jsonifier | 2313.17 | 0.0691633 | 350.645ms | 7932 | 40 | 204.626 | 3270.2 | 0.0622163 | 5(Loss) | true |

----
### Marine IK Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 766.036 | 0.0762733 | 604.275ms | 4604 | 30 | 573.375 | 5731.73 | 0.0436359 | 1(Win) | true |
| Jsonifier (two-stage) | 633.131 | 0.0470249 | 720.737ms | 4604 | 80 | 850.804 | 6934.93 | 0.177408 | 2(Loss) | true |
| simdjson (reflection) STATISTICAL TIE | 534.276 | 0.129184 | 851.72ms | 4604 | 40 | 4508.38 | 8218.08 | 0.0130826 | 3(Tie) | true |
| Glaze STATISTICAL TIE | 533.239 | 0.197064 | 825.635ms | 4604 | 2560 | 674035 | 8234.06 | 0.151996 | 3(Tie) | true |
| simdjson (ondemand) | 435.863 | 0.071514 | 1037.21ms | 4604 | 80 | 4151.86 | 10073.6 | 0.00756985 | 5(Loss) | true |

----
### Marine IK Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 953.379 | 0.0516001 | 576.43ms | 4604 | 40 | 225.892 | 4605.43 | 0.00705739 | 1(Win) | true |
| Jsonifier (two-stage) | 761.848 | 0.0628664 | 694.507ms | 4604 | 2560 | 33605.5 | 5763.24 | 0.015092 | 2(Loss) | true |
| Glaze | 638.806 | 0.0614938 | 813.078ms | 4604 | 2560 | 45733.6 | 6873.32 | 0.000727456 | 3(Loss) | true |
| simdjson (reflection) | 607.905 | 0.0451691 | 857.053ms | 4604 | 4890 | 52046.6 | 7222.7 | 0.0305666 | 4(Loss) | true |
| simdjson (ondemand) | 483.836 | 0.036886 | 1067.82ms | 4604 | 320 | 3585.47 | 9074.8 | 0.0530252 | 5(Loss) | true |

----
### Marine IK Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Android-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2281.95 | 0.0399822 | 219.087ms | 4918 | 160 | 108.049 | 2055.34 | 0.0310072 | 1(Win) | true |
| simdjson (reflection) | 1468.65 | 0.0263311 | 332.211ms | 4918 | 320 | 226.269 | 3193.52 | 0.0970752 | 2(Loss) | true |
| Glaze | 854.312 | 0.048776 | 527.609ms | 4604 | 160 | 1005.47 | 5139.48 | 0.0340386 | 3(Loss) | true |

----
### Marine IK Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2399.36 | 0.0549695 | 211.933ms | 4918 | 160 | 184.736 | 1954.76 | 0.0671888 | 1(Win) | true |
| simdjson (reflection) | 1466.67 | 0.220736 | 325.284ms | 4918 | 2560 | 127556 | 3197.85 | 0.236925 | 2(Loss) | true |
| Glaze | 922.085 | 0.041514 | 537.408ms | 4604 | 40 | 156.307 | 4761.73 | 0.335061 | 3(Loss) | true |

----
### Marine IK Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2196.6 | 0.0390698 | 805.395ms | 18245 | 40 | 383.115 | 7921.25 | 0.134629 | 1(Win) | true |
| Jsonifier (two-stage) | 2153.01 | 0.0662338 | 825.756ms | 18245 | 30 | 859.559 | 8081.6 | 0.0206272 | 2(Loss) | true |
| simdjson (reflection) | 1817.13 | 0.152917 | 986.487ms | 18245 | 40 | 8576.05 | 9575.42 | 0.189995 | 3(Loss) | true |
| simdjson (ondemand) | 1542.6 | 0.120562 | 1158.99ms | 18245 | 30 | 5547.78 | 11279.5 | 0.0389936 | 4(Loss) | true |
| Glaze | 1526.9 | 0.0512447 | 1163.1ms | 18245 | 80 | 2728.08 | 11395.5 | 0.0781619 | 5(Loss) | true |

----
### Marine IK Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2595.6 | 0.0309744 | 791.99ms | 18245 | 40 | 172.456 | 6703.57 | 0.0971819 | 1(Win) | true |
| Jsonifier (two-stage) | 2530.64 | 0.028265 | 809.833ms | 18245 | 160 | 604.29 | 6875.66 | 0.0235377 | 2(Loss) | true |
| simdjson (reflection) | 2048.51 | 0.0889922 | 994.472ms | 18245 | 1280 | 73134.9 | 8493.87 | 0.0441484 | 3(Loss) | true |
| Glaze | 1699.55 | 0.0371796 | 1149.91ms | 18245 | 4890 | 70849.6 | 10237.9 | 0.0663486 | 4(Loss) | true |
| simdjson (ondemand) | 1662.15 | 0.0529641 | 1199.98ms | 18245 | 4890 | 150322 | 10468.3 | 0.0833822 | 5(Loss) | true |

----
### Marine IK Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Android-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 6857.43 | 0.0572855 | 354.735ms | 24893 | 80 | 314.638 | 3461.91 | 0.197836 | 1(Win) | true |
| Glaze | 2603.73 | 0.0855906 | 925.629ms | 24579 | 40 | 2374.91 | 9002.6 | 0.0292594 | 2(Loss) | true |
| simdjson (reflection) | 306.722 | 0.109064 | 7727.6ms | 24893 | 1280 | 9.12091e+06 | 77398.5 | 0.05421 | 3(Loss) | true |

----
### Marine IK Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 7052.27 | 0.0976352 | 353.408ms | 24893 | 30 | 324.064 | 3366.27 | 0.0761886 | 1(Win) | true |
| Glaze | 2949.47 | 0.0390563 | 850.859ms | 24579 | 80 | 770.744 | 7947.3 | 0.0821708 | 2(Loss) | true |
| simdjson (reflection) | 309.317 | 0.110867 | 7301.44ms | 24893 | 80 | 579216 | 76749.1 | 0.00211725 | 3(Loss) | true |

----
### Marine IK Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Marine%20IK%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Marine%20IK%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Glaze | 5230.78 | 0.241164 | 93.257ms | 4604 | 30 | 122.938 | 839.4 | 0.00397125 | 1(Win) | true |
| Jsonifier (two-stage) | 2753.43 | 0.128218 | 172.564ms | 4604 | 30 | 125.413 | 1594.63 | 0.0564075 | 2(Loss) | true |
| simdjson (reflection) STATISTICAL TIE | 2477.59 | 0.217579 | 189.698ms | 4604 | 40 | 594.712 | 1772.17 | 0.0709546 | 3(Tie) | true |
| simdjson (ondemand) STATISTICAL TIE | 2465.86 | 0.238253 | 191.11ms | 4604 | 160 | 2879.59 | 1780.6 | 0.345595 | 3(Tie) | true |
| Jsonifier | 1300.25 | 0.0674558 | 361.491ms | 4604 | 30 | 155.661 | 3376.83 | 0.054321 | 5(Loss) | true |

----
### Marine IK Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Marine%20IK%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Marine%20IK%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Glaze | 5350.43 | 0.0962198 | 94.2149ms | 4604 | 320 | 199.513 | 820.628 | 0.0575348 | 1(Win) | true |
| Jsonifier (two-stage) | 2796.04 | 0.140328 | 171.495ms | 4604 | 30 | 145.678 | 1570.33 | 0.272445 | 2(Loss) | true |
| simdjson (reflection) | 2532.81 | 0.199076 | 188.179ms | 4604 | 30 | 357.292 | 1733.53 | 0.197663 | 3(Loss) | true |
| simdjson (ondemand) | 2479.46 | 0.347079 | 192.478ms | 4604 | 80 | 3022.06 | 1770.84 | 0.0388385 | 4(Loss) | true |
| Jsonifier | 1306.32 | 0.0360802 | 361.893ms | 4604 | 30 | 44.1195 | 3361.13 | 0.129748 | 5(Loss) | true |

----
### Marine IK Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Marine%20IK%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Marine%20IK%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Glaze | 9041.2 | 0.0566781 | 206.96ms | 18245 | 160 | 190.365 | 1924.5 | 0.029869 | 1(Win) | true |
| Jsonifier (two-stage) | 6317.24 | 0.0868347 | 292.139ms | 18245 | 30 | 171.609 | 2754.33 | 0.0314557 | 2(Loss) | true |
| simdjson (reflection) | 5166.11 | 0.140153 | 363.153ms | 18245 | 30 | 668.478 | 3368.07 | 0.00296897 | 3(Loss) | true |
| simdjson (ondemand) | 5085.8 | 0.198425 | 369.963ms | 18245 | 80 | 3686.82 | 3421.25 | 0.171426 | 4(Loss) | true |
| Jsonifier | 2516.16 | 0.0159105 | 751.411ms | 18245 | 160 | 193.687 | 6915.21 | 0.0588724 | 5(Loss) | true |

----
### Marine IK Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Marine%20IK%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Marine%20IK%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Glaze | 9153.57 | 0.0446908 | 203.633ms | 18245 | 160 | 115.469 | 1900.88 | 0.0763389 | 1(Win) | true |
| Jsonifier (two-stage) | 6380.85 | 0.0539904 | 294.586ms | 18245 | 80 | 173.402 | 2726.88 | 0.0842746 | 2(Loss) | true |
| simdjson (reflection) | 5182.11 | 0.101825 | 363.03ms | 18245 | 80 | 935.138 | 3357.66 | 0.0256941 | 3(Loss) | true |
| simdjson (ondemand) | 5111.21 | 0.247003 | 370.577ms | 18245 | 80 | 5656.31 | 3404.24 | 0.134577 | 4(Loss) | true |
| Jsonifier | 2526.56 | 0.0330948 | 827.131ms | 18245 | 40 | 207.782 | 6886.75 | 0.0433011 | 5(Loss) | true |

----
### Mesh Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Mesh%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Mesh%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1056.45 | 0.0923752 | 122.379ms | 1219 | 160 | 165.324 | 1100.41 | 0.0426161 | 1(Win) | true |
| Jsonifier (two-stage) | 851.327 | 0.135651 | 149.091ms | 1219 | 80 | 274.504 | 1365.55 | 0.018311 | 2(Loss) | true |
| Glaze | 692.915 | 0.158191 | 181.409ms | 1219 | 80 | 563.512 | 1677.74 | 0.00372512 | 3(Loss) | true |
| simdjson (reflection) | 615.103 | 0.177473 | 201.85ms | 1219 | 40 | 450.025 | 1889.97 | 0.473579 | 4(Loss) | true |
| simdjson (ondemand) | 552.253 | 0.169222 | 226.682ms | 1219 | 30 | 380.685 | 2105.07 | 0.00475067 | 5(Loss) | true |

----
### Mesh Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Mesh%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Mesh%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1232.13 | 0.0931672 | 113.343ms | 1219 | 160 | 123.635 | 943.513 | 0.0198686 | 1(Win) | true |
| Glaze | 1000.65 | 0.0774873 | 144.557ms | 1219 | 320 | 259.333 | 1161.78 | 0.0998928 | 2(Loss) | true |
| Jsonifier (two-stage) | 951.586 | 0.0636183 | 142.206ms | 1219 | 160 | 96.6484 | 1221.67 | 0.0266099 | 3(Loss) | true |
| simdjson (ondemand) | 717.721 | 0.100487 | 188.676ms | 1219 | 80 | 211.937 | 1619.75 | 0.0432352 | 4(Loss) | true |
| simdjson (reflection) | 710.044 | 0.0788814 | 194.576ms | 1219 | 160 | 266.874 | 1637.26 | 0.247513 | 5(Loss) | true |

----
### Mesh Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Mesh%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Android-GCC/Mesh%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (reflection) | 1372.23 | 0.0674296 | 96.9845ms | 1251 | 640 | 219.959 | 869.422 | 0.0312806 | 1(Win) | true |
| Jsonifier | 1264.79 | 0.0808516 | 106.639ms | 1251 | 320 | 186.125 | 943.275 | 0.351915 | 2(Loss) | true |
| Glaze | 875.068 | 0.143037 | 142.195ms | 1181 | 80 | 271.144 | 1287.09 | 0.0476107 | 3(Loss) | true |

----
### Mesh Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Mesh%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Mesh%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (reflection) | 1400.44 | 0.11801 | 93.0461ms | 1251 | 1280 | 1293.7 | 851.911 | 0.040884 | 1(Win) | true |
| Jsonifier | 1304.29 | 0.0672705 | 101.513ms | 1251 | 320 | 121.161 | 914.706 | 0.106705 | 2(Loss) | true |
| Glaze | 893.804 | 0.123813 | 138.798ms | 1181 | 1280 | 3115.69 | 1260.11 | 0.276408 | 3(Loss) | true |

----
### Mesh Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Mesh%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Mesh%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1425 | 0.206024 | 158.503ms | 2157 | 30 | 265.357 | 1443.57 | 0.0600005 | 1(Win) | true |
| Jsonifier | 1257.34 | 0.138692 | 178.687ms | 2157 | 40 | 205.946 | 1636.05 | 0.0152784 | 2(Loss) | true |
| simdjson (reflection) | 1065.05 | 0.0776199 | 207.666ms | 2157 | 160 | 359.606 | 1931.44 | 0.00905979 | 3(Loss) | true |
| Glaze | 1058.49 | 0.156702 | 210.141ms | 2157 | 40 | 370.964 | 1943.4 | 0.170094 | 4(Loss) | true |
| simdjson (ondemand) | 955.443 | 0.0812144 | 229.906ms | 2157 | 160 | 489.189 | 2153.01 | 0.313978 | 5(Loss) | true |

----
### Mesh Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Mesh%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Mesh%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1601.4 | 0.152977 | 150.02ms | 2157 | 40 | 154.459 | 1284.55 | 0.324117 | 1(Win) | true |
| Jsonifier | 1484.74 | 0.120166 | 161.919ms | 2157 | 40 | 110.871 | 1385.47 | 0.119551 | 2(Loss) | true |
| Glaze | 1436.86 | 0.152039 | 172.641ms | 2157 | 40 | 189.515 | 1431.65 | 0.105826 | 3(Loss) | true |
| simdjson (ondemand) | 1234.11 | 0.0575244 | 195.889ms | 2157 | 320 | 294.201 | 1666.84 | 0.164879 | 4(Loss) | true |
| simdjson (reflection) | 1217.78 | 0.101123 | 198.239ms | 2157 | 320 | 933.701 | 1689.2 | 0.24647 | 5(Loss) | true |

----
### Mesh Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Mesh%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Android-GCC/Mesh%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2377.12 | 0.100195 | 114.485ms | 2566 | 160 | 170.224 | 1029.45 | 0.110374 | 1(Win) | true |
| Glaze | 1302.25 | 0.134171 | 196.78ms | 2507 | 40 | 242.715 | 1835.95 | 0.000907787 | 2(Loss) | true |
| simdjson (reflection) | 217.246 | 0.181261 | 1147.1ms | 2566 | 320 | 133403 | 11264.3 | 0.0942356 | 3(Loss) | true |

----
### Mesh Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Mesh%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Mesh%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2505.83 | 0.215352 | 109.28ms | 2566 | 40 | 176.917 | 976.575 | 0.178663 | 1(Win) | true |
| Glaze | 1439.93 | 0.0572696 | 180.04ms | 2507 | 320 | 289.35 | 1660.4 | 0.169674 | 2(Loss) | true |
| simdjson (reflection) | 218.38 | 0.180979 | 1181.64ms | 2566 | 40 | 16451.5 | 11205.9 | 0.202237 | 3(Loss) | true |

----
### Mesh Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Mesh%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Mesh%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Glaze | 2083.2 | 0.368805 | 64.5323ms | 1219 | 40 | 169.433 | 558.05 | 0.27252 | 1(Win) | true |
| Jsonifier (two-stage) | 1836.61 | 0.136184 | 73.3307ms | 1219 | 320 | 237.78 | 632.975 | 0.0779439 | 2(Loss) | true |
| simdjson (reflection) | 1597.21 | 0.154753 | 83.6708ms | 1219 | 80 | 101.496 | 727.85 | 0.00343466 | 3(Loss) | true |
| simdjson (ondemand) | 1420.72 | 0.0672519 | 92.7775ms | 1219 | 640 | 193.81 | 818.266 | 0.04886 | 4(Loss) | true |
| Jsonifier | 838.604 | 0.145919 | 147.479ms | 1219 | 30 | 122.754 | 1386.27 | 0.0601497 | 5(Loss) | true |

----
### Mesh Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Mesh%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Mesh%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Glaze | 2489.59 | 0.105439 | 54.8966ms | 1219 | 320 | 77.5717 | 466.956 | 0.0361252 | 1(Win) | true |
| Jsonifier (two-stage) | 1905.68 | 0.322389 | 70.4886ms | 1219 | 320 | 1237.71 | 610.034 | 0.0281826 | 2(Loss) | true |
| simdjson (ondemand) | 1644.28 | 0.197262 | 80.7741ms | 1219 | 80 | 155.607 | 707.013 | 0.0867072 | 3(Loss) | true |
| simdjson (reflection) | 1629.07 | 0.100282 | 81.3271ms | 1219 | 320 | 163.88 | 713.616 | 0.0328325 | 4(Loss) | true |
| Jsonifier | 851.216 | 0.106624 | 148.109ms | 1219 | 320 | 678.562 | 1365.73 | 0.331367 | 5(Loss) | true |

----
### Mesh Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Mesh%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Mesh%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Glaze | 2992.16 | 0.147467 | 78.4204ms | 2157 | 160 | 164.453 | 687.487 | 0.0946366 | 1(Win) | true |
| Jsonifier (two-stage) | 2915.14 | 0.575093 | 79.1532ms | 2157 | 640 | 10539.9 | 705.652 | 0.65181 | 2(Loss) | true |
| simdjson (reflection) | 2665.3 | 0.301113 | 86.694ms | 2157 | 30 | 162.028 | 771.8 | 0.0992363 | 3(Loss) | true |
| simdjson (ondemand) | 2381.05 | 0.129483 | 96.8239ms | 2157 | 80 | 100.11 | 863.938 | 0.00144684 | 4(Loss) | true |
| Jsonifier | 1045.81 | 0.122741 | 207.026ms | 2157 | 30 | 174.861 | 1966.97 | 0.137079 | 5(Loss) | true |

----
### Mesh Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Mesh%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Mesh%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Glaze | 3546.07 | 0.225797 | 66.2446ms | 2157 | 80 | 137.256 | 580.1 | 0.107624 | 1(Win) | true |
| Jsonifier (two-stage) | 3086.34 | 0.163148 | 76.9342ms | 2157 | 320 | 378.376 | 666.509 | 0.412297 | 2(Loss) | true |
| simdjson (ondemand) | 2746.34 | 0.16444 | 84.8266ms | 2157 | 80 | 121.366 | 749.025 | 0.0433709 | 3(Loss) | true |
| simdjson (reflection) | 2710.96 | 0.132648 | 85.2303ms | 2157 | 80 | 81.0481 | 758.8 | 0.0494446 | 4(Loss) | true |
| Jsonifier | 1080.96 | 0.0575334 | 203.222ms | 2157 | 40 | 47.9487 | 1903 | 0.169619 | 5(Loss) | true |

----
### Semantic Scholar Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2075.94 | 0.0661315 | 172.114ms | 3450 | 320 | 351.54 | 1584.91 | 0.0748695 | 1(Win) | true |
| Jsonifier (two-stage) | 1732.21 | 0.207293 | 206.506ms | 3450 | 80 | 1240.22 | 1899.41 | 0.0177655 | 2(Loss) | true |
| Glaze | 1577.54 | 0.102405 | 227.206ms | 3450 | 160 | 729.868 | 2085.64 | 0.0604964 | 3(Loss) | true |
| simdjson (ondemand) | 1217.25 | 0.195635 | 268.593ms | 3450 | 4890 | 136736 | 2702.96 | 0.213031 | 4(Loss) | true |
| simdjson (reflection) | 1117.31 | 0.234981 | 288.822ms | 3450 | 4890 | 234136 | 2944.74 | 0.737184 | 5(Loss) | true |

----
### Semantic Scholar Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2316.81 | 0.211483 | 169.964ms | 3450 | 30 | 270.602 | 1420.13 | 0.0609899 | 1(Win) | true |
| Jsonifier (two-stage) | 1915.04 | 0.176401 | 201.757ms | 3450 | 40 | 367.404 | 1718.08 | 0.137078 | 2(Loss) | true |
| Glaze | 1851.6 | 0.125129 | 208.769ms | 3450 | 320 | 1582.01 | 1776.94 | 0.140845 | 3(Loss) | true |
| simdjson (ondemand) | 1530.24 | 0.257706 | 248.176ms | 3450 | 30 | 921.059 | 2150.1 | 0.999171 | 4(Loss) | true |
| simdjson (reflection) | 1185.18 | 0.258135 | 288.7ms | 3450 | 4890 | 251114 | 2776.09 | 1.0841 | 5(Loss) | true |

----
### Semantic Scholar Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Android-GCC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 10652.1 | 0.162645 | 38.2041ms | 3450 | 640 | 161.521 | 308.875 | 0.0596568 | 1(Win) | true |
| simdjson (reflection) | 10287.8 | 0.280563 | 39.3264ms | 3450 | 320 | 257.632 | 319.812 | 0.00390839 | 2(Loss) | true |
| Glaze | 3292.32 | 0.20018 | 111.068ms | 3450 | 40 | 160.079 | 999.35 | 0.198857 | 3(Loss) | true |

----
### Semantic Scholar Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 11236.5 | 0.150922 | 36.2448ms | 3450 | 640 | 124.986 | 292.811 | 0.0815774 | 1(Win) | true |
| simdjson (reflection) | 10787.6 | 0.114699 | 37.4938ms | 3450 | 1280 | 156.646 | 304.997 | 0.880004 | 2(Loss) | true |
| Glaze | 3897.97 | 0.171214 | 93.2415ms | 3450 | 80 | 167.083 | 844.075 | 0.503066 | 3(Loss) | true |

----
### Semantic Scholar Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2268.55 | 0.122892 | 195.59ms | 4321 | 40 | 199.333 | 1816.5 | 0.0716175 | 1(Win) | true |
| Jsonifier (two-stage) | 1945.52 | 0.0773712 | 229.478ms | 4321 | 320 | 859.425 | 2118.12 | 0.773118 | 2(Loss) | true |
| Glaze | 1692.18 | 0.126975 | 258.712ms | 4321 | 320 | 3059.6 | 2435.22 | 0.129005 | 3(Loss) | true |
| simdjson (ondemand) | 1550.83 | 0.498829 | 280.812ms | 4321 | 30 | 5270.63 | 2657.17 | 0.232617 | 4(Loss) | true |
| simdjson (reflection) | 1479.33 | 0.310928 | 297.251ms | 4321 | 320 | 24005.3 | 2785.6 | 0.32205 | 5(Loss) | true |

----
### Semantic Scholar Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2552.28 | 0.0774199 | 191.55ms | 4321 | 30 | 46.8747 | 1614.57 | 0.00206458 | 1(Win) | true |
| Jsonifier (two-stage) | 2045.15 | 0.357644 | 227.161ms | 4321 | 1280 | 66470.5 | 2014.92 | 0.153661 | 2(Loss) | true |
| Glaze | 1972.42 | 0.138857 | 240.541ms | 4321 | 40 | 336.64 | 2089.22 | 0.0912583 | 3(Loss) | true |
| simdjson (ondemand) | 1820.59 | 0.252802 | 258.039ms | 4321 | 160 | 5238.75 | 2263.46 | 0.106698 | 4(Loss) | true |
| simdjson (reflection) | 1539.25 | 0.414198 | 299.119ms | 4321 | 640 | 78694.5 | 2677.16 | 0.219873 | 5(Loss) | true |

----
### Semantic Scholar Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Android-GCC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 10390.3 | 0.323754 | 50.399ms | 4654 | 320 | 612.04 | 427.169 | 0.247881 | 1(Win) | true |
| Glaze | 3243.32 | 0.245265 | 145.99ms | 4654 | 40 | 450.615 | 1368.47 | 0.285995 | 2(Loss) | true |
| simdjson (reflection) | 422.858 | 0.128824 | 1054.31ms | 4654 | 2560 | 468054 | 10496.2 | 0.139035 | 3(Loss) | true |

----
### Semantic Scholar Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 12066.6 | 0.37863 | 44.1682ms | 4654 | 40 | 77.584 | 367.825 | 0.0566072 | 1(Win) | true |
| Glaze | 3601.56 | 0.219688 | 132.69ms | 4654 | 320 | 2345.5 | 1232.36 | 0.190329 | 2(Loss) | true |
| simdjson (reflection) | 424.285 | 0.485333 | 1064.61ms | 4654 | 30 | 77328.4 | 10460.9 | 0.0912161 | 3(Loss) | true |

----
### Semantic Scholar Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 4229.83 | 0.111843 | 88.4234ms | 3450 | 160 | 121.097 | 777.85 | 0.187665 | 1(Win) | true |
| simdjson (reflection) | 3192.64 | 0.221601 | 115.598ms | 3450 | 40 | 208.613 | 1030.55 | 0.027501 | 2(Loss) | true |
| simdjson (ondemand) | 3174.43 | 0.129318 | 114.467ms | 3450 | 80 | 143.72 | 1036.46 | 0.00120601 | 3(Loss) | true |
| Jsonifier | 2979.76 | 0.130167 | 122.641ms | 3450 | 80 | 165.26 | 1104.17 | 0 | 4(Loss) | true |
| Glaze | 2060.2 | 0.0638366 | 174.856ms | 3450 | 160 | 166.295 | 1597.02 | 0.139519 | 5(Loss) | true |

----
### Semantic Scholar Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 4400.25 | 0.125056 | 87.0879ms | 3450 | 160 | 139.899 | 747.725 | 0.436549 | 1(Win) | true |
| simdjson (ondemand) | 3413.53 | 0.132316 | 108.734ms | 3450 | 80 | 130.12 | 963.862 | 0.0350276 | 2(Loss) | true |
| simdjson (reflection) | 3236.43 | 0.130495 | 115.325ms | 3450 | 160 | 281.586 | 1016.61 | 0.226344 | 3(Loss) | true |
| Jsonifier | 3051.76 | 0.111776 | 120.773ms | 3450 | 320 | 464.712 | 1078.12 | 0 | 4(Loss) | true |
| Glaze | 2129.67 | 0.0939748 | 170.55ms | 3450 | 80 | 168.627 | 1544.92 | 0 | 5(Loss) | true |

----
### Semantic Scholar Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 4476.86 | 0.269919 | 101.794ms | 4321 | 1280 | 7901.33 | 920.473 | 0.0692209 | 1(Win) | true |
| simdjson (ondemand) | 3679.47 | 0.0411526 | 123.51ms | 4321 | 640 | 135.947 | 1119.95 | 0.0136744 | 2(Loss) | true |
| simdjson (reflection) | 3613.27 | 0.0970536 | 124.591ms | 4321 | 160 | 196.024 | 1140.47 | 0.269446 | 3(Loss) | true |
| Jsonifier | 3056.96 | 0.104491 | 148.173ms | 4321 | 80 | 158.721 | 1348.01 | 0.0231769 | 4(Loss) | true |
| Glaze | 2405.76 | 0.114585 | 185.668ms | 4321 | 40 | 154.092 | 1712.9 | 0.291053 | 5(Loss) | true |

----
### Semantic Scholar Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 4694.66 | 0.223704 | 100.516ms | 4321 | 160 | 616.921 | 877.769 | 0.017804 | 1(Win) | true |
| simdjson (ondemand) | 3910.82 | 0.270982 | 118.525ms | 4321 | 80 | 652.238 | 1053.7 | 0.0902398 | 2(Loss) | true |
| simdjson (reflection) | 3708.99 | 0.144142 | 124.661ms | 4321 | 80 | 205.176 | 1111.04 | 0.0957229 | 3(Loss) | true |
| Jsonifier | 3135.54 | 0.206913 | 146.544ms | 4321 | 30 | 221.84 | 1314.23 | 0.0633681 | 4(Loss) | true |
| Glaze | 2455.87 | 0.147628 | 184.274ms | 4321 | 640 | 3927.15 | 1677.95 | 0.194891 | 5(Loss) | true |

----
### Twitter Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Twitter%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Twitter%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2165.71 | 0.201841 | 140.715ms | 2889 | 40 | 263.738 | 1272.17 | 0.164147 | 1(Win) | true |
| Glaze | 1946.15 | 0.193672 | 154.74ms | 2889 | 80 | 601.403 | 1415.7 | 0.0229516 | 2(Loss) | true |
| Jsonifier (two-stage) | 1690.22 | 0.13818 | 176.496ms | 2889 | 160 | 811.744 | 1630.06 | 0.470746 | 3(Loss) | true |
| simdjson (ondemand) | 1384.18 | 0.425096 | 211.017ms | 2889 | 320 | 22910.6 | 1990.47 | 0.390086 | 4(Loss) | true |
| simdjson (reflection) | 1191.4 | 0.264071 | 227.916ms | 2889 | 4890 | 182360 | 2312.54 | 0.482099 | 5(Loss) | true |

----
### Twitter Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Twitter%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Twitter%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2403.99 | 0.155452 | 131.827ms | 2889 | 320 | 1015.71 | 1146.08 | 0.00736152 | 1(Win) | true |
| Glaze | 2098.17 | 0.171898 | 149.359ms | 2889 | 40 | 203.804 | 1313.12 | 0.113726 | 2(Loss) | true |
| Jsonifier (two-stage) | 1792.16 | 0.715051 | 165.959ms | 2889 | 640 | 77338.7 | 1537.35 | 0.195421 | 3(Loss) | true |
| simdjson (ondemand) | 1441.41 | 0.101609 | 211.851ms | 2889 | 80 | 301.768 | 1911.44 | 0.575423 | 4(Loss) | true |
| simdjson (reflection) | 1290.83 | 0.517364 | 221.593ms | 2889 | 1280 | 156084 | 2134.41 | 0.310104 | 5(Loss) | true |

----
### Twitter Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Twitter%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Android-GCC/Twitter%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 10029.5 | 0.207406 | 37.8178ms | 2963 | 320 | 109.27 | 281.744 | 0.342663 | 1(Win) | true |
| simdjson (reflection) | 8496.94 | 0.79412 | 39.9386ms | 2963 | 640 | 4463.65 | 332.559 | 0.181688 | 2(Loss) | true |
| Glaze | 3557.71 | 0.525969 | 89.1624ms | 2963 | 1280 | 22338.4 | 794.257 | 1.07844 | 3(Loss) | true |

----
### Twitter Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Twitter%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Twitter%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 10961 | 0.25675 | 33.1761ms | 2963 | 160 | 70.0981 | 257.8 | 0.125908 | 1(Win) | true |
| simdjson (reflection) | 9741.19 | 0.124436 | 35.8864ms | 2963 | 640 | 83.3893 | 290.081 | 0.0430728 | 2(Loss) | true |
| Glaze | 3949.46 | 0.204335 | 81.8337ms | 2963 | 80 | 170.987 | 715.475 | 0.18833 | 3(Loss) | true |

----
### Twitter Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2342.24 | 0.0990106 | 169.906ms | 3808 | 80 | 188.531 | 1550.47 | 0.0177334 | 1(Win) | true |
| Glaze | 2074.4 | 0.136119 | 189.596ms | 3808 | 40 | 227.148 | 1750.67 | 0.163004 | 2(Loss) | true |
| Jsonifier (two-stage) | 1980.53 | 0.0998744 | 197.629ms | 3808 | 80 | 268.306 | 1833.65 | 0.335153 | 3(Loss) | true |
| simdjson (ondemand) | 1769.2 | 0.150362 | 221.089ms | 3808 | 40 | 381.046 | 2052.68 | 0.307188 | 4(Loss) | true |
| simdjson (reflection) | 1523.47 | 0.387421 | 237.111ms | 3808 | 2560 | 218339 | 2383.76 | 0.107039 | 5(Loss) | true |

----
### Twitter Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2558.81 | 0.147318 | 160.183ms | 3808 | 40 | 174.859 | 1419.25 | 0.0598549 | 1(Win) | true |
| Glaze | 2239.56 | 0.186692 | 181.666ms | 3808 | 30 | 274.944 | 1621.57 | 0.0575907 | 2(Loss) | true |
| Jsonifier (two-stage) | 2185.81 | 0.0897026 | 185.606ms | 3808 | 80 | 177.692 | 1661.44 | 0.0368793 | 3(Loss) | true |
| simdjson (reflection) | 1785.17 | 0.564373 | 230.491ms | 3808 | 160 | 21090.4 | 2034.31 | 0.524723 | 4(Loss) | true |
| simdjson (ondemand) | 1756.65 | 0.257021 | 214.723ms | 3808 | 4890 | 138060 | 2067.34 | 0.388158 | 5(Loss) | true |

----
### Twitter Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Android-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 11426.3 | 0.16756 | 43.5361ms | 4300 | 320 | 115.722 | 358.891 | 0.181654 | 1(Win) | true |
| Glaze | 2861.29 | 0.295144 | 153.894ms | 4300 | 30 | 536.786 | 1433.2 | 0.0604342 | 2(Loss) | true |
| simdjson (reflection) | 433.79 | 0.167323 | 974.929ms | 4300 | 80 | 20016 | 9453.42 | 0.0722482 | 3(Loss) | true |

----
### Twitter Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 11997.7 | 0.400849 | 42.0388ms | 4300 | 40 | 75.0872 | 341.8 | 0.0584795 | 1(Win) | true |
| Glaze | 3660.04 | 0.412248 | 124.969ms | 4300 | 40 | 853.379 | 1120.42 | 0.0185907 | 2(Loss) | true |
| simdjson (reflection) | 430.072 | 0.57641 | 1003.36ms | 4300 | 40 | 120831 | 9535.15 | 0.692215 | 3(Loss) | true |

----
### Twitter Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Twitter%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Twitter%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3792.25 | 0.213801 | 82.2604ms | 2889 | 40 | 96.5122 | 726.525 | 0.243718 | 1(Win) | true |
| simdjson (ondemand) | 3293.01 | 0.0692039 | 93.1076ms | 2889 | 320 | 107.281 | 836.672 | 0.0489529 | 2(Loss) | true |
| simdjson (reflection) | 3202.98 | 0.0945798 | 96.6298ms | 2889 | 160 | 105.902 | 860.188 | 0.0537385 | 3(Loss) | true |
| Jsonifier | 2236.18 | 0.110292 | 134.665ms | 2889 | 80 | 147.726 | 1232.09 | 0.029413 | 4(Loss) | true |
| Glaze | 2125.04 | 0.105399 | 142.161ms | 2889 | 80 | 149.392 | 1296.53 | 0.175162 | 5(Loss) | true |

----
### Twitter Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Twitter%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Twitter%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3885.92 | 0.126294 | 81.6691ms | 2889 | 160 | 128.289 | 709.013 | 0.806198 | 1(Win) | true |
| simdjson (ondemand) | 3358.63 | 0.178755 | 91.9675ms | 2889 | 80 | 172.02 | 820.325 | 0.0792997 | 2(Loss) | true |
| simdjson (reflection) | 3275.47 | 0.226792 | 95.683ms | 2889 | 40 | 145.567 | 841.15 | 0.108859 | 3(Loss) | true |
| Jsonifier | 2246.18 | 0.127 | 134.339ms | 2889 | 40 | 97.0667 | 1226.6 | 0.0624644 | 4(Loss) | true |
| Glaze | 2158.04 | 0.136913 | 139.966ms | 2889 | 40 | 122.215 | 1276.7 | 0.0860855 | 5(Loss) | true |

----
### Twitter Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Twitter%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Twitter%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 4394.04 | 0.186888 | 92.9261ms | 3808 | 160 | 381.723 | 826.481 | 0.00378095 | 1(Win) | true |
| simdjson (ondemand) | 3906.3 | 0.205118 | 103.885ms | 3808 | 40 | 145.456 | 929.675 | 0.000896379 | 2(Loss) | true |
| simdjson (reflection) | 3799.43 | 0.0777277 | 106.576ms | 3808 | 320 | 176.628 | 955.825 | 0.0744874 | 3(Loss) | true |
| Jsonifier | 2615.38 | 0.154932 | 151.258ms | 3808 | 40 | 185.126 | 1388.55 | 0.10694 | 4(Loss) | true |
| Glaze | 2540.17 | 0.183392 | 157.235ms | 3808 | 30 | 206.23 | 1429.67 | 0.0583226 | 5(Loss) | true |

----
### Twitter Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Twitter%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Twitter%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 4482.67 | 0.0677348 | 92.1959ms | 3808 | 320 | 96.3595 | 810.141 | 0.0088727 | 1(Win) | true |
| simdjson (ondemand) | 3982.23 | 0.0781741 | 102.126ms | 3808 | 160 | 81.3182 | 911.95 | 0.0178158 | 2(Loss) | true |
| simdjson (reflection) | 3863.25 | 0.0900129 | 104.839ms | 3808 | 320 | 229.112 | 940.034 | 0.0795151 | 3(Loss) | true |
| Jsonifier | 2638.66 | 0.17277 | 150.087ms | 3808 | 40 | 226.164 | 1376.3 | 0.412446 | 4(Loss) | true |
| Glaze | 2554.39 | 0.0764397 | 156.016ms | 3808 | 160 | 188.963 | 1421.71 | 0.124565 | 5(Loss) | true |

----
### Update Center Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Update%20Center%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Update%20Center%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2120.29 | 0.0734218 | 220.945ms | 4557 | 320 | 724.712 | 2049.67 | 0.0730836 | 1(Win) | true |
| Glaze | 1792.86 | 0.131674 | 254.053ms | 4557 | 160 | 1630 | 2424 | 0.110994 | 2(Loss) | true |
| Jsonifier (two-stage) | 1714.94 | 0.234698 | 270.82ms | 4557 | 80 | 2829.89 | 2534.14 | 0.167921 | 3(Loss) | true |
| simdjson (ondemand) | 1634.6 | 0.146814 | 281.184ms | 4557 | 320 | 4875.48 | 2658.68 | 0.146315 | 4(Loss) | true |
| simdjson (reflection) | 1424.34 | 0.296739 | 317.2ms | 4557 | 320 | 26231.9 | 3051.17 | 0.119872 | 5(Loss) | true |

----
### Update Center Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Update%20Center%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Update%20Center%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2677.25 | 0.247845 | 192.148ms | 4557 | 30 | 485.582 | 1623.27 | 0.0534188 | 1(Win) | true |
| Glaze | 2255.26 | 0.310249 | 228.279ms | 4557 | 30 | 1072.28 | 1927 | 0.00345949 | 2(Loss) | true |
| Jsonifier (two-stage) | 2075.65 | 0.189374 | 243.488ms | 4557 | 80 | 1257.71 | 2093.75 | 0.090664 | 3(Loss) | true |
| simdjson (ondemand) | 1734.52 | 0.118074 | 288.546ms | 4557 | 160 | 1400.33 | 2505.54 | 0.0907165 | 4(Loss) | true |
| simdjson (reflection) | 1571.14 | 0.195443 | 308.682ms | 4557 | 4890 | 142915 | 2766.08 | 0.0481344 | 5(Loss) | true |

----
### Update Center Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Update%20Center%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Android-GCC/Update%20Center%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 12207.6 | 0.165412 | 44.1627ms | 4743 | 320 | 120.206 | 370.528 | 0.0666723 | 1(Win) | true |
| simdjson (reflection) | 11940.4 | 0.19414 | 44.9833ms | 4743 | 320 | 173.081 | 378.822 | 0.0206189 | 2(Loss) | true |
| Glaze | 3988.96 | 0.147886 | 121.517ms | 4743 | 160 | 449.947 | 1133.95 | 0.0794316 | 3(Loss) | true |

----
### Update Center Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Update%20Center%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Update%20Center%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 13965.8 | 0.134861 | 39.1799ms | 4743 | 2560 | 488.41 | 323.882 | 0.0989207 | 1(Win) | true |
| simdjson (reflection) | 13401.3 | 0.223334 | 40.4595ms | 4743 | 640 | 363.664 | 337.525 | 0.0871064 | 2(Loss) | true |
| Glaze | 5602.8 | 0.229702 | 89.8822ms | 4743 | 40 | 137.558 | 807.325 | 0.207046 | 3(Loss) | true |

----
### Update Center Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Update%20Center%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Update%20Center%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2250.65 | 0.239473 | 238.258ms | 5312 | 30 | 871.637 | 2250.87 | 0.346807 | 1(Win) | true |
| Glaze | 1973.55 | 0.241702 | 269.265ms | 5312 | 30 | 1154.78 | 2566.9 | 0.268086 | 2(Loss) | true |
| simdjson (ondemand) STATISTICAL TIE | 1851.36 | 0.391939 | 288.861ms | 5312 | 80 | 9201.56 | 2736.32 | 0.0521043 | 3(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 1843.53 | 0.174483 | 290.685ms | 5312 | 80 | 1839.14 | 2747.95 | 0.241414 | 3(Tie) | true |
| simdjson (reflection) | 1612.92 | 0.228956 | 324.969ms | 5312 | 640 | 33095.7 | 3140.83 | 0.110463 | 5(Loss) | true |

----
### Update Center Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Update%20Center%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Update%20Center%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2796.57 | 0.0934216 | 216.246ms | 5312 | 320 | 916.451 | 1811.47 | 0.128528 | 1(Win) | true |
| Glaze | 2397.58 | 0.164182 | 246.413ms | 5312 | 30 | 361.03 | 2112.93 | 0.0788171 | 2(Loss) | true |
| Jsonifier (two-stage) | 2194.82 | 0.154784 | 264.952ms | 5312 | 320 | 4084.34 | 2308.12 | 0.0212519 | 3(Loss) | true |
| simdjson (ondemand) | 1963.37 | 0.435319 | 290.971ms | 5312 | 160 | 20185.9 | 2580.22 | 0.171928 | 4(Loss) | true |
| simdjson (reflection) | 1846.51 | 0.67618 | 320.145ms | 5312 | 160 | 55062.6 | 2743.51 | 0.240004 | 5(Loss) | true |

----
### Update Center Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Update%20Center%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Android-GCC/Update%20Center%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 13594.1 | 0.410484 | 48.4027ms | 5865 | 40 | 114.1 | 411.45 | 0.0121507 | 1(Win) | true |
| Glaze | 3370.46 | 0.122823 | 175.727ms | 5865 | 320 | 1329.43 | 1659.51 | 0.0869231 | 2(Loss) | true |
| simdjson (reflection) | 535.264 | 0.0932637 | 1063.46ms | 5865 | 30 | 2849.35 | 10449.6 | 0.207455 | 3(Loss) | true |

----
### Update Center Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Update%20Center%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Update%20Center%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 14343.6 | 0.294108 | 46.2552ms | 5865 | 40 | 52.6128 | 389.95 | 1.04466 | 1(Win) | true |
| Glaze | 4614.66 | 0.290039 | 130.232ms | 5865 | 1280 | 15819 | 1212.07 | 0.0191397 | 2(Loss) | true |
| simdjson (reflection) | 542.745 | 0.0960537 | 1090.55ms | 5865 | 30 | 2939.63 | 10305.6 | 0.544618 | 3(Loss) | true |

----
### Update Center Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Update%20Center%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Update%20Center%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 4761.2 | 0.129281 | 102.74ms | 4557 | 320 | 445.6 | 912.772 | 0.705394 | 1(Win) | true |
| simdjson (ondemand) | 3816.66 | 0.0751644 | 126.04ms | 4557 | 640 | 468.809 | 1138.66 | 0.0349794 | 2(Loss) | true |
| simdjson (reflection) | 3704.73 | 0.281723 | 128.905ms | 4557 | 30 | 327.651 | 1173.07 | 0.0369539 | 3(Loss) | true |
| Jsonifier | 3554.49 | 0.228736 | 134.696ms | 4557 | 40 | 312.849 | 1222.65 | 0.602948 | 4(Loss) | true |
| Glaze | 3055.73 | 0.123847 | 154.761ms | 4557 | 80 | 248.195 | 1422.21 | 0.021968 | 5(Loss) | true |

----
### Update Center Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Update%20Center%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Update%20Center%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 5021.02 | 0.134387 | 97.3735ms | 4557 | 320 | 432.951 | 865.541 | 0.038617 | 1(Win) | true |
| simdjson (ondemand) | 3976.37 | 0.110788 | 121.575ms | 4557 | 160 | 234.58 | 1092.93 | 0.370213 | 2(Loss) | true |
| simdjson (reflection) | 3843.52 | 0.262222 | 124.87ms | 4557 | 640 | 5626.23 | 1130.71 | 0.165 | 3(Loss) | true |
| Jsonifier | 3720.08 | 0.14446 | 130.717ms | 4557 | 40 | 113.922 | 1168.22 | 0.236672 | 4(Loss) | true |
| Glaze | 3172.71 | 0.177183 | 150.209ms | 4557 | 40 | 235.615 | 1369.78 | 0.124872 | 5(Loss) | true |

----
### Update Center Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Update%20Center%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Update%20Center%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 4802.47 | 0.131816 | 117.817ms | 5312 | 640 | 1237.38 | 1054.86 | 0.262379 | 1(Win) | true |
| simdjson (reflection) | 4038.79 | 0.128194 | 138.303ms | 5312 | 320 | 827.37 | 1254.32 | 0.0585822 | 2(Loss) | true |
| simdjson (ondemand) | 3729.92 | 0.341812 | 134.857ms | 5312 | 4890 | 105390 | 1358.18 | 0.0806919 | 3(Loss) | true |
| Jsonifier | 3636.58 | 0.0924322 | 151.988ms | 5312 | 160 | 265.275 | 1393.04 | 0.314415 | 4(Loss) | true |
| Glaze | 3063.45 | 0.197038 | 178.978ms | 5312 | 30 | 318.506 | 1653.67 | 0.207189 | 5(Loss) | true |

----
### Update Center Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Update%20Center%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Update%20Center%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 5044.17 | 0.118828 | 113.135ms | 5312 | 320 | 455.745 | 1004.31 | 0.00809077 | 1(Win) | true |
| simdjson (ondemand) | 4325.36 | 0.167162 | 129.897ms | 5312 | 640 | 2453.17 | 1171.21 | 0.132383 | 2(Loss) | true |
| simdjson (reflection) | 4201.64 | 0.211554 | 133.279ms | 5312 | 30 | 195.183 | 1205.7 | 0.291133 | 3(Loss) | true |
| Jsonifier | 3782.79 | 0.107575 | 147.651ms | 5312 | 80 | 166.035 | 1339.2 | 0.00186675 | 4(Loss) | true |
| Glaze | 3181.16 | 0.0665904 | 174.066ms | 5312 | 160 | 179.924 | 1592.47 | 0.0988049 | 5(Loss) | true |

----
### Minify Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Minify%20Test.json):

<p align="left"><a href="./graphs/Android-GCC/Minify%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Android-GCC/Minify%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 7111.97 | 0.0217808 | 6332.82ms | 466906 | 30 | 5578.87 | 62609.4 | 0.0871314 | 1(Win) | true |
| simdjson (ondemand) | 6667.25 | 0.0605116 | 6682.24ms | 466906 | 2560 | 4.18103e+06 | 66785.6 | 0.0161557 | 2(Loss) | true |
| Glaze | 1643.75 | 0.0373283 | 6908.79ms | 466906 | 1280 | 1.30879e+07 | 270890 | 0.102763 | 3(Loss) | true |

----
### Minify Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Minify%20Test.json):

<p align="left"><a href="./graphs/Android-GCC/Minify%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Minify%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 6821.73 | 0.128655 | 6461.34ms | 466906 | 2560 | 1.80536e+07 | 65273.3 | 0.310791 | 1(Win) | true |
| simdjson (ondemand) | 6565.74 | 0.0762716 | 6776.82ms | 466906 | 4890 | 1.30836e+07 | 67818.2 | 0.0661373 | 2(Loss) | true |
| Glaze | 1630.55 | 0.0513087 | 6957.01ms | 466906 | 1280 | 2.51296e+07 | 273084 | 0.0744734 | 3(Loss) | true |

----
### Prettify Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Prettify%20Test.json):

<p align="left"><a href="./graphs/Android-GCC/Prettify%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Android-GCC/Prettify%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2883.75 | 0.141463 | 5877.74ms | 699405 | 320 | 3.4259e+07 | 231297 | 0.537872 | 1(Win) | true |
| Glaze | 2586.03 | 0.20102 | 6626.59ms | 699405 | 160 | 4.30119e+07 | 257926 | 0.284876 | 2(Loss) | true |
| simdjson (ondemand) | 1787.99 | 0.12867 | 5185.75ms | 767297 | 320 | 8.87362e+07 | 409259 | 0.217412 | 3(Loss) | true |

----
### Prettify Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Prettify%20Test.json):

<p align="left"><a href="./graphs/Android-GCC/Prettify%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Prettify%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2832.17 | 0.124017 | 5981.34ms | 699405 | 640 | 5.45963e+07 | 235510 | 0.105321 | 1(Win) | true |
| Glaze | 2564.09 | 0.257286 | 6667.26ms | 699405 | 30 | 1.34383e+07 | 260133 | 0.100254 | 2(Loss) | true |
| simdjson (ondemand) | 1763.3 | 0.122175 | 5275.08ms | 767297 | 320 | 8.22598e+07 | 414989 | 0.0571434 | 3(Loss) | true |

----
### Validate Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Minify%20Test.json):

<p align="left"><a href="./graphs/Android-GCC/Validate%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Validate%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2223.08 | 0.0326567 | 6916.81ms | 631514 | 1280 | 1.00187e+07 | 270912 | 0.0757789 | 1(Win) | true |
| Glaze | 2085.13 | 0.0332738 | 7366.38ms | 631514 | 1280 | 1.18226e+07 | 288835 | 0.0460762 | 2(Loss) | true |
