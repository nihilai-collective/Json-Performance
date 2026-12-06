# Json-Performance: Stage-1 Parsing
Just a bit of performance profiling of some JSON libraries (compiled and run on Linux 7.0.0-44-generic using the GCC 16.2.1 compiler).  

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

<p align="left"><a href="./graphs/Linux-GCC/Bool%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Bool%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 2116.46 | 0.131572 | 745.636ms | 905 | 2560 | 736.959 | 407.791 | 0.00258641 | 2.69315 | 12.0321 | 2.71492 | 0.00111102 | 0.000164883 | 1.59703e-05 | 1(Win) | true |
| simdjson (stage-1) | 1082.54 | 0.0521322 | 784.561ms | 905 | 4890 | 844.761 | 797.272 | 0.0314571 | 5.02742 | 28.1934 | 6.00553 | 0.00111266 | 0.000149363 | 1.01685e-05 | 2(Loss) | true |

----
### Double Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Double%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Double%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 3055.79 | 0.0775468 | 757.025ms | 1811 | 1280 | 245.882 | 565.191 | 0.158985 | 1.81068 | 9.01436 | 2.35726 | 0.000552181 | 7.37679e-05 | 3.88252e-06 | 1(Win) | true |
| simdjson (stage-1) | 1350.42 | 0.0673182 | 830.79ms | 1811 | 80 | 59.2998 | 1278.94 | 0.13604 | 4.00861 | 20.8564 | 4.96135 | 0.000911099 | 0.00015185 | 4.83158e-05 | 2(Loss) | true |

----
### Int64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Int64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Int64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 2661.34 | 0.0873862 | 747.783ms | 1313 | 2560 | 432.767 | 470.505 | 0.262123 | 2.13138 | 10.1577 | 2.49276 | 0.000766077 | 7.40789e-05 | 0 | 1(Win) | true |
| simdjson (stage-1) | 1229.31 | 0.0652261 | 801.32ms | 1313 | 2560 | 1130.04 | 1018.6 | 0.065044 | 4.40898 | 24.92 | 5.68926 | 0.00141523 | 7.40789e-05 | 1.78503e-06 | 2(Loss) | true |

----
### String Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/String%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/String%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 2902.15 | 0.0995856 | 858.377ms | 4215 | 320 | 608.835 | 1385.09 | 0.520036 | 1.80281 | 8.94472 | 1.0726 | 0.00219528 | 3.11388e-05 | 4.4484e-06 | 1(Win) | true |
| simdjson (stage-1) | 2696.73 | 0.0567556 | 856.348ms | 4215 | 4890 | 3499.81 | 1490.59 | 0.0069016 | 1.96238 | 9.88422 | 0.932622 | 0.00131816 | 4.09968e-05 | 6.40424e-06 | 2(Loss) | true |

----
### Uint64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Uint64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Uint64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 2529.48 | 0.0923242 | 750.086ms | 1213 | 4890 | 871.763 | 457.33 | 0.137932 | 2.23058 | 10.5004 | 2.53339 | 0.000830303 | 0.000132174 | 2.69743e-05 | 1(Win) | true |
| simdjson (stage-1) | 1180.85 | 0.155889 | 807.367ms | 1213 | 320 | 746.306 | 979.641 | 0.204894 | 4.55257 | 26.6447 | 5.9934 | 0.00127525 | 0.000128813 | 1.28813e-05 | 2(Loss) | true |

----
### Apache Builds Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 16806.6 | 0.0259399 | 1252.75ms | 94653 | 2560 | 4969.22 | 5371 | 0.0129619 | 0.30863 | 1.6682 | 0.102152 | 2.27765e-05 | 2.38123e-06 | 1.6095e-07 | 1(Win) | true |
| simdjson (stage-1) | 13950.4 | 0.0313311 | 1360.8ms | 94653 | 1280 | 5260.86 | 6470.64 | 0.00647195 | 0.371659 | 2.01526 | 0.0771661 | 3.12738e-05 | 1.34537e-06 | 2.47615e-08 | 2(Loss) | true |

----
### Apache Builds Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 15908.3 | 0.182729 | 1464.28ms | 124597 | 80 | 14903 | 7469.36 | 0.023602 | 0.325113 | 1.68018 | 0.0881242 | 1.79579e-05 | 1.50485e-06 | 1.00323e-07 | 1(Win) | true |
| simdjson (stage-1) | 14716.3 | 0.0472684 | 1519.83ms | 124597 | 30 | 436.999 | 8074.37 | 0.000825651 | 0.351937 | 1.8435 | 0.0692473 | 2.19374e-05 | 1.60518e-06 | 0 | 2(Loss) | true |

----
### Canada Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 14451.4 | 0.0187833 | 8037.32ms | 2251027 | 2560 | 1.99308e+06 | 148550 | 0.0942421 | 0.354345 | 1.67877 | 0.110613 | 0.00205578 | 0.0244505 | 7.39767e-07 | 1(Win) | true |
| simdjson (stage-1) | 11896.9 | 0.0128143 | 9675.35ms | 2251027 | 2560 | 1.36874e+06 | 180446 | 0.0444812 | 0.432408 | 2.1019 | 0.0806473 | 0.00140988 | 0.0244296 | 1.30912e-06 | 2(Loss) | true |

----
### Canada Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 17744.7 | 0.0327225 | 7562.63ms | 5373214 | 320 | 2.8574e+06 | 288778 | 0.00404198 | 0.285047 | 1.36205 | 0.0692389 | 0.00104397 | 0.0195684 | 8.74709e-07 | 1(Win) | true |
| simdjson (stage-1) | 15984.8 | 0.0322508 | 8389.13ms | 5373214 | 640 | 6.84095e+06 | 320573 | 0.0548561 | 0.320505 | 1.59979 | 0.0578118 | 0.00092078 | 0.0196044 | 1.60926e-06 | 2(Loss) | true |

----
### CitmCatalog Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 10459.3 | 0.0154089 | 5289.72ms | 500299 | 4890 | 241605 | 45617 | 0.000713288 | 0.492053 | 2.53185 | 0.173934 | 1.3094e-05 | 4.86662e-06 | 3.87171e-06 | 1(Win) | true |
| simdjson (stage-1) | 9803.46 | 0.0380857 | 5511.01ms | 500299 | 160 | 54972.4 | 48668.8 | 0.0331725 | 0.515998 | 2.80238 | 0.112561 | 6.81093e-05 | 7.533e-06 | 3.07316e-06 | 2(Loss) | true |

----
### CitmCatalog Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 15176 | 0.0263355 | 8031.83ms | 1151920 | 4890 | 1.77714e+06 | 72387.7 | 0.0556786 | 0.337695 | 1.80099 | 0.0980694 | 0.000153838 | 0.00257214 | 3.13409e-06 | 1(Win) | true |
| simdjson (stage-1) | 14108.6 | 0.0236225 | 8538.44ms | 1151920 | 4890 | 1.65439e+06 | 77864.2 | 0.0154544 | 0.363554 | 1.9361 | 0.073131 | 0.000346125 | 0.00430762 | 2.28409e-06 | 2(Loss) | true |

----
### Discord Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 11675.3 | 0.0652016 | 1177.39ms | 56369 | 80 | 721.028 | 4604.4 | 0.0797513 | 0.453441 | 2.30428 | 0.154092 | 6.83e-05 | 1.06441e-05 | 0 | 1(Win) | true |
| simdjson (stage-1) | 10521.5 | 0.0559549 | 1223.62ms | 56369 | 40 | 326.933 | 5109.3 | 0.45784 | 0.485263 | 2.59153 | 0.103035 | 7.14045e-05 | 7.0961e-06 | 0 | 2(Loss) | true |

----
### Discord Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 13519.3 | 0.031631 | 1312.03ms | 83958 | 1280 | 4492.13 | 5922.53 | 0.00783493 | 0.383482 | 2.04177 | 0.117452 | 2.46682e-05 | 2.18673e-06 | 1.86105e-08 | 1(Win) | true |
| simdjson (stage-1) | 12968.3 | 0.0341189 | 1329.8ms | 83958 | 80 | 355.007 | 6174.18 | 0.0287405 | 0.400384 | 2.18387 | 0.084447 | 5.79159e-05 | 2.67991e-06 | 2.97768e-07 | 2(Loss) | true |

----
### Github Events Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 18435.7 | 0.0441498 | 990.679ms | 53331 | 1280 | 1898.92 | 2758.8 | 0.0244329 | 0.283678 | 1.45394 | 0.0849413 | 3.82634e-05 | 2.54894e-06 | 0 | 1(Win) | true |
| simdjson (stage-1) | 15517.7 | 0.0122155 | 1077.36ms | 53331 | 640 | 102.59 | 3277.57 | 0.039886 | 0.336146 | 1.74743 | 0.0651966 | 3.67399e-05 | 2.98841e-06 | 5.27367e-07 | 2(Loss) | true |

----
### Github Events Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 17382.1 | 0.0449737 | 1084.1ms | 65103 | 80 | 206.446 | 3571.9 | 0.136994 | 0.299889 | 1.54142 | 0.0770932 | 8.29455e-05 | 3.84007e-06 | 3.84007e-07 | 1(Win) | true |
| simdjson (stage-1) | 16699.9 | 0.0802389 | 1096.2ms | 65103 | 320 | 2847.69 | 3717.81 | 0.103784 | 0.317444 | 1.68504 | 0.0622399 | 3.12966e-05 | 2.16004e-06 | 7.68014e-07 | 2(Loss) | true |

----
### Google Maps Response Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 10170.9 | 0.0833769 | 826.235ms | 11812 | 4890 | 4169.92 | 1107.55 | 0.412676 | 0.52298 | 2.52582 | 0.175669 | 8.51098e-05 | 1.64818e-05 | 3.84345e-06 | 1(Win) | true |
| simdjson (stage-1) | 9572.81 | 0.195561 | 841.439ms | 11812 | 40 | 211.833 | 1176.75 | 0.0269175 | 0.55691 | 2.81519 | 0.117084 | 8.46597e-05 | 1.69319e-05 | 4.23298e-06 | 2(Loss) | true |

----
### Google Maps Response Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 14734.9 | 0.0751756 | 884.104ms | 25388 | 640 | 976.548 | 1643.16 | 0.0538876 | 0.358138 | 1.85162 | 0.103277 | 4.38199e-05 | 5.3544e-06 | 4.92359e-07 | 1(Win) | true |
| simdjson (stage-1) | 13765.4 | 0.0686445 | 902.48ms | 25388 | 80 | 116.623 | 1758.9 | 0.0142154 | 0.377053 | 1.97822 | 0.0768867 | 0.000143769 | 9.35481e-06 | 2.95415e-06 | 2(Loss) | true |

----
### Instruments Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 11048.8 | 0.0296948 | 1656.75ms | 108313 | 1280 | 9865.08 | 9348.99 | 0.00706911 | 0.467963 | 2.40687 | 0.163729 | 1.93233e-05 | 2.09174e-06 | 4.47199e-07 | 1(Win) | true |
| simdjson (stage-1) | 10241 | 0.0494955 | 1713.06ms | 108313 | 30 | 747.702 | 10086.4 | 0.0700121 | 0.495783 | 2.67105 | 0.109017 | 3.87765e-05 | 2.12348e-05 | 1.93883e-05 | 2(Loss) | true |

----
### Instruments Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 14004.1 | 0.0269053 | 1977.08ms | 183677 | 40 | 453.036 | 12508.3 | 0.0391893 | 0.369171 | 1.98065 | 0.113117 | 3.44354e-05 | 1.08887e-06 | 1.36108e-07 | 1(Win) | true |
| simdjson (stage-1) | 13301.5 | 0.024147 | 2040.96ms | 183677 | 1280 | 12943.4 | 13169.1 | 0.109092 | 0.388659 | 2.13402 | 0.0823457 | 3.83656e-05 | 3.19855e-06 | 2.10968e-06 | 2(Loss) | true |

----
### Marine IK Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 7516.33 | 0.0950476 | 6171.59ms | 1834197 | 640 | 3.13143e+07 | 232723 | 0.167384 | 0.682814 | 2.9649 | 0.213712 | 0.00625335 | 0.0377116 | 1.16451e-06 | 1(Win) | true |
| simdjson (stage-1) | 7220.69 | 0.13723 | 6362.69ms | 1834197 | 40 | 4.42069e+06 | 242252 | 0.131475 | 0.708507 | 3.30201 | 0.160353 | 0.00414601 | 0.0375282 | 3.21667e-06 | 2(Loss) | true |

----
### Marine IK Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 14009.3 | 0.0783935 | 6475.15ms | 7351818 | 640 | 9.85137e+07 | 500470 | 0.35148 | 0.363274 | 1.54566 | 0.0821145 | 0.0025152 | 0.0211366 | 0.000182484 | 1(Win) | true |
| simdjson (stage-1) | 13879.6 | 0.0734467 | 6535.77ms | 7351818 | 320 | 4.40487e+07 | 505149 | 0.0524323 | 0.36841 | 1.7809 | 0.0660418 | 0.00102908 | 0.0211891 | 0.000176564 | 2(Loss) | true |

----
### Random Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 13402.5 | 0.07032 | 4008.47ms | 461466 | 30 | 15995 | 32836.2 | 0.00751148 | 0.384707 | 2.02795 | 0.131945 | 0.000140928 | 4.62295e-06 | 3.97285e-06 | 1(Win) | true |
| simdjson (stage-1) | 11869.9 | 0.0255322 | 4447.19ms | 461466 | 4890 | 438198 | 37076 | 0.239904 | 0.431858 | 2.35067 | 0.0920372 | 1.60974e-05 | 4.16695e-06 | 3.03337e-06 | 2(Loss) | true |

----
### Random Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 14588.6 | 0.0379918 | 5494.23ms | 728486 | 4890 | 1.60067e+06 | 47621.9 | 0.350191 | 0.351249 | 1.8134 | 0.0990672 | 0.000622073 | 6.26674e-06 | 1.54816e-06 | 1(Win) | true |
| simdjson (stage-1) | 13997.5 | 0.0922981 | 5674.93ms | 728486 | 1280 | 2.6862e+06 | 49633.1 | 0.00396645 | 0.365039 | 1.97425 | 0.0748896 | 0.000177757 | 6.05279e-06 | 2.04083e-06 | 2(Loss) | true |

----
### Twitter Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 16508.3 | 0.0198715 | 3436.91ms | 466906 | 1280 | 36772.8 | 26972.9 | 0.0141742 | 0.312304 | 1.63035 | 0.0987566 | 1.98498e-05 | 7.61328e-07 | 2.97838e-07 | 1(Win) | true |
| simdjson (stage-1) | 14175 | 0.00880443 | 3871.65ms | 466906 | 4890 | 37404.8 | 31412.9 | 0.00460325 | 0.363559 | 1.93522 | 0.0728777 | 2.67313e-05 | 1.87371e-06 | 1.15848e-06 | 2(Loss) | true |

----
### Twitter Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 16705.1 | 0.10298 | 4362.01ms | 631514 | 80 | 110273 | 36052.4 | 0.0360369 | 0.307806 | 1.63181 | 0.0839728 | 2.50984e-05 | 2.21689e-06 | 1.68246e-06 | 1(Win) | true |
| simdjson (stage-1) | 15570.8 | 0.0314148 | 4608.78ms | 631514 | 1280 | 188983 | 38678.8 | 0.119587 | 0.328786 | 1.78296 | 0.0659448 | 3.06233e-05 | 2.37524e-06 | 1.72947e-06 | 2(Loss) | true |
