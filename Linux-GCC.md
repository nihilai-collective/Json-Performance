# Json-Performance: Stage-1 Parsing (AVX512, Intel)
Just a bit of performance profiling of some JSON libraries (compiled and run on Linux 7.0.0-1021-aws using the GCC 16.0.1 compiler).  

Latest results: (Dec 25, 2026)
#### Here are the commits we used:
----
| Jsonifier: [4b90ac0](https://github.com/nihilai-collective/Jsonifier/commit/4b90ac0)  
| simdjson: [75070390e](https://github.com/simdjson/simdjson/commit/75070390e)  

#### How We Benchmarked & What We Tested

| Library | Active Implementation |
| :--- | :--- |
| **Jsonifier (stage-1)** | `AVX512` |
| **simdjson (stage-1)** | `icelake` |

> Each library picks its own instruction-set implementation at build or run time, and these are the ones that produced the results below.

> **Sampling (Intel(R) Xeon(R) 6975P-C-AVX512):**  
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
| Jsonifier (stage-1) | 1300.04 | 0.257629 | 8109.06ms | 905 | 640 | 1872.21 | 663.884 | 0.0348207 | 3.41125 | 13.4972 | 2.71713 | 0.00688709 | 0 | 0 | 1(Win) | true |
| simdjson (stage-1) | 570.675 | 2.30588 | 8177.56ms | 905 | 160 | 194586 | 1512.38 | 0.680518 | 7.03628 | 30.4144 | 6.22762 | 0.00844613 | 0 | 0 | 2(Loss) | true |

----
### Double Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Double%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Double%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1783.06 | 0.297866 | 8179.79ms | 1811 | 160 | 1331.89 | 968.619 | 0.0548161 | 2.3629 | 10.2468 | 2.35837 | 0.0036651 | 0 | 0 | 1(Win) | true |
| simdjson (stage-1) | 709.624 | 1.43368 | 8211.48ms | 1811 | 640 | 779229 | 2433.83 | 0.118371 | 5.39965 | 25.7355 | 5.42132 | 0.00370652 | 0 | 0 | 2(Loss) | true |

----
### Int64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Int64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Int64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1532.75 | 0.28451 | 8171.09ms | 1313 | 320 | 1728.75 | 816.947 | 0.520944 | 2.80686 | 11.4783 | 2.49429 | 0.00427694 | 0 | 0 | 1(Win) | true |
| simdjson (stage-1) | 621.475 | 0.95483 | 8197.17ms | 1313 | 2560 | 947488 | 2014.84 | 0.000523462 | 6.19755 | 29.783 | 5.91242 | 0.00505551 | 0 | 0 | 2(Loss) | true |

----
### String Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/String%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/String%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1773.35 | 0.453387 | 8178.97ms | 4215 | 2560 | 270387 | 2266.75 | 0.40915 | 2.20451 | 8.08707 | 0.988375 | 0.00259119 | 0 | 0 | 1(Win) | true |
| simdjson (stage-1) | 1717.66 | 0.698326 | 8208.07ms | 4215 | 1280 | 341858 | 2340.24 | 0.0523177 | 2.25976 | 8.19715 | 0.923845 | 0.00348903 | 0 | 0 | 2(Loss) | true |

----
### Uint64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Uint64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Uint64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1459.24 | 0.269477 | 8147.98ms | 1213 | 320 | 1460.36 | 792.744 | 0.684252 | 2.98214 | 11.8475 | 2.53504 | 0.00499279 | 0 | 0 | 1(Win) | true |
| simdjson (stage-1) | 615.575 | 1.05977 | 8171.65ms | 1213 | 1280 | 507680 | 1879.23 | 0.59862 | 6.37567 | 31.9909 | 6.3174 | 0.00802504 | 0 | 0 | 2(Loss) | true |

----
### Apache Builds Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 20702.2 | 0.42875 | 8287.98ms | 94653 | 2560 | 894715 | 4360.32 | 0.142268 | 0.183062 | 0.747826 | 0.0319378 | 6.36577e-05 | 0 | 0 | 1(Win) | true |
| simdjson (stage-1) | 14450.4 | 0.386162 | 8417.95ms | 94653 | 1280 | 744828 | 6246.75 | 0.244329 | 0.261202 | 0.949331 | 0.047521 | 0.000137047 | 0 | 0 | 2(Loss) | true |

----
### Apache Builds Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 17174.3 | 0.0420925 | 8426.28ms | 124597 | 40 | 339.256 | 6918.77 | 0.135077 | 0.220895 | 0.816745 | 0.0317423 | 4.81553e-05 | 0 | 0 | 1(Win) | true |
| simdjson (stage-1) | 13303.4 | 0.211526 | 8472.61ms | 124597 | 2560 | 913814 | 8931.95 | 0.194085 | 0.281061 | 0.948041 | 0.0473287 | 0.000120862 | 0 | 0 | 2(Loss) | true |

----
### Canada Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 17223.5 | 0.143723 | 7680.47ms | 2251027 | 1280 | 4.10755e+07 | 124641 | 0.138651 | 0.21248 | 0.742379 | 0.03128 | 3.74482e-06 | 0 | 0 | 1(Win) | true |
| simdjson (stage-1) | 12972.9 | 0.120573 | 8699.6ms | 2251027 | 1280 | 5.09569e+07 | 165480 | 0.0761057 | 0.28224 | 0.945538 | 0.0469084 | 4.29075e-06 | 0 | 0 | 2(Loss) | true |

----
### Canada Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 16236.3 | 0.124233 | 6287.7ms | 5373214 | 640 | 9.83903e+07 | 315608 | 0.13175 | 0.223591 | 0.81258 | 0.0312624 | 1.76483e-06 | 0 | 0 | 1(Win) | true |
| simdjson (stage-1) | 12978.9 | 0.161743 | 7266.84ms | 5373214 | 320 | 1.30494e+08 | 394816 | 0.0193474 | 0.280818 | 0.945405 | 0.046889 | 1.85992e-06 | 0 | 0 | 2(Loss) | true |

----
### CitmCatalog Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 18719.8 | 0.120374 | 9367.6ms | 500299 | 2560 | 2.40967e+06 | 25487.5 | 0.567876 | 0.197607 | 0.83235 | 0.0415852 | 5.38186e-05 | 0 | 0 | 1(Win) | true |
| simdjson (stage-1) | 12304.9 | 0.326265 | 5046.25ms | 500299 | 160 | 2.56074e+06 | 38775 | 0.0493796 | 0.299037 | 1.00745 | 0.0572219 | 0.000458438 | 0 | 0 | 2(Loss) | true |

----
### CitmCatalog Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 17102.9 | 0.202845 | 5756.37ms | 1151920 | 1280 | 2.17291e+07 | 64232.2 | 0.0524092 | 0.214513 | 0.812893 | 0.0313035 | 7.88697e-06 | 0 | 0 | 1(Win) | true |
| simdjson (stage-1) | 14108.3 | 0.138439 | 6084.95ms | 1151920 | 1280 | 1.48739e+07 | 77866 | 0.188655 | 0.25922 | 0.94573 | 0.0469391 | 7.31998e-06 | 0 | 0 | 2(Loss) | true |

----
### Discord Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 18840.6 | 0.482235 | 8229.46ms | 56369 | 80 | 15146 | 2853.29 | 0.440461 | 0.206556 | 0.802622 | 0.0368642 | 8.91447e-05 | 0 | 0 | 1(Win) | true |
| simdjson (stage-1) | 12421.8 | 0.415371 | 8323.16ms | 56369 | 2560 | 827223 | 4327.68 | 0.393242 | 0.304671 | 0.987707 | 0.0525645 | 0.000173106 | 0 | 0 | 2(Loss) | true |

----
### Discord Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 17344.3 | 0.50517 | 8290.45ms | 83958 | 1280 | 696135 | 4616.41 | 0.713872 | 0.218567 | 0.826199 | 0.0320161 | 8.38403e-05 | 0 | 0 | 1(Win) | true |
| simdjson (stage-1) | 14220.1 | 0.517552 | 8362.5ms | 83958 | 1280 | 1.08702e+06 | 5630.65 | 0.180229 | 0.264846 | 0.954453 | 0.0476667 | 0.000169039 | 0 | 0 | 2(Loss) | true |

----
### Github Events Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 18440.2 | 0.588976 | 8220.64ms | 53331 | 2560 | 675561 | 2758.13 | 1.03172 | 0.208583 | 0.76689 | 0.0329265 | 9.47209e-05 | 0 | 0 | 1(Win) | true |
| simdjson (stage-1) | 12581.6 | 0.737002 | 8318.04ms | 53331 | 1280 | 1.13615e+06 | 4042.45 | 1.86543 | 0.298442 | 0.926722 | 0.0452646 | 0.000260563 | 0 | 0 | 2(Loss) | true |

----
### Github Events Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 16651.7 | 0.555268 | 8258.29ms | 65103 | 1280 | 548655 | 3728.57 | 0.181931 | 0.228736 | 0.82964 | 0.0322875 | 0.000152871 | 0 | 0 | 1(Win) | true |
| simdjson (stage-1) | 14084.9 | 0.406259 | 8308.9ms | 65103 | 2560 | 820996 | 4408.06 | 0.334828 | 0.269185 | 0.92839 | 0.0452361 | 0.000374095 | 0 | 0 | 2(Loss) | true |

----
### Google Maps Response Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 15820.2 | 1.31324 | 8129.42ms | 11812 | 40 | 3497.59 | 712.05 | 0.658048 | 0.280422 | 0.860481 | 0.0462242 | 0.000423298 | 0 | 0 | 1(Win) | true |
| simdjson (stage-1) | 11283.4 | 0.988432 | 8102.15ms | 11812 | 40 | 3895.11 | 998.35 | 0.0216978 | 0.371565 | 1.04335 | 0.0625635 | 0.000592618 | 0 | 0 | 2(Loss) | true |

----
### Google Maps Response Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 15408 | 1.01042 | 8153.68ms | 25388 | 1280 | 322684 | 1571.39 | 0.0297717 | 0.258194 | 0.828581 | 0.0336774 | 0.000236824 | 0 | 0 | 1(Win) | true |
| simdjson (stage-1) | 11965.1 | 0.863001 | 8197.32ms | 25388 | 1280 | 390352 | 2023.54 | 0.402598 | 0.325844 | 0.964393 | 0.0497875 | 0.000315879 | 0 | 0 | 2(Loss) | true |

----
### Instruments Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 19862.5 | 0.333033 | 8329.41ms | 108313 | 40 | 11998.6 | 5200.52 | 0.10069 | 0.191933 | 0.803625 | 0.0384441 | 5.5395e-05 | 0 | 0 | 1(Win) | true |
| simdjson (stage-1) | 13690 | 0.224569 | 8445.43ms | 108313 | 2560 | 735011 | 7545.32 | 0.0120743 | 0.274287 | 0.989392 | 0.0541395 | 0.000141567 | 0 | 0 | 2(Loss) | true |

----
### Instruments Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 17074 | 0.191415 | 8641.66ms | 183677 | 2560 | 987257 | 10259.3 | 0.243576 | 0.218397 | 0.814795 | 0.031599 | 3.29787e-05 | 0 | 0 | 1(Win) | true |
| simdjson (stage-1) | 13635.5 | 0.258717 | 8719.13ms | 183677 | 30 | 33139.1 | 12846.5 | 0.0036325 | 0.275212 | 0.947604 | 0.0472623 | 4.35547e-05 | 0 | 0 | 2(Loss) | true |

----
### Marine IK Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 11464.5 | 0.105544 | 8376.94ms | 1834197 | 1280 | 3.31941e+07 | 152578 | 0.00357003 | 0.318408 | 0.845724 | 0.0433171 | 0.000120499 | 0 | 0 | 1(Win) | true |
| simdjson (stage-1) | 11377 | 0.161277 | 8450.95ms | 1834197 | 640 | 3.93517e+07 | 153752 | 0.142622 | 0.320791 | 1.01774 | 0.058936 | 0.000169947 | 0 | 0 | 2(Loss) | true |

----
### Marine IK Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 16157.1 | 0.150685 | 7762.11ms | 7351818 | 320 | 1.36821e+08 | 433943 | 0.211666 | 0.224559 | 0.81256 | 0.0312589 | 1.35808e-06 | 0 | 0 | 1(Win) | true |
| simdjson (stage-1) | 12987.1 | 0.153689 | 9132.51ms | 7351818 | 320 | 2.20292e+08 | 539860 | 0.000974202 | 0.280723 | 0.945383 | 0.0468853 | 1.46945e-06 | 0 | 0 | 2(Loss) | true |

----
### Mesh Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 19524.1 | 0.128998 | 9731.78ms | 650573 | 2560 | 4.30182e+06 | 31777.8 | 0.038238 | 0.189175 | 0.78678 | 0.0366124 | 1.93363e-05 | 0 | 0 | 1(Win) | true |
| simdjson (stage-1) | 13198.9 | 0.23465 | 5270.26ms | 650573 | 320 | 3.8932e+06 | 47006.4 | 0.077164 | 0.279511 | 0.97758 | 0.0522402 | 2.03571e-05 | 0 | 0 | 2(Loss) | true |

----
### Mesh Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 17211.5 | 0.225322 | 5591.04ms | 1066167 | 640 | 1.13397e+07 | 59075.4 | 0.0806081 | 0.213397 | 0.813027 | 0.0313197 | 1.03217e-05 | 0 | 0 | 1(Win) | true |
| simdjson (stage-1) | 14317.6 | 0.133421 | 5928.08ms | 1066167 | 1280 | 1.14914e+07 | 71016 | 0.255174 | 0.256633 | 0.94583 | 0.0469561 | 8.76973e-06 | 0 | 0 | 2(Loss) | true |

----
### Semantic Scholar Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 15830.2 | 0.181948 | 8822.41ms | 8588350 | 160 | 1.41795e+08 | 517396 | 0.00735118 | 0.229895 | 0.756327 | 0.0324661 | 0.0010997 | 0 | 0 | 1(Win) | true |
| simdjson (stage-1) | 11194.4 | 0.178393 | 5757.42ms | 8588350 | 80 | 1.36288e+08 | 731657 | 0.128643 | 0.325462 | 0.890754 | 0.0422859 | 0.00235275 | 0 | 0 | 2(Loss) | true |

----
### Semantic Scholar Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 15851.8 | 0.140144 | 5089.64ms | 10377903 | 320 | 2.44998e+08 | 624355 | 0.211328 | 0.229552 | 0.815247 | 0.0312641 | 0.000114229 | 0 | 0 | 1(Win) | true |
| simdjson (stage-1) | 12334 | 0.0860834 | 6203.93ms | 10377903 | 320 | 1.52687e+08 | 802428 | 0.124924 | 0.295023 | 0.894103 | 0.0420809 | 0.00111523 | 0 | 0 | 2(Loss) | true |

----
### Twitter Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 19818.4 | 0.120302 | 9201.47ms | 466906 | 2560 | 1.87029e+06 | 22467.8 | 0.161514 | 0.18675 | 0.76836 | 0.032724 | 1.51864e-05 | 0 | 0 | 1(Win) | true |
| simdjson (stage-1) | 13592 | 0.183915 | 9728.89ms | 466906 | 640 | 2.32329e+06 | 32760.1 | 0.015036 | 0.272124 | 0.932149 | 0.0456238 | 0.000234519 | 0 | 0 | 2(Loss) | true |

----
### Twitter Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 17155.6 | 0.117671 | 9849.83ms | 631514 | 2560 | 4.36849e+06 | 35105.6 | 0.17408 | 0.215328 | 0.822807 | 0.0313644 | 2.58252e-05 | 0 | 0 | 1(Win) | true |
| simdjson (stage-1) | 13414.6 | 0.168057 | 5194.81ms | 631514 | 640 | 3.6434e+06 | 44895.9 | 0.0315422 | 0.275028 | 0.929382 | 0.0449524 | 0.000352429 | 0 | 0 | 2(Loss) | true |

----
### Update Center Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 20107 | 0.160119 | 9378.79ms | 532959 | 1280 | 2.09696e+06 | 25278.3 | 0.146955 | 0.18349 | 0.745326 | 0.0315635 | 7.97142e-05 | 0 | 0 | 1(Win) | true |
| simdjson (stage-1) | 13657.1 | 0.0985135 | 9970.79ms | 532959 | 2560 | 3.44112e+06 | 37216.4 | 0.20699 | 0.270076 | 0.929483 | 0.0455364 | 0.000148345 | 0 | 0 | 2(Loss) | true |

----
### Update Center Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 17177.6 | 0.19951 | 5062.89ms | 704785 | 1280 | 7.80054e+06 | 39128.5 | 0.089046 | 0.214379 | 0.813579 | 0.0313444 | 4.55303e-05 | 0 | 0 | 1(Win) | true |
| simdjson (stage-1) | 13340.9 | 0.173037 | 5304.53ms | 704785 | 640 | 4.8641e+06 | 50381.6 | 0.297166 | 0.275064 | 0.931893 | 0.0456722 | 0.000299092 | 0 | 0 | 2(Loss) | true |
