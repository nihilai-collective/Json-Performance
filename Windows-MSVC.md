# Json-Performance: Stage-1 Parsing, stage-1-opt vs simdjson-opt (AVX512, AMD)
Just a bit of performance profiling of some JSON libraries (compiled and run on Windows 10.0.26100 using the MSVC 19.52.37032.0 compiler).  

Latest results: (Jan 02, 2027)
#### Here are the commits we used:
----
| Jsonifier: [fc5635e](https://github.com/nihilai-collective/Jsonifier/commit/fc5635e)  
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

<p align="left"><a href="./graphs/Windows-MSVC/Bool%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Bool%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 967.841 | 470730 | 0.146064 | 0.342193 | 1.51279e+08 | 2.55787 | 320 | 6105.58ms | 477723 |
| simdjson (stage-1) DID NOT CONVERGE | -(Loss) | false | 477.838 | 953445 | 0.260464 | 4.60627 | 1.9735e+09 | 5.18096 | 320 | 6002.78ms | 477723 |

----
### Double Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Double%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Double%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 1281.57 | 1.06196e+06 | 0.381224 | 0.398251 | 6.55598e+08 | 1.93183 | 40 | 6791.27ms | 1427089 |
| simdjson (stage-1) | 2(Loss) | true | 347.296 | 3.91879e+06 | 2.52092 | 0.192688 | 1.5615e+12 | 7.12827 | 160 | 9538.61ms | 1427089 |

----
### Int64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Int64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Int64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 776.524 | 616090 | 0.313324 | 0.540571 | 2.98103e+08 | 3.18818 | 80 | 8097.26ms | 501648 |
| simdjson (stage-1) | 2(Loss) | true | 420.057 | 1.13891e+06 | 0.305951 | 0.174587 | 1.9427e+09 | 5.89369 | 160 | 7537.79ms | 501648 |

----
### String Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/String%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/String%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) DID NOT CONVERGE | -(Win) | false | 2235.49 | 2.61386e+06 | 1.19547 | 9.38909 | 3.90571e+10 | 1.10746 | 40 | 5363.96ms | 6127099 |
| simdjson (stage-1) DID NOT CONVERGE | -(Loss) | false | 971.887 | 6.01228e+06 | 0.653762 | 11.4631 | 4.63488e+10 | 2.54728 | 30 | 8071.54ms | 6127099 |

----
### Uint64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Uint64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Uint64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 756.491 | 632815 | 0.63014 | 2.21207 | 6.36044e+08 | 3.27261 | 40 | 8589.02ms | 501973 |
| simdjson (stage-1) | 2(Loss) | true | 426.558 | 1.12228e+06 | 0.779908 | 2.35042 | 2.29833e+09 | 5.80384 | 30 | 8742.25ms | 501973 |

----
### Apache Builds Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 26637.6 | 3388.75 | 0.117309 | 0.110783 | 1264.24 | 0.0921194 | 80 | 343.245ms | 94653 |
| simdjson (stage-1) | 2(Loss) | true | 19883.5 | 4539.84 | 0.341483 | 0.28314 | 615262 | 0.12361 | 2560 | 479.634ms | 94653 |

----
### Apache Builds Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) STATISTICAL TIE | 1(Tie) | true | 20101.5 | 5911.25 | 0.160142 | 0.211015 | 14338.1 | 0.122606 | 160 | 632.917ms | 124597 |
| simdjson (stage-1) STATISTICAL TIE | 1(Tie) | true | 20025.5 | 5933.67 | 0.491776 | 0.172183 | 1.08991e+06 | 0.123001 | 1280 | 602.464ms | 124597 |

----
### Canada Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 31020.9 | 69203.3 | 0.257866 | 0.631873 | 2.03808e+07 | 0.0797728 | 640 | 7046.01ms | 2251027 |
| simdjson (stage-1) | 2(Loss) | true | 20053.4 | 107051 | 0.256995 | 0.282935 | 4.84411e+07 | 0.123423 | 640 | 5625.74ms | 2251027 |

----
### Canada Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 23272.9 | 220183 | 0.122399 | 0.167407 | 4.64837e+07 | 0.106366 | 640 | 5716.42ms | 5373214 |
| simdjson (stage-1) | 2(Loss) | true | 20291.8 | 252531 | 0.277784 | 0.505201 | 7.87342e+07 | 0.121993 | 160 | 6670.38ms | 5373214 |

----
### CitmCatalog Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 22394.9 | 21305 | 0.19232 | 0.117481 | 67153.8 | 0.110374 | 40 | 2172.17ms | 500299 |
| simdjson (stage-1) | 2(Loss) | true | 19014.5 | 25092.5 | 0.277538 | 0.182783 | 6.20789e+06 | 0.130052 | 1280 | 2551.01ms | 500299 |

----
### CitmCatalog Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 21171.6 | 51888.2 | 0.147598 | 0.32681 | 1.50155e+07 | 0.116874 | 2560 | 5269.32ms | 1151920 |
| simdjson (stage-1) | 2(Loss) | true | 20057.8 | 54769.5 | 0.199657 | 0.119249 | 1.53059e+07 | 0.123368 | 1280 | 5600.08ms | 1151920 |

----
### Discord Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 24949.2 | 2154.69 | 0.465816 | 0.0471578 | 257891 | 0.0976811 | 2560 | 220.274ms | 56369 |
| simdjson (stage-1) | 2(Loss) | true | 19042.6 | 2823.03 | 0.284665 | 0.0879159 | 315796 | 0.128556 | 4890 | 302.003ms | 56369 |

----
### Discord Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 22187.3 | 3608.75 | 0.337919 | 0.625204 | 380697 | 0.110653 | 2560 | 392.471ms | 83958 |
| simdjson (stage-1) | 2(Loss) | true | 19786.3 | 4046.67 | 0.228932 | 0.164474 | 2574.71 | 0.124376 | 30 | 429.25ms | 83958 |

----
### Github Events Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 26663.4 | 1907.5 | 0.67493 | 0.480965 | 212156 | 0.0915609 | 1280 | 193.718ms | 53331 |
| simdjson (stage-1) | 2(Loss) | true | 20264.1 | 2509.88 | 0.263515 | 0.152535 | 213907 | 0.120748 | 4890 | 254.526ms | 53331 |

----
### Github Events Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 23429.1 | 2650 | 0.302129 | 0.872818 | 2564.1 | 0.104923 | 40 | 278.938ms | 65103 |
| simdjson (stage-1) | 2(Loss) | true | 20882.8 | 2973.12 | 0.165298 | 0.105219 | 3864.39 | 0.117353 | 160 | 308.27ms | 65103 |

----
### Google Maps Response Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 24622.5 | 457.5 | 1.73023 | 0.182482 | 2506.41 | 0.0967364 | 40 | 50.9264ms | 11812 |
| simdjson (stage-1) | 2(Loss) | true | 18875.4 | 596.797 | 0.0836776 | 0.013089 | 638.427 | 0.124495 | 2560 | 64.0867ms | 11812 |

----
### Google Maps Response Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 23151.1 | 1045.82 | 0.376515 | 0.848085 | 39693.3 | 0.10413 | 2560 | 109.887ms | 25388 |
| simdjson (stage-1) | 2(Loss) | true | 19990.2 | 1211.19 | 0.467602 | 0.830425 | 156850 | 0.120983 | 4890 | 124.456ms | 25388 |

----
### Instruments Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 22752.4 | 4539.98 | 0.241738 | 0.179095 | 588986 | 0.108142 | 4890 | 473.084ms | 108313 |
| simdjson (stage-1) | 2(Loss) | true | 19669.5 | 5251.55 | 0.204327 | 0.301242 | 563038 | 0.125198 | 4890 | 545.033ms | 108313 |

----
### Instruments Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 23253 | 7533.12 | 0.365314 | 0.229704 | 969379 | 0.105911 | 1280 | 779.595ms | 183677 |
| simdjson (stage-1) | 2(Loss) | true | 20415.9 | 8580 | 0.217646 | 0.664842 | 13948.7 | 0.120822 | 40 | 877.001ms | 183677 |

----
### Marine IK Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 22977.8 | 76126.9 | 0.249531 | 0.0914575 | 2.30944e+07 | 0.107697 | 640 | 7748.87ms | 1834197 |
| simdjson (stage-1) | 2(Loss) | true | 18366.5 | 95239.9 | 0.17581 | 0.181203 | 3.5887e+07 | 0.134749 | 1280 | 5056.79ms | 1834197 |

----
### Marine IK Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 21772.9 | 322016 | 0.383437 | 0.333109 | 1.21964e+08 | 0.113704 | 80 | 8499.71ms | 7351818 |
| simdjson (stage-1) | 2(Loss) | true | 20435.5 | 343092 | 0.119078 | 0.275648 | 1.06822e+08 | 0.121143 | 640 | 9033.23ms | 7351818 |

----
### Mesh Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 31854.5 | 19477.1 | 0.255941 | 0.237095 | 6.36164e+06 | 0.0775858 | 2560 | 1988.64ms | 650573 |
| simdjson (stage-1) | 2(Loss) | true | 20335.4 | 30510.1 | 0.176009 | 0.104711 | 7.3824e+06 | 0.121617 | 2560 | 3082.46ms | 650573 |

----
### Mesh Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 25839.5 | 39349.7 | 0.198696 | 0.323635 | 2.9893e+07 | 0.0957339 | 4890 | 3962.97ms | 1066167 |
| simdjson (stage-1) | 2(Loss) | true | 19958.2 | 50945.2 | 0.29906 | 0.441445 | 1.4856e+07 | 0.123963 | 640 | 5136.1ms | 1066167 |

----
### Semantic Scholar Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 16679 | 491065 | 0.361628 | 0.282155 | 1.26143e+08 | 0.148428 | 40 | 6126.2ms | 8588350 |
| simdjson (stage-1) | 2(Loss) | true | 15244.4 | 537278 | 0.617136 | 0.242457 | 4.39763e+08 | 0.1624 | 40 | 6845.32ms | 8588350 |

----
### Semantic Scholar Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 19924.6 | 496729 | 0.134129 | 0.157274 | 1.42047e+08 | 0.124251 | 320 | 6561.22ms | 10377903 |
| simdjson (stage-1) | 2(Loss) | true | 19606.6 | 504785 | 0.325818 | 0.175673 | 1.08199e+08 | 0.12627 | 40 | 6563.31ms | 10377903 |

----
### Twitter Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 26765.2 | 16636.4 | 0.434496 | 0.0610856 | 3.34404e+06 | 0.0923431 | 640 | 1683.58ms | 466906 |
| simdjson (stage-1) | 2(Loss) | true | 21568.2 | 20645 | 0.0457225 | 0.0564789 | 3564.1 | 0.114639 | 40 | 2190.96ms | 466906 |

----
### Twitter Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 22739.6 | 26485 | 1.12083 | 0.236541 | 7.04965e+06 | 0.108748 | 80 | 2800.46ms | 631514 |
| simdjson (stage-1) | 2(Loss) | true | 21378.2 | 28171.7 | 0.129689 | 0.767448 | 6.5274e+06 | 0.115693 | 4890 | 2915.12ms | 631514 |

----
### Update Center Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 24981.2 | 20346 | 0.141164 | 0.250984 | 4.03382e+06 | 0.0989695 | 4890 | 2049.6ms | 532959 |
| simdjson (stage-1) | 2(Loss) | true | 21892.9 | 23216.2 | 0.171236 | 0.159084 | 4.0459e+06 | 0.112957 | 2560 | 2348.61ms | 532959 |

----
### Update Center Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 21479.1 | 31292.5 | 0.718716 | 0.672922 | 2.02328e+06 | 0.115218 | 40 | 3199.51ms | 704785 |
| simdjson (stage-1) | 2(Loss) | true | 20452.2 | 32863.8 | 0.406 | 1.01839 | 5.69686e+06 | 0.120953 | 320 | 3353.1ms | 704785 |
