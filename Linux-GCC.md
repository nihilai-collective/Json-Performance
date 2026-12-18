# Json-Performance: Stage-1 Parsing
Just a bit of performance profiling of some JSON libraries (compiled and run on Linux 7.0.0-48-generic using the GCC 16.2.1 compiler).  

Latest results: (Dec 22, 2026)
#### Here are the commits we used:
----
| Jsonifier: [ad1b8ad](https://github.com/nihilai-collective/Jsonifier/commit/ad1b8ad)  
| simdjson: [6cf2a125c](https://github.com/simdjson/simdjson/commit/6cf2a125c)  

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
### Bool Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Bool%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Bool%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 2204.92 | 0.409809 | 753.693ms | 905 | 320 | 823.425 | 391.431 | 0.700798 | 2.56604 | 11.8044 | 2.71381 | 0.00122238 | 0.000100138 | 1.38122e-05 | 1(Win) | true |
| simdjson (stage-1) | 1070.57 | 0.107713 | 814.876ms | 905 | 4890 | 3687.35 | 806.185 | 0.0979152 | 5.05556 | 28.189 | 6.00442 | 0.00115649 | 0.000115694 | 2.48562e-05 | 2(Loss) | true |

----
### Double Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Double%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Double%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 3215.6 | 0.11911 | 766.423ms | 1811 | 4890 | 2001.33 | 537.102 | 0.0174369 | 1.74404 | 8.90061 | 2.35671 | 0.000599156 | 0.000123422 | 4.34744e-05 | 1(Win) | true |
| simdjson (stage-1) | 1300.95 | 0.059878 | 845.57ms | 1811 | 40 | 25.2763 | 1327.58 | 0.063439 | 4.08691 | 20.8542 | 4.9608 | 0.000924903 | 9.66317e-05 | 0 | 2(Loss) | true |

----
### Int64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Int64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Int64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 2834.45 | 0.126125 | 757.881ms | 1313 | 4890 | 1518.1 | 441.77 | 0.355074 | 1.99442 | 10.0008 | 2.492 | 0.000841826 | 0.000109025 | 2.92809e-05 | 1(Win) | true |
| simdjson (stage-1) | 1218.01 | 0.124907 | 815.015ms | 1313 | 2560 | 4221.28 | 1028.05 | 0.219594 | 4.37265 | 24.917 | 5.6885 | 0.00114986 | 0.00011216 | 2.14204e-05 | 2(Loss) | true |

----
### String Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/String%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/String%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 2932.28 | 0.100207 | 864.318ms | 4215 | 2560 | 4830.78 | 1370.86 | 0.0187177 | 1.80777 | 9.27378 | 1.1312 | 0.00183673 | 3.23436e-05 | 3.15095e-06 | 1(Win) | true |
| simdjson (stage-1) | 2808.78 | 0.0347276 | 861.4ms | 4215 | 320 | 79.0423 | 1431.13 | 0.0523786 | 1.88768 | 9.9153 | 0.932859 | 0.00136862 | 3.78114e-05 | 2.2242e-06 | 2(Loss) | true |

----
### Uint64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Uint64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Uint64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 2633.07 | 0.169996 | 757.25ms | 1213 | 320 | 178.494 | 439.337 | 0.141036 | 2.14505 | 10.3306 | 2.53256 | 0.00086047 | 0.000113355 | 3.09151e-05 | 1(Win) | true |
| simdjson (stage-1) | 1170.58 | 0.0347344 | 806.156ms | 1213 | 2560 | 301.635 | 988.238 | 0.133148 | 4.60921 | 26.6414 | 5.99258 | 0.00123113 | 0.000103372 | 1.80338e-05 | 2(Loss) | true |

----
### Apache Builds Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 16462 | 0.0501432 | 1271.92ms | 94653 | 40 | 302.404 | 5483.43 | 0.0092695 | 0.315313 | 1.66922 | 0.0732887 | 2.11298e-05 | 1.05649e-06 | 0 | 1(Win) | true |
| simdjson (stage-1) | 13227.2 | 0.0718783 | 1407.99ms | 94653 | 640 | 15399.7 | 6824.45 | 0.0553006 | 0.391314 | 1.96808 | 0.0771767 | 2.47285e-05 | 1.45267e-06 | 1.48569e-07 | 2(Loss) | true |

----
### Apache Builds Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 16743.2 | 0.0251642 | 1442.02ms | 124597 | 160 | 510.299 | 7096.91 | 0.0138284 | 0.30959 | 1.65786 | 0.0653788 | 1.74061e-05 | 3.16019e-06 | 2.00647e-06 | 1(Win) | true |
| simdjson (stage-1) | 14956.9 | 0.0288764 | 1519.19ms | 124597 | 40 | 210.512 | 7944.48 | 0.00241252 | 0.346288 | 1.79638 | 0.0692553 | 1.78576e-05 | 1.80582e-06 | 0 | 2(Loss) | true |

----
### Canada Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 15314.8 | 0.0800941 | 7571.44ms | 2251027 | 2560 | 3.22688e+07 | 140175 | 0.058964 | 0.330315 | 1.66043 | 0.0767366 | 0.00149948 | 0.0247907 | 8.49166e-05 | 1(Win) | true |
| simdjson (stage-1) | 11736.9 | 0.0905619 | 9785.48ms | 2251027 | 2560 | 7.02401e+07 | 182906 | 0.20296 | 0.434463 | 2.05501 | 0.0806477 | 0.00142431 | 0.0244291 | 9.19946e-05 | 2(Loss) | true |

----
### Canada Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 18646 | 0.151352 | 7211.19ms | 5373214 | 640 | 1.10727e+08 | 274820 | 0.0860872 | 0.271171 | 1.3107 | 0.0539037 | 0.00083042 | 0.019566 | 9.81169e-05 | 1(Win) | true |
| simdjson (stage-1) | 15250 | 0.0837396 | 8825.47ms | 5373214 | 1280 | 1.01344e+08 | 336019 | 0.106862 | 0.331976 | 1.55291 | 0.057812 | 0.000651412 | 0.0196027 | 9.06172e-05 | 2(Loss) | true |

----
### CitmCatalog Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 10492.1 | 0.0213952 | 5274.11ms | 500299 | 4890 | 462885 | 45474.3 | 0.139101 | 0.485573 | 2.45457 | 0.108643 | 8.16322e-06 | 1.39659e-05 | 9.12828e-06 | 1(Win) | true |
| simdjson (stage-1) | 9773.28 | 0.0675465 | 5606.31ms | 500299 | 640 | 695929 | 48819.1 | 0.0337841 | 0.518365 | 2.75547 | 0.112563 | 2.58096e-05 | 6.45583e-05 | 8.4106e-06 | 2(Loss) | true |

----
### CitmCatalog Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 15537.5 | 0.0910834 | 8030.26ms | 1151920 | 40 | 165890 | 70703.5 | 0.152694 | 0.331433 | 1.74787 | 0.0692141 | 0.000275714 | 0.00362738 | 2.20067e-05 | 1(Win) | true |
| simdjson (stage-1) | 13299.2 | 0.105443 | 9232.8ms | 1151920 | 40 | 303449 | 82603.1 | 0.525712 | 0.38712 | 1.88921 | 0.0731319 | 0.000451182 | 0.00317055 | 3.23373e-06 | 2(Loss) | true |

----
### Discord Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 11535.9 | 0.452364 | 1215.43ms | 56369 | 40 | 17775.1 | 4660.02 | 0.422916 | 0.44903 | 2.24444 | 0.0990797 | 3.81415e-05 | 1.95143e-05 | 1.68532e-05 | 1(Win) | true |
| simdjson (stage-1) | 10612.8 | 0.0509664 | 1231.29ms | 56369 | 40 | 266.592 | 5065.35 | 0.0121757 | 0.489466 | 2.54422 | 0.103053 | 0.000105998 | 1.37487e-05 | 7.53961e-06 | 2(Loss) | true |

----
### Discord Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 13519.2 | 0.16969 | 1320.21ms | 83958 | 4890 | 493905 | 5922.59 | 0.0410097 | 0.380997 | 1.99886 | 0.0805284 | 4.46908e-05 | 4.50366e-06 | 1.63925e-06 | 1(Win) | true |
| simdjson (stage-1) | 12296.7 | 0.0310026 | 1380.34ms | 83958 | 160 | 652.03 | 6511.41 | 0.0119008 | 0.421751 | 2.13669 | 0.0844589 | 5.54593e-05 | 7.4442e-06 | 5.35982e-06 | 2(Loss) | true |

----
### Github Events Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 18883.8 | 0.0595111 | 990.407ms | 53331 | 4890 | 12562.8 | 2693.34 | 0.0399837 | 0.27668 | 1.46337 | 0.0645404 | 3.62247e-05 | 4.43654e-06 | 1.2769e-06 | 1(Win) | true |
| simdjson (stage-1) | 15627 | 0.102207 | 1047.65ms | 53331 | 640 | 7081.83 | 3254.65 | 0.0154563 | 0.333538 | 1.69684 | 0.0652154 | 3.82927e-05 | 3.69157e-06 | 1.11333e-06 | 2(Loss) | true |

----
### Github Events Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 17002.8 | 0.0796716 | 1087.97ms | 65103 | 640 | 5416.84 | 3651.57 | 0.224867 | 0.306626 | 1.54982 | 0.0610264 | 5.6929e-05 | 5.6161e-06 | 3.55206e-06 | 1(Win) | true |
| simdjson (stage-1) | 15567.5 | 0.0774791 | 1119.74ms | 65103 | 1280 | 12222.1 | 3988.26 | 0.0109489 | 0.331916 | 1.63539 | 0.0622553 | 3.12966e-05 | 3.74407e-06 | 2.04004e-06 | 2(Loss) | true |

----
### Google Maps Response Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 10353.9 | 0.111926 | 822.289ms | 11812 | 160 | 237.257 | 1087.97 | 0.0585608 | 0.517305 | 2.45733 | 0.112343 | 8.46597e-05 | 9.52421e-06 | 0 | 1(Win) | true |
| simdjson (stage-1) | 9637.27 | 0.0922691 | 833.03ms | 11812 | 2560 | 2977.77 | 1168.88 | 0.105392 | 0.550149 | 2.76685 | 0.117169 | 0.000104899 | 8.89588e-06 | 9.25965e-07 | 2(Loss) | true |

----
### Google Maps Response Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 15257.6 | 0.0632321 | 878.335ms | 25388 | 4890 | 4923.41 | 1586.87 | 0.00547785 | 0.346819 | 1.78521 | 0.0724753 | 4.05889e-05 | 7.12057e-06 | 1.63515e-06 | 1(Win) | true |
| simdjson (stage-1) | 13495.7 | 0.0485078 | 897.835ms | 25388 | 160 | 121.174 | 1794.04 | 0.0212464 | 0.390516 | 1.93068 | 0.0769261 | 4.5297e-05 | 1.40322e-05 | 6.40066e-06 | 2(Loss) | true |

----
### Instruments Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 11247 | 0.0332868 | 1640.52ms | 108313 | 2560 | 23926.2 | 9184.25 | 0.0434106 | 0.458107 | 2.3206 | 0.102878 | 1.90529e-05 | 3.9166e-06 | 2.41632e-06 | 1(Win) | true |
| simdjson (stage-1) | 10375.5 | 0.103583 | 1728.07ms | 108313 | 640 | 68061 | 9955.72 | 0.0456188 | 0.496867 | 2.62401 | 0.109027 | 3.98007e-05 | 2.72647e-06 | 1.35602e-06 | 2(Loss) | true |

----
### Instruments Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 13905.8 | 0.141638 | 1987.38ms | 183677 | 160 | 50933.2 | 12596.8 | 0.487058 | 0.368476 | 1.94634 | 0.078404 | 6.15891e-05 | 3.6409e-06 | 2.92633e-06 | 1(Win) | true |
| simdjson (stage-1) | 12551.2 | 0.0359056 | 2124.39ms | 183677 | 2560 | 64284.4 | 13956.3 | 0.00809939 | 0.406163 | 2.08704 | 0.0823512 | 2.94292e-05 | 3.38995e-06 | 2.52226e-06 | 2(Loss) | true |

----
### Marine IK Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 9085.68 | 0.0482452 | 5159.04ms | 1834197 | 640 | 5.52161e+06 | 192526 | 0.0352532 | 0.565892 | 2.85319 | 0.128732 | 0.000993999 | 0.0377008 | 8.66072e-05 | 1(Win) | true |
| simdjson (stage-1) | 7060.63 | 0.0553045 | 6441.89ms | 1834197 | 30 | 563181 | 247744 | 0.0158118 | 0.715433 | 3.25512 | 0.160354 | 0.00439311 | 0.0376782 | 6.5242e-06 | 2(Loss) | true |

----
### Marine IK Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 16425.2 | 0.0999466 | 5526.06ms | 7351818 | 160 | 2.91221e+07 | 426858 | 0.370443 | 0.310052 | 1.52332 | 0.0621342 | 0.00109531 | 0.0211313 | 0.000107494 | 1(Win) | true |
| simdjson (stage-1) | 14118.2 | 0.0616865 | 6416.4ms | 7351818 | 320 | 3.00303e+07 | 496609 | 0.118134 | 0.359975 | 1.73402 | 0.066042 | 0.000819098 | 0.021193 | 0.000114142 | 2(Loss) | true |

----
### Mesh Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 12870.8 | 0.0181087 | 5547.31ms | 650573 | 4890 | 372617 | 48204.8 | 0.0721802 | 0.397055 | 2.12353 | 0.0978338 | 3.49731e-05 | 0.000591413 | 1.1947e-05 | 1(Win) | true |
| simdjson (stage-1) | 9436.5 | 0.0553831 | 7289.28ms | 650573 | 160 | 212151 | 65748.4 | 0.0832406 | 0.545573 | 2.58155 | 0.12613 | 0.000184779 | 0.00126081 | 7.75278e-06 | 2(Loss) | true |

----
### Mesh Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 14982.8 | 0.0447347 | 7549.92ms | 1066167 | 640 | 589841 | 67862.9 | 0.0896133 | 0.340735 | 1.81966 | 0.0770659 | 3.55347e-05 | 0.00307868 | 7.63981e-06 | 1(Win) | true |
| simdjson (stage-1) | 12932.1 | 0.0423011 | 8592.03ms | 1066167 | 4890 | 5.40913e+06 | 78624.4 | 0.100063 | 0.394342 | 2.06188 | 0.0809846 | 3.93231e-05 | 0.0028833 | 1.96294e-05 | 2(Loss) | true |

----
### Semantic Scholar Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 11596.2 | 0.132774 | 9064.84ms | 8588350 | 160 | 1.40713e+08 | 706309 | 0.0845271 | 0.436839 | 1.46474 | 0.0649469 | 0.00610712 | 0.0208653 | 0.000137198 | 1(Win) | true |
| simdjson (stage-1) | 10512.1 | 0.0579229 | 10039.5ms | 8588350 | 640 | 1.30354e+08 | 779151 | 2.90781e-05 | 0.485938 | 1.64888 | 0.0630803 | 0.00583981 | 0.0208855 | 0.000140652 | 2(Loss) | true |

----
### Semantic Scholar Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 12536.2 | 0.0797734 | 5024.42ms | 10377903 | 320 | 1.26927e+08 | 789484 | 0.121152 | 0.406437 | 1.53549 | 0.0607427 | 0.00447228 | 0.0199688 | 0.000202756 | 1(Win) | true |
| simdjson (stage-1) | 11512.9 | 0.121714 | 5494.32ms | 10377903 | 320 | 3.50334e+08 | 859655 | 0.0787769 | 0.444591 | 1.58171 | 0.0598409 | 0.0043853 | 0.0199788 | 0.00018016 | 2(Loss) | true |

----
### Twitter Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 16551.1 | 0.0386017 | 3420.66ms | 466906 | 1280 | 138047 | 26903.1 | 0.095602 | 0.306897 | 1.64092 | 0.0716376 | 6.22114e-06 | 4.7286e-06 | 3.8903e-06 | 1(Win) | true |
| simdjson (stage-1) | 14020.6 | 0.0178069 | 3900.29ms | 466906 | 4890 | 156391 | 31758.7 | 0.0830442 | 0.362034 | 1.88563 | 0.0728798 | 2.6023e-05 | 2.43258e-06 | 1.8413e-06 | 2(Loss) | true |

----
### Twitter Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 16200.4 | 0.0318777 | 4453.37ms | 631514 | 1280 | 179763 | 37175.6 | 0.229058 | 0.315911 | 1.63412 | 0.0640731 | 1.48143e-05 | 2.50267e-06 | 2.06473e-06 | 1(Win) | true |
| simdjson (stage-1) | 14751.7 | 0.269791 | 4825.64ms | 631514 | 2560 | 3.10582e+07 | 40826.3 | 0.00415267 | 0.346791 | 1.73405 | 0.0659463 | 3.63951e-05 | 1.04764e-05 | 6.73419e-06 | 2(Loss) | true |

----
### Update Center Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 16814 | 0.101553 | 3742.56ms | 532959 | 160 | 150782 | 30228.9 | 0.177371 | 0.301857 | 1.60804 | 0.0705627 | 1.23133e-05 | 1.99359e-06 | 8.32616e-07 | 1(Win) | true |
| simdjson (stage-1) | 13739.8 | 0.0222249 | 4445.99ms | 532959 | 4890 | 330535 | 36992.5 | 0.0560249 | 0.371251 | 1.87541 | 0.0728218 | 1.51111e-05 | 1.93042e-06 | 1.50566e-06 | 2(Loss) | true |

----
### Update Center Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 16372.7 | 0.0276656 | 4834.27ms | 704785 | 2560 | 330212 | 41052.2 | 0.131187 | 0.31064 | 1.62664 | 0.0640394 | 5.62117e-06 | 9.98088e-06 | 6.63489e-06 | 1(Win) | true |
| simdjson (stage-1) | 14503.8 | 0.0731855 | 5314.22ms | 704785 | 320 | 368085 | 46341.9 | 0.219586 | 0.347935 | 1.74138 | 0.0666516 | 3.63453e-05 | 5.90606e-06 | 1.17944e-06 | 2(Loss) | true |
