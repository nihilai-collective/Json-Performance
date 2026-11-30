# Json-Performance: Stage-1 Parsing
Just a bit of performance profiling of some JSON libraries (compiled and run on Linux 7.0.0-44-generic using the GCC 16.2.1 compiler).  

Latest results: (Nov 30, 2026)
#### Here are the commits we used:
----
| Jsonifier: [e7d0d31](https://github.com/nihilai-collective/Jsonifier/commit/e7d0d31)  
| simdjson: [6584ccc9c](https://github.com/simdjson/simdjson/commit/6584ccc9c)  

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
*Generated with BenchmarkSuite commit: [23af44c](https://github.com/nihilai-collective/benchmarksuite/commit/23af44c)*

----
### Bool Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Bool%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Bool%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 2192.06 | 0.0690238 | 744.315ms | 905 | 1280 | 94.5362 | 393.727 | 0.0105154 | 2.59282 | 11.589 | 2.71492 | 0.00110756 | 9.75483e-05 | 8.6326e-07 | 1(Win) | true |
| simdjson (stage-1) | 1074.73 | 0.130973 | 786.179ms | 905 | 320 | 354.006 | 803.059 | 0.0229643 | 5.02565 | 28.1934 | 6.00552 | 0.00110497 | 6.90608e-05 | 6.90608e-06 | 2(Loss) | true |

----
### Double Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Double%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Double%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 3101.73 | 0.109625 | 763.559ms | 1811 | 320 | 119.234 | 556.819 | 0.0280533 | 1.77759 | 8.79293 | 2.35726 | 0.000811016 | 9.31806e-05 | 8.62783e-06 | 1(Win) | true |
| simdjson (stage-1) | 1334.24 | 0.0481769 | 841.009ms | 1811 | 4890 | 1901.75 | 1294.44 | 0.0207857 | 3.96838 | 20.8564 | 4.96135 | 0.000905283 | 0.000116421 | 5.75894e-06 | 2(Loss) | true |

----
### Int64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Int64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Int64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 2618.28 | 0.231156 | 754.828ms | 1313 | 1280 | 1564.29 | 478.243 | 0.408918 | 2.12641 | 9.85225 | 2.49277 | 0.000838966 | 0.000123762 | 1.36853e-05 | 1(Win) | true |
| simdjson (stage-1) | 1226.74 | 0.0643112 | 810.396ms | 1313 | 640 | 275.791 | 1020.74 | 0.246292 | 4.37491 | 24.92 | 5.68926 | 0.000762805 | 9.52018e-05 | 2.38005e-06 | 2(Loss) | true |

----
### String Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/String%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/String%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 2866.53 | 0.274847 | 852.191ms | 4215 | 160 | 2376.75 | 1402.3 | 0.0606515 | 1.84901 | 8.6 | 1.09158 | 0.00211002 | 4.00356e-05 | 0 | 1(Win) | true |
| simdjson (stage-1) | 2761.24 | 0.0507681 | 858.129ms | 4215 | 320 | 174.791 | 1455.77 | 0.142524 | 1.92289 | 9.88422 | 0.932622 | 0.00156509 | 4.4484e-05 | 2.9656e-06 | 2(Loss) | true |

----
### Uint64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Uint64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Uint64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 2620.32 | 0.0491052 | 748.174ms | 1213 | 1280 | 60.1557 | 441.475 | 0.00672416 | 2.14016 | 10.1698 | 2.53339 | 0.000839216 | 9.46775e-05 | 1.28813e-06 | 1(Win) | true |
| simdjson (stage-1) | 1181.3 | 0.149267 | 803.631ms | 1213 | 640 | 1367.44 | 979.267 | 0.084335 | 4.53496 | 26.6447 | 5.99341 | 0.00082569 | 0.000112067 | 0 | 2(Loss) | true |

----
### Apache Builds Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 16746.5 | 0.0617302 | 1257.16ms | 94653 | 40 | 442.871 | 5390.27 | 0.0496511 | 0.309982 | 1.66818 | 0.102152 | 2.29787e-05 | 5.01833e-06 | 2.90535e-06 | 1(Win) | true |
| simdjson (stage-1) | 13962.6 | 0.0299423 | 1364.03ms | 94653 | 1280 | 4796.37 | 6464.97 | 0.0137418 | 0.371069 | 2.01526 | 0.0771661 | 2.16746e-05 | 2.04695e-06 | 3.54915e-07 | 2(Loss) | true |

----
### Apache Builds Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 15905.1 | 0.0272602 | 1463.7ms | 124597 | 2560 | 10617.9 | 7470.86 | 0.0181258 | 0.324242 | 1.68016 | 0.0881242 | 2.27295e-05 | 1.51112e-06 | 3.54267e-07 | 1(Win) | true |
| simdjson (stage-1) | 14710.1 | 0.0365582 | 1525.21ms | 124597 | 40 | 348.831 | 8077.8 | 0.0516083 | 0.352224 | 1.8435 | 0.0692473 | 7.02264e-05 | 8.02588e-07 | 0 | 2(Loss) | true |

----
### Canada Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 14224.1 | 0.0386838 | 8129.14ms | 2251027 | 640 | 2.18148e+06 | 150924 | 0.194447 | 0.355552 | 1.67877 | 0.110613 | 0.00214758 | 0.0246708 | 3.31515e-06 | 1(Win) | true |
| simdjson (stage-1) | 11744.6 | 0.0225982 | 9795.26ms | 2251027 | 2560 | 4.36794e+06 | 182786 | 0.0219199 | 0.432703 | 2.1019 | 0.0806473 | 0.0014162 | 0.0246468 | 2.54485e-06 | 2(Loss) | true |

----
### Canada Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 17916.7 | 0.0125241 | 7515.32ms | 5373214 | 1280 | 1.64231e+06 | 286007 | 0.00574854 | 0.28204 | 1.36205 | 0.0692391 | 0.000954738 | 0.0195584 | 4.21419e-06 | 1(Win) | true |
| simdjson (stage-1) | 15824.6 | 0.0224698 | 8498.79ms | 5373214 | 1280 | 6.77656e+06 | 323818 | 0.163382 | 0.320401 | 1.59979 | 0.0578118 | 0.000917056 | 0.0195792 | 4.88287e-06 | 2(Loss) | true |

----
### CitmCatalog Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 10280.9 | 0.0591301 | 5351.32ms | 500299 | 80 | 60242.4 | 46408.5 | 0.0361864 | 0.491979 | 2.53185 | 0.173932 | 3.0132e-05 | 2.32361e-06 | 1.62403e-06 | 1(Win) | true |
| simdjson (stage-1) | 9838.28 | 0.021139 | 5563.69ms | 500299 | 1280 | 134524 | 48496.5 | 0.0442732 | 0.514779 | 2.80238 | 0.112561 | 3.15343e-05 | 4.0304e-06 | 4.66908e-07 | 2(Loss) | true |

----
### CitmCatalog Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 14988.1 | 0.154665 | 8103.7ms | 1151920 | 30 | 385527 | 73295 | 0.0236886 | 0.339914 | 1.80099 | 0.0980693 | 0.000240063 | 0.00380411 | 6.91599e-06 | 1(Win) | true |
| simdjson (stage-1) | 14014.5 | 0.0207252 | 8608.32ms | 1151920 | 2560 | 675659 | 78387.1 | 0.166057 | 0.363248 | 1.9361 | 0.073131 | 0.000325542 | 0.00675223 | 1.40187e-06 | 2(Loss) | true |

----
### Discord Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 11428.8 | 0.0372605 | 1192.42ms | 56369 | 1280 | 3931.77 | 4703.7 | 0.0195197 | 0.454384 | 2.30423 | 0.154092 | 3.62428e-05 | 6.91592e-06 | 2.09279e-06 | 1(Win) | true |
| simdjson (stage-1) | 10725.7 | 0.039443 | 1217.74ms | 56369 | 320 | 1250.61 | 5012.06 | 0.039514 | 0.484047 | 2.59153 | 0.103035 | 3.69219e-05 | 6.3754e-06 | 1.10877e-07 | 2(Loss) | true |

----
### Discord Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 13429 | 0.0751029 | 1313.87ms | 83958 | 640 | 12833.1 | 5962.36 | 0.0256754 | 0.385099 | 2.04176 | 0.117452 | 5.70039e-05 | 5.4901e-06 | 3.10795e-06 | 1(Win) | true |
| simdjson (stage-1) | 12933.7 | 0.0584647 | 1336.99ms | 83958 | 1280 | 16767.9 | 6190.71 | 0.0798077 | 0.399856 | 2.18387 | 0.0844485 | 3.89611e-05 | 2.27979e-06 | 2.79157e-07 | 2(Loss) | true |

----
### Github Events Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 18269 | 0.0555218 | 996.698ms | 53331 | 80 | 191.139 | 2783.97 | 0.151992 | 0.286264 | 1.45394 | 0.08496 | 0.000105473 | 2.57824e-06 | 0 | 1(Win) | true |
| simdjson (stage-1) | 15473 | 0.01959 | 1045.8ms | 53331 | 160 | 66.344 | 3287.04 | 0.0112195 | 0.337135 | 1.74743 | 0.0651966 | 3.79704e-05 | 5.85963e-06 | 9.37541e-07 | 2(Loss) | true |

----
### Github Events Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 17412.1 | 0.0285903 | 1074.39ms | 65103 | 4890 | 5082.17 | 3565.75 | 0.0895321 | 0.298299 | 1.54139 | 0.0770779 | 3.13582e-05 | 3.08148e-06 | 6.06244e-07 | 1(Win) | true |
| simdjson (stage-1) | 16437.4 | 0.0295099 | 1094.49ms | 65103 | 80 | 99.3948 | 3777.19 | 0.0829955 | 0.31683 | 1.68504 | 0.0622398 | 3.07206e-05 | 3.64807e-06 | 0 | 2(Loss) | true |

----
### Google Maps Response Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 10213.9 | 0.0746321 | 820.665ms | 11812 | 320 | 216.802 | 1102.89 | 0.0209633 | 0.522614 | 2.52565 | 0.175669 | 8.49242e-05 | 1.0847e-05 | 2.64561e-07 | 1(Win) | true |
| simdjson (stage-1) | 9673.62 | 0.0518905 | 825.822ms | 11812 | 2560 | 934.727 | 1164.49 | 0.062701 | 0.550349 | 2.81519 | 0.117085 | 8.56187e-05 | 1.12439e-05 | 2.71175e-06 | 2(Loss) | true |

----
### Google Maps Response Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 14704.5 | 0.0403669 | 877.698ms | 25388 | 320 | 141.37 | 1646.56 | 0.0582994 | 0.359089 | 1.85158 | 0.103277 | 4.48046e-05 | 8.00083e-06 | 0 | 1(Win) | true |
| simdjson (stage-1) | 14034 | 0.0491033 | 885.897ms | 25388 | 2560 | 1837.2 | 1725.23 | 0.00819569 | 0.374908 | 1.97822 | 0.0768869 | 4.67895e-05 | 4.81588e-06 | 6.00062e-07 | 2(Loss) | true |

----
### Instruments Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 11184.9 | 0.0244784 | 1648.57ms | 108313 | 2560 | 13082.8 | 9235.24 | 0.0129286 | 0.461918 | 2.40686 | 0.163739 | 1.93017e-05 | 1.94027e-06 | 4.58019e-07 | 1(Win) | true |
| simdjson (stage-1) | 10581.8 | 0.0275419 | 1694.94ms | 108313 | 2560 | 18504 | 9761.56 | 0.0730331 | 0.484111 | 2.67105 | 0.109017 | 5.06057e-05 | 1.64815e-06 | 8.65547e-08 | 2(Loss) | true |

----
### Instruments Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 13681 | 0.0196585 | 2004.76ms | 183677 | 4890 | 30980.3 | 12803.8 | 0.0807517 | 0.374806 | 1.98065 | 0.113117 | 2.04135e-05 | 2.22784e-06 | 1.13674e-06 | 1(Win) | true |
| simdjson (stage-1) | 12852.5 | 0.0257557 | 2085.16ms | 183677 | 2560 | 31544.3 | 13629.1 | 0.368271 | 0.398152 | 2.13402 | 0.0823457 | 2.90209e-05 | 9.05972e-07 | 1.44615e-07 | 2(Loss) | true |

----
### Marine IK Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 7543.23 | 0.0979774 | 6133.46ms | 1834197 | 640 | 3.30376e+07 | 231893 | 0.0272317 | 0.672635 | 2.9649 | 0.213713 | 0.00604104 | 0.0377077 | 3.025e-06 | 1(Win) | true |
| simdjson (stage-1) | 7333 | 0.0283739 | 6294.09ms | 1834197 | 1280 | 5.86377e+06 | 238542 | 0.0344175 | 0.693943 | 3.30201 | 0.160353 | 0.00389042 | 0.0376737 | 1.34809e-06 | 2(Loss) | true |

----
### Marine IK Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 14379 | 0.0847033 | 6317.09ms | 7351818 | 320 | 5.4586e+07 | 487602 | 0.084848 | 0.35132 | 1.54566 | 0.0821143 | 0.00225343 | 0.0211599 | 0.000123004 | 1(Win) | true |
| simdjson (stage-1) | 14271.4 | 0.106828 | 6385.03ms | 7351818 | 80 | 2.20351e+07 | 491280 | 0.206987 | 0.357586 | 1.7809 | 0.0660418 | 0.00105402 | 0.0211873 | 1.47157e-05 | 2(Loss) | true |

----
### Random Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 13379.2 | 0.144118 | 3981.33ms | 461466 | 30 | 67418.6 | 32893.5 | 0.0327212 | 0.377983 | 2.02795 | 0.131947 | 6.38545e-05 | 9.4626e-06 | 7.94569e-06 | 1(Win) | true |
| simdjson (stage-1) | 11939.9 | 0.0561206 | 4421.5ms | 461466 | 320 | 136923 | 36858.7 | 0.278464 | 0.426945 | 2.35067 | 0.0920372 | 0.000175616 | 1.02933e-06 | 1.0835e-07 | 2(Loss) | true |

----
### Random Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 14841.2 | 0.151804 | 5429.15ms | 728486 | 40 | 201991 | 46811.6 | 0.00858124 | 0.345581 | 1.8134 | 0.0990672 | 0.00015467 | 4.87312e-06 | 3.98086e-06 | 1(Win) | true |
| simdjson (stage-1) | 13642.6 | 0.0218552 | 5832.43ms | 728486 | 2560 | 317104 | 50924.4 | 0.121991 | 0.373294 | 1.97425 | 0.0748896 | 0.000175665 | 0.000181016 | 1.93198e-06 | 2(Loss) | true |

----
### Twitter Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 16520.9 | 0.095875 | 3491.81ms | 466906 | 80 | 53418.8 | 26952.4 | 0.0816052 | 0.311981 | 1.63035 | 0.0987587 | 2.24885e-05 | 9.10247e-06 | 8.54026e-06 | 1(Win) | true |
| simdjson (stage-1) | 13801 | 0.0905209 | 3919.23ms | 466906 | 30 | 25589.4 | 32264.2 | 0.00568194 | 0.366698 | 1.93522 | 0.0728777 | 0.000137715 | 7.85312e-07 | 0 | 2(Loss) | true |

----
### Twitter Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 16485.1 | 0.0119035 | 4377.24ms | 631514 | 4890 | 92478.7 | 36533.6 | 0.038044 | 0.306809 | 1.63181 | 0.0839744 | 1.33713e-05 | 3.80331e-06 | 3.2133e-06 | 1(Win) | true |
| simdjson (stage-1) | 15389.2 | 0.0246209 | 4627.92ms | 631514 | 640 | 59418.2 | 39135.1 | 0.00775298 | 0.328688 | 1.78296 | 0.0659448 | 3.19074e-05 | 8.06593e-07 | 2.30102e-07 | 2(Loss) | true |
