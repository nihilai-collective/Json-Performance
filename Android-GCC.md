# Json-Performance: Stage-1 Parsing (SVE2, Pixel 10)
Just a bit of performance profiling of some JSON libraries (compiled and run on Android 16 using the GCC 16.2.0 compiler).  

Latest results: (Jan 01, 2027)
#### Here are the commits we used:
----
| Jsonifier: [951e1d3](https://github.com/nihilai-collective/Jsonifier/commit/951e1d3)  
| simdjson: [e14847559](https://github.com/simdjson/simdjson/commit/e14847559)  

#### How We Benchmarked & What We Tested

| Library | Active Implementation |
| :--- | :--- |
| **Jsonifier (stage-1)** | `SVE2` |
| **simdjson (stage-1)** | `arm64` |

> Each library picks its own instruction-set implementation at build or run time, and these are the ones that produced the results below.

> **Sampling (Google Tensor G5 (Cortex-X4)-SVE2):**  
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
*Generated with BenchmarkSuite commit: [32342cd](https://github.com/nihilai-collective/benchmarksuite/commit/32342cd)*

----
### Bool Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Android-GCC/Bool%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Bool%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 977.623 | 0.187163 | 5929.82ms | 477723 | 640 | 4.86891e+08 | 466020 | 0.203854 | 1(Win) | true |
| simdjson (stage-1) | 564.469 | 0.304565 | 5148.6ms | 477723 | 320 | 1.93367e+09 | 807116 | 0.207708 | 2(Loss) | true |

----
### Double Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Android-GCC/Double%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Double%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1226.35 | 0.558284 | 6952.41ms | 1427089 | 40 | 1.53549e+09 | 1.10978e+06 | 0.138755 | 1(Win) | true |
| simdjson (stage-1) | 741.563 | 0.326601 | 5694.74ms | 1427089 | 80 | 2.87429e+09 | 1.83528e+06 | 0.535454 | 2(Loss) | true |

----
### Int64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Android-GCC/Int64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Int64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 762.232 | 0.225376 | 7980.17ms | 501648 | 640 | 1.28062e+09 | 627642 | 0.00307043 | 1(Win) | true |
| simdjson (stage-1) | 474.412 | 0.34149 | 6367.78ms | 501648 | 160 | 1.89741e+09 | 1.00842e+06 | 0.131493 | 2(Loss) | true |

----
### String Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Android-GCC/String%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/String%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 4046.42 | 0.188969 | 9089.73ms | 6127099 | 320 | 2.38286e+09 | 1.44406e+06 | 0.198598 | 1(Win) | true |
| simdjson (stage-1) | 2324.17 | 0.0773782 | 7800.01ms | 6127099 | 160 | 6.05525e+08 | 2.51413e+06 | 0.079253 | 2(Loss) | true |

----
### Uint64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Android-GCC/Uint64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Uint64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 772.687 | 0.199552 | 7900.95ms | 501973 | 640 | 9.78236e+08 | 619550 | 0.183272 | 1(Win) | true |
| simdjson (stage-1) | 491.234 | 0.320748 | 6128.73ms | 501973 | 160 | 1.56326e+09 | 974523 | 0.179854 | 2(Loss) | true |

----
### Apache Builds Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 8487.51 | 0.0220476 | 1110.18ms | 94653 | 80 | 439.866 | 10635.4 | 0.000352594 | 1(Win) | true |
| simdjson (stage-1) | 7065.76 | 0.0216895 | 1342.64ms | 94653 | 40 | 307.122 | 12775.4 | 0.0188477 | 2(Loss) | true |

----
### Apache Builds Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 8446.67 | 0.0303423 | 1447.26ms | 124597 | 40 | 728.789 | 14067.7 | 0.0239969 | 1(Win) | true |
| simdjson (stage-1) | 7395.25 | 0.0256919 | 1671.28ms | 124597 | 30 | 511.237 | 16067.7 | 0.0215707 | 2(Loss) | true |

----
### Canada Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Canada%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Canada%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 7754.97 | 0.0879566 | 7054.62ms | 2251027 | 640 | 3.79419e+07 | 276822 | 0.0670408 | 1(Win) | true |
| simdjson (stage-1) | 6572.32 | 0.0636378 | 8352.06ms | 2251027 | 1280 | 5.53049e+07 | 326634 | 0.0651908 | 2(Loss) | true |

----
### Canada Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Canada%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Canada%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 9009.04 | 0.182616 | 7238.92ms | 5373214 | 640 | 6.90509e+08 | 568795 | 0.229529 | 1(Win) | true |
| simdjson (stage-1) | 6827.91 | 0.136032 | 9570.9ms | 5373214 | 640 | 6.67043e+08 | 750493 | 0.204392 | 2(Loss) | true |

----
### CitmCatalog Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 4914.26 | 0.0436918 | 9701.66ms | 500299 | 4890 | 8.79936e+06 | 97089.4 | 0.0804723 | 1(Win) | true |
| simdjson (stage-1) | 4788.97 | 0.072621 | 5072.97ms | 500299 | 2560 | 1.34011e+07 | 99629.4 | 0.01762 | 2(Loss) | true |

----
### CitmCatalog Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 7799.65 | 0.100871 | 7151.16ms | 1151920 | 1280 | 2.58365e+07 | 140847 | 0.0210939 | 1(Win) | true |
| simdjson (stage-1) | 7328.84 | 0.135225 | 7804.04ms | 1151920 | 30 | 1.23257e+06 | 149895 | 0.0410563 | 2(Loss) | true |

----
### Discord Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Discord%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Discord%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 5677.55 | 0.03249 | 974.696ms | 56369 | 160 | 1514.19 | 9468.46 | 0.00712842 | 1(Win) | true |
| simdjson (stage-1) | 5447.95 | 0.0217094 | 1022.94ms | 56369 | 80 | 367.114 | 9867.5 | 0.0755574 | 2(Loss) | true |

----
### Discord Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Discord%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Discord%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (stage-1) | 6896.44 | 0.0241604 | 1195.68ms | 83958 | 30 | 236.051 | 11610.1 | 0.0831913 | 1(Win) | true |
| Jsonifier (stage-1) | 6862.94 | 0.0245209 | 1215.7ms | 83958 | 160 | 1309.47 | 11666.8 | 0.0128586 | 2(Loss) | true |

----
### Github Events Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Github%20Events%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Github%20Events%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 9801.98 | 0.0364825 | 552.522ms | 53331 | 160 | 573.351 | 5188.79 | 0.0320505 | 1(Win) | true |
| simdjson (stage-1) | 7314.71 | 0.036214 | 721.169ms | 53331 | 30 | 190.213 | 6953.17 | 0.0753222 | 2(Loss) | true |

----
### Github Events Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 9166.48 | 0.0176435 | 698.089ms | 65103 | 160 | 228.5 | 6773.27 | 0.00784272 | 1(Win) | true |
| simdjson (stage-1) | 7567.07 | 0.0369784 | 846.742ms | 65103 | 30 | 276.162 | 8204.9 | 0.042269 | 2(Loss) | true |

----
### Google Maps Response Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 4939.48 | 0.0482219 | 237.219ms | 11812 | 160 | 193.506 | 2280.56 | 0.158153 | 1(Win) | true |
| simdjson (stage-1) | 4791.7 | 0.047157 | 245.318ms | 11812 | 160 | 196.644 | 2350.9 | 0.0558609 | 2(Loss) | true |

----
### Google Maps Response Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 7708.46 | 0.0542318 | 326.617ms | 25388 | 80 | 232.124 | 3140.95 | 0.0517627 | 1(Win) | true |
| simdjson (stage-1) | 7181.14 | 0.0521802 | 351.663ms | 25388 | 160 | 495.224 | 3371.59 | 0.0131632 | 2(Loss) | true |

----
### Instruments Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Instruments%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Instruments%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 5317.61 | 0.0216654 | 1964.68ms | 108313 | 40 | 708.471 | 19425.1 | 0.00321759 | 1(Win) | true |
| simdjson (stage-1) | 5077.18 | 0.333542 | 2064.29ms | 108313 | 80 | 368390 | 20345 | 0.179022 | 2(Loss) | true |

----
### Instruments Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Instruments%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Instruments%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 7094.48 | 0.0395832 | 2527.1ms | 183677 | 40 | 3820.76 | 24690.8 | 0.0097887 | 1(Win) | true |
| simdjson (stage-1) | 7027.92 | 0.0413495 | 2533.72ms | 183677 | 30 | 3186.52 | 24924.6 | 0.0772257 | 2(Loss) | true |

----
### Marine IK Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (stage-1) | 3725.06 | 0.0662439 | 5960.63ms | 1834197 | 640 | 6.19297e+07 | 469584 | 0.0602018 | 1(Win) | true |
| Jsonifier (stage-1) | 3618.1 | 0.208841 | 6167.45ms | 1834197 | 80 | 8.15553e+07 | 483466 | 0.41476 | 2(Loss) | true |

----
### Marine IK Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 6788.5 | 0.318741 | 6488.92ms | 7351818 | 320 | 3.46792e+09 | 1.03281e+06 | 0.186684 | 1(Win) | true |
| simdjson (stage-1) | 5923.87 | 0.669235 | 7420.87ms | 7351818 | 80 | 5.0191e+09 | 1.18356e+06 | 0.0888931 | 2(Loss) | true |

----
### Mesh Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Mesh%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Mesh%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 5322.54 | 0.116566 | 5943.53ms | 650573 | 1280 | 2.36323e+07 | 116567 | 0.030963 | 1(Win) | true |
| simdjson (stage-1) | 4883.35 | 0.123573 | 6562.05ms | 650573 | 160 | 3.94388e+06 | 127051 | 0.0490212 | 2(Loss) | true |

----
### Mesh Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Mesh%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Mesh%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 7080.87 | 0.168868 | 7432.28ms | 1066167 | 80 | 4.70392e+06 | 143595 | 0.0138478 | 1(Win) | true |
| simdjson (stage-1) | 6766.93 | 0.0562977 | 7685.01ms | 1066167 | 2560 | 1.83185e+07 | 150257 | 0.0404256 | 2(Loss) | true |

----
### Semantic Scholar Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Semantic%20Scholar%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Semantic%20Scholar%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 5991.8 | 0.335139 | 8655.1ms | 8588350 | 320 | 6.71592e+09 | 1.36695e+06 | 0.0247814 | 1(Win) | true |
| simdjson (stage-1) | 4945.28 | 0.507334 | 5123.29ms | 8588350 | 160 | 1.12966e+10 | 1.65622e+06 | 0.627195 | 2(Loss) | true |

----
### Semantic Scholar Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Semantic%20Scholar%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Semantic%20Scholar%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 6010.82 | 0.421155 | 5103.92ms | 10377903 | 160 | 7.69406e+09 | 1.64656e+06 | 0.390965 | 1(Win) | true |
| simdjson (stage-1) | 5457.1 | 1.00809 | 5496.74ms | 10377903 | 40 | 1.33708e+10 | 1.81363e+06 | 0.885727 | 2(Loss) | true |

----
### Twitter Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Twitter%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Twitter%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 8528.12 | 0.0184362 | 5348.62ms | 466906 | 30 | 2779.8 | 52212.7 | 0.016596 | 1(Win) | true |
| simdjson (stage-1) | 6710.76 | 0.111563 | 6626.65ms | 466906 | 2560 | 1.4028e+07 | 66352.6 | 0.110154 | 2(Loss) | true |

----
### Twitter Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Twitter%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Twitter%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 8536.05 | 0.0729808 | 7044.5ms | 631514 | 4890 | 1.29652e+07 | 70554.7 | 0.02175 | 1(Win) | true |
| simdjson (stage-1) | 7528.31 | 0.0277134 | 8219.33ms | 631514 | 30 | 14746 | 79999.2 | 0.00858268 | 2(Loss) | true |

----
### Update Center Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Update%20Center%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Update%20Center%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 8793.67 | 0.021085 | 5916.39ms | 532959 | 40 | 5940.92 | 57799.5 | 0.0435656 | 1(Win) | true |
| simdjson (stage-1) | 7103.55 | 0.166729 | 7269.04ms | 532959 | 160 | 2.2771e+06 | 71551.4 | 0.0390388 | 2(Loss) | true |

----
### Update Center Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Update%20Center%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Update%20Center%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 8675.14 | 0.0691378 | 7897.18ms | 704785 | 30 | 86082.1 | 77478.3 | 0.0169108 | 1(Win) | true |
| simdjson (stage-1) | 7366.61 | 0.0606819 | 9095.21ms | 704785 | 4890 | 1.49902e+07 | 91240.8 | 0.0826628 | 2(Loss) | true |
