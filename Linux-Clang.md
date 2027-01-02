# Json-Performance: Stage-1 Parsing vs simdjson-opt (AVX512, Intel)
Just a bit of performance profiling of some JSON libraries (compiled and run on Linux 7.0.0-1021-aws using the Clang 24.0.0 compiler).  

Latest results: (Jan 02, 2027)
#### Here are the commits we used:
----
| Jsonifier: [d621aeb](https://github.com/nihilai-collective/Jsonifier/commit/d621aeb)  
| simdjson: [94398f45](https://github.com/nihilai-collective/simdjson/commit/94398f45)  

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
*Generated with BenchmarkSuite commit: [55f39cf](https://github.com/nihilai-collective/benchmarksuite/commit/55f39cf)*

----
### Bool Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Bool%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Bool%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 853.175 | 533996 | 0.177948 | 0.00915469 | 2.88943e+08 | 4.26625 | 11.2337 | 3.04674 | 0.0641309 | 320 | 8084.04ms | 477723 |
| simdjson (stage-1) | 2(Loss) | true | 607.556 | 749877 | 0.0966432 | 0.109446 | 1.68063e+08 | 6.00713 | 21.6772 | 5.18663 | 0.052892 | 320 | 5390.46ms | 477723 |

----
### Double Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Double%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Double%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 1035.84 | 1.31389e+06 | 0.0818973 | 0.0414543 | 1.85258e+08 | 3.52666 | 7.75201 | 2.3504 | 0.0641899 | 160 | 8918.84ms | 1427089 |
| simdjson (stage-1) | 2(Loss) | true | 683.497 | 1.9912e+06 | 0.128336 | 0.0816305 | 5.22413e+08 | 5.34878 | 14.6044 | 3.74429 | 0.093521 | 80 | 6514.43ms | 1427089 |

----
### Int64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Int64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Int64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 653.024 | 732605 | 0.105735 | 0.0106927 | 9.60055e+07 | 5.60069 | 10.9841 | 2.99682 | 0.126607 | 160 | 5285.97ms | 501648 |
| simdjson (stage-1) | 2(Loss) | true | 430.953 | 1.11012e+06 | 0.197118 | 0.132016 | 1.91537e+08 | 8.48202 | 27.332 | 6.18583 | 0.109697 | 40 | 7679.37ms | 501648 |

----
### String Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/String%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/String%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 6058.81 | 964424 | 0.104589 | 0.00818366 | 1.62791e+08 | 0.603019 | 2.00813 | 0.235124 | 0.00352768 | 160 | 6757.91ms | 6127099 |
| simdjson (stage-1) | 2(Loss) | true | 5017.73 | 1.16452e+06 | 0.100187 | 0.0719086 | 4.35579e+08 | 0.727775 | 2.38368 | 0.301532 | 0.0036843 | 320 | 7974.11ms | 6127099 |

----
### Uint64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Uint64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Uint64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 668.689 | 715906 | 0.0797654 | 0.101106 | 1.0435e+08 | 5.45383 | 10.9809 | 2.99617 | 0.112337 | 320 | 5160.95ms | 501973 |
| simdjson (stage-1) | 2(Loss) | true | 423.306 | 1.1309e+06 | 0.197728 | 0.0598607 | 8.00035e+08 | 8.5981 | 27.3203 | 6.18362 | 0.110269 | 160 | 7746.89ms | 501973 |

----
### Apache Builds Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 22320.9 | 4044.1 | 0.140042 | 0.258965 | 962.231 | 0.172431 | 0.578904 | 0.0338922 | 6.33894e-05 | 30 | 8998.27ms | 94653 |
| simdjson (stage-1) | 2(Loss) | true | 17877.4 | 5049.3 | 0.301344 | 0.026728 | 592691 | 0.211645 | 0.761751 | 0.055339 | 0.000121331 | 2560 | 9091.96ms | 94653 |

----
### Apache Builds Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 18475.5 | 6431.49 | 0.177963 | 0.170587 | 640606 | 0.203831 | 0.648041 | 0.0337087 | 4.90465e-05 | 4890 | 9246.81ms | 124597 |
| simdjson (stage-1) | 2(Loss) | true | 17880.9 | 6645.35 | 0.186362 | 0.0173188 | 749996 | 0.210581 | 0.760516 | 0.0551458 | 0.000112837 | 4890 | 9265.29ms | 124597 |

----
### Canada Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 18403 | 116652 | 0.303482 | 0.0775825 | 2.00525e+07 | 0.198952 | 0.574379 | 0.0332298 | 3.32348e-06 | 160 | 5477.82ms | 2251027 |
| simdjson (stage-1) | 2(Loss) | true | 16956.5 | 126603 | 0.17382 | 0.020171 | 3.09932e+07 | 0.216546 | 0.758007 | 0.0547182 | 3.44148e-06 | 640 | 5759.66ms | 2251027 |

----
### Canada Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 18252.4 | 280746 | 0.0914248 | 0.0791506 | 8.43269e+07 | 0.200489 | 0.644599 | 0.0332143 | 1.59137e-06 | 1280 | 9671.8ms | 5373214 |
| simdjson (stage-1) | 2(Loss) | true | 16544.6 | 309725 | 0.11024 | 0.460868 | 7.46132e+07 | 0.221273 | 0.757892 | 0.0547003 | 1.61682e-06 | 640 | 5264.65ms | 5373214 |

----
### CitmCatalog Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 20010.1 | 23844 | 0.192241 | 0.0806112 | 2.68944e+06 | 0.184913 | 0.637491 | 0.0435241 | 1.50176e-05 | 1280 | 5594.23ms | 500299 |
| simdjson (stage-1) | 2(Loss) | true | 15534.3 | 30714.1 | 0.173606 | 0.266111 | 3.63927e+06 | 0.238057 | 0.81985 | 0.0650212 | 0.000468117 | 1280 | 6019.55ms | 500299 |

----
### CitmCatalog Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 18428.5 | 59611.9 | 0.0905185 | 0.200976 | 7.45386e+06 | 0.200079 | 0.644858 | 0.0332567 | 7.13449e-06 | 2560 | 7676.46ms | 1151920 |
| simdjson (stage-1) | 2(Loss) | true | 16595.9 | 66194.3 | 0.123756 | 0.0232348 | 1.71796e+07 | 0.221754 | 0.75818 | 0.0547461 | 7.29624e-06 | 2560 | 8007.77ms | 1151920 |

----
### Discord Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 20561.8 | 2614.45 | 0.1375 | 1.33779 | 516.921 | 0.190278 | 0.621263 | 0.0393479 | 8.87012e-05 | 40 | 8932.4ms | 56369 |
| simdjson (stage-1) | 2(Loss) | true | 16579.2 | 3242.47 | 0.756143 | 0.14811 | 384715 | 0.233105 | 0.803048 | 0.0609555 | 0.000157029 | 640 | 8919.19ms | 56369 |

----
### Discord Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 18964.2 | 4222.1 | 0.106091 | 0.0908746 | 802.554 | 0.202563 | 0.657912 | 0.0343862 | 8.36728e-05 | 40 | 9009.54ms | 83958 |
| simdjson (stage-1) | 2(Loss) | true | 17661.2 | 4533.58 | 0.311915 | 0.259149 | 977829 | 0.213844 | 0.769778 | 0.0557899 | 0.00014223 | 4890 | 9108.18ms | 83958 |

----
### Github Events Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 20223.9 | 2514.86 | 0.727916 | 0.26363 | 857887 | 0.189499 | 0.596651 | 0.0353454 | 9.47942e-05 | 2560 | 8868.22ms | 53331 |
| simdjson (stage-1) | 2(Loss) | true | 17636.2 | 2883.87 | 0.672331 | 0.0907129 | 962405 | 0.216592 | 0.749189 | 0.0540774 | 0.000153808 | 2560 | 8938.3ms | 53331 |

----
### Github Events Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 18518.8 | 3352.65 | 0.0742104 | 0.0871684 | 495.218 | 0.208928 | 0.660553 | 0.0346835 | 0.000107522 | 80 | 8929.31ms | 65103 |
| simdjson (stage-1) | 2(Loss) | true | 18044.8 | 3440.72 | 0.110827 | 0.366068 | 581.64 | 0.214116 | 0.748783 | 0.0538378 | 0.00035559 | 40 | 8976.24ms | 65103 |

----
### Google Maps Response Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 16983 | 663.3 | 0.28331 | 0.350543 | 105.941 | 0.262276 | 0.660769 | 0.0474941 | 0.000423298 | 30 | 8702.03ms | 11812 |
| simdjson (stage-1) | 2(Loss) | true | 13764.4 | 818.403 | 0.509039 | 0.687142 | 44430 | 0.312772 | 0.850068 | 0.0698443 | 0.000509479 | 2560 | 8730.2ms | 11812 |

----
### Google Maps Response Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) STATISTICAL TIE | 1(Tie) | true | 16958.4 | 1427.72 | 0.5699 | 0.176894 | 169483 | 0.238376 | 0.658423 | 0.035529 | 0.000237978 | 2560 | 8781.64ms | 25388 |
| simdjson (stage-1) STATISTICAL TIE | 1(Tie) | true | 16935.3 | 1429.67 | 0.157777 | 0.0955021 | 152.644 | 0.240066 | 0.774263 | 0.0573499 | 0.000282286 | 30 | 8754.6ms | 25388 |

----
### Instruments Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 20447.9 | 5051.63 | 0.315166 | 0.0598304 | 648905 | 0.184303 | 0.617747 | 0.0403276 | 4.72408e-05 | 2560 | 9125.92ms | 108313 |
| simdjson (stage-1) | 2(Loss) | true | 16726.5 | 6175.53 | 0.481994 | 0.218461 | 2.26815e+06 | 0.223798 | 0.801243 | 0.0618948 | 0.000139468 | 2560 | 9254.56ms | 108313 |

----
### Instruments Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 18798.1 | 9318.37 | 0.160075 | 0.313985 | 1.08802e+06 | 0.198491 | 0.646472 | 0.0335318 | 3.32205e-05 | 4890 | 9533.27ms | 183677 |
| simdjson (stage-1) | 2(Loss) | true | 18303.5 | 9570.2 | 0.146932 | 0.0278613 | 966911 | 0.204029 | 0.759839 | 0.0550369 | 3.83598e-05 | 4890 | 9592.14ms | 183677 |

----
### Marine IK Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (stage-1) | 1(Win) | true | 11902.2 | 146967 | 0.178026 | 0.0634751 | 2.19055e+07 | 0.307716 | 0.830199 | 0.0667481 | 0.000160699 | 320 | 6242.89ms | 1834197 |
| Jsonifier (stage-1) | 2(Loss) | true | 11464.1 | 152584 | 0.128093 | 0.043286 | 2.44482e+07 | 0.320642 | 0.648012 | 0.0452662 | 9.35184e-05 | 640 | 6401.73ms | 1834197 |

----
### Marine IK Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 18036.3 | 388729 | 0.264062 | 0.00744358 | 8.42938e+07 | 0.201913 | 0.644581 | 0.0332112 | 1.14598e-06 | 80 | 6221.54ms | 7351818 |
| simdjson (stage-1) | 2(Loss) | true | 16807.3 | 417155 | 0.106033 | 0.318028 | 1.25216e+08 | 0.217263 | 0.757873 | 0.054697 | 1.22376e-06 | 640 | 6657.2ms | 7351818 |

----
### Mesh Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 21059.3 | 29461.3 | 0.141454 | 0.152956 | 2.22304e+06 | 0.175815 | 0.606907 | 0.0385568 | 1.89052e-05 | 1280 | 6044.66ms | 650573 |
| simdjson (stage-1) | 2(Loss) | true | 17080.4 | 36324.4 | 0.105111 | 0.209479 | 3.7319e+06 | 0.216267 | 0.789985 | 0.060044 | 1.94774e-05 | 2560 | 6387.8ms | 650573 |

----
### Mesh Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 18349.4 | 55411.9 | 0.11504 | 0.185263 | 1.04027e+07 | 0.200021 | 0.644935 | 0.0332706 | 8.95915e-06 | 2560 | 7434.53ms | 1066167 |
| simdjson (stage-1) | 2(Loss) | true | 16650.2 | 61066.9 | 0.134321 | 0.202689 | 8.61213e+06 | 0.220767 | 0.75827 | 0.0547626 | 8.00326e-06 | 1280 | 7750.41ms | 1066167 |

----
### Semantic Scholar Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 16918.6 | 484111 | 0.0825722 | 0.410422 | 1.02268e+08 | 0.215551 | 0.585247 | 0.0345814 | 0.00105504 | 640 | 7494.7ms | 8588350 |
| simdjson (stage-1) | 2(Loss) | true | 13047.3 | 627753 | 0.288188 | 0.0423302 | 1.30915e+08 | 0.279696 | 0.716046 | 0.0503556 | 0.00245938 | 40 | 9279.73ms | 8588350 |

----
### Semantic Scholar Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 17551.8 | 563883 | 0.0853657 | 0.0388094 | 1.48295e+08 | 0.207892 | 0.647398 | 0.0333551 | 6.84298e-05 | 640 | 8457.97ms | 10377903 |
| simdjson (stage-1) | 2(Loss) | true | 15436.1 | 641167 | 0.0732542 | 0.103915 | 1.41185e+08 | 0.236488 | 0.717208 | 0.0501022 | 0.00111701 | 640 | 9471.63ms | 10377903 |

----
### Twitter Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 21718.5 | 20502.2 | 0.131039 | 0.01448 | 1.84775e+06 | 0.170689 | 0.597184 | 0.0353134 | 1.34613e-05 | 2560 | 5429.66ms | 466906 |
| simdjson (stage-1) | 2(Loss) | true | 18214.1 | 24446.8 | 0.115446 | 0.128128 | 2.03912e+06 | 0.203476 | 0.75451 | 0.0544371 | 0.000215463 | 2560 | 5711.03ms | 466906 |

----
### Twitter Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 19298.5 | 31207.6 | 0.0995421 | 0.00277702 | 38600.6 | 0.193397 | 0.65505 | 0.0337396 | 1.02927e-05 | 40 | 6042.18ms | 631514 |
| simdjson (stage-1) | 2(Loss) | true | 18161.7 | 33160.9 | 0.106083 | 0.024617 | 3.16797e+06 | 0.203681 | 0.749345 | 0.0534747 | 0.000301856 | 2560 | 6138.29ms | 631514 |

----
### Update Center Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 22477.2 | 22612.7 | 0.148828 | 0.153052 | 2.89941e+06 | 0.164829 | 0.576684 | 0.0335317 | 2.35991e-05 | 2560 | 5542.37ms | 532959 |
| simdjson (stage-1) | 2(Loss) | true | 18229.3 | 27881.9 | 0.24923 | 0.0990308 | 3.09048e+06 | 0.202363 | 0.745284 | 0.0533719 | 0.000258697 | 640 | 5823.93ms | 532959 |

----
### Update Center Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 18971.1 | 35429.4 | 0.121365 | 0.0772819 | 2.36661e+06 | 0.19493 | 0.645519 | 0.0333109 | 4.25174e-05 | 1280 | 6246.13ms | 704785 |
| simdjson (stage-1) | 2(Loss) | true | 17709.9 | 37952.6 | 0.106227 | 0.188754 | 4.16096e+06 | 0.208396 | 0.747065 | 0.0534972 | 0.000338719 | 2560 | 6398.36ms | 704785 |
