# Json-Performance: Stage-1 Parsing
Just a bit of performance profiling of some JSON libraries (compiled and run on Linux 7.0.0-48-generic using the Clang 24.0.0 compiler).  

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

<p align="left"><a href="./graphs/Linux-Clang/Bool%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Bool%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 2037.78 | 0.110207 | 758.43ms | 905 | 640 | 139.438 | 423.538 | 0.198084 | 2.77909 | 13.3503 | 2.93591 | 0.00118957 | 0.000108771 | 2.76243e-05 | 1(Win) | true |
| simdjson (stage-1) | 1129.93 | 0.0828361 | 803.087ms | 905 | 4890 | 1957.68 | 763.83 | 0.00853656 | 4.78874 | 23.6829 | 5.46851 | 0.00977437 | 8.36073e-05 | 2.35004e-05 | 2(Loss) | true |

----
### Double Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Double%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Double%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 2837.25 | 0.181845 | 770.87ms | 1811 | 80 | 98.0247 | 608.725 | 0.0493076 | 1.94656 | 9.67311 | 2.4677 | 0.00201546 | 7.59249e-05 | 0 | 1(Win) | true |
| simdjson (stage-1) | 1325.95 | 0.0618844 | 840.406ms | 1811 | 160 | 103.96 | 1302.54 | 0.0196769 | 4.0071 | 19.5207 | 4.73219 | 0.00219492 | 6.90226e-05 | 6.90226e-06 | 2(Loss) | true |

----
### Int64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Int64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Int64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 2523.78 | 0.163093 | 763.537ms | 1313 | 80 | 52.3823 | 496.15 | 0.31644 | 2.21688 | 11.0663 | 2.64509 | 0.000809216 | 0.000114242 | 0 | 1(Win) | true |
| simdjson (stage-1) | 1166.12 | 0.102868 | 819.649ms | 1313 | 2560 | 3123.55 | 1073.8 | 0.082219 | 4.59673 | 22.936 | 5.15689 | 0.000777382 | 6.12862e-05 | 1.90404e-05 | 2(Loss) | true |

----
### String Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/String%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/String%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 3555.01 | 0.0714155 | 831.786ms | 4215 | 4890 | 3188.67 | 1130.73 | 0.0367366 | 1.50556 | 7.64864 | 0.95089 | 0.00112215 | 3.58055e-05 | 1.60591e-05 | 1(Win) | true |
| simdjson (stage-1) | 3344.11 | 0.12379 | 839.928ms | 4215 | 320 | 708.522 | 1202.03 | 0.054885 | 1.59579 | 8.29395 | 0.878292 | 0.0012715 | 3.48458e-05 | 2.29834e-05 | 2(Loss) | true |

----
### Uint64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Uint64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Uint64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 2247.7 | 0.460205 | 769.051ms | 1213 | 80 | 448.783 | 514.663 | 0.0509783 | 2.53316 | 11.4839 | 2.69827 | 0.000865622 | 8.24402e-05 | 0 | 1(Win) | true |
| simdjson (stage-1) | 1094.16 | 0.0761116 | 821.519ms | 1213 | 4890 | 3166.41 | 1057.25 | 0.0426603 | 4.8843 | 24.4971 | 5.49959 | 0.00113848 | 8.54748e-05 | 1.65218e-05 | 2(Loss) | true |

----
### Apache Builds Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 16465.5 | 0.042089 | 1273.92ms | 94653 | 80 | 425.937 | 5482.25 | 0.0269123 | 0.315398 | 1.72812 | 0.0888614 | 2.19222e-05 | 2.11298e-06 | 0 | 1(Win) | true |
| simdjson (stage-1) | 13843.8 | 0.0514625 | 1375.65ms | 94653 | 1280 | 14412.8 | 6520.47 | 0.171914 | 0.37372 | 1.79933 | 0.0771978 | 2.05768e-05 | 2.70726e-06 | 7.67606e-07 | 2(Loss) | true |

----
### Apache Builds Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 16466.5 | 0.0484431 | 1457.34ms | 124597 | 2560 | 31283.8 | 7216.18 | 0.00575996 | 0.310954 | 1.76108 | 0.080941 | 1.63715e-05 | 2.48614e-06 | 1.32302e-06 | 1(Win) | true |
| simdjson (stage-1) | 15217.1 | 0.0357591 | 1502.82ms | 124597 | 2560 | 19960.3 | 7808.67 | 0.0184756 | 0.339199 | 1.6338 | 0.0692714 | 1.57257e-05 | 2.22593e-06 | 1.16626e-06 | 2(Loss) | true |

----
### Canada Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 14581.5 | 0.055673 | 7884.1ms | 2251027 | 640 | 4.2996e+06 | 147224 | 0.220996 | 0.344305 | 1.69309 | 0.0767366 | 0.00162379 | 0.024861 | 1.34314e-06 | 1(Win) | true |
| simdjson (stage-1) | 12253.8 | 0.1675 | 9324.66ms | 2251027 | 40 | 3.44439e+06 | 175190 | 0.195082 | 0.416829 | 1.88064 | 0.080645 | 0.00102384 | 0.0247828 | 0.0001208 | 2(Loss) | true |

----
### Canada Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 17770.5 | 0.0797865 | 7564.89ms | 5373214 | 1280 | 6.77547e+07 | 288360 | 0.123069 | 0.283346 | 1.39897 | 0.0539039 | 0.000816788 | 0.0195695 | 8.46405e-05 | 1(Win) | true |
| simdjson (stage-1) | 15721 | 0.0629702 | 8583.07ms | 5373214 | 640 | 2.69625e+07 | 325953 | 0.364308 | 0.325644 | 1.40135 | 0.0578109 | 0.000953738 | 0.0196085 | 0.000122318 | 2(Loss) | true |

----
### CitmCatalog Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 10790.3 | 0.0467564 | 5151.41ms | 500299 | 1280 | 547121 | 44217.7 | 0.164766 | 0.473548 | 2.49422 | 0.124262 | 2.82722e-05 | 1.71538e-05 | 6.90525e-06 | 1(Win) | true |
| simdjson (stage-1) | 9749.12 | 0.110767 | 5664.46ms | 500299 | 40 | 117546 | 48940.1 | 0.0307614 | 0.528769 | 2.56215 | 0.112557 | 4.70719e-05 | 3.5079e-05 | 7.64543e-06 | 2(Loss) | true |

----
### CitmCatalog Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 14349.1 | 0.145853 | 8437.73ms | 1151920 | 4890 | 6.09727e+07 | 76559.4 | 0.210409 | 0.35214 | 1.85038 | 0.0847412 | 0.000650514 | 0.00334822 | 1.33457e-05 | 1(Win) | true |
| simdjson (stage-1) | 14293 | 0.0745286 | 8490.46ms | 1151920 | 80 | 262505 | 76860 | 0.0365896 | 0.360204 | 1.72236 | 0.0731275 | 0.000151378 | 0.00383042 | 7.62857e-06 | 2(Loss) | true |

----
### Discord Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 11526.6 | 0.0754813 | 1190.77ms | 56369 | 1280 | 15862.4 | 4663.8 | 0.124131 | 0.447426 | 2.28727 | 0.115773 | 3.62289e-05 | 5.57155e-06 | 2.28683e-06 | 1(Win) | true |
| simdjson (stage-1) | 10638.4 | 0.0274706 | 1236.29ms | 56369 | 80 | 154.154 | 5053.19 | 0.00618383 | 0.489285 | 2.35606 | 0.103656 | 7.02957e-05 | 7.53961e-06 | 2.43928e-06 | 2(Loss) | true |

----
### Discord Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 13101.4 | 0.0404244 | 1341.14ms | 83958 | 4890 | 29845.6 | 6111.43 | 0.0893178 | 0.391394 | 2.08745 | 0.0969179 | 3.72886e-05 | 2.23356e-06 | 4.04331e-07 | 1(Win) | true |
| simdjson (stage-1) | 12839.7 | 0.0698019 | 1345.52ms | 83958 | 640 | 12126.3 | 6236 | 0.239281 | 0.402934 | 1.95699 | 0.0848401 | 2.30956e-05 | 8.03973e-06 | 6.51367e-06 | 2(Loss) | true |

----
### Github Events Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 18060.9 | 0.0922469 | 1007.91ms | 53331 | 2560 | 17275.3 | 2816.05 | 0.034403 | 0.288565 | 1.51985 | 0.0779848 | 6.68584e-05 | 4.4167e-06 | 1.07671e-06 | 1(Win) | true |
| simdjson (stage-1) | 15694.9 | 0.049774 | 1046.29ms | 53331 | 2560 | 6660.19 | 3240.56 | 0.300569 | 0.328297 | 1.54766 | 0.0662842 | 5.63037e-05 | 2.65148e-06 | 7.17805e-07 | 2(Loss) | true |

----
### Github Events Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 16747.8 | 0.213488 | 1105ms | 65103 | 40 | 2505.48 | 3707.18 | 0.0267428 | 0.311222 | 1.64846 | 0.0748353 | 3.07206e-05 | 6.52812e-06 | 5.3761e-06 | 1(Win) | true |
| simdjson (stage-1) | 16470 | 0.131504 | 1101.08ms | 65103 | 30 | 737.252 | 3769.7 | 0.21267 | 0.316549 | 1.48634 | 0.0631 | 4.60808e-05 | 6.14411e-06 | 2.04804e-06 | 2(Loss) | true |

----
### Google Maps Response Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 10483.8 | 0.21319 | 825.613ms | 11812 | 40 | 209.897 | 1074.5 | 0 | 0.511207 | 2.4967 | 0.127836 | 8.46597e-05 | 1.05825e-05 | 0 | 1(Win) | true |
| simdjson (stage-1) | 9677.35 | 0.0565331 | 835.099ms | 11812 | 80 | 34.6441 | 1164.04 | 0.0633972 | 0.551417 | 2.57264 | 0.116746 | 0.000110058 | 6.34948e-06 | 2.11649e-06 | 2(Loss) | true |

----
### Google Maps Response Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 14527.7 | 0.0703656 | 894.663ms | 25388 | 4890 | 6724.97 | 1666.6 | 0.235808 | 0.36066 | 1.88491 | 0.0880339 | 4.8813e-05 | 5.12295e-06 | 4.75242e-07 | 1(Win) | true |
| simdjson (stage-1) | 14159 | 0.0602018 | 891.715ms | 25388 | 30 | 31.7931 | 1710 | 0.0175408 | 0.37321 | 1.76067 | 0.0767292 | 3.93887e-05 | 6.56478e-06 | 0 | 2(Loss) | true |

----
### Instruments Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 11424.3 | 0.0429738 | 1629.06ms | 108313 | 4890 | 73828.3 | 9041.76 | 0.105898 | 0.451091 | 2.36368 | 0.118481 | 1.89993e-05 | 4.80883e-06 | 2.8566e-06 | 1(Win) | true |
| simdjson (stage-1) | 10235.6 | 0.0398415 | 1736.07ms | 108313 | 4890 | 79053 | 10091.8 | 0.050554 | 0.502958 | 2.44249 | 0.108897 | 3.53384e-05 | 4.17445e-06 | 2.02964e-06 | 2(Loss) | true |

----
### Instruments Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 13459.7 | 0.0848989 | 2023.39ms | 183677 | 320 | 39065.7 | 13014.3 | 0.0513594 | 0.376501 | 2.04052 | 0.0940129 | 2.56394e-05 | 5.81864e-06 | 4.6447e-06 | 1(Win) | true |
| simdjson (stage-1) | 13179.3 | 0.0664242 | 2067.57ms | 183677 | 160 | 12470.8 | 13291.1 | 0.062581 | 0.391939 | 1.91194 | 0.0823457 | 2.52822e-05 | 1.42914e-06 | 1.70136e-07 | 2(Loss) | true |

----
### Marine IK Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 8928.07 | 0.448251 | 5210.98ms | 1834197 | 320 | 2.46813e+08 | 195924 | 0.109021 | 0.571637 | 2.86512 | 0.136892 | 0.00179628 | 0.0377185 | 9.27211e-05 | 1(Win) | true |
| simdjson (stage-1) | 7192.32 | 0.356875 | 6493.62ms | 1834197 | 320 | 2.41067e+08 | 243208 | 0.245705 | 0.716011 | 3.07998 | 0.152979 | 0.00410042 | 0.0376412 | 8.83084e-05 | 2(Loss) | true |

----
### Marine IK Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 15334 | 0.305691 | 6008.54ms | 7351818 | 160 | 3.1258e+08 | 457233 | 0.134004 | 0.329582 | 1.6144 | 0.0669809 | 0.00122991 | 0.0211738 | 1.86859e-06 | 1(Win) | true |
| simdjson (stage-1) | 14230 | 0.575177 | 6513.28ms | 7351818 | 40 | 3.21249e+08 | 492708 | 0.113014 | 0.36152 | 1.57423 | 0.0660411 | 0.00104777 | 0.0211905 | 7.58724e-05 | 2(Loss) | true |

----
### Mesh Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 12693.3 | 0.0838748 | 5577.82ms | 650573 | 80 | 134460 | 48878.8 | 0.074006 | 0.399293 | 2.14171 | 0.09784 | 0.000206472 | 0.000198056 | 6.76327e-06 | 1(Win) | true |
| simdjson (stage-1) | 10449.8 | 0.140621 | 6764.23ms | 650573 | 40 | 278826 | 59372.8 | 0.05541 | 0.491983 | 2.39742 | 0.116729 | 8.70771e-05 | 0.000804867 | 5.80258e-06 | 2(Loss) | true |

----
### Mesh Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 14833.4 | 0.0976271 | 7624.38ms | 1066167 | 2560 | 1.14644e+07 | 68546.5 | 0.243592 | 0.341636 | 1.89509 | 0.0770734 | 3.5933e-05 | 0.00394619 | 2.3399e-05 | 1(Win) | true |
| simdjson (stage-1) | 13072.8 | 0.172198 | 8544.55ms | 1066167 | 2560 | 4.59206e+07 | 77777.8 | 0.311621 | 0.389685 | 1.89121 | 0.0809799 | 5.05447e-05 | 0.00427008 | 1.77282e-05 | 2(Loss) | true |

----
### Semantic Scholar Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 11271.7 | 0.0479453 | 9358.41ms | 8588350 | 640 | 7.76806e+07 | 726641 | 0.141389 | 0.450015 | 1.52109 | 0.075113 | 0.00612316 | 0.0208671 | 0.000199956 | 1(Win) | true |
| simdjson (stage-1) | 10352.3 | 0.1372 | 5059.65ms | 8588350 | 40 | 4.71324e+07 | 791178 | 0.276713 | 0.494303 | 1.51441 | 0.0633538 | 0.00627036 | 0.0208887 | 0.00024271 | 2(Loss) | true |

----
### Semantic Scholar Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 11500 | 0.162924 | 5488.58ms | 10377903 | 320 | 6.2914e+08 | 860624 | 0.152174 | 0.440998 | 1.63456 | 0.0718483 | 0.00456623 | 0.0199778 | 0.000199426 | 1(Win) | true |
| simdjson (stage-1) | 11415.4 | 0.175979 | 5544.05ms | 10377903 | 320 | 7.4492e+08 | 867002 | 0.301579 | 0.447375 | 1.44474 | 0.0600498 | 0.00469968 | 0.0199796 | 0.000209087 | 2(Loss) | true |

----
### Twitter Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 16060.4 | 0.032175 | 3508.23ms | 466906 | 4890 | 389128 | 27725.1 | 0.0945823 | 0.315562 | 1.69443 | 0.0858289 | 2.29659e-05 | 4.33564e-06 | 2.81363e-06 | 1(Win) | true |
| simdjson (stage-1) | 14066 | 0.110816 | 3857.5ms | 466906 | 80 | 98448.7 | 31656.2 | 0.103879 | 0.359568 | 1.7282 | 0.0739293 | 5.3303e-05 | 9.63791e-07 | 4.0158e-07 | 2(Loss) | true |

----
### Twitter Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 15747.1 | 0.0422857 | 4564.39ms | 631514 | 2560 | 669564 | 38245.7 | 0.00886413 | 0.320521 | 1.73251 | 0.0784924 | 2.72139e-05 | 6.39398e-06 | 3.94328e-06 | 1(Win) | true |
| simdjson (stage-1) | 15474.1 | 0.0172331 | 4629.27ms | 631514 | 4890 | 219984 | 38920.5 | 0.0150997 | 0.328753 | 1.57855 | 0.0666621 | 2.25744e-05 | 2.45814e-06 | 2.09417e-06 | 2(Loss) | true |

----
### Update Center Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 16117.3 | 0.0293675 | 3886.64ms | 532959 | 2560 | 219573 | 31535.7 | 0.221723 | 0.314518 | 1.6677 | 0.0846313 | 1.37367e-05 | 3.30701e-06 | 2.92515e-06 | 1(Win) | true |
| simdjson (stage-1) | 14359.2 | 0.151286 | 4277.41ms | 532959 | 80 | 229411 | 35396.7 | 0.170523 | 0.355711 | 1.71642 | 0.0728481 | 2.11555e-05 | 9.31122e-06 | 5.79313e-06 | 2(Loss) | true |

----
### Update Center Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 15831.7 | 0.0449855 | 4987.05ms | 704785 | 1280 | 466890 | 42455.1 | 0.0343241 | 0.320572 | 1.73033 | 0.0784694 | 1.79875e-05 | 3.83428e-06 | 1.16724e-06 | 1(Win) | true |
| simdjson (stage-1) | 15542.7 | 0.0379484 | 5052.82ms | 704785 | 1280 | 344711 | 43244.4 | 0.0280824 | 0.329444 | 1.58541 | 0.0666644 | 1.67615e-05 | 9.73258e-06 | 5.19884e-06 | 2(Loss) | true |
