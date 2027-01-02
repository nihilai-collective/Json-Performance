# Json-Performance: Stage-1 Parsing
Just a bit of performance profiling of some JSON libraries (compiled and run on Linux 7.0.0-56-generic using the GCC 16.2.1 compiler).  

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

<p align="left"><a href="./graphs/Linux-GCC/Bool%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Bool%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 1431.68 | 318221 | 0.0374973 | 0.00211286 | 1.8225e+07 | 3.59432 | 11.0244 | 2.62808 | 0.0513022 | 0.367885 | 0.000186526 | 1280 | 8334.49ms | 477723 |
| simdjson (stage-1) | 2(Loss) | true | 815.922 | 558377 | 0.116045 | 0.0954541 | 2.68714e+08 | 6.30294 | 26.3062 | 5.53584 | 0.0593178 | 0.367905 | 0.000994441 | 640 | 7245.99ms | 477723 |

----
### Double Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Double%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Double%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 1718.71 | 791858 | 0.177936 | 0.298584 | 3.17644e+08 | 3.04596 | 7.68193 | 2.21025 | 0.0655718 | 0.139947 | 2.34875e-05 | 160 | 5061.96ms | 1427089 |
| simdjson (stage-1) | 2(Loss) | true | 941.301 | 1.44585e+06 | 0.0445626 | 0.0564935 | 1.32842e+08 | 5.53409 | 15.7343 | 3.88343 | 0.0950674 | 0.139934 | 0.000228308 | 320 | 9180.34ms | 1427089 |

----
### Int64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Int64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Int64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 1085.81 | 440599 | 0.105849 | 0.0546131 | 3.48003e+07 | 4.74238 | 10.7847 | 2.59812 | 0.109789 | 0.358138 | 0.000367713 | 160 | 5692.64ms | 501648 |
| simdjson (stage-1) | 2(Loss) | true | 618.266 | 773791 | 0.0812561 | 0.0508901 | 2.53011e+08 | 8.36336 | 30.5214 | 6.78429 | 0.112767 | 0.35817 | 0.000340621 | 640 | 9968.99ms | 501648 |

----
### String Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/String%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/String%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 6191.94 | 943688 | 0.105327 | 0.0601089 | 7.90364e+07 | 0.831339 | 3.08876 | 0.299585 | 0.0113646 | 0.045323 | 0.000225739 | 80 | 6048.33ms | 6127099 |
| simdjson (stage-1) | 2(Loss) | true | 4910.6 | 1.18993e+06 | 0.092468 | 0.106743 | 3.87412e+08 | 1.04671 | 3.9888 | 0.348882 | 0.0106775 | 0.0453773 | 0.000408793 | 320 | 7547.28ms | 6127099 |

----
### Uint64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Uint64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Uint64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 1097.89 | 436036 | 0.0906105 | 0.00237647 | 2.4976e+07 | 4.72654 | 10.7816 | 2.59774 | 0.109405 | 0.390235 | 0.000129601 | 160 | 5685.25ms | 501973 |
| simdjson (stage-1) | 2(Loss) | true | 614.152 | 779479 | 0.114291 | 0.23893 | 2.53971e+08 | 8.38717 | 30.5077 | 6.7812 | 0.112898 | 0.392025 | 0.00101538 | 320 | 9975.29ms | 501973 |

----
### Apache Builds Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 16506.1 | 5468.78 | 0.0735715 | 0.00585676 | 10360.5 | 0.314637 | 1.66099 | 0.0732149 | 3.24211e-05 | 8.15479e-06 | 6.71862e-06 | 640 | 1258.91ms | 94653 |
| simdjson (stage-1) | 2(Loss) | true | 13664.2 | 6606.18 | 0.0313609 | 0.0162753 | 171.687 | 0.3865 | 1.96807 | 0.0771766 | 2.13939e-05 | 1.84886e-06 | 0 | 40 | 1385.49ms | 94653 |

----
### Apache Builds Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 16505 | 7199.32 | 0.0438586 | 0.0382051 | 12761.5 | 0.314351 | 1.65753 | 0.0653307 | 1.79203e-05 | 1.12237e-06 | 1.44215e-07 | 1280 | 1430.83ms | 124597 |
| simdjson (stage-1) | 2(Loss) | true | 14460.2 | 8217.41 | 0.0266863 | 0.0990292 | 12310.8 | 0.358291 | 1.79637 | 0.0692554 | 1.66098e-05 | 9.68748e-07 | 9.71883e-08 | 2560 | 1532.48ms | 124597 |

----
### Canada Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 15321.3 | 140115 | 0.0575742 | 0.0135498 | 4.16492e+06 | 0.336085 | 1.6526 | 0.0767335 | 0.00151564 | 0.0245478 | 1.65064e-05 | 640 | 7586.51ms | 2251027 |
| simdjson (stage-1) | 2(Loss) | true | 11322.3 | 189604 | 0.031526 | 0.0406971 | 4.57346e+06 | 0.454644 | 2.05501 | 0.0806477 | 0.00183752 | 0.0243332 | 2.36951e-05 | 1280 | 5041.57ms | 2251027 |

----
### Canada Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 19145.4 | 267651 | 0.0147284 | 0.0428587 | 994555 | 0.268868 | 1.31069 | 0.0539022 | 0.000835728 | 0.0195627 | 1.64578e-05 | 640 | 7037.22ms | 5373214 |
| simdjson (stage-1) | 2(Loss) | true | 15477.9 | 331072 | 0.0589453 | 0.024964 | 4.87476e+07 | 0.332353 | 1.55291 | 0.057812 | 0.000746926 | 0.0195995 | 3.83058e-05 | 1280 | 8669.53ms | 5373214 |

----
### CitmCatalog Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 10498.5 | 45446.7 | 0.0471267 | 0.00185654 | 73393.7 | 0.490734 | 2.44668 | 0.108627 | 3.38298e-05 | 1.68274e-05 | 1.62653e-05 | 160 | 5257.94ms | 500299 |
| simdjson (stage-1) | 2(Loss) | true | 9756.83 | 48901.3 | 0.00649128 | 0.00613554 | 49273.3 | 0.528074 | 2.75547 | 0.112563 | 2.09646e-05 | 6.0005e-07 | 1.5737e-07 | 4890 | 5608.32ms | 500299 |

----
### CitmCatalog Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 15792.6 | 69561.6 | 0.0207887 | 0.0130073 | 133837 | 0.326198 | 1.74783 | 0.0692089 | 0.000306575 | 0.00459309 | 4.87773e-06 | 640 | 7689.25ms | 1151920 |
| simdjson (stage-1) | 2(Loss) | true | 13609.3 | 80721.2 | 0.0313394 | 0.020363 | 409579 | 0.378344 | 1.88921 | 0.0731319 | 0.000533708 | 0.00447248 | 6.67364e-06 | 640 | 8794.44ms | 1151920 |

----
### Discord Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 11711.6 | 4590.12 | 0.0901475 | 0.0238907 | 5479.06 | 0.451812 | 2.23538 | 0.098902 | 3.57022e-05 | 4.37962e-06 | 0 | 320 | 1177.81ms | 56369 |
| simdjson (stage-1) | 2(Loss) | true | 10417 | 5160.56 | 0.0274194 | 0.178961 | 5125.65 | 0.498318 | 2.5442 | 0.103053 | 5.52927e-05 | 2.80656e-06 | 1.52455e-07 | 2560 | 1226.62ms | 56369 |

----
### Discord Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 13897.6 | 5761.32 | 0.029443 | 0.0958062 | 230.197 | 0.380338 | 1.99838 | 0.0804569 | 4.91317e-05 | 4.31764e-06 | 0 | 80 | 1294.94ms | 83958 |
| simdjson (stage-1) | 2(Loss) | true | 12399.1 | 6457.62 | 0.0232241 | 0.0611306 | 179.934 | 0.418262 | 2.13668 | 0.0844589 | 7.57819e-05 | 2.38214e-06 | 0 | 80 | 1357.05ms | 83958 |

----
### Github Events Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 18974.4 | 2680.48 | 0.0373536 | 0.027288 | 160.402 | 0.280972 | 1.4548 | 0.0644091 | 3.59781e-05 | 7.26594e-06 | 0 | 160 | 983.145ms | 53331 |
| simdjson (stage-1) | 2(Loss) | true | 15476.7 | 3286.26 | 0.0308445 | 0.0422034 | 82.196 | 0.343405 | 1.69682 | 0.0652154 | 9.82074e-05 | 4.21893e-06 | 0 | 80 | 1037.23ms | 53331 |

----
### Github Events Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 17053.9 | 3640.64 | 0.075565 | 0.0137572 | 9687.37 | 0.305608 | 1.54907 | 0.0608882 | 3.16446e-05 | 5.10009e-06 | 1.32002e-06 | 1280 | 1076.76ms | 65103 |
| simdjson (stage-1) | 2(Loss) | true | 16160.8 | 3841.83 | 0.0333963 | 0.0216863 | 49.3851 | 0.328304 | 1.63538 | 0.0622552 | 3.07206e-05 | 2.56005e-06 | 0 | 30 | 1096.84ms | 65103 |

----
### Google Maps Response Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 10451.2 | 1077.85 | 0.222014 | 0.106808 | 229.054 | 0.521243 | 2.44387 | 0.111666 | 8.46597e-05 | 8.46597e-06 | 0 | 40 | 810.104ms | 11812 |
| simdjson (stage-1) | 2(Loss) | true | 9752.86 | 1155.03 | 0.0812819 | 0.132206 | 35.2558 | 0.558142 | 2.76676 | 0.117169 | 8.46597e-05 | 4.23298e-06 | 0 | 40 | 820.449ms | 11812 |

----
### Google Maps Response Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 15687.7 | 1543.36 | 0.104874 | 0.0252151 | 1676.7 | 0.341353 | 1.78348 | 0.0722389 | 4.11735e-05 | 3.69269e-06 | 0 | 640 | 859.36ms | 25388 |
| simdjson (stage-1) | 2(Loss) | true | 14108.5 | 1716.12 | 0.089818 | 0.139559 | 95.0353 | 0.380749 | 1.93064 | 0.0769261 | 4.23428e-05 | 9.84717e-06 | 9.84717e-07 | 40 | 879.166ms | 25388 |

----
### Instruments Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 11403.6 | 9058.1 | 0.0617283 | 0.00772849 | 1250.55 | 0.462274 | 2.31237 | 0.102813 | 1.93883e-05 | 4.38544e-06 | 0 | 40 | 1629.46ms | 108313 |
| simdjson (stage-1) | 2(Loss) | true | 10183.2 | 10143.7 | 0.050523 | 0.035739 | 16809.5 | 0.507573 | 2.624 | 0.109027 | 3.88342e-05 | 2.94286e-06 | 1.32717e-06 | 640 | 1726.01ms | 108313 |

----
### Instruments Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 14091.7 | 12430.6 | 0.0362814 | 0.16626 | 26035.4 | 0.366515 | 1.94611 | 0.0783714 | 2.3249e-05 | 8.25158e-07 | 2.97737e-08 | 1280 | 1956.78ms | 183677 |
| simdjson (stage-1) | 2(Loss) | true | 12475.3 | 14041.2 | 0.108449 | 0.0248438 | 18550.1 | 0.41408 | 2.08704 | 0.0823512 | 0.000179391 | 1.49719e-06 | 0 | 80 | 2101.54ms | 183677 |

----
### Marine IK Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 9126.99 | 191654 | 0.0787286 | 0.00402434 | 1.82134e+06 | 0.563769 | 2.84536 | 0.128728 | 0.000867287 | 0.0376794 | 9.08436e-06 | 80 | 5077.98ms | 1834197 |
| simdjson (stage-1) | 2(Loss) | true | 7243.68 | 241483 | 0.0342863 | 0.0135864 | 8.77454e+06 | 0.714339 | 3.25512 | 0.160354 | 0.00432164 | 0.0376631 | 1.73982e-05 | 1280 | 6388.73ms | 1834197 |

----
### Marine IK Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 16154.4 | 434015 | 0.0437854 | 0.0493853 | 2.31125e+07 | 0.318861 | 1.52331 | 0.062133 | 0.0012195 | 0.0211433 | 2.02399e-05 | 640 | 5617.64ms | 7351818 |
| simdjson (stage-1) | 2(Loss) | true | 13881.4 | 505080 | 0.0531024 | 0.0195453 | 1.15098e+07 | 0.370427 | 1.73402 | 0.066042 | 0.000884989 | 0.0211871 | 4.17507e-05 | 160 | 6523.3ms | 7351818 |

----
### Mesh Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 13015.2 | 47670.1 | 0.0380687 | 0.0273845 | 210770 | 0.395685 | 2.11566 | 0.0978215 | 6.29998e-05 | 2.58186e-06 | 2.00304e-06 | 640 | 5485.67ms | 650573 |
| simdjson (stage-1) | 2(Loss) | true | 9379.71 | 66146.5 | 0.0486664 | 0.183535 | 41450.7 | 0.559473 | 2.58155 | 0.12613 | 0.000687471 | 1.42182e-06 | 0 | 40 | 7311.05ms | 650573 |

----
### Mesh Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 15109.1 | 67295.4 | 0.010737 | 0.00840117 | 133653 | 0.341016 | 1.81962 | 0.0770602 | 3.64049e-05 | 0.00441643 | 5.6313e-06 | 2560 | 7466.68ms | 1066167 |
| simdjson (stage-1) | 2(Loss) | true | 13097.6 | 77630.5 | 0.0412835 | 0.0337852 | 164338 | 0.393318 | 2.06188 | 0.0809846 | 4.02024e-05 | 0.00417628 | 8.06042e-06 | 160 | 8488.96ms | 1066167 |

----
### Semantic Scholar Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 12056.6 | 679339 | 0.059111 | 0.0546894 | 1.03202e+08 | 0.426254 | 1.45692 | 0.0649461 | 0.00603227 | 0.0208633 | 7.49549e-05 | 640 | 8745.84ms | 8588350 |
| simdjson (stage-1) | 2(Loss) | true | 11001.6 | 744481 | 0.0410513 | 0.137178 | 7.47227e+06 | 0.467582 | 1.64888 | 0.0630803 | 0.00587855 | 0.0208851 | 6.94385e-05 | 80 | 9555.16ms | 8588350 |

----
### Semantic Scholar Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 12940.4 | 764827 | 0.0302434 | 0.102155 | 1.71213e+07 | 0.397331 | 1.53549 | 0.0607421 | 0.00447605 | 0.0199734 | 7.78553e-05 | 320 | 9845.12ms | 10377903 |
| simdjson (stage-1) | 2(Loss) | true | 11997.8 | 824912 | 0.0418092 | 0.0441606 | 4.75793e+06 | 0.428895 | 1.58171 | 0.0598409 | 0.00453177 | 0.0199862 | 2.838e-05 | 40 | 5266.17ms | 10377903 |

----
### Twitter Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 16764.4 | 26560.8 | 0.0200929 | 0.0208586 | 72913.2 | 0.307419 | 1.63293 | 0.071614 | 1.13128e-05 | 3.24694e-06 | 1.2792e-06 | 2560 | 3372.55ms | 466906 |
| simdjson (stage-1) | 2(Loss) | true | 14255.6 | 31235.2 | 0.0260791 | 0.110281 | 324475 | 0.361411 | 1.88562 | 0.0728798 | 2.31244e-05 | 4.28921e-06 | 4.9624e-07 | 4890 | 3839.61ms | 466906 |

----
### Twitter Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 16308.4 | 36929.3 | 0.0152852 | 0.0107054 | 155809 | 0.315986 | 1.63401 | 0.0640572 | 1.7457e-05 | 3.51025e-07 | 3.33538e-08 | 4890 | 4407.48ms | 631514 |
| simdjson (stage-1) | 2(Loss) | true | 15011.3 | 40120.4 | 0.013218 | 0.0647027 | 71995 | 0.343201 | 1.73405 | 0.0659463 | 3.23324e-05 | 1.81545e-06 | 1.86803e-07 | 2560 | 4727.62ms | 631514 |

----
### Update Center Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 17190.7 | 29566.5 | 0.0124612 | 9.63809e-05 | 66378.9 | 0.299797 | 1.60017 | 0.0705496 | 8.3003e-06 | 1.6035e-06 | 2.41734e-08 | 4890 | 3665.36ms | 532959 |
| simdjson (stage-1) | 2(Loss) | true | 14068.4 | 36128.5 | 0.017253 | 0.0278368 | 189992 | 0.367429 | 1.87541 | 0.0728218 | 1.16443e-05 | 1.41702e-06 | 5.10328e-08 | 4890 | 4322.18ms | 532959 |

----
### Update Center Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 16542.3 | 40631.4 | 0.0153709 | 0.00284579 | 99853.3 | 0.31148 | 1.62657 | 0.0640281 | 1.18371e-05 | 1.64501e-06 | 4.15685e-08 | 2560 | 4778.1ms | 704785 |
| simdjson (stage-1) | 2(Loss) | true | 14832.4 | 45315.2 | 0.0290247 | 0.148271 | 110714 | 0.347666 | 1.74137 | 0.0666516 | 0.000153059 | 5.34294e-07 | 2.66039e-07 | 640 | 5224.51ms | 704785 |
