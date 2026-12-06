# Json-Performance: Stage-1 Parsing
Just a bit of performance profiling of some JSON libraries (compiled and run on Linux 7.0.0-44-generic using the Clang 24.0.0 compiler).  

Latest results: (Dec 06, 2026)
#### Here are the commits we used:
----
| Jsonifier: [37d34a6](https://github.com/nihilai-collective/Jsonifier/commit/37d34a6)  
| simdjson: [63f98b70f](https://github.com/simdjson/simdjson/commit/63f98b70f)  

#### How We Benchmarked & What We Tested

| Library | Active Implementation |
| :--- | :--- |
| **Jsonifier (stage-1)** | `AVX2` |
| **simdjson (stage-1)** | `haswell` |

> Each library picks its own instruction-set implementation at build or run time, and these are the ones that produced the results below.

> **Sampling (Intel(R) Core(TM) i9-14900KF-AVX2):**  
> Iterations: 100 → 200 → 400 ... (max 100000), doubling per epoch.  
> Window: last `max(iterations/10, 30)` samples (max 100000). Runs for 5s or until the cap.  
> Epoch used: lowest RSE + mean shift (1st epoch is just a fallback).  
> Converged = RSE ≤ 5% and mean shift ≤ 2.5%. Non-converged ones still get ranked.  
> Ties: Welch's t-test (Bessel-corrected).

---

##### A Few Details
* **Stage-1 Only:** Just stage-1 on both sides, structural indexing with no tape or DOM built.
* **No UTF-8 Validation:** Off for both libraries.

---
*Generated with BenchmarkSuite commit: [e9bab72](https://github.com/nihilai-collective/benchmarksuite/commit/e9bab72)*

----
### Bool Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Bool%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Bool%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 1973.77 | 0.36282 | 748.065ms | 905 | 1280 | 3221.78 | 437.273 | 0.23442 | 2.862 | 12.0442 | 2.93923 | 0.00118008 | 7.07873e-05 | 6.90608e-06 | 1(Win) | true |
| simdjson (stage-1) | 1094.54 | 0.131157 | 790.147ms | 905 | 1280 | 1369.06 | 788.525 | 0.0910682 | 4.94872 | 23.9227 | 5.47182 | 0.0068491 | 0.000141575 | 6.12914e-05 | 2(Loss) | true |

----
### Double Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Double%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Double%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 2976.41 | 0.496937 | 762.29ms | 1811 | 640 | 5321.49 | 580.264 | 0.47302 | 1.88263 | 9.02043 | 2.46935 | 0.00137528 | 6.47087e-05 | 2.58835e-06 | 1(Win) | true |
| simdjson (stage-1) | 1243.36 | 0.0709353 | 841.153ms | 1811 | 2560 | 2485.49 | 1389.07 | 0.151156 | 4.27408 | 19.6405 | 4.73385 | 0.00100946 | 5.09042e-05 | 1.40202e-05 | 2(Loss) | true |

----
### Int64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Int64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Int64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 2779.06 | 0.0872267 | 744.387ms | 1313 | 640 | 98.8582 | 450.575 | 0.0208024 | 2.056 | 10.166 | 2.64737 | 0.000810406 | 4.76009e-05 | 0 | 1(Win) | true |
| simdjson (stage-1) | 969.6 | 0.134256 | 827.485ms | 1313 | 30 | 90.1851 | 1291.43 | 0.0335657 | 5.52435 | 23.1013 | 5.15918 | 0.00134552 | 0.000101549 | 0 | 2(Loss) | true |

----
### String Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/String%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/String%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 3647.59 | 0.0847339 | 822.267ms | 4215 | 320 | 279.028 | 1102.03 | 0.201171 | 1.4671 | 7.22088 | 0.951839 | 0.00156732 | 1.8535e-05 | 8.1554e-06 | 1(Win) | true |
| simdjson (stage-1) | 3326.05 | 0.0509342 | 830.985ms | 4215 | 4890 | 1852.96 | 1208.56 | 0.100442 | 1.59802 | 8.30558 | 0.879004 | 0.00130399 | 3.03231e-05 | 8.10233e-06 | 2(Loss) | true |

----
### Uint64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Uint64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Uint64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 2570.77 | 0.0696921 | 748.046ms | 1213 | 1280 | 125.885 | 449.985 | 0.260582 | 2.21761 | 10.5095 | 2.70074 | 0.0008463 | 0.000109491 | 4.05761e-05 | 1(Win) | true |
| simdjson (stage-1) | 925.372 | 0.0719942 | 834.529ms | 1213 | 160 | 129.6 | 1250.1 | 0.0339857 | 5.64684 | 24.676 | 5.50206 | 0.00205585 | 0.00010305 | 2.57626e-05 | 2(Loss) | true |

----
### Apache Builds Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 16822.3 | 0.0564885 | 1251.1ms | 94653 | 2560 | 23521.2 | 5365.99 | 0.0271311 | 0.308099 | 1.73926 | 0.117757 | 2.19057e-05 | 1.78695e-06 | 2.43488e-07 | 1(Win) | true |
| simdjson (stage-1) | 13604.2 | 0.0195134 | 1375.25ms | 94653 | 4890 | 8197.85 | 6635.32 | 0.00117983 | 0.380658 | 1.81521 | 0.0772084 | 2.09138e-05 | 1.3676e-06 | 1.05865e-07 | 2(Loss) | true |

----
### Apache Builds Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 16204.3 | 0.0343888 | 1450.64ms | 124597 | 4890 | 31095.5 | 7332.92 | 0.138914 | 0.31823 | 1.74942 | 0.103694 | 2.01418e-05 | 1.27199e-06 | 2.41269e-07 | 1(Win) | true |
| simdjson (stage-1) | 14681 | 0.0954685 | 1517.98ms | 124597 | 80 | 4776.53 | 8093.77 | 0.0645975 | 0.3509 | 1.64961 | 0.0692794 | 1.56505e-05 | 6.52102e-06 | 5.01617e-06 | 2(Loss) | true |

----
### Canada Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 13613.3 | 0.175806 | 8448.39ms | 2251027 | 40 | 3.07443e+06 | 157695 | 0.0179281 | 0.377163 | 1.723 | 0.110614 | 0.00210917 | 0.0248553 | 2.70987e-06 | 1(Win) | true |
| simdjson (stage-1) | 11545 | 0.0277996 | 9947.63ms | 2251027 | 160 | 427539 | 185947 | 0.0488745 | 0.445823 | 1.89627 | 0.0806455 | 0.00165135 | 0.0247771 | 7.27446e-07 | 2(Loss) | true |

----
### Canada Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 17718.5 | 0.150378 | 7577.44ms | 5373214 | 80 | 1.51311e+07 | 289205 | 0.182934 | 0.284946 | 1.4283 | 0.0692394 | 0.000951414 | 0.0195671 | 9.00299e-07 | 1(Win) | true |
| simdjson (stage-1) | 15449 | 0.0338239 | 8672.21ms | 5373214 | 320 | 4.02778e+06 | 331691 | 0.00665202 | 0.332881 | 1.41698 | 0.0578111 | 0.000962983 | 0.0196029 | 7.50656e-06 | 2(Loss) | true |

----
### CitmCatalog Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 10174.8 | 0.0368547 | 5440.82ms | 500299 | 4890 | 1.4605e+06 | 46892.4 | 0.0189959 | 0.505479 | 2.57397 | 0.189557 | 3.00025e-05 | 5.36285e-06 | 3.58518e-06 | 1(Win) | true |
| simdjson (stage-1) | 9572.01 | 0.0108855 | 5715.19ms | 500299 | 2560 | 75368.4 | 49845.6 | 0.0415783 | 0.538132 | 2.57783 | 0.112559 | 1.03805e-05 | 2.9701e-06 | 1.61934e-06 | 2(Loss) | true |

----
### CitmCatalog Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 15099.8 | 0.16617 | 8000.79ms | 1151920 | 30 | 438457 | 72752.8 | 0.0570099 | 0.340076 | 1.86578 | 0.113597 | 0.000420139 | 0.00418357 | 7.20536e-06 | 1(Win) | true |
| simdjson (stage-1) | 13774 | 0.0231827 | 8764.81ms | 1151920 | 2560 | 875170 | 79755.8 | 0.0022251 | 0.372708 | 1.738 | 0.0731284 | 0.000290246 | 0.00459309 | 2.79086e-06 | 2(Loss) | true |

----
### Discord Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 10920.4 | 0.0447634 | 1205.4ms | 56369 | 2560 | 12430.4 | 4922.66 | 0.116617 | 0.477756 | 2.35159 | 0.170856 | 3.70882e-05 | 2.39078e-06 | 1.80174e-07 | 1(Win) | true |
| simdjson (stage-1) | 10602.5 | 0.0717168 | 1221.7ms | 56369 | 320 | 4231.14 | 5070.29 | 0.011835 | 0.498545 | 2.3721 | 0.103674 | 5.36088e-05 | 1.60771e-06 | 0 | 2(Loss) | true |

----
### Discord Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 13692 | 0.0127068 | 1301.51ms | 83958 | 640 | 353.381 | 5847.86 | 0.0581606 | 0.378928 | 2.09561 | 0.133853 | 2.384e-05 | 2.02854e-06 | 0 | 1(Win) | true |
| simdjson (stage-1) | 12669.7 | 0.020943 | 1344.73ms | 83958 | 4890 | 8565.99 | 6319.67 | 0.00445142 | 0.408855 | 1.9729 | 0.084852 | 2.36729e-05 | 1.68065e-06 | 2.43573e-07 | 2(Loss) | true |

----
### Github Events Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 16402.2 | 0.0438955 | 1028.94ms | 53331 | 2560 | 4742.82 | 3100.84 | 0.0470921 | 0.317881 | 1.51874 | 0.0984231 | 3.94573e-05 | 4.25556e-06 | 1.84578e-06 | 1(Win) | true |
| simdjson (stage-1) | 15428.2 | 0.0874136 | 1041.6ms | 53331 | 2560 | 21258.2 | 3296.59 | 0.0240366 | 0.337664 | 1.56376 | 0.0663029 | 3.24038e-05 | 2.55626e-06 | 4.39472e-08 | 2(Loss) | true |

----
### Github Events Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 17261.4 | 0.0822108 | 1091.55ms | 65103 | 80 | 699.513 | 3596.86 | 0.0963572 | 0.302043 | 1.60664 | 0.0909328 | 3.07206e-05 | 5.18409e-06 | 3.26406e-06 | 1(Win) | true |
| simdjson (stage-1) | 16091.9 | 0.057419 | 1114.57ms | 65103 | 2560 | 12564.3 | 3858.28 | 0.161011 | 0.322787 | 1.50234 | 0.0631154 | 3.75067e-05 | 4.33808e-06 | 2.31604e-06 | 2(Loss) | true |

----
### Google Maps Response Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 10236.7 | 0.0819783 | 828.322ms | 11812 | 2560 | 2083.35 | 1100.43 | 0.243644 | 0.513976 | 2.56849 | 0.1915 | 8.63462e-05 | 1.02518e-05 | 2.91018e-06 | 1(Win) | true |
| simdjson (stage-1) | 9484.15 | 0.0311391 | 835.639ms | 11812 | 160 | 21.8868 | 1187.75 | 0.0126273 | 0.561901 | 2.59042 | 0.11683 | 0.000169319 | 8.99509e-06 | 0 | 2(Loss) | true |

----
### Google Maps Response Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 14955.8 | 0.0534321 | 878.079ms | 25388 | 320 | 239.437 | 1618.89 | 0.0691536 | 0.353173 | 1.91331 | 0.118914 | 4.91128e-05 | 4.55432e-06 | 7.38538e-07 | 1(Win) | true |
| simdjson (stage-1) | 13737.9 | 0.182494 | 895.415ms | 25388 | 320 | 3310.24 | 1762.41 | 0.00585171 | 0.380718 | 1.77726 | 0.0767687 | 4.01272e-05 | 5.16977e-06 | 4.92359e-07 | 2(Loss) | true |

----
### Instruments Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 11288.2 | 0.0393483 | 1636.01ms | 108313 | 1280 | 16594.8 | 9150.72 | 0.0110379 | 0.45833 | 2.45385 | 0.17937 | 2.79139e-05 | 3.4694e-06 | 1.44979e-06 | 1(Win) | true |
| simdjson (stage-1) | 10084.1 | 0.0610309 | 1745.84ms | 108313 | 640 | 25012.9 | 10243.4 | 0.0568795 | 0.512551 | 2.45756 | 0.108907 | 4.82254e-05 | 2.04846e-06 | 8.65547e-07 | 2(Loss) | true |

----
### Instruments Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 13924.9 | 0.087663 | 1998.71ms | 183677 | 320 | 38914.1 | 12579.5 | 0.0686908 | 0.369308 | 2.03941 | 0.128739 | 2.45165e-05 | 1.48018e-06 | 6.12488e-07 | 1(Win) | true |
| simdjson (stage-1) | 12865.9 | 0.0652142 | 2079.23ms | 183677 | 2560 | 201815 | 13614.9 | 0.085262 | 0.400361 | 1.9277 | 0.0823512 | 2.97269e-05 | 2.49887e-06 | 1.39511e-06 | 2(Loss) | true |

----
### Marine IK Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 7399.84 | 0.109749 | 6247.92ms | 1834197 | 1280 | 8.61504e+07 | 236387 | 0.18634 | 0.688813 | 2.98138 | 0.221873 | 0.00666945 | 0.0377439 | 5.23944e-06 | 1(Win) | true |
| simdjson (stage-1) | 7032.97 | 0.0356012 | 6580.57ms | 1834197 | 1280 | 1.00359e+07 | 248718 | 0.0836657 | 0.730168 | 3.08886 | 0.152979 | 0.00441543 | 0.0375715 | 2.75538e-06 | 2(Loss) | true |

----
### Marine IK Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 13906.2 | 0.149521 | 6501.24ms | 7351818 | 320 | 1.81856e+08 | 504181 | 0.232685 | 0.361792 | 1.64084 | 0.0664891 | 0.00231424 | 0.0211307 | 3.38564e-06 | 1(Win) | true |
| simdjson (stage-1) | 13788.5 | 0.0957589 | 6555.76ms | 7351818 | 640 | 1.51738e+08 | 508485 | 0.164849 | 0.366973 | 1.58986 | 0.0660413 | 0.000872997 | 0.0211782 | 9.83919e-06 | 2(Loss) | true |

----
### Random Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 13212.2 | 0.0507718 | 4064.86ms | 461466 | 1280 | 366087 | 33309.2 | 0.186602 | 0.387709 | 2.08716 | 0.147573 | 1.2611e-05 | 7.02415e-06 | 6.42484e-06 | 1(Win) | true |
| simdjson (stage-1) | 11664 | 0.0260452 | 4499.35ms | 461466 | 4890 | 472227 | 37730.5 | 0.0432241 | 0.440209 | 2.14087 | 0.0920285 | 9.48741e-06 | 3.75747e-06 | 2.10364e-06 | 2(Loss) | true |

----
### Random Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 15028.1 | 0.054979 | 5339.38ms | 728486 | 4890 | 3.1589e+06 | 46229.2 | 0.134566 | 0.33933 | 1.87898 | 0.114693 | 8.16692e-05 | 5.50123e-06 | 6.31896e-07 | 1(Win) | true |
| simdjson (stage-1) | 13712 | 0.12927 | 5747.71ms | 728486 | 640 | 2.74548e+06 | 50666.6 | 0.00159743 | 0.373352 | 1.7744 | 0.0748856 | 5.55669e-05 | 1.22128e-05 | 5.34284e-06 | 2(Loss) | true |

----
### Twitter Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 15612.4 | 0.054776 | 3585.64ms | 466906 | 2560 | 624801 | 28520.7 | 0.184823 | 0.325493 | 1.69121 | 0.11295 | 2.12193e-05 | 1.39047e-06 | 9.43712e-07 | 1(Win) | true |
| simdjson (stage-1) | 14041.7 | 0.0614609 | 3891.76ms | 466906 | 640 | 243107 | 31711 | 0.00506009 | 0.366814 | 1.74384 | 0.0739315 | 6.75993e-06 | 5.18707e-07 | 1.07088e-07 | 2(Loss) | true |

----
### Twitter Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 16490.8 | 0.108638 | 4401.48ms | 631514 | 160 | 251864 | 36521 | 0.00484334 | 0.310161 | 1.69627 | 0.0983938 | 2.24757e-05 | 3.23627e-06 | 2.86019e-06 | 1(Win) | true |
| simdjson (stage-1) | 15152.1 | 0.0243316 | 4698.31ms | 631514 | 4890 | 457375 | 39747.5 | 0.126555 | 0.337728 | 1.59421 | 0.0666637 | 2.2167e-05 | 4.3143e-06 | 3.64237e-06 | 2(Loss) | true |
