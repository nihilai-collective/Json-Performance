# Json-Performance: Stage-1 Parsing (AVX512, Intel)
Just a bit of performance profiling of some JSON libraries (compiled and run on Linux 7.0.0-1021-aws using the Clang 24.0.0 compiler).  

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

<p align="left"><a href="./graphs/Linux-Clang/Bool%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Bool%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1060.59 | 0.0676115 | 8103.21ms | 905 | 30 | 9.08161 | 813.767 | 0.024571 | 4.11569 | 12.0464 | 3.15912 | 0.0130387 | 0 | 0 | 1(Win) | true |
| simdjson (stage-1) | 629.802 | 0.22156 | 8165.71ms | 905 | 320 | 2949.99 | 1370.39 | 0.481413 | 6.44395 | 23.253 | 5.47072 | 0.0335981 | 0 | 0 | 2(Loss) | true |

----
### Double Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Double%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Double%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1904.18 | 1.35134 | 8081.22ms | 1811 | 640 | 96145.3 | 907.005 | 1.86092 | 2.21847 | 9.02154 | 2.57924 | 0.00335536 | 0 | 0 | 1(Win) | true |
| simdjson (stage-1) | 877.424 | 0.411214 | 8125.18ms | 1811 | 2560 | 167724 | 1968.38 | 0.0191666 | 4.48978 | 19.3059 | 4.7333 | 0.00460834 | 0 | 0 | 2(Loss) | true |

----
### Int64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Int64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Int64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1703.57 | 0.0990094 | 8120.83ms | 1313 | 640 | 338.957 | 735.031 | 0.259095 | 2.56612 | 10.1676 | 2.79893 | 0.00380926 | 0 | 0 | 1(Win) | true |
| simdjson (stage-1) | 859.534 | 0.098019 | 8134.43ms | 1313 | 160 | 326.245 | 1456.81 | 0.133604 | 4.73261 | 22.6398 | 5.15842 | 0.0061786 | 0 | 0 | 2(Loss) | true |

----
### String Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/String%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/String%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 2432.91 | 0.545487 | 8184.43ms | 4215 | 30 | 2436.87 | 1652.23 | 2.45773 | 1.65223 | 6.42444 | 0.976038 | 0.00167655 | 0 | 0 | 1(Win) | true |
| simdjson (stage-1) | 2216.16 | 0.69383 | 8205.88ms | 4215 | 640 | 101363 | 1813.83 | 1.50611 | 1.79179 | 6.31248 | 0.828474 | 0.00276283 | 0 | 0 | 2(Loss) | true |

----
### Uint64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Uint64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Uint64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1590.41 | 0.755449 | 8102.53ms | 1213 | 80 | 2415.47 | 727.362 | 0.046379 | 2.76931 | 10.5111 | 2.8648 | 0.00498763 | 0 | 0 | 1(Win) | true |
| simdjson (stage-1) | 795.129 | 0.290268 | 8194.7ms | 1213 | 30 | 535.016 | 1454.87 | 0.0686876 | 5.09384 | 24.1764 | 5.50124 | 0.00659522 | 0 | 0 | 2(Loss) | true |

----
### Apache Builds Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 20194 | 0.477425 | 8277.76ms | 94653 | 1280 | 582970 | 4470.06 | 0.274764 | 0.188593 | 0.571329 | 0.0339345 | 6.37361e-05 | 0 | 0 | 1(Win) | true |
| simdjson (stage-1) | 16292.4 | 0.441413 | 8320.89ms | 94653 | 30 | 17943.6 | 5540.5 | 0.140377 | 0.233766 | 0.769336 | 0.0553495 | 0.000127131 | 0 | 0 | 2(Loss) | true |

----
### Apache Builds Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 18528.5 | 0.272261 | 8337.8ms | 124597 | 1280 | 390227 | 6413.11 | 0.351928 | 0.2039 | 0.650161 | 0.0337489 | 5.29269e-05 | 0 | 0 | 1(Win) | true |
| simdjson (stage-1) | 16130.2 | 0.248373 | 8412.78ms | 124597 | 2560 | 857004 | 7366.6 | 0.256329 | 0.232462 | 0.768116 | 0.0551539 | 0.00011303 | 0 | 0 | 2(Loss) | true |

----
### Canada Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 16093.9 | 0.118169 | 7771.06ms | 2251027 | 1280 | 3.18022e+07 | 133389 | 0.0970627 | 0.227519 | 0.566579 | 0.0332324 | 3.30648e-06 | 0 | 0 | 1(Win) | true |
| simdjson (stage-1) | 15054.3 | 0.122909 | 8004.71ms | 2251027 | 1280 | 3.93201e+07 | 142600 | 0.0978924 | 0.243415 | 0.765818 | 0.0547186 | 3.68235e-06 | 0 | 0 | 2(Loss) | true |

----
### Canada Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 18068 | 0.111761 | 5782.14ms | 5373214 | 640 | 6.43e+07 | 283612 | 0.0978972 | 0.202154 | 0.646556 | 0.0332156 | 1.44583e-06 | 0 | 0 | 1(Win) | true |
| simdjson (stage-1) | 15528.8 | 0.104359 | 6401.53ms | 5373214 | 640 | 7.5899e+07 | 329988 | 0.0675225 | 0.236157 | 0.765704 | 0.0547005 | 1.64153e-06 | 0 | 0 | 2(Loss) | true |

----
### CitmCatalog Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 19042.9 | 0.112626 | 9281.74ms | 500299 | 2560 | 2.0385e+06 | 25055.1 | 0.0415567 | 0.194567 | 0.629727 | 0.043534 | 1.20163e-05 | 0 | 0 | 1(Win) | true |
| simdjson (stage-1) | 14659.6 | 0.176728 | 9703.21ms | 500299 | 640 | 2.11742e+06 | 32546.8 | 0.031608 | 0.252322 | 0.827657 | 0.0650232 | 0.000263649 | 0 | 0 | 2(Loss) | true |

----
### CitmCatalog Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 18705.8 | 0.129149 | 5580.63ms | 1151920 | 1280 | 7.36349e+06 | 58728.1 | 0.0533942 | 0.196919 | 0.646829 | 0.033261 | 7.13279e-06 | 0 | 0 | 1(Win) | true |
| simdjson (stage-1) | 15629.1 | 0.132211 | 5898.99ms | 1151920 | 1280 | 1.1054e+07 | 70289.2 | 0.147454 | 0.235566 | 0.765991 | 0.0547469 | 7.82593e-06 | 0 | 0 | 2(Loss) | true |

----
### Discord Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 18951.2 | 0.749998 | 8169.23ms | 56369 | 1280 | 579344 | 2836.63 | 0.382494 | 0.204393 | 0.612997 | 0.0391705 | 9.3067e-05 | 0 | 0 | 1(Win) | true |
| simdjson (stage-1) | 15475.7 | 0.21562 | 8192.11ms | 56369 | 40 | 2243.97 | 3473.68 | 0.150191 | 0.249648 | 0.810658 | 0.0609732 | 0.000160549 | 0 | 0 | 2(Loss) | true |

----
### Discord Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 18047.3 | 0.301694 | 8218.79ms | 83958 | 2560 | 458644 | 4436.6 | 0.34251 | 0.210271 | 0.660104 | 0.0344459 | 8.47848e-05 | 0 | 0 | 1(Win) | true |
| simdjson (stage-1) | 16036.2 | 0.370491 | 8250.39ms | 83958 | 1280 | 438012 | 4992.99 | 0.00730659 | 0.236502 | 0.77746 | 0.0558018 | 0.000172789 | 0 | 0 | 2(Loss) | true |

----
### Github Events Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 19086.2 | 0.447404 | 8197.47ms | 53331 | 40 | 5685.67 | 2664.78 | 0.0184472 | 0.204824 | 0.588307 | 0.0351765 | 0.000112505 | 0 | 0 | 1(Win) | true |
| simdjson (stage-1) | 16641.4 | 0.864649 | 8200.5ms | 53331 | 30 | 20950 | 3056.27 | 0.40733 | 0.231585 | 0.751927 | 0.0540961 | 0.000206259 | 0 | 0 | 2(Loss) | true |

----
### Github Events Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 17667.5 | 1.07003 | 8240.68ms | 65103 | 640 | 904948 | 3514.2 | 0.451455 | 0.214364 | 0.662874 | 0.034776 | 7.91294e-05 | 0 | 0 | 1(Win) | true |
| simdjson (stage-1) | 15988.4 | 0.410844 | 8222.22ms | 65103 | 2560 | 651603 | 3883.25 | 0.214815 | 0.238129 | 0.752546 | 0.0538532 | 0.00034527 | 0 | 0 | 2(Loss) | true |

----
### Google Maps Response Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 15882 | 0.679433 | 8097.21ms | 11812 | 1280 | 29726.1 | 709.28 | 1.35707 | 0.277689 | 0.655689 | 0.0480867 | 0.000423298 | 0 | 0 | 1(Win) | true |
| simdjson (stage-1) | 12600.7 | 0.796979 | 8102.26ms | 11812 | 2560 | 129955 | 893.983 | 0.426482 | 0.337211 | 0.857687 | 0.0699289 | 0.000510901 | 0 | 0 | 2(Loss) | true |

----
### Google Maps Response Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 17175.8 | 0.878373 | 8154.6ms | 25388 | 1280 | 196242 | 1409.65 | 0.858695 | 0.235174 | 0.661179 | 0.0357256 | 0.000237748 | 0 | 0 | 1(Win) | true |
| simdjson (stage-1) | 14943.5 | 0.590674 | 8150.86ms | 25388 | 2560 | 234470 | 1620.23 | 1.49663 | 0.267196 | 0.781984 | 0.0573893 | 0.000276259 | 0 | 0 | 2(Loss) | true |

----
### Instruments Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 19367.4 | 0.335045 | 8339.15ms | 108313 | 2560 | 817463 | 5333.48 | 0.245678 | 0.194355 | 0.610195 | 0.0403831 | 4.77421e-05 | 0 | 0 | 1(Win) | true |
| simdjson (stage-1) | 15108.1 | 0.270655 | 8444.54ms | 108313 | 2560 | 876622 | 6837.06 | 0.314408 | 0.247605 | 0.809035 | 0.061904 | 0.000140276 | 0 | 0 | 2(Loss) | true |

----
### Instruments Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 19144 | 0.106248 | 8509.85ms | 183677 | 80 | 7560.92 | 9150.01 | 0.240812 | 0.196597 | 0.648535 | 0.0335589 | 3.2666e-05 | 0 | 0 | 1(Win) | true |
| simdjson (stage-1) | 16661 | 0.126528 | 8624.02ms | 183677 | 30 | 5308.86 | 10513.6 | 0.0057072 | 0.22586 | 0.767636 | 0.0550423 | 3.81104e-05 | 0 | 0 | 2(Loss) | true |

----
### Marine IK Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (stage-1) | 11645.8 | 0.114405 | 8225.3ms | 1834197 | 1280 | 3.77962e+07 | 150202 | 0.0782039 | 0.312608 | 0.83801 | 0.0667486 | 0.000150114 | 0 | 0 | 1(Win) | true |
| Jsonifier (stage-1) | 11538.3 | 0.313605 | 8252.59ms | 1834197 | 160 | 3.61657e+07 | 151602 | 0.00332296 | 0.315185 | 0.640214 | 0.0452695 | 8.82709e-05 | 0 | 0 | 2(Loss) | true |

----
### Marine IK Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 17710.3 | 0.0994608 | 7223.22ms | 7351818 | 640 | 9.92257e+07 | 395886 | 0.0290802 | 0.206495 | 0.646537 | 0.033212 | 1.09582e-06 | 0 | 0 | 1(Win) | true |
| simdjson (stage-1) | 15170.8 | 0.146702 | 8080.63ms | 7351818 | 320 | 1.47095e+08 | 462154 | 0.0347428 | 0.238762 | 0.765685 | 0.0546971 | 1.28412e-06 | 0 | 0 | 2(Loss) | true |

----
### Mesh Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 20053.8 | 0.204075 | 9702.31ms | 650573 | 640 | 2.55126e+06 | 30938.4 | 0.0247074 | 0.184246 | 0.599135 | 0.0385645 | 1.76767e-05 | 0 | 0 | 1(Win) | true |
| simdjson (stage-1) | 15637.5 | 0.193339 | 5035.84ms | 650573 | 640 | 3.76596e+06 | 39676.1 | 0.0482269 | 0.234526 | 0.797794 | 0.0600456 | 2.04435e-05 | 0 | 0 | 2(Loss) | true |

----
### Mesh Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 18487.9 | 0.153825 | 5532.03ms | 1066167 | 1280 | 9.16093e+06 | 54997 | 0.14431 | 0.197669 | 0.646907 | 0.0332753 | 8.18279e-06 | 0 | 0 | 1(Win) | true |
| simdjson (stage-1) | 15712.5 | 0.132811 | 5732.2ms | 1066167 | 1280 | 9.45453e+06 | 64711.5 | 0.0593196 | 0.234266 | 0.76608 | 0.0547635 | 8.09046e-06 | 0 | 0 | 2(Loss) | true |

----
### Semantic Scholar Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 15058.1 | 0.114803 | 9145.87ms | 8588350 | 320 | 1.24777e+08 | 543926 | 0.0246124 | 0.241007 | 0.577192 | 0.034503 | 0.000943457 | 0 | 0 | 1(Win) | true |
| simdjson (stage-1) | 12168.8 | 0.273514 | 5373.51ms | 8588350 | 40 | 1.35563e+08 | 673072 | 0.212806 | 0.298911 | 0.715157 | 0.0503557 | 0.0024819 | 0 | 0 | 2(Loss) | true |

----
### Semantic Scholar Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 17461.3 | 0.0806176 | 9423.63ms | 10377903 | 640 | 1.3363e+08 | 566803 | 0.113185 | 0.20795 | 0.649353 | 0.0333555 | 6.47849e-05 | 0 | 0 | 1(Win) | true |
| simdjson (stage-1) | 14143.8 | 0.0981523 | 5493.69ms | 10377903 | 320 | 1.50951e+08 | 699749 | 0.0276282 | 0.257838 | 0.717806 | 0.0501023 | 0.00119568 | 0 | 0 | 2(Loss) | true |

----
### Twitter Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 20497.2 | 0.173827 | 9152.75ms | 466906 | 2560 | 3.65045e+06 | 21723.8 | 0.250836 | 0.180182 | 0.58844 | 0.0350092 | 1.35784e-05 | 0 | 0 | 1(Win) | true |
| simdjson (stage-1) | 16609.7 | 0.106831 | 9483.34ms | 466906 | 2560 | 2.09975e+06 | 26808.2 | 0.16831 | 0.221944 | 0.758251 | 0.0544393 | 0.000205975 | 0 | 0 | 2(Loss) | true |

----
### Twitter Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 18734.5 | 0.102002 | 9681.46ms | 631514 | 2560 | 2.75255e+06 | 32147 | 0.0717972 | 0.196443 | 0.657043 | 0.0337507 | 1.2976e-05 | 0 | 0 | 1(Win) | true |
| simdjson (stage-1) | 16284.4 | 0.13672 | 5013.61ms | 631514 | 1280 | 3.27264e+06 | 36983.8 | 0.0662351 | 0.225628 | 0.754112 | 0.0534763 | 0.000310567 | 0 | 0 | 2(Loss) | true |

----
### Update Center Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 21268.7 | 0.109039 | 9296.41ms | 532959 | 2560 | 1.73824e+06 | 23897.6 | 0.113492 | 0.174517 | 0.568894 | 0.0335336 | 1.92535e-05 | 0 | 0 | 1(Win) | true |
| simdjson (stage-1) | 16413.6 | 0.224519 | 9681.12ms | 532959 | 640 | 3.09361e+06 | 30966.3 | 0.178455 | 0.224722 | 0.750619 | 0.0533719 | 0.000268017 | 0 | 0 | 2(Loss) | true |

----
### Update Center Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 18692.1 | 0.103265 | 9930.7ms | 704785 | 2560 | 3.52975e+06 | 35958.2 | 0.166945 | 0.196953 | 0.647508 | 0.0333209 | 4.46856e-05 | 0 | 0 | 1(Win) | true |
| simdjson (stage-1) | 16199.1 | 0.318294 | 5095.55ms | 704785 | 40 | 697672 | 41492.2 | 0.101065 | 0.228686 | 0.752922 | 0.0534986 | 0.000374369 | 0 | 0 | 2(Loss) | true |
