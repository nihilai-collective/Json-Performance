# Json-Performance: Stage-1 Parsing, stage-1-opt vs simdjson-opt (AVX512, AMD)
Just a bit of performance profiling of some JSON libraries (compiled and run on Linux 7.0.0-1024-azure using the GCC 16.2.0 compiler).  

Latest results: (Jan 02, 2027)
#### Here are the commits we used:
----
| Jsonifier: [801b468](https://github.com/nihilai-collective/Jsonifier/commit/801b468)  
| simdjson: [94398f45](https://github.com/nihilai-collective/simdjson/commit/94398f45)  

#### How We Benchmarked & What We Tested

| Library | Active Implementation |
| :--- | :--- |
| **Jsonifier (stage-1)** | `AVX512` |
| **simdjson (stage-1)** | `icelake` |

> Each library picks its own instruction-set implementation at build or run time, and these are the ones that produced the results below.

> **Sampling (AMD EPYC 9V45 96-Core Processor-AVX512):**  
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

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 1370.68 | 332384 | 0.1042 | 0.349353 | 3.83854e+07 | 1.8061 | 320 | 8478.42ms | 477723 |
| simdjson (stage-1) | 2(Loss) | true | 658.171 | 692210 | 0.159177 | 0.565421 | 4.85617e+07 | 3.76154 | 40 | 8827ms | 477723 |

----
### Double Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Double%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Double%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 1590.67 | 855599 | 0.0865628 | 0.91001 | 8.77653e+07 | 1.5564 | 160 | 5480.9ms | 1427089 |
| simdjson (stage-1) | 2(Loss) | true | 737.809 | 1.84462e+06 | 0.102373 | 0.438572 | 1.42641e+08 | 3.35562 | 40 | 5684.78ms | 1427089 |

----
### Int64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Int64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Int64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 922.695 | 518491 | 0.0935311 | 0.00225961 | 7.52565e+07 | 2.68312 | 320 | 6547.02ms | 501648 |
| simdjson (stage-1) | 2(Loss) | true | 479.089 | 998580 | 0.0887139 | 0.388856 | 3.13913e+07 | 5.16767 | 40 | 6356.01ms | 501648 |

----
### String Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/String%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/String%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 7420.29 | 787470 | 0.246607 | 0.0534211 | 1.13136e+08 | 0.333643 | 30 | 10030.1ms | 6127099 |
| simdjson (stage-1) | 2(Loss) | true | 5704.95 | 1.02424e+06 | 0.189039 | 0.19589 | 1.19966e+09 | 0.433967 | 320 | 6475.24ms | 6127099 |

----
### Uint64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Uint64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Uint64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 926.76 | 516551 | 0.0961416 | 0.340491 | 3.94611e+07 | 2.67125 | 160 | 6589.02ms | 501973 |
| simdjson (stage-1) | 2(Loss) | true | 471.045 | 1.01629e+06 | 0.0913604 | 0.821738 | 6.89672e+07 | 5.2558 | 80 | 6357.67ms | 501973 |

----
### Apache Builds Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 26181.4 | 3447.8 | 0.0507991 | 0.115882 | 92.0276 | 0.0938223 | 30 | 348.525ms | 94653 |
| simdjson (stage-1) | 2(Loss) | true | 21876.8 | 4126.2 | 0.0686753 | 0.0645859 | 321.19 | 0.112456 | 40 | 421.695ms | 94653 |

----
### Apache Builds Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 21849.5 | 5438.35 | 0.0339539 | 0.0659335 | 136.387 | 0.112786 | 40 | 554.051ms | 124597 |
| simdjson (stage-1) | 2(Loss) | true | 21762.1 | 5460.18 | 0.0370148 | 0.016938 | 326.779 | 0.113204 | 80 | 555.266ms | 124597 |

----
### Canada Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 32413.6 | 66229.7 | 0.109514 | 0.348008 | 6.73369e+06 | 0.0763496 | 1280 | 6765.3ms | 2251027 |
| simdjson (stage-1) | 2(Loss) | true | 22613.5 | 94931.9 | 0.230737 | 0.873341 | 1.53535e+07 | 0.109441 | 320 | 5058.91ms | 2251027 |

----
### Canada Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 26514.1 | 193267 | 0.132593 | 0.244043 | 1.05069e+07 | 0.093364 | 160 | 5175.26ms | 5373214 |
| simdjson (stage-1) | 2(Loss) | true | 21963.8 | 233307 | 0.0642975 | 0.116922 | 2.8804e+07 | 0.112707 | 1280 | 5959.96ms | 5373214 |

----
### CitmCatalog Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 22141.2 | 21549.1 | 0.226157 | 0.431746 | 1.52004e+06 | 0.111663 | 640 | 2107.6ms | 500299 |
| simdjson (stage-1) | 2(Loss) | true | 20594.7 | 23167.2 | 0.356459 | 0.25749 | 545577 | 0.120071 | 80 | 2336.45ms | 500299 |

----
### CitmCatalog Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 22109.9 | 49686.1 | 0.25755 | 0.235149 | 5.24014e+06 | 0.111916 | 320 | 4985.49ms | 1151920 |
| simdjson (stage-1) | 2(Loss) | true | 21777.8 | 50443.9 | 0.114291 | 0.129543 | 8.509e+06 | 0.113613 | 2560 | 5084.63ms | 1151920 |

----
### Discord Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 23915.1 | 2247.85 | 0.0779792 | 0.00667349 | 122.9 | 0.102234 | 40 | 228.193ms | 56369 |
| simdjson (stage-1) | 2(Loss) | true | 20856.1 | 2577.55 | 0.0506979 | 0.114319 | 68.3051 | 0.117476 | 40 | 261.575ms | 56369 |

----
### Discord Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 22210.4 | 3605 | 0.0270504 | 0.2043 | 76.0759 | 0.110658 | 80 | 375.972ms | 83958 |
| simdjson (stage-1) | 2(Loss) | true | 21932.1 | 3650.75 | 0.0677997 | 0.00958615 | 245.064 | 0.112056 | 40 | 371.468ms | 83958 |

----
### Github Events Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 27411.1 | 1855.47 | 0.0628587 | 0 | 40.8092 | 0.089132 | 30 | 198.447ms | 53331 |
| simdjson (stage-1) | 2(Loss) | true | 21617.4 | 2352.75 | 0.0550561 | 0.109921 | 67.1154 | 0.113177 | 40 | 239.854ms | 53331 |

----
### Github Events Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 22704.7 | 2734.55 | 0.0413017 | 0.0444726 | 51.0231 | 0.108005 | 40 | 280.084ms | 65103 |
| simdjson (stage-1) | 2(Loss) | true | 22141.3 | 2804.13 | 0.0564956 | 0.0629626 | 75.292 | 0.110756 | 30 | 279.431ms | 65103 |

----
### Google Maps Response Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 23212.5 | 485.291 | 0.0327187 | 0.0550875 | 32.2704 | 0.100975 | 1280 | 53.4463ms | 11812 |
| simdjson (stage-1) | 2(Loss) | true | 20906.3 | 538.824 | 0.0260746 | 0.0444926 | 25.2662 | 0.112804 | 1280 | 57.2821ms | 11812 |

----
### Google Maps Response Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (stage-1) | 1(Win) | true | 22360.4 | 1082.8 | 0.0480828 | 0.00505081 | 173.483 | 0.10807 | 640 | 112.9ms | 25388 |
| Jsonifier (stage-1) | 2(Loss) | true | 21699.6 | 1115.78 | 0.0417324 | 0.044832 | 34.6912 | 0.111556 | 160 | 115.123ms | 25388 |

----
### Instruments Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 24637.2 | 4192.66 | 0.0365877 | 0.0444426 | 188.252 | 0.0998667 | 80 | 423.547ms | 108313 |
| simdjson (stage-1) | 2(Loss) | true | 21941.6 | 4707.73 | 0.0700662 | 0.127288 | 326.409 | 0.112164 | 30 | 479.308ms | 108313 |

----
### Instruments Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (stage-1) | 1(Win) | true | 22346.6 | 7838.7 | 0.0996561 | 0.102162 | 2440.93 | 0.110407 | 40 | 785.096ms | 183677 |
| Jsonifier (stage-1) | 2(Loss) | true | 21756.9 | 8051.15 | 0.357098 | 0.0971354 | 529020 | 0.113421 | 640 | 808.461ms | 183677 |

----
### Marine IK Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 24116.4 | 72532.6 | 0.414636 | 0.0575245 | 7.23586e+06 | 0.102622 | 80 | 7342.37ms | 1834197 |
| simdjson (stage-1) | 2(Loss) | true | 20416.5 | 85677.2 | 0.362779 | 0.191671 | 3.86434e+06 | 0.12122 | 40 | 8513.8ms | 1834197 |

----
### Marine IK Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 23100.8 | 303506 | 0.111206 | 0.185823 | 1.82268e+07 | 0.107161 | 160 | 7745.11ms | 7351818 |
| simdjson (stage-1) | 2(Loss) | true | 21848.1 | 320909 | 0.0894905 | 0.312855 | 5.27834e+07 | 0.113307 | 640 | 8294.44ms | 7351818 |

----
### Mesh Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 30255.7 | 20506.4 | 0.165156 | 0.0742518 | 5.60886e+06 | 0.0817178 | 4890 | 2082.47ms | 650573 |
| simdjson (stage-1) | 2(Loss) | true | 21858.3 | 28384.3 | 0.186154 | 0.0717624 | 3.57365e+06 | 0.113159 | 1280 | 2880.97ms | 650573 |

----
### Mesh Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 26299.1 | 38661.9 | 0.19364 | 0.289336 | 2.74073e+07 | 0.0940724 | 4890 | 3882.21ms | 1066167 |
| simdjson (stage-1) | 2(Loss) | true | 22103.4 | 46001 | 0.316519 | 0.0322652 | 6.78394e+06 | 0.111937 | 320 | 4661.36ms | 1066167 |

----
### Semantic Scholar Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 17693.3 | 462914 | 0.379965 | 0.453442 | 1.23751e+08 | 0.139922 | 40 | 5725.16ms | 8588350 |
| simdjson (stage-1) | 2(Loss) | true | 15965.5 | 513012 | 0.16534 | 0.657515 | 1.15114e+08 | 0.155064 | 160 | 6452.15ms | 8588350 |

----
### Semantic Scholar Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 21137.1 | 468235 | 0.166022 | 0.658264 | 9.66897e+07 | 0.117124 | 160 | 5908.37ms | 10377903 |
| simdjson (stage-1) | 2(Loss) | true | 20149.6 | 491184 | 0.0783999 | 0.801189 | 4.74535e+07 | 0.122865 | 320 | 6315.98ms | 10377903 |

----
### Twitter Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 25307.5 | 17594.6 | 0.112767 | 0.36167 | 1.00777e+06 | 0.0976767 | 2560 | 1751.59ms | 466906 |
| simdjson (stage-1) | 2(Loss) | true | 22487.7 | 19800.9 | 0.0212125 | 0.230434 | 529.266 | 0.109955 | 30 | 2044.74ms | 466906 |

----
### Twitter Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 22070.7 | 27287.7 | 0.209094 | 0.103911 | 2.08352e+06 | 0.112067 | 640 | 2763.84ms | 631514 |
| simdjson (stage-1) | 2(Loss) | true | 21571.9 | 27918.6 | 0.142508 | 0.101844 | 7.74056e+06 | 0.114657 | 4890 | 2831.4ms | 631514 |

----
### Update Center Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 25894.8 | 19628.3 | 0.195029 | 0.128336 | 937872 | 0.0954768 | 640 | 1953.96ms | 532959 |
| simdjson (stage-1) | 2(Loss) | true | 22104.6 | 22993.8 | 0.696444 | 0.147103 | 4.10313e+06 | 0.111874 | 160 | 2310.27ms | 532959 |

----
### Update Center Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 22045.5 | 30488.5 | 0.087724 | 0.00964592 | 3.49799e+06 | 0.112203 | 4890 | 3104.72ms | 704785 |
| simdjson (stage-1) | 2(Loss) | true | 21801.8 | 30829.4 | 0.169158 | 0.0663446 | 1.74059e+06 | 0.113457 | 640 | 3095.23ms | 704785 |
