# Json-Performance: Stage-1 Parsing (AVX512, Intel)
Just a bit of performance profiling of some JSON libraries (compiled and run on Linux 7.0.0-1021-aws using the Clang 24.0.0 compiler).  

Latest results: (Dec 25, 2026)
#### Here are the commits we used:
----
| Jsonifier: [1e2a8f5](https://github.com/nihilai-collective/Jsonifier/commit/1e2a8f5)  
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
| Jsonifier (stage-1) | 1057.51 | 0.267664 | 8059.93ms | 905 | 80 | 381.766 | 816.138 | 0.0352393 | 4.10329 | 12.0464 | 3.15912 | 0.0121823 | 0 | 0 | 1(Win) | true |
| simdjson (stage-1) | 655.477 | 0.241197 | 8145.24ms | 905 | 80 | 806.891 | 1316.71 | 0.246484 | 6.24859 | 23.253 | 5.47072 | 0.0316022 | 0 | 0 | 2(Loss) | true |

----
### Double Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Double%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Double%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1964.2 | 0.769296 | 8084.9ms | 1811 | 2560 | 117136 | 879.29 | 1.03499 | 2.15539 | 9.02155 | 2.57924 | 0.00283963 | 0 | 0 | 1(Win) | true |
| simdjson (stage-1) | 888.119 | 0.325398 | 8122.89ms | 1811 | 2560 | 102510 | 1944.68 | 0.0130984 | 4.45876 | 19.3059 | 4.7333 | 0.00411526 | 0 | 0 | 2(Loss) | true |

----
### Int64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Int64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Int64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1718.84 | 0.128919 | 8036.9ms | 1313 | 40 | 35.2821 | 728.5 | 0.441873 | 2.55954 | 10.1676 | 2.79893 | 0.00456969 | 0 | 0 | 1(Win) | true |
| simdjson (stage-1) | 848.127 | 0.288092 | 8120.96ms | 1313 | 80 | 1447.31 | 1476.4 | 0.276933 | 4.78475 | 22.6398 | 5.15842 | 0.00609292 | 0 | 0 | 2(Loss) | true |

----
### String Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/String%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/String%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 2352.8 | 0.619509 | 8114.88ms | 4215 | 1280 | 143394 | 1708.49 | 0.124534 | 1.70343 | 6.42445 | 0.97604 | 0.00162608 | 0 | 0 | 1(Win) | true |
| simdjson (stage-1) | 2039.11 | 0.38836 | 8121.79ms | 4215 | 2560 | 150046 | 1971.32 | 1.48594 | 1.93888 | 6.31246 | 0.828471 | 0.00280249 | 0 | 0 | 2(Loss) | true |

----
### Uint64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Uint64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Uint64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1688.93 | 0.534122 | 8014.79ms | 1213 | 30 | 401.513 | 684.933 | 0.209705 | 2.62759 | 10.5111 | 2.8648 | 0.00527617 | 0 | 0 | 1(Win) | true |
| simdjson (stage-1) | 791.981 | 0.229743 | 8087.12ms | 1213 | 40 | 450.438 | 1460.65 | 0.0627969 | 5.14163 | 24.1764 | 5.50124 | 0.00661583 | 0 | 0 | 2(Loss) | true |

----
### Apache Builds Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 20231.5 | 0.365185 | 8241.12ms | 94653 | 2560 | 679639 | 4461.76 | 0.426823 | 0.188179 | 0.571329 | 0.0339346 | 6.36907e-05 | 0 | 0 | 1(Win) | true |
| simdjson (stage-1) | 15917.9 | 0.321829 | 8321.94ms | 94653 | 2560 | 852686 | 5670.86 | 0.242109 | 0.237536 | 0.769336 | 0.0553496 | 0.00012746 | 0 | 0 | 2(Loss) | true |

----
### Apache Builds Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 18881.5 | 0.067157 | 8343.05ms | 124597 | 40 | 714.472 | 6293.2 | 0.0355006 | 0.20124 | 0.65016 | 0.0337488 | 4.81553e-05 | 0 | 0 | 1(Win) | true |
| simdjson (stage-1) | 16185.3 | 0.254777 | 8431.49ms | 124597 | 2560 | 895639 | 7341.53 | 0.231988 | 0.232664 | 0.768117 | 0.0551539 | 0.000112905 | 0 | 0 | 2(Loss) | true |

----
### Canada Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 15713.4 | 0.152238 | 8124.71ms | 2251027 | 1280 | 5.53703e+07 | 136619 | 0.105028 | 0.232662 | 0.566579 | 0.0332324 | 3.34014e-06 | 0 | 0 | 1(Win) | true |
| simdjson (stage-1) | 14862.2 | 0.174435 | 8316.42ms | 2251027 | 1280 | 8.12588e+07 | 144443 | 0.220572 | 0.245461 | 0.765818 | 0.0547187 | 3.46786e-06 | 0 | 0 | 2(Loss) | true |

----
### Canada Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 17915.4 | 0.217932 | 5959.74ms | 5373214 | 320 | 1.24339e+08 | 286027 | 0.0196972 | 0.203344 | 0.646556 | 0.0332156 | 1.46328e-06 | 0 | 0 | 1(Win) | true |
| simdjson (stage-1) | 15426.2 | 0.138659 | 6560.52ms | 5373214 | 640 | 1.35777e+08 | 332181 | 0.0549417 | 0.236985 | 0.765704 | 0.0547005 | 1.60082e-06 | 0 | 0 | 2(Loss) | true |

----
### CitmCatalog Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 18997.1 | 0.230155 | 9331.33ms | 500299 | 640 | 2.13848e+06 | 25115.5 | 0.236018 | 0.195412 | 0.629728 | 0.0435341 | 1.32796e-05 | 0 | 0 | 1(Win) | true |
| simdjson (stage-1) | 14689.4 | 0.107453 | 9721.92ms | 500299 | 2560 | 3.11838e+06 | 32480.8 | 0.273512 | 0.252312 | 0.827657 | 0.0650232 | 0.00025317 | 0 | 0 | 2(Loss) | true |

----
### CitmCatalog Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 18656.9 | 0.200883 | 5673.12ms | 1151920 | 640 | 8.95435e+06 | 58882.1 | 0.204339 | 0.197597 | 0.646829 | 0.033261 | 7.15382e-06 | 0 | 0 | 1(Win) | true |
| simdjson (stage-1) | 15432.5 | 0.321026 | 5986.48ms | 1151920 | 320 | 1.67111e+07 | 71184.6 | 0.207522 | 0.238555 | 0.765991 | 0.0547469 | 7.60144e-06 | 0 | 0 | 2(Loss) | true |

----
### Discord Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 18489.5 | 0.616426 | 8113.21ms | 56369 | 2560 | 822301 | 2907.47 | 1.18545 | 0.208837 | 0.612997 | 0.0391705 | 0.000100988 | 0 | 0 | 1(Win) | true |
| simdjson (stage-1) | 15012.5 | 0.458534 | 8194.05ms | 56369 | 2560 | 690176 | 3580.87 | 2.13131 | 0.255341 | 0.810659 | 0.0609734 | 0.000151686 | 0 | 0 | 2(Loss) | true |

----
### Discord Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 18280.8 | 0.112825 | 8239.73ms | 83958 | 40 | 976.789 | 4379.93 | 0.165993 | 0.209871 | 0.660104 | 0.0344458 | 8.36728e-05 | 0 | 0 | 1(Win) | true |
| simdjson (stage-1) | 15731.4 | 0.696132 | 8242.29ms | 83958 | 640 | 803436 | 5089.73 | 0.173628 | 0.239307 | 0.777461 | 0.0558021 | 0.000168797 | 0 | 0 | 2(Loss) | true |

----
### Github Events Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 19564.5 | 0.735883 | 8105.12ms | 53331 | 1280 | 468433 | 2599.62 | 0.293117 | 0.200047 | 0.588307 | 0.0351766 | 9.40324e-05 | 0 | 0 | 1(Win) | true |
| simdjson (stage-1) | 16184.1 | 0.831345 | 8166.38ms | 53331 | 1280 | 873683 | 3142.61 | 0.461933 | 0.238817 | 0.751927 | 0.0540961 | 0.00021959 | 0 | 0 | 2(Loss) | true |

----
### Github Events Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 18441.2 | 0.0534502 | 8208.32ms | 65103 | 30 | 97.1506 | 3366.77 | 0.09298 | 0.209862 | 0.662873 | 0.0347757 | 7.68014e-05 | 0 | 0 | 1(Win) | true |
| simdjson (stage-1) | 16035.2 | 0.401235 | 8233.46ms | 65103 | 2560 | 617863 | 3871.92 | 0.17427 | 0.23813 | 0.752546 | 0.0538532 | 0.000335412 | 0 | 0 | 2(Loss) | true |

----
### Google Maps Response Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 16115.9 | 0.131443 | 8062.88ms | 11812 | 80 | 67.5315 | 698.987 | 0.294202 | 0.27515 | 0.655689 | 0.0480867 | 0.000425415 | 0 | 0 | 1(Win) | true |
| simdjson (stage-1) | 13344.2 | 0.0989179 | 8064.72ms | 11812 | 40 | 27.8917 | 844.175 | 0.113394 | 0.323015 | 0.857687 | 0.0699289 | 0.000507958 | 0 | 0 | 2(Loss) | true |

----
### Google Maps Response Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 17871.6 | 0.136779 | 8101.39ms | 25388 | 30 | 103.013 | 1354.77 | 0.135508 | 0.228596 | 0.661179 | 0.0357255 | 0.000236332 | 0 | 0 | 1(Win) | true |
| simdjson (stage-1) | 15533.6 | 0.033113 | 8077.07ms | 25388 | 80 | 21.3108 | 1558.67 | 0.0192508 | 0.26072 | 0.781984 | 0.0573893 | 0.000275721 | 0 | 0 | 2(Loss) | true |

----
### Instruments Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 19558.8 | 0.0510376 | 8269.97ms | 108313 | 40 | 290.615 | 5281.27 | 0.156126 | 0.195085 | 0.610195 | 0.040383 | 0.000105943 | 0 | 0 | 1(Win) | true |
| simdjson (stage-1) | 15042.1 | 0.412744 | 8352.47ms | 108313 | 1280 | 1.02829e+06 | 6867.07 | 0.184418 | 0.250203 | 0.809035 | 0.061904 | 0.000139303 | 0 | 0 | 2(Loss) | true |

----
### Instruments Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 18745.1 | 0.234113 | 8468.61ms | 183677 | 2560 | 1.22526e+06 | 9344.75 | 0.110868 | 0.199702 | 0.648535 | 0.033559 | 3.7953e-05 | 0 | 0 | 1(Win) | true |
| simdjson (stage-1) | 16479 | 0.180355 | 8535.11ms | 183677 | 2560 | 940909 | 10629.8 | 0.0310508 | 0.227441 | 0.767636 | 0.0550423 | 3.83975e-05 | 0 | 0 | 2(Loss) | true |

----
### Marine IK Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (stage-1) STATISTICAL TIE | 11441.8 | 0.243146 | 8498.94ms | 1834197 | 640 | 8.84331e+07 | 152880 | 0.166473 | 0.315548 | 0.83801 | 0.0667487 | 0.000160623 | 0 | 0 | 1(Tie) | true |
| Jsonifier (stage-1) STATISTICAL TIE | 11379.6 | 0.161447 | 8501.22ms | 1834197 | 640 | 3.94165e+07 | 153716 | 0.0501302 | 0.3181 | 0.640214 | 0.0452696 | 8.55875e-05 | 0 | 0 | 1(Tie) | true |

----
### Marine IK Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 17592.1 | 0.164529 | 7390.31ms | 7351818 | 320 | 1.37591e+08 | 398545 | 0.0357282 | 0.207348 | 0.646537 | 0.033212 | 1.06224e-06 | 0 | 0 | 1(Win) | true |
| simdjson (stage-1) | 15151.4 | 0.117206 | 8213.59ms | 7351818 | 640 | 1.88263e+08 | 462745 | 0.00738582 | 0.240422 | 0.765685 | 0.0546971 | 1.22397e-06 | 0 | 0 | 2(Loss) | true |

----
### Mesh Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 19991.8 | 0.111559 | 9631.08ms | 650573 | 2560 | 3.06856e+06 | 31034.4 | 0.0545807 | 0.185434 | 0.599135 | 0.0385645 | 1.79944e-05 | 0 | 0 | 1(Win) | true |
| simdjson (stage-1) | 15795.3 | 0.1317 | 5012.06ms | 650573 | 1280 | 3.42548e+06 | 39279.7 | 0.0820143 | 0.234317 | 0.797794 | 0.0600456 | 2.01901e-05 | 0 | 0 | 2(Loss) | true |

----
### Mesh Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 18625.2 | 0.306799 | 5533.46ms | 1066167 | 320 | 8.97643e+06 | 54591.3 | 0.156242 | 0.198013 | 0.646907 | 0.0332753 | 8.30369e-06 | 0 | 0 | 1(Win) | true |
| simdjson (stage-1) | 15516.4 | 0.147411 | 5783.8ms | 1066167 | 1280 | 1.19437e+07 | 65529.2 | 0.0986661 | 0.237455 | 0.76608 | 0.0547635 | 8.03111e-06 | 0 | 0 | 2(Loss) | true |

----
### Semantic Scholar Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 14370.8 | 0.371358 | 9311.35ms | 8588350 | 30 | 1.34389e+08 | 569940 | 0.149809 | 0.252548 | 0.577192 | 0.034503 | 0.00123184 | 0 | 0 | 1(Win) | true |
| simdjson (stage-1) | 12144 | 0.10757 | 5427.18ms | 8588350 | 320 | 1.68433e+08 | 674447 | 0.203253 | 0.299804 | 0.715157 | 0.0503557 | 0.00246365 | 0 | 0 | 2(Loss) | true |

----
### Semantic Scholar Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 17371.7 | 0.0933972 | 9598.82ms | 10377903 | 640 | 1.81211e+08 | 569728 | 0.0450612 | 0.209515 | 0.649353 | 0.0333555 | 6.63063e-05 | 0 | 0 | 1(Win) | true |
| simdjson (stage-1) | 14058.8 | 0.27799 | 5615.61ms | 10377903 | 40 | 1.53194e+08 | 703981 | 0.0970461 | 0.259078 | 0.717806 | 0.0501023 | 0.00118864 | 0 | 0 | 2(Loss) | true |

----
### Twitter Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 20548.1 | 0.130074 | 9119.17ms | 466906 | 2560 | 2.03392e+06 | 21670 | 0.119983 | 0.180782 | 0.58844 | 0.0350092 | 1.37784e-05 | 0 | 0 | 1(Win) | true |
| simdjson (stage-1) | 16716.4 | 0.167653 | 9372.5ms | 466906 | 1280 | 2.55273e+06 | 26637.1 | 0.0217584 | 0.222056 | 0.758251 | 0.0544393 | 0.000204108 | 0 | 0 | 2(Loss) | true |

----
### Twitter Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 18795.5 | 0.160892 | 9650.1ms | 631514 | 2560 | 6.80408e+06 | 32042.8 | 0.0872558 | 0.197081 | 0.657043 | 0.0337507 | 1.13065e-05 | 0 | 0 | 1(Win) | true |
| simdjson (stage-1) | 16392.1 | 0.0959243 | 9901.23ms | 631514 | 2560 | 3.17974e+06 | 36740.7 | 0.0573031 | 0.226088 | 0.754112 | 0.0534763 | 0.000313944 | 0 | 0 | 2(Loss) | true |

----
### Update Center Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 21106.4 | 0.154886 | 9239.99ms | 532959 | 2560 | 3.56139e+06 | 24081.2 | 0.0343097 | 0.175816 | 0.568894 | 0.0335336 | 2.34635e-05 | 0 | 0 | 1(Win) | true |
| simdjson (stage-1) | 16422.7 | 0.111399 | 9623.58ms | 532959 | 2560 | 3.04297e+06 | 30949.2 | 0.00804429 | 0.226002 | 0.750619 | 0.0533719 | 0.000302422 | 0 | 0 | 2(Loss) | true |

----
### Update Center Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 18861.7 | 0.160244 | 9847.94ms | 704785 | 640 | 2.08685e+06 | 35634.8 | 0.0707418 | 0.196829 | 0.647508 | 0.0333208 | 4.37656e-05 | 0 | 0 | 1(Win) | true |
| simdjson (stage-1) | 15681.6 | 0.144638 | 5138.28ms | 704785 | 1280 | 4.91934e+06 | 42861.4 | 0.0309259 | 0.235669 | 0.752922 | 0.0534987 | 0.000548042 | 0 | 0 | 2(Loss) | true |
