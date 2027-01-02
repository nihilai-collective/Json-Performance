# Json-Performance: Stage-1 Parsing
Just a bit of performance profiling of some JSON libraries (compiled and run on Linux 7.0.0-56-generic using the Clang 24.0.0 compiler).  

Latest results: (Jan 01, 2027)
#### Here are the commits we used:
----
| Jsonifier: [951e1d3](https://github.com/nihilai-collective/Jsonifier/commit/951e1d3)  
| simdjson: [e14847559](https://github.com/simdjson/simdjson/commit/e14847559)  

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
*Generated with BenchmarkSuite commit: [55f39cf](https://github.com/nihilai-collective/benchmarksuite/commit/55f39cf)*

----
### Bool Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Bool%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Bool%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 1280.61 | 355761 | 0.0377465 | 0.0833291 | 5.77058e+06 | 4.015 | 12.2803 | 2.83741 | 0.0521758 | 0.368116 | 0.000318614 | 320 | 9287.71ms | 477723 |
| simdjson (stage-1) | 2(Loss) | true | 882.445 | 516284 | 0.0921748 | 0.0365606 | 1.44938e+08 | 5.8201 | 22.3051 | 5.18662 | 0.0526471 | 0.367952 | 0.00091316 | 640 | 6668.38ms | 477723 |

----
### Double Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Double%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Double%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 1503.21 | 905379 | 0.0620161 | 0.177537 | 2.52208e+07 | 3.42822 | 8.10236 | 2.28033 | 0.0647834 | 0.139972 | 0.00111095 | 80 | 5738.55ms | 1427089 |
| simdjson (stage-1) | 2(Loss) | true | 1010.98 | 1.34619e+06 | 0.131287 | 0.198448 | 9.37082e+07 | 5.16392 | 14.8146 | 3.74429 | 0.0905534 | 0.139977 | 0.000654549 | 30 | 8616.21ms | 1427089 |

----
### Int64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Int64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Int64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 969.838 | 493287 | 0.0852972 | 0.0125424 | 2.83263e+07 | 5.30637 | 11.9808 | 2.79747 | 0.106626 | 0.358036 | 0.0013776 | 160 | 6377.43ms | 501648 |
| simdjson (stage-1) | 2(Loss) | true | 590.233 | 810543 | 0.0693771 | 0.0474929 | 9.48648e+06 | 8.7199 | 27.93 | 6.18583 | 0.110612 | 0.358156 | 0.000295626 | 30 | 5162.44ms | 501648 |

----
### String Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/String%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/String%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 5871.12 | 995255 | 0.137639 | 0.0741622 | 6.00482e+08 | 0.874703 | 2.81075 | 0.289573 | 0.0116581 | 0.045323 | 0.000524992 | 320 | 6402.03ms | 6127099 |
| simdjson (stage-1) | 2(Loss) | true | 5095 | 1.14686e+06 | 0.119559 | 0.0450513 | 6.01642e+08 | 1.00039 | 3.356 | 0.324101 | 0.0108606 | 0.0453983 | 0.00070518 | 320 | 7305.93ms | 6127099 |

----
### Uint64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Uint64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Uint64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 965.601 | 495773 | 0.0525373 | 0.0700386 | 4.34192e+07 | 5.33135 | 11.9769 | 2.79695 | 0.106668 | 0.391357 | 0.00197507 | 640 | 6404.78ms | 501973 |
| simdjson (stage-1) | 2(Loss) | true | 590.262 | 811028 | 0.0299203 | 0.127078 | 1.88432e+07 | 8.7133 | 27.9179 | 6.18361 | 0.109765 | 0.391764 | 0.00270329 | 320 | 5165.13ms | 501973 |

----
### Apache Builds Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 16413.8 | 5499.52 | 0.0459054 | 0.00485814 | 8158.07 | 0.316013 | 1.72784 | 0.0888192 | 2.14187e-05 | 1.7168e-06 | 4.45707e-07 | 1280 | 1266.96ms | 94653 |
| simdjson (stage-1) | 2(Loss) | true | 13865 | 6510.49 | 0.048193 | 0.0154414 | 12601 | 0.373891 | 1.79934 | 0.0771978 | 2.14352e-05 | 5.71991e-06 | 3.88756e-06 | 1280 | 1366.49ms | 94653 |

----
### Apache Builds Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 16288.7 | 7294.93 | 0.0292047 | 0.0437139 | 1452.44 | 0.318227 | 1.76483 | 0.0809249 | 1.6428e-05 | 3.98786e-06 | 2.40776e-06 | 320 | 1451.09ms | 124597 |
| simdjson (stage-1) | 2(Loss) | true | 15176.8 | 7829.37 | 0.0318756 | 0.0264259 | 7972.22 | 0.341099 | 1.6338 | 0.0692714 | 2.89872e-05 | 1.06594e-06 | 2.06917e-07 | 1280 | 1498.32ms | 124597 |

----
### Canada Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 14831.9 | 144738 | 0.0132619 | 0.0982855 | 943233 | 0.346985 | 1.69308 | 0.0767353 | 0.00152896 | 0.0248375 | 3.85437e-05 | 2560 | 7840.64ms | 2251027 |
| simdjson (stage-1) | 2(Loss) | true | 12411.8 | 172960 | 0.017224 | 0.157445 | 1.13598e+06 | 0.414623 | 1.88064 | 0.080645 | 0.000926741 | 0.024714 | 3.20218e-05 | 1280 | 9274.56ms | 2251027 |

----
### Canada Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 18091.4 | 283245 | 0.0416325 | 0.134162 | 8.8996e+06 | 0.280769 | 1.41069 | 0.0539034 | 0.000826418 | 0.0195681 | 2.14054e-05 | 640 | 7397.47ms | 5373214 |
| simdjson (stage-1) | 2(Loss) | true | 15892.7 | 322430 | 0.0184265 | 0.0606803 | 2.25911e+06 | 0.323715 | 1.40135 | 0.0578109 | 0.000916654 | 0.0196062 | 2.33828e-06 | 640 | 8448.9ms | 5373214 |

----
### CitmCatalog Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 10874 | 43877.4 | 0.0448549 | 0.0433691 | 123951 | 0.473651 | 2.49417 | 0.124256 | 5.15754e-05 | 2.8358e-06 | 1.43664e-07 | 320 | 5105.44ms | 500299 |
| simdjson (stage-1) | 2(Loss) | true | 9772.75 | 48821.7 | 0.0373019 | 0.00663171 | 106130 | 0.527057 | 2.56215 | 0.112557 | 1.50785e-05 | 1.27674e-05 | 1.21865e-05 | 320 | 5592.96ms | 500299 |

----
### CitmCatalog Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 14820 | 74126.8 | 0.0356712 | 0.0457779 | 1.78989e+06 | 0.34571 | 1.85431 | 0.0847395 | 0.000532199 | 0.00345273 | 7.3739e-06 | 2560 | 8171.41ms | 1151920 |
| simdjson (stage-1) | 2(Loss) | true | 14331 | 76655.8 | 0.0182889 | 0.0364418 | 503157 | 0.35926 | 1.72236 | 0.0731275 | 0.000111293 | 0.00306261 | 1.29149e-05 | 2560 | 8393.61ms | 1151920 |

----
### Discord Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 11811.5 | 4551.29 | 0.0672951 | 0.0817056 | 6003.67 | 0.446982 | 2.28679 | 0.115702 | 5.33039e-05 | 1.74631e-06 | 8.31574e-08 | 640 | 1173.13ms | 56369 |
| simdjson (stage-1) | 2(Loss) | true | 10771.6 | 4990.67 | 0.0340674 | 0.00716129 | 7400.09 | 0.487474 | 2.35608 | 0.103656 | 3.5432e-05 | 2.14823e-06 | 2.97981e-07 | 2560 | 1213.08ms | 56369 |

----
### Discord Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 13231.2 | 6051.51 | 0.0372147 | 0.0212931 | 12983.6 | 0.392194 | 2.09107 | 0.0968938 | 4.91782e-05 | 2.01459e-06 | 1.25621e-07 | 2560 | 1325.65ms | 83958 |
| simdjson (stage-1) | 2(Loss) | true | 13074.5 | 6124.04 | 0.155201 | 0.171647 | 14454 | 0.403382 | 1.957 | 0.0848402 | 4.21342e-05 | 2.60547e-06 | 0 | 160 | 1334.79ms | 83958 |

----
### Github Events Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 18168.4 | 2799.39 | 0.0304617 | 0.0864706 | 3555.83 | 0.288712 | 1.51938 | 0.0779284 | 3.77816e-05 | 2.33139e-06 | 2.4541e-07 | 4890 | 999.237ms | 53331 |
| simdjson (stage-1) | 2(Loss) | true | 16014.5 | 3175.89 | 0.037882 | 0.223509 | 7077.92 | 0.328164 | 1.54767 | 0.0662842 | 4.81041e-05 | 2.71101e-06 | 2.49244e-07 | 4890 | 1034.13ms | 53331 |

----
### Github Events Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 16719.6 | 3713.42 | 0.0441802 | 0.0272982 | 13161.7 | 0.311509 | 1.65338 | 0.0747892 | 4.72116e-05 | 1.92239e-06 | 1.57058e-07 | 4890 | 1090.23ms | 65103 |
| simdjson (stage-1) | 2(Loss) | true | 16594.3 | 3741.46 | 0.0330479 | 0.255805 | 7476.15 | 0.315309 | 1.48635 | 0.0631001 | 3.06986e-05 | 2.52863e-06 | 7.94714e-07 | 4890 | 1090.42ms | 65103 |

----
### Google Maps Response Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 10736.5 | 1049.2 | 0.118783 | 0.0113168 | 1988.1 | 0.507478 | 2.49263 | 0.127413 | 8.51888e-05 | 5.42351e-06 | 1.05825e-06 | 1280 | 810.828ms | 11812 |
| simdjson (stage-1) | 2(Loss) | true | 9808.11 | 1148.52 | 0.0959582 | 0.000544176 | 194.339 | 0.549567 | 2.57272 | 0.116746 | 8.46597e-05 | 1.64028e-05 | 1.05825e-05 | 160 | 818.128ms | 11812 |

----
### Google Maps Response Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 15443.6 | 1567.77 | 0.0900854 | 0.116803 | 59.8402 | 0.349777 | 1.8879 | 0.0879549 | 5.51442e-05 | 2.62591e-06 | 0 | 30 | 871.57ms | 25388 |
| simdjson (stage-1) | 2(Loss) | true | 14110 | 1715.93 | 0.061277 | 0.0719271 | 33.1678 | 0.374615 | 1.76071 | 0.0767292 | 7.87774e-05 | 5.25183e-06 | 0 | 30 | 879.137ms | 25388 |

----
### Instruments Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 11344.6 | 9105.24 | 0.0357452 | 0.00493387 | 13559 | 0.455947 | 2.36345 | 0.118453 | 1.92728e-05 | 1.05308e-06 | 6.4916e-08 | 1280 | 1628.19ms | 108313 |
| simdjson (stage-1) | 2(Loss) | true | 10257.7 | 10070 | 0.0597432 | 0.0145522 | 23164.2 | 0.504113 | 2.4425 | 0.108898 | 3.94834e-05 | 2.6832e-06 | 1.61569e-06 | 640 | 1723.3ms | 108313 |

----
### Instruments Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 13839 | 12657.5 | 0.031516 | 0.0402454 | 77816.1 | 0.372568 | 2.0443 | 0.094002 | 2.57198e-05 | 8.09414e-07 | 1.11336e-07 | 4890 | 1987.41ms | 183677 |
| simdjson (stage-1) | 2(Loss) | true | 13159.2 | 13311.5 | 0.0147065 | 0.00645895 | 18740.6 | 0.392549 | 1.91194 | 0.0823457 | 2.8403e-05 | 6.94738e-07 | 1.18016e-07 | 4890 | 2052.09ms | 183677 |

----
### Marine IK Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 9152.55 | 191119 | 0.0430098 | 0.138607 | 2.16219e+06 | 0.562406 | 2.86511 | 0.136891 | 0.00123309 | 0.0377147 | 5.72458e-07 | 320 | 5096.95ms | 1834197 |
| simdjson (stage-1) | 2(Loss) | true | 7199.61 | 242961 | 0.0486139 | 0.129837 | 4.46421e+06 | 0.715608 | 3.07998 | 0.152979 | 0.00416696 | 0.0376696 | 2.80811e-05 | 320 | 6387.87ms | 1834197 |

----
### Marine IK Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 15168.1 | 462236 | 0.0840066 | 0.247081 | 4.82508e+07 | 0.335344 | 1.62369 | 0.0669805 | 0.00122703 | 0.0211451 | 6.7726e-05 | 320 | 5967.68ms | 7351818 |
| simdjson (stage-1) | 2(Loss) | true | 14166.6 | 494913 | 0.0751803 | 0.0421374 | 8.86025e+07 | 0.363014 | 1.57423 | 0.0660411 | 0.0010597 | 0.0211948 | 5.73155e-05 | 640 | 6376.2ms | 7351818 |

----
### Mesh Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 13401.9 | 46294.6 | 0.0139207 | 0.0227096 | 106321 | 0.384462 | 2.14167 | 0.0978354 | 2.86971e-05 | 5.54619e-06 | 5.86622e-07 | 2560 | 5364.19ms | 650573 |
| simdjson (stage-1) | 2(Loss) | true | 10547.6 | 58822.4 | 0.0193444 | 0.024878 | 331465 | 0.488524 | 2.39742 | 0.11673 | 1.8097e-05 | 0.00049331 | 6.34657e-07 | 2560 | 6607.9ms | 650573 |

----
### Mesh Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 14849.9 | 68470.3 | 0.0523038 | 0.142231 | 1.64165e+06 | 0.346006 | 1.90678 | 0.0770715 | 3.5627e-05 | 0.00292224 | 2.20819e-05 | 1280 | 7591.49ms | 1066167 |
| simdjson (stage-1) | 2(Loss) | true | 13118 | 77510.1 | 0.0566396 | 0.151062 | 2.46699e+06 | 0.392612 | 1.89121 | 0.0809799 | 0.000157804 | 0.00313535 | 7.82593e-06 | 1280 | 8481.37ms | 1066167 |

----
### Semantic Scholar Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 11713.2 | 699255 | 0.0435367 | 0.157268 | 5.93146e+07 | 0.437458 | 1.52109 | 0.0751125 | 0.00604821 | 0.0208659 | 4.16438e-05 | 640 | 9002.26ms | 8588350 |
| simdjson (stage-1) | 2(Loss) | true | 10579 | 774218 | 0.0243565 | 0.135352 | 5.68953e+06 | 0.486296 | 1.51441 | 0.0633538 | 0.00609732 | 0.0208886 | 2.23151e-05 | 160 | 9952.16ms | 8588350 |

----
### Semantic Scholar Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 11967.7 | 826986 | 0.0501087 | 0.0651925 | 5.49506e+07 | 0.42844 | 1.64086 | 0.0718481 | 0.00462202 | 0.0199793 | 6.79596e-05 | 320 | 5266.5ms | 10377903 |
| simdjson (stage-1) | 2(Loss) | true | 11658.1 | 848947 | 0.0589456 | 0.048278 | 4.00667e+07 | 0.442092 | 1.44474 | 0.0600498 | 0.00470138 | 0.0199884 | 6.4874e-05 | 160 | 5403.49ms | 10377903 |

----
### Twitter Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 16344.7 | 27242.9 | 0.0236719 | 0.102536 | 203368 | 0.31548 | 1.69433 | 0.0858204 | 2.139e-05 | 1.93284e-06 | 1.17819e-06 | 4890 | 3438.72ms | 466906 |
| simdjson (stage-1) | 2(Loss) | true | 14412 | 30896.1 | 0.0238628 | 0.126307 | 69576.4 | 0.358168 | 1.7282 | 0.0739293 | 4.99465e-06 | 9.95583e-07 | 2.09156e-07 | 1280 | 3791.15ms | 466906 |

----
### Twitter Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 16277.7 | 36999 | 0.0433518 | 0.0579318 | 1.25807e+06 | 0.315763 | 1.73743 | 0.0784876 | 3.4572e-05 | 2.93028e-06 | 1.55468e-06 | 4890 | 4426.32ms | 631514 |
| simdjson (stage-1) | 2(Loss) | true | 15795.7 | 38128 | 0.0205035 | 0.0110041 | 156453 | 0.327499 | 1.57855 | 0.0666621 | 2.41953e-05 | 4.7443e-07 | 2.43091e-07 | 2560 | 4538.69ms | 631514 |

----
### Update Center Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 16942.7 | 29999.4 | 0.0354934 | 0.0150859 | 72560.4 | 0.304178 | 1.66765 | 0.0846257 | 1.56497e-05 | 1.3574e-06 | 1.02611e-06 | 640 | 3721.44ms | 532959 |
| simdjson (stage-1) | 2(Loss) | true | 14572.3 | 34879.2 | 0.036206 | 0.0036108 | 51032.1 | 0.353667 | 1.71643 | 0.0728481 | 7.66358e-06 | 9.32295e-07 | 9.38158e-08 | 320 | 4192.13ms | 532959 |

----
### Update Center Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 16482.7 | 40778.3 | 0.0297314 | 0.126992 | 718781 | 0.31161 | 1.73483 | 0.0784651 | 1.72731e-05 | 1.8425e-06 | 9.49107e-07 | 4890 | 4806.97ms | 704785 |
| simdjson (stage-1) | 2(Loss) | true | 15725.3 | 42742.4 | 0.0557342 | 0.0212566 | 45399.6 | 0.327657 | 1.58541 | 0.0666644 | 1.128e-05 | 4.61134e-07 | 1.59623e-07 | 80 | 4966.15ms | 704785 |
