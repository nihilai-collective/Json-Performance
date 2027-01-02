# Json-Performance: Stage-1 Parsing (SVE2, Pixel 10)
Just a bit of performance profiling of some JSON libraries (compiled and run on Android 16 using the Clang 23.1.6 compiler).  

Latest results: (Dec 31, 2026)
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

<p align="left"><a href="./graphs/Android-Clang/Bool%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/Bool%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 764.003 | 0.275651 | 7568.81ms | 477723 | 320 | 8.64635e+08 | 596322 | 0.0480104 | 1(Win) | true |
| simdjson (stage-1) | 483.195 | 0.220332 | 5925.04ms | 477723 | 320 | 1.38106e+09 | 942874 | 0.516531 | 2(Loss) | true |

----
### Double Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Android-Clang/Double%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/Double%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1210.37 | 0.0622486 | 7080.82ms | 1427089 | 320 | 1.56774e+08 | 1.12443e+06 | 0.0682681 | 1(Win) | true |
| simdjson (stage-1) | 670.598 | 0.0879235 | 6291.44ms | 1427089 | 80 | 2.54729e+08 | 2.0295e+06 | 0.00219948 | 2(Loss) | true |

----
### Int64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Android-Clang/Int64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/Int64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 625.597 | 0.251627 | 9670.98ms | 501648 | 320 | 1.18488e+09 | 764723 | 0.284009 | 1(Win) | true |
| simdjson (stage-1) | 473.233 | 0.207763 | 6396.26ms | 501648 | 320 | 1.41167e+09 | 1.01094e+06 | 0.304105 | 2(Loss) | true |

----
### String Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Android-Clang/String%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/String%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 3473.58 | 0.381985 | 5214.55ms | 6127099 | 40 | 1.65161e+09 | 1.6822e+06 | 0.124217 | 1(Win) | true |
| simdjson (stage-1) | 2745.35 | 0.316508 | 6599.47ms | 6127099 | 30 | 1.36146e+09 | 2.12842e+06 | 0.171301 | 2(Loss) | true |

----
### Uint64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Android-Clang/Uint64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/Uint64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 649.383 | 0.271102 | 9357.42ms | 501973 | 320 | 1.27813e+09 | 737190 | 0.0677864 | 1(Win) | true |
| simdjson (stage-1) | 466.489 | 0.197982 | 6478.56ms | 501973 | 320 | 1.32093e+09 | 1.02622e+06 | 0.47114 | 2(Loss) | true |

----
### Apache Builds Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 8344.47 | 0.0283804 | 1110.54ms | 94653 | 40 | 377.025 | 10817.7 | 0.0164056 | 1(Win) | true |
| simdjson (stage-1) | 6340.12 | 0.369129 | 1493.7ms | 94653 | 40 | 110482 | 14237.6 | 0.437988 | 2(Loss) | true |

----
### Apache Builds Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 8249.41 | 0.231905 | 1427.17ms | 124597 | 2560 | 2.85648e+06 | 14404.1 | 0.250003 | 1(Win) | true |
| simdjson (stage-1) | 6871.57 | 0.298833 | 1716.05ms | 124597 | 1280 | 3.41799e+06 | 17292.3 | 0.146914 | 2(Loss) | true |

----
### Canada Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Canada%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/Canada%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 7833.63 | 0.0610521 | 6995.87ms | 2251027 | 1280 | 3.583e+07 | 274043 | 0.011457 | 1(Win) | true |
| simdjson (stage-1) | 5970.04 | 0.11785 | 9158.29ms | 2251027 | 320 | 5.74672e+07 | 359587 | 0.0724811 | 2(Loss) | true |

----
### Canada Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Canada%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/Canada%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 9181.76 | 0.18472 | 7164.24ms | 5373214 | 640 | 6.80183e+08 | 558095 | 0.466256 | 1(Win) | true |
| simdjson (stage-1) | 7005.18 | 0.153569 | 9291.93ms | 5373214 | 640 | 8.07636e+08 | 731501 | 0.013832 | 2(Loss) | true |

----
### CitmCatalog Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 5127.1 | 0.0660488 | 9308.17ms | 500299 | 2560 | 9.67131e+06 | 93058.8 | 0.0554176 | 1(Win) | true |
| simdjson (stage-1) | 3796.27 | 0.108403 | 6390.14ms | 500299 | 1280 | 2.37593e+07 | 125682 | 0.0576098 | 2(Loss) | true |

----
### CitmCatalog Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 7971.76 | 0.0487161 | 7040.31ms | 1151920 | 2560 | 1.15378e+07 | 137806 | 0.0149406 | 1(Win) | true |
| simdjson (stage-1) | 6457.85 | 0.0687496 | 8638.18ms | 1151920 | 2560 | 3.50146e+07 | 170112 | 0.105677 | 2(Loss) | true |

----
### Discord Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Discord%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/Discord%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 5830.12 | 0.393497 | 952.296ms | 56369 | 160 | 210634 | 9220.68 | 0.0355731 | 1(Win) | true |
| simdjson (stage-1) | 4071.37 | 0.223117 | 1282ms | 56369 | 4890 | 4.24399e+06 | 13203.8 | 1.15871 | 2(Loss) | true |

----
### Discord Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Discord%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/Discord%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 6899.55 | 0.213444 | 1172.83ms | 83958 | 640 | 392674 | 11604.9 | 0.031516 | 1(Win) | true |
| simdjson (stage-1) | 5770.71 | 0.0352267 | 1467.21ms | 83958 | 30 | 716.69 | 13875 | 0.0189754 | 2(Loss) | true |

----
### Github Events Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Github%20Events%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/Github%20Events%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 9401.71 | 0.0610466 | 555.915ms | 53331 | 30 | 327.183 | 5409.7 | 0.303468 | 1(Win) | true |
| simdjson (stage-1) | 6955.91 | 0.0301626 | 779.946ms | 53331 | 40 | 194.558 | 7311.82 | 0.0443149 | 2(Loss) | true |

----
### Github Events Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 9121.86 | 0.0502995 | 704.863ms | 65103 | 30 | 351.628 | 6806.4 | 0.344562 | 1(Win) | true |
| simdjson (stage-1) | 7506.82 | 0.176395 | 871.497ms | 65103 | 40 | 8513.73 | 8270.75 | 0.250705 | 2(Loss) | true |

----
### Google Maps Response Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 5197.68 | 0.102497 | 229.666ms | 11812 | 40 | 197.384 | 2167.28 | 0.0280769 | 1(Win) | true |
| simdjson (stage-1) | 3926.39 | 0.0761995 | 294.91ms | 11812 | 30 | 143.379 | 2869 | 0.0290377 | 2(Loss) | true |

----
### Google Maps Response Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 7450.68 | 0.234417 | 325.422ms | 25388 | 2560 | 148554 | 3249.62 | 1.06312 | 1(Win) | true |
| simdjson (stage-1) | 6320.56 | 0.135985 | 384.238ms | 25388 | 4890 | 132689 | 3830.66 | 0.204685 | 2(Loss) | true |

----
### Instruments Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Instruments%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/Instruments%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 5153.93 | 0.221963 | 1946.62ms | 108313 | 4890 | 9.67733e+06 | 20042 | 0.438525 | 1(Win) | true |
| simdjson (stage-1) | 3932.67 | 0.149742 | 2594.37ms | 108313 | 4890 | 7.56448e+06 | 26265.9 | 0.356487 | 2(Loss) | true |

----
### Instruments Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Instruments%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/Instruments%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 7191.49 | 0.0268076 | 2510.92ms | 183677 | 30 | 1279.11 | 24357.7 | 0.0749126 | 1(Win) | true |
| simdjson (stage-1) | 5802.74 | 0.119437 | 3001.22ms | 183677 | 4890 | 6.35669e+06 | 30187.1 | 0.28346 | 2(Loss) | true |

----
### Marine IK Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 4018.34 | 0.0632759 | 5522.96ms | 1834197 | 640 | 4.85572e+07 | 435310 | 0.0346155 | 1(Win) | true |
| simdjson (stage-1) | 3083.44 | 0.0598029 | 7204.81ms | 1834197 | 640 | 7.36624e+07 | 567297 | 0.00647244 | 2(Loss) | true |

----
### Marine IK Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 6921.89 | 0.352986 | 6360.39ms | 7351818 | 320 | 4.09076e+09 | 1.01291e+06 | 0.182722 | 1(Win) | true |
| simdjson (stage-1) | 6257.07 | 0.313613 | 7056.05ms | 7351818 | 320 | 3.95171e+09 | 1.12053e+06 | 0.0797283 | 2(Loss) | true |

----
### Mesh Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Mesh%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/Mesh%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 5490.14 | 0.0530407 | 5770.68ms | 650573 | 2560 | 9.19779e+06 | 113009 | 0.0136855 | 1(Win) | true |
| simdjson (stage-1) | 4096.23 | 0.0966438 | 7701.39ms | 650573 | 1280 | 2.74272e+07 | 151465 | 0.168693 | 2(Loss) | true |

----
### Mesh Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Mesh%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/Mesh%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 7101.05 | 0.0568994 | 7307.81ms | 1066167 | 2560 | 1.69926e+07 | 143187 | 0.174271 | 1(Win) | true |
| simdjson (stage-1) | 5968.06 | 0.0420217 | 8713.02ms | 1066167 | 2560 | 1.31212e+07 | 170370 | 0.0169898 | 2(Loss) | true |

----
### Semantic Scholar Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Semantic%20Scholar%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/Semantic%20Scholar%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 6671.02 | 0.802634 | 7684.99ms | 8588350 | 80 | 7.76892e+09 | 1.22777e+06 | 0.294788 | 1(Win) | true |
| simdjson (stage-1) | 4184.32 | 0.811806 | 5997.96ms | 8588350 | 40 | 1.01003e+10 | 1.95742e+06 | 0.123067 | 2(Loss) | true |

----
### Semantic Scholar Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Semantic%20Scholar%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/Semantic%20Scholar%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 6805.64 | 0.927322 | 9023.94ms | 10377903 | 80 | 1.4549e+10 | 1.45426e+06 | 0.723367 | 1(Win) | true |
| simdjson (stage-1) | 4912.14 | 0.550149 | 6272.24ms | 10377903 | 160 | 1.96588e+10 | 2.01483e+06 | 0.120095 | 2(Loss) | true |

----
### Twitter Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Twitter%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/Twitter%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 8116.29 | 0.252064 | 5456.74ms | 466906 | 640 | 1.2239e+07 | 54862.1 | 0.0129114 | 1(Win) | true |
| simdjson (stage-1) | 6146.18 | 0.0775084 | 7233.47ms | 466906 | 2560 | 8.0721e+06 | 72447.7 | 0.00213296 | 2(Loss) | true |

----
### Twitter Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Twitter%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/Twitter%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 8460.31 | 0.069174 | 7092.69ms | 631514 | 4890 | 1.18574e+07 | 71186.4 | 0.0769796 | 1(Win) | true |
| simdjson (stage-1) | 7143.1 | 0.0618167 | 8418.59ms | 631514 | 2560 | 6.95415e+06 | 84313.3 | 0.0539393 | 2(Loss) | true |

----
### Update Center Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Update%20Center%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/Update%20Center%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 8470.18 | 0.0269268 | 5985.2ms | 532959 | 4890 | 1.27668e+06 | 60006.9 | 0.124984 | 1(Win) | true |
| simdjson (stage-1) | 6479.64 | 0.0161896 | 7892.61ms | 532959 | 30 | 4838.17 | 78441 | 0.052029 | 2(Loss) | true |

----
### Update Center Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Update%20Center%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/Update%20Center%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 8537.36 | 0.0313416 | 7873.58ms | 704785 | 4890 | 2.97726e+06 | 78728.7 | 0.0765376 | 1(Win) | true |
| simdjson (stage-1) | 7235.88 | 0.0204916 | 9315.42ms | 704785 | 2560 | 927521 | 92889.2 | 0.0525191 | 2(Loss) | true |
