# Json-Performance: Generic Parsing & Streaming vs simdjson On Demand (AVX512, Intel)
Just a bit of performance profiling of some JSON libraries (compiled and run on Linux 7.0.0-1021-aws using the Clang 24.0.0 compiler).  

Latest results: (Jan 01, 2027)
#### Here are the commits we used:
----
| Jsonifier (Generic): [951e1d3](https://github.com/nihilai-collective/Jsonifier/commit/951e1d3)  
| simdjson: [e14847559](https://github.com/simdjson/simdjson/commit/e14847559)  

#### How We Benchmarked & What We Tested

| Library | Active Implementation |
| :--- | :--- |
| **Jsonifier (generic)** | `AVX512` |
| **simdjson (ondemand)** | `icelake` |

> SIMD paths above are whatever each library picked at build/run time on this box.

> **Sampling (Intel(R) Xeon(R) 6975P-C-AVX512):**  
> Iterations: 100 → 200 → 400 ... (max 100000), doubling per epoch.  
> Window: last `max(iterations/10, 30)` samples (max 100000). Runs for 5s or until the cap.  
> Epoch used: lowest RSE + mean shift (1st epoch is just a fallback).  
> Converged = RSE ≤ 5% and mean shift ≤ 2.5%. Non-converged ones still get ranked.  
> Ties: Welch's t-test (Bessel-corrected).

---

##### A Few Details
* **UTF-8 Validation:** Full validation, both libraries, every test.
* **Schema-Free Traversal:** No schemas. `Jsonifier (generic)` walks its stage-1 tape via `jsonifier::generic`, `simdjson (ondemand)` walks On Demand. Same structs, same field-by-field fill.
* **Streaming:** `jsonifier_core::iterateMany` vs `ondemand::parser::iterate_many` (unthreaded), 1 MiB batches.

##### The Test Variants
* **Amazon Cellphones:** Ratings per brand over `amazon_cellphones.ndjson` (from the simdjson repo, 10 MiB for Large).
* **Stream Formats:** Sums `"id"` over `{"id","name","payload","flag"}` docs (same as simdjson's stream benchmarks), 16/4096-byte payloads, 16 MB total.
* **Stream:** Each corpus doc's main record array, split into one doc per record, 4 MiB total.
* **(NDJSON) vs. (Comma-Separated):** Newline vs comma separators (simdjson `stream_format::comma_delimited`, Jsonifier `allowCommaSeparated`).
* **Key Traversal Order:** Standard = document order. `Reverse` = each object's keys backwards, worst case for forward-only parsers like simdjson On Demand ($O(N^2)$ rescans).
* **Sparse:** Same doc, only a few fields per record of the main arrays (like Twitter Partial). `Sparse Reverse` = same fields, reversed.

---
*Generated with BenchmarkSuite commit: [55f39cf](https://github.com/nihilai-collective/benchmarksuite/commit/55f39cf)*

----
### Bool Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Bool%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Bool%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 461.723 | 986721 | 0.18123 | 0.151034 | 1.27911e+08 | 7.83358 | 29.1197 | 5.39596 | 0.0599617 | 40 | 6877.31ms | 477723 |
| simdjson (ondemand) | 2(Loss) | true | 399.218 | 1.14121e+06 | 0.687524 | 0.384912 | 9.84978e+09 | 9.12058 | 39.1663 | 8.34933 | 0.0566473 | 160 | 7950ms | 477723 |

----
### Double Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Double%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Double%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 467.121 | 2.91355e+06 | 0.108273 | 0.137551 | 7.96111e+08 | 7.78683 | 28.7976 | 5.81376 | 0.0655034 | 80 | 9395.82ms | 1427089 |
| simdjson (ondemand) | 2(Loss) | true | 360.526 | 3.77498e+06 | 0.18869 | 0.0904292 | 2.02949e+09 | 10.1127 | 36.6246 | 7.22063 | 0.0960167 | 40 | 5843.19ms | 1427089 |

----
### Int64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Int64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Int64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 302.379 | 1.58215e+06 | 0.236134 | 0.185081 | 1.11661e+09 | 12.0192 | 44.2445 | 7.86037 | 0.118195 | 80 | 5209.14ms | 501648 |
| simdjson (ondemand) | 2(Loss) | true | 189.063 | 2.53042e+06 | 0.364764 | 0.0469219 | 6.8155e+09 | 19.2353 | 64.9765 | 12.8343 | 0.104912 | 80 | 8186.13ms | 501648 |

----
### String Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/String%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/String%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (ondemand) | 1(Win) | true | 1102.74 | 5.29887e+06 | 0.103439 | 0.128881 | 1.2017e+09 | 3.30644 | 9.95543 | 1.97369 | 0.0230751 | 40 | 8146.11ms | 6127099 |
| Jsonifier (generic) | 2(Loss) | true | 1057.55 | 5.52527e+06 | 0.124787 | 0.319673 | 1.42615e+09 | 3.43911 | 9.98398 | 2.02995 | 0.0219895 | 30 | 8476.8ms | 6127099 |

----
### String Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/String%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/String%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1772.94 | 3.29579e+06 | 0.110633 | 0.030662 | 3.98851e+08 | 2.0514 | 5.06796 | 0.901481 | 0.0126908 | 30 | 5102.49ms | 6127099 |
| simdjson (ondemand) | 2(Loss) | true | 1500.46 | 3.8943e+06 | 0.0894635 | 0.185951 | 3.64143e+08 | 2.42806 | 6.46387 | 1.22759 | 0.015455 | 30 | 6037.28ms | 6127099 |

----
### Uint64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Uint64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Uint64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 333.558 | 1.43519e+06 | 0.126778 | 0.021725 | 2.64848e+08 | 10.9378 | 43.2219 | 7.6563 | 0.120346 | 80 | 9732.35ms | 501973 |
| simdjson (ondemand) | 2(Loss) | true | 198.321 | 2.41386e+06 | 0.134696 | 0.0767599 | 4.22858e+08 | 18.3681 | 62.9952 | 13.0464 | 0.10556 | 40 | 7817.63ms | 501973 |

----
### Apache Builds Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1175.46 | 76793.9 | 0.0887087 | 0.000540709 | 1.18803e+07 | 3.12668 | 13.0966 | 2.64275 | 0.0100031 | 2560 | 8517.8ms | 94653 |
| simdjson (ondemand) | 2(Loss) | true | 957.436 | 94281.1 | 0.0640765 | 0.22462 | 9.34302e+06 | 3.84906 | 15.0925 | 3.07754 | 0.0138587 | 2560 | 9255.65ms | 94653 |

----
### Apache Builds Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1731.89 | 52121.3 | 0.168475 | 0.0171401 | 9.86992e+06 | 2.12869 | 9.17352 | 1.76189 | 0.00609958 | 1280 | 7943.4ms | 94653 |
| simdjson (ondemand) | 2(Loss) | true | 1290.86 | 69928.6 | 0.202769 | 0.189081 | 6.43371e+06 | 2.85439 | 11.2266 | 2.21106 | 0.00955946 | 320 | 8902.91ms | 94653 |

----
### Apache Builds Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1523.75 | 77981.9 | 0.0921842 | 0.163214 | 1.32294e+07 | 2.40206 | 10.4652 | 2.09741 | 0.00731916 | 2560 | 8532.35ms | 124597 |
| simdjson (ondemand) | 2(Loss) | true | 1222.46 | 97201.1 | 0.0837393 | 0.0142874 | 1.69606e+07 | 2.98779 | 11.6596 | 2.35283 | 0.0106165 | 2560 | 9441.99ms | 124597 |

----
### Apache Builds Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2212.98 | 53694.6 | 0.128648 | 0.0861934 | 6.10769e+06 | 1.65789 | 7.51863 | 1.43601 | 0.00479001 | 1280 | 8098.88ms | 124597 |
| simdjson (ondemand) | 2(Loss) | true | 1656.65 | 71726.1 | 0.307929 | 0.0466313 | 7.80505e+06 | 2.21432 | 8.71247 | 1.6922 | 0.00714263 | 160 | 9006.46ms | 124597 |

----
### Apache Builds Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 801.441 | 112632 | 0.171958 | 0.0950925 | 2.40078e+07 | 4.55508 | 20.0218 | 4.03474 | 0.0190666 | 640 | 5068.51ms | 94653 |
| simdjson (ondemand) | 2(Loss) | true | 529.956 | 170331 | 0.145161 | 0.0615589 | 1.9563e+07 | 6.92277 | 33.3367 | 6.98674 | 0.0156337 | 320 | 6569.93ms | 94653 |

----
### Apache Builds Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1117.13 | 80803.6 | 0.0814667 | 0.201525 | 1.10933e+07 | 3.27619 | 16.1445 | 3.17833 | 0.00878261 | 2560 | 9418.26ms | 94653 |
| simdjson (ondemand) | 2(Loss) | true | 599.774 | 150504 | 0.434747 | 0.03341 | 1.28437e+07 | 6.12134 | 29.5039 | 6.14037 | 0.0164369 | 30 | 6366.95ms | 94653 |

----
### Apache Builds Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1070.56 | 110993 | 0.149918 | 0.0292531 | 1.77207e+07 | 3.41616 | 15.5429 | 3.11026 | 0.0095889 | 640 | 5050.77ms | 124597 |
| simdjson (ondemand) | 2(Loss) | true | 649.069 | 183070 | 0.299554 | 0.0717721 | 2.40588e+07 | 5.65063 | 25.2737 | 5.28217 | 0.0164365 | 80 | 6841.51ms | 124597 |

----
### Apache Builds Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1377.05 | 86289.2 | 0.153192 | 0.000642828 | 1.11832e+07 | 2.65622 | 12.604 | 2.46056 | 0.00661975 | 640 | 9705.79ms | 124597 |
| simdjson (ondemand) | 2(Loss) | true | 782.87 | 151781 | 0.0764139 | 0.144189 | 1.72183e+07 | 4.67347 | 22.3636 | 4.64 | 0.0082796 | 1280 | 6525.07ms | 124597 |

----
### Apache Builds Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1858.54 | 48569.4 | 0.246688 | 0.0896557 | 4.59381e+06 | 1.97436 | 8.23462 | 1.59385 | 0.00522956 | 320 | 6883.65ms | 94653 |
| simdjson (ondemand) | 2(Loss) | true | 1403.5 | 64316.5 | 0.23627 | 0.0966837 | 7.38942e+06 | 2.62977 | 9.61828 | 1.92125 | 0.0129401 | 320 | 7622.35ms | 94653 |

----
### Apache Builds Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2477.63 | 36433.3 | 0.107729 | 0.413177 | 3.94373e+06 | 1.48743 | 6.32446 | 1.13996 | 0.00412959 | 2560 | 6656.28ms | 94653 |
| simdjson (ondemand) | 2(Loss) | true | 1847.8 | 48851.7 | 0.136617 | 0.207369 | 5.70134e+06 | 1.99326 | 7.73594 | 1.47393 | 0.00705921 | 1280 | 7255.57ms | 94653 |

----
### Apache Builds Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2521.47 | 47125.2 | 0.10088 | 0.341161 | 5.7857e+06 | 1.45209 | 6.33969 | 1.22566 | 0.00292712 | 2560 | 6843.08ms | 124597 |
| simdjson (ondemand) | 2(Loss) | true | 1863.53 | 63763.3 | 0.115719 | 0.289205 | 6.96886e+06 | 1.96433 | 7.2547 | 1.43441 | 0.00805303 | 1280 | 7681.96ms | 124597 |

----
### Apache Builds Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3396.26 | 34987 | 0.243857 | 0.333184 | 4.65869e+06 | 1.08486 | 4.88501 | 0.879867 | 0.00224869 | 640 | 6539.89ms | 124597 |
| simdjson (ondemand) | 2(Loss) | true | 2411.55 | 49273.2 | 0.0889929 | 0.0356953 | 4.92235e+06 | 1.52136 | 5.8257 | 1.09458 | 0.00520516 | 2560 | 7284.22ms | 124597 |

----
### Apache Builds Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1427.29 | 63244.5 | 0.113623 | 0.174471 | 1.32195e+07 | 2.57607 | 12.1135 | 2.34993 | 0.00685914 | 2560 | 7620.12ms | 94653 |
| simdjson (ondemand) | 2(Loss) | true | 1202.36 | 75076.1 | 0.106783 | 0.346877 | 1.64532e+07 | 3.04905 | 12.1537 | 2.42894 | 0.011985 | 2560 | 8257.02ms | 94653 |

----
### Apache Builds Sparse Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1753.88 | 51467.6 | 0.0879202 | 0.0893318 | 5.24186e+06 | 2.09386 | 10.23 | 1.91566 | 0.0055683 | 2560 | 7387.62ms | 94653 |
| simdjson (ondemand) | 2(Loss) | true | 1482.54 | 60887.5 | 0.0881171 | 0.156271 | 7.36914e+06 | 2.48456 | 10.3006 | 2.00138 | 0.00845962 | 2560 | 7870.42ms | 94653 |

----
### Apache Builds Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1772.95 | 67021 | 0.109042 | 0.146361 | 6.83628e+06 | 2.06586 | 9.39904 | 1.79296 | 0.00551476 | 1280 | 7844.85ms | 124597 |
| simdjson (ondemand) | 2(Loss) | true | 1613.46 | 73646 | 0.245694 | 0.0809124 | 1.0477e+07 | 2.27513 | 9.18231 | 1.82035 | 0.00750482 | 320 | 8152.88ms | 124597 |

----
### Apache Builds Sparse Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2180.14 | 54503.3 | 0.0869272 | 0.0348123 | 5.74642e+06 | 1.68496 | 7.96873 | 1.46325 | 0.00437921 | 2560 | 7552.56ms | 124597 |
| simdjson (ondemand) | 2(Loss) | true | 1913.35 | 62103.1 | 0.111229 | 0.0421173 | 6.10767e+06 | 1.92741 | 7.77225 | 1.49513 | 0.00698089 | 1280 | 7936.37ms | 124597 |

----
### Canada Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 648.816 | 3.30872e+06 | 0.0766254 | 0.402989 | 5.14227e+08 | 5.61933 | 27.1025 | 4.84218 | 0.0127693 | 80 | 5122.33ms | 2251027 |
| simdjson (ondemand) | 2(Loss) | true | 623.922 | 3.44073e+06 | 0.132683 | 0.152748 | 8.3367e+08 | 5.80319 | 28.2424 | 5.28463 | 0.0127525 | 40 | 5324.07ms | 2251027 |

----
### Canada Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 781.095 | 2.74838e+06 | 0.119745 | 0.0333617 | 8.66484e+08 | 4.64846 | 22.224 | 3.66483 | 0.0116498 | 80 | 5149.28ms | 2251027 |
| simdjson (ondemand) | 2(Loss) | true | 749.448 | 2.86444e+06 | 0.116118 | 0.307997 | 8.85046e+08 | 4.86244 | 23.3597 | 4.10648 | 0.0114932 | 80 | 5304.45ms | 2251027 |

----
### Canada Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1456.34 | 3.51862e+06 | 0.105737 | 0.0864773 | 1.10736e+09 | 2.48192 | 11.836 | 2.0684 | 0.00520732 | 80 | 5461.83ms | 5373214 |
| simdjson (ondemand) | 2(Loss) | true | 1416.84 | 3.61671e+06 | 0.122959 | 0.073516 | 7.91057e+08 | 2.57861 | 12.317 | 2.25454 | 0.00533473 | 40 | 5609.75ms | 5373214 |

----
### Canada Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1728.87 | 2.96396e+06 | 0.159663 | 0.0668113 | 8.95811e+08 | 2.0919 | 9.79183 | 1.57527 | 0.00472408 | 40 | 5481.32ms | 5373214 |
| simdjson (ondemand) | 2(Loss) | true | 1676.16 | 3.05717e+06 | 0.0949684 | 0.134484 | 6.74354e+08 | 2.18282 | 10.2724 | 1.76138 | 0.00482476 | 80 | 5632.92ms | 5373214 |

----
### Canada Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 594.775 | 3.60934e+06 | 0.153271 | 0.240768 | 1.22416e+09 | 6.09526 | 29.556 | 4.99124 | 0.0128199 | 40 | 5571.03ms | 2251027 |
| simdjson (ondemand) | 2(Loss) | true | 552.826 | 3.88322e+06 | 0.0922184 | 0.148391 | 1.02591e+09 | 6.54465 | 32.2507 | 6.17506 | 0.0127117 | 80 | 5975.2ms | 2251027 |

----
### Canada Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 701.452 | 3.06043e+06 | 0.192767 | 0.0684925 | 1.04413e+09 | 5.15783 | 24.6761 | 3.81379 | 0.0116749 | 30 | 5591.65ms | 2251027 |
| simdjson (ondemand) | 2(Loss) | true | 647.444 | 3.31572e+06 | 0.155664 | 0.0630018 | 1.06559e+09 | 5.59701 | 27.372 | 4.99829 | 0.0115626 | 40 | 5986.67ms | 2251027 |

----
### Canada Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1287.27 | 3.98074e+06 | 0.135997 | 0.0187836 | 8.79245e+08 | 2.8149 | 12.8634 | 2.131 | 0.00522085 | 30 | 6142.56ms | 5373214 |
| simdjson (ondemand) | 2(Loss) | true | 1177.84 | 4.35058e+06 | 0.1284 | 0.0695864 | 1.2482e+09 | 3.07576 | 13.9965 | 2.62778 | 0.00531324 | 40 | 6713.02ms | 5373214 |

----
### Canada Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1505.75 | 3.40316e+06 | 0.0886244 | 0.186328 | 7.27715e+08 | 2.41312 | 10.8187 | 1.63755 | 0.00472367 | 80 | 6156.57ms | 5373214 |
| simdjson (ondemand) | 2(Loss) | true | 1353.24 | 3.78669e+06 | 0.0965038 | 0.090197 | 4.00617e+08 | 2.68325 | 11.9525 | 2.13471 | 0.00488196 | 30 | 6729.75ms | 5373214 |

----
### Canada Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 7983.13 | 268910 | 0.177413 | 0.0351379 | 7.28342e+07 | 0.456538 | 1.79445 | 0.107604 | 6.92878e-06 | 320 | 9372.13ms | 2251027 |
| simdjson (ondemand) | 2(Loss) | true | 7164.8 | 299624 | 0.207161 | 0.305362 | 1.23288e+08 | 0.508514 | 2.32203 | 0.367522 | 7.97553e-06 | 320 | 5064.55ms | 2251027 |

----
### Canada Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 8057.08 | 266442 | 0.108153 | 0.261092 | 1.0629e+08 | 0.45199 | 1.79437 | 0.107587 | 4.59547e-06 | 1280 | 9355.34ms | 2251027 |
| simdjson (ondemand) | 2(Loss) | true | 7170.79 | 299374 | 0.244107 | 0.00879622 | 8.54488e+07 | 0.508517 | 2.32196 | 0.367505 | 6.38875e-06 | 160 | 5062.79ms | 2251027 |

----
### Canada Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 9916.88 | 516724 | 0.205474 | 0.0118864 | 9.0182e+07 | 0.368264 | 1.15037 | 0.0643733 | 3.34297e-06 | 80 | 7849.25ms | 5373214 |
| simdjson (ondemand) | 2(Loss) | true | 8857.66 | 578516 | 0.216928 | 0.0385688 | 1.25995e+08 | 0.408703 | 1.45851 | 0.194824 | 3.63377e-06 | 80 | 8617.2ms | 5373214 |

----
### Canada Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 9914.92 | 516827 | 0.0737474 | 0.0834149 | 9.29745e+07 | 0.367174 | 1.15033 | 0.064366 | 2.30803e-06 | 640 | 7844.35ms | 5373214 |
| simdjson (ondemand) | 2(Loss) | true | 8935.37 | 573485 | 0.0865129 | 0.181027 | 1.57538e+08 | 0.406774 | 1.45848 | 0.194817 | 2.84455e-06 | 640 | 8579.58ms | 5373214 |

----
### Canada Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 5136.03 | 417978 | 0.232629 | 0.0123392 | 1.51271e+08 | 0.706575 | 3.01997 | 0.181902 | 8.32953e-06 | 160 | 6555.87ms | 2251027 |
| simdjson (ondemand) | 2(Loss) | true | 4721.2 | 454703 | 0.15351 | 0.00771666 | 1.55912e+08 | 0.769976 | 3.6589 | 0.6646 | 9.32769e-06 | 320 | 7044.31ms | 2251027 |

----
### Canada Sparse Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 5162.37 | 415845 | 0.215562 | 0.135703 | 1.28567e+08 | 0.702986 | 3.01989 | 0.181885 | 5.53914e-06 | 160 | 6557.5ms | 2251027 |
| simdjson (ondemand) | 2(Loss) | true | 4703.31 | 456433 | 0.137207 | 0.251872 | 2.51008e+08 | 0.770927 | 3.65883 | 0.664583 | 7.46187e-06 | 640 | 7066.68ms | 2251027 |

----
### Canada Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 6853.24 | 747719 | 0.0696346 | 0.0501662 | 8.67514e+07 | 0.529376 | 1.66379 | 0.0955007 | 3.79487e-06 | 320 | 5340.06ms | 5373214 |
| simdjson (ondemand) | 2(Loss) | true | 6348.97 | 807106 | 0.0906619 | 0.0373495 | 8.56705e+07 | 0.571275 | 2.01858 | 0.31928 | 4.37704e-06 | 160 | 5724ms | 5373214 |

----
### Canada Sparse Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 6872.6 | 745612 | 0.184253 | 0.00240959 | 5.66206e+07 | 0.526421 | 1.66376 | 0.0954935 | 2.97773e-06 | 30 | 5348.22ms | 5373214 |
| simdjson (ondemand) | 2(Loss) | true | 6386.66 | 802344 | 0.0777008 | 0.0373387 | 1.24372e+08 | 0.567732 | 2.01854 | 0.319273 | 3.55176e-06 | 320 | 5698.5ms | 5373214 |

----
### CitmCatalog Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1047.91 | 455309 | 0.198789 | 0.0592282 | 1.31075e+08 | 3.47195 | 14.6745 | 2.68314 | 0.0152921 | 160 | 7037.12ms | 500299 |
| simdjson (ondemand) | 2(Loss) | true | 942.906 | 506012 | 0.133223 | 0.0364316 | 1.45422e+08 | 3.87557 | 16.0563 | 2.85836 | 0.0170183 | 320 | 7652.78ms | 500299 |

----
### CitmCatalog Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1202.3 | 396842 | 0.329066 | 0.327067 | 5.45695e+08 | 3.02483 | 13.5544 | 2.41214 | 0.010502 | 320 | 6926.83ms | 500299 |
| simdjson (ondemand) | 2(Loss) | true | 1070.16 | 445841 | 0.104387 | 0.0668152 | 1.38621e+08 | 3.4024 | 14.9267 | 2.58516 | 0.0123952 | 640 | 7540.34ms | 500299 |

----
### CitmCatalog Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2129.6 | 515851 | 0.0994758 | 0.23686 | 1.68525e+08 | 1.70992 | 7.03972 | 1.25561 | 0.00627761 | 640 | 7838.06ms | 1151920 |
| simdjson (ondemand) | 2(Loss) | true | 1950.78 | 563136 | 0.289586 | 0.0227491 | 2.12752e+08 | 1.85338 | 7.41977 | 1.27682 | 0.00661433 | 80 | 8388.55ms | 1151920 |

----
### CitmCatalog Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2448.71 | 448627 | 0.143563 | 0.0112295 | 1.32741e+08 | 1.48627 | 6.55374 | 1.13793 | 0.00444137 | 320 | 7759.43ms | 1151920 |
| simdjson (ondemand) | 2(Loss) | true | 2224.86 | 493764 | 0.190645 | 0.0624765 | 1.41778e+08 | 1.62774 | 6.93228 | 1.15884 | 0.00474467 | 160 | 8315.5ms | 1151920 |

----
### CitmCatalog Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 493.621 | 966577 | 0.163886 | 0.00775089 | 2.00745e+08 | 7.35403 | 36.4266 | 6.82192 | 0.0214184 | 80 | 6714.33ms | 500299 |
| simdjson (ondemand) | 2(Loss) | true | 312.834 | 1.52516e+06 | 0.192591 | 0.0838954 | 3.45116e+08 | 11.6206 | 62.6286 | 12.9205 | 0.0274218 | 40 | 5049.68ms | 500299 |

----
### CitmCatalog Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 531.243 | 898125 | 0.238323 | 0.0348458 | 1.83259e+08 | 6.84649 | 35.2827 | 6.54733 | 0.016256 | 40 | 6618.49ms | 500299 |
| simdjson (ondemand) | 2(Loss) | true | 328.189 | 1.4538e+06 | 0.0820356 | 0.00819318 | 4.55163e+08 | 11.0781 | 61.496 | 12.648 | 0.0223416 | 320 | 10145.9ms | 500299 |

----
### CitmCatalog Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1048.39 | 1.04785e+06 | 0.104577 | 0.0293908 | 1.92127e+08 | 3.46448 | 16.1836 | 2.99738 | 0.00878298 | 160 | 7249.42ms | 1151920 |
| simdjson (ondemand) | 2(Loss) | true | 664.325 | 1.65364e+06 | 0.169928 | 0.00379706 | 6.31689e+08 | 5.45885 | 27.6134 | 5.64115 | 0.0109554 | 80 | 5444.55ms | 1151920 |

----
### CitmCatalog Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1129 | 973031 | 0.0680668 | 0.26109 | 1.4037e+08 | 3.23274 | 15.6838 | 2.87748 | 0.00660771 | 320 | 7157.05ms | 1151920 |
| simdjson (ondemand) | 2(Loss) | true | 697.97 | 1.57393e+06 | 0.20578 | 0.18158 | 3.14703e+08 | 5.19145 | 27.1214 | 5.52282 | 0.00878082 | 30 | 5416.83ms | 1151920 |

----
### CitmCatalog Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 5728.95 | 83282.7 | 0.138836 | 0.0879989 | 1.7113e+07 | 0.639309 | 3.36308 | 0.633887 | 0.000983777 | 1280 | 8698.53ms | 500299 |
| simdjson (ondemand) | 2(Loss) | true | 4837.13 | 98637.5 | 0.090924 | 0.103561 | 2.05912e+07 | 0.75431 | 3.67951 | 0.674469 | 0.00144542 | 2560 | 9490.65ms | 500299 |

----
### CitmCatalog Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 5839.75 | 81702.5 | 0.0770932 | 0.172603 | 1.01565e+07 | 0.626879 | 3.33286 | 0.626332 | 0.000942759 | 2560 | 8617.41ms | 500299 |
| simdjson (ondemand) | 2(Loss) | true | 4949.96 | 96389.2 | 0.113738 | 0.0296323 | 1.53844e+07 | 0.737072 | 3.64934 | 0.666935 | 0.0014393 | 1280 | 9359.2ms | 500299 |

----
### CitmCatalog Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 8548.56 | 128508 | 0.13116 | 0.0553211 | 3.63641e+07 | 0.427632 | 1.82216 | 0.292624 | 0.000412761 | 1280 | 5665.9ms | 1151920 |
| simdjson (ondemand) | 2(Loss) | true | 7560.19 | 145308 | 0.151819 | 0.227969 | 6.2293e+07 | 0.483923 | 2.04446 | 0.328278 | 0.000428726 | 1280 | 6075.76ms | 1151920 |

----
### CitmCatalog Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 8870.18 | 123848 | 0.123038 | 0.400794 | 2.97214e+07 | 0.412227 | 1.80903 | 0.289342 | 0.000392173 | 1280 | 5545.22ms | 1151920 |
| simdjson (ondemand) | 2(Loss) | true | 7798.97 | 140859 | 0.108893 | 0.0105191 | 3.01148e+07 | 0.46759 | 2.03135 | 0.325006 | 0.000408425 | 1280 | 5957.43ms | 1151920 |

----
### CitmCatalog Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2555.88 | 186677 | 0.117881 | 0.25732 | 3.09916e+07 | 1.4414 | 8.0775 | 1.30281 | 0.00211845 | 640 | 7019.99ms | 500299 |
| simdjson (ondemand) | 2(Loss) | true | 2501.67 | 190722 | 0.0902238 | 0.266047 | 3.79012e+07 | 1.4665 | 8.26759 | 1.67936 | 0.0028 | 1280 | 7079.29ms | 500299 |

----
### CitmCatalog Sparse Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2544.18 | 187535 | 0.1233 | 0.0724499 | 6.84378e+07 | 1.43455 | 8.04729 | 1.29525 | 0.00211514 | 1280 | 6999.77ms | 500299 |
| simdjson (ondemand) | 2(Loss) | true | 2516.78 | 189576 | 0.286035 | 0.0757432 | 2.35232e+07 | 1.45679 | 8.23742 | 1.67183 | 0.00275533 | 80 | 7058.66ms | 500299 |

----
### CitmCatalog Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (ondemand) STATISTICAL TIE | 1(Tie) | true | 4614.36 | 238073 | 0.11203 | 0.0624932 | 9.10538e+07 | 0.78824 | 4.03714 | 0.764721 | 0.000992147 | 1280 | 8476.35ms | 1151920 |
| Jsonifier (generic) STATISTICAL TIE | 1(Tie) | true | 4614.35 | 238074 | 0.134071 | 0.0140109 | 6.52044e+07 | 0.790148 | 3.88466 | 0.585257 | 0.00106934 | 640 | 8461.67ms | 1151920 |

----
### CitmCatalog Sparse Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 4701.82 | 233645 | 0.106156 | 0.283168 | 7.87428e+07 | 0.77434 | 3.87154 | 0.581976 | 0.0010509 | 1280 | 8358.53ms | 1151920 |
| simdjson (ondemand) | 2(Loss) | true | 4680.17 | 234726 | 0.14479 | 0.158468 | 1.47846e+08 | 0.777274 | 4.02404 | 0.761449 | 0.000977472 | 1280 | 8332.92ms | 1151920 |

----
### Discord Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1311.08 | 41002.5 | 0.310855 | 0.188743 | 5.19863e+06 | 2.82102 | 12.0813 | 2.4447 | 0.00450874 | 320 | 6510.24ms | 56369 |
| simdjson (ondemand) | 2(Loss) | true | 1007.96 | 53333.3 | 0.120055 | 0.117653 | 5.24769e+06 | 3.63182 | 14.5362 | 2.69665 | 0.0108553 | 1280 | 7160.2ms | 56369 |

----
### Discord Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1750.01 | 30718.5 | 0.23797 | 0.317911 | 3.41998e+06 | 2.119 | 9.73251 | 1.92015 | 0.00342207 | 640 | 6221.55ms | 56369 |
| simdjson (ondemand) | 2(Loss) | true | 1238.99 | 43388.2 | 0.099036 | 0.202752 | 4.72682e+06 | 2.95924 | 12.2886 | 2.19773 | 0.00858544 | 2560 | 6901.38ms | 56369 |

----
### Discord Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1804.6 | 44369.3 | 0.410486 | 0.00388767 | 5.3074e+06 | 2.039 | 8.98711 | 1.82133 | 0.00348232 | 160 | 6687.63ms | 83958 |
| simdjson (ondemand) | 2(Loss) | true | 1481.53 | 54044.7 | 0.10948 | 0.213986 | 8.96226e+06 | 2.4775 | 10.017 | 1.83066 | 0.00610336 | 2560 | 7195.17ms | 83958 |

----
### Discord Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2363.2 | 33881.4 | 0.3526 | 0.297552 | 9.1341e+06 | 1.55146 | 7.41971 | 1.47108 | 0.00187966 | 640 | 6391.81ms | 83958 |
| simdjson (ondemand) | 2(Loss) | true | 1794.37 | 44622.1 | 0.193955 | 0.445844 | 4.79382e+06 | 2.04057 | 8.51413 | 1.49686 | 0.0054783 | 640 | 6961.13ms | 83958 |

----
### Discord Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 552.249 | 97343.2 | 0.135657 | 0.270105 | 1.11603e+07 | 6.65052 | 33.3696 | 6.58127 | 0.00988728 | 640 | 9392.68ms | 56369 |
| simdjson (ondemand) | 2(Loss) | true | 154.295 | 348408 | 0.114449 | 0.0303655 | 5.08801e+07 | 23.7122 | 134.985 | 27.7668 | 0.0268153 | 320 | 5555.34ms | 56369 |

----
### Discord Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 616.118 | 87252.2 | 0.198533 | 0.0980448 | 9.60214e+06 | 5.92116 | 31.0333 | 6.06585 | 0.00827006 | 320 | 9157.52ms | 56369 |
| simdjson (ondemand) | 2(Loss) | true | 158.966 | 338170 | 0.165432 | 0.0154706 | 5.00757e+07 | 23.0716 | 132.76 | 27.2774 | 0.0257813 | 160 | 5476.16ms | 56369 |

----
### Discord Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 744.075 | 107608 | 0.0980307 | 0.0423394 | 1.42438e+07 | 4.9239 | 23.561 | 4.74163 | 0.00662763 | 1280 | 9914ms | 83958 |
| simdjson (ondemand) | 2(Loss) | true | 228.131 | 350977 | 0.079467 | 0.145961 | 4.97864e+07 | 16.1155 | 90.5767 | 18.6107 | 0.0182463 | 640 | 5576.47ms | 83958 |

----
### Discord Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 829.76 | 96496.1 | 0.173253 | 0.0392025 | 8.94395e+06 | 4.43918 | 22.0034 | 4.39791 | 0.00579821 | 320 | 9610.86ms | 83958 |
| simdjson (ondemand) | 2(Loss) | true | 234.201 | 341880 | 0.125395 | 0.360656 | 1.17621e+08 | 15.6757 | 89.09 | 18.284 | 0.0161618 | 640 | 5510.72ms | 83958 |

----
### Discord Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1937.96 | 27739.2 | 0.235955 | 0.030697 | 2.74175e+06 | 1.89557 | 8.17376 | 1.42548 | 0.00225429 | 640 | 5857.44ms | 56369 |
| simdjson (ondemand) | 2(Loss) | true | 1770.36 | 30365.4 | 0.312005 | 0.240633 | 2.8723e+06 | 2.06678 | 8.61708 | 1.64547 | 0.00394028 | 320 | 5974.23ms | 56369 |

----
### Discord Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2514.42 | 21379.7 | 0.254679 | 0.106435 | 1.89746e+06 | 1.46635 | 6.51915 | 1.0625 | 0.00148899 | 640 | 5736.89ms | 56369 |
| simdjson (ondemand) | 2(Loss) | true | 2230.65 | 24099.6 | 0.19217 | 0.4333 | 5.49073e+06 | 1.65128 | 7.01786 | 1.29568 | 0.00339932 | 2560 | 5849.6ms | 56369 |

----
### Discord Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2738.25 | 29240.8 | 0.248985 | 0.0179576 | 3.39237e+06 | 1.33737 | 5.81668 | 1.00152 | 0.00172168 | 640 | 5920.2ms | 83958 |
| simdjson (ondemand) | 2(Loss) | true | 2468.41 | 32437.3 | 0.17241 | 0.0209848 | 4.00337e+06 | 1.4869 | 6.03801 | 1.12402 | 0.00323414 | 1280 | 6077.89ms | 83958 |

----
### Discord Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3523.15 | 22726.4 | 0.149002 | 0.127602 | 2.93554e+06 | 1.04263 | 4.70297 | 0.756581 | 0.00103374 | 2560 | 5800.94ms | 83958 |
| simdjson (ondemand) | 2(Loss) | true | 3087.11 | 25936.4 | 0.118861 | 0.0716462 | 2.43297e+06 | 1.19187 | 4.96616 | 0.889695 | 0.00259168 | 2560 | 5963.81ms | 83958 |

----
### Discord Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1492.23 | 36025 | 0.282278 | 0.0566074 | 3.3091e+06 | 2.46144 | 11.6946 | 2.11927 | 0.00350481 | 320 | 6266.22ms | 56369 |
| simdjson (ondemand) | 2(Loss) | true | 1011.95 | 53122.9 | 0.122681 | 0.152452 | 1.08732e+07 | 3.61327 | 15.0376 | 2.81174 | 0.0126272 | 2560 | 7148.73ms | 56369 |

----
### Discord Sparse Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1820.58 | 29527.8 | 0.133044 | 0.342717 | 3.9509e+06 | 2.01404 | 10.0573 | 1.76152 | 0.00233223 | 2560 | 6154.42ms | 56369 |
| simdjson (ondemand) | 2(Loss) | true | 1138.87 | 47202.7 | 0.197903 | 0.217478 | 5.58495e+06 | 3.22178 | 13.5135 | 2.48113 | 0.0120246 | 640 | 7039.76ms | 56369 |

----
### Discord Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2099.07 | 38144.8 | 0.203213 | 0.0599885 | 3.8455e+06 | 1.74333 | 8.16345 | 1.45482 | 0.00215979 | 640 | 6374.07ms | 83958 |
| simdjson (ondemand) | 2(Loss) | true | 1489.25 | 53764.3 | 0.131004 | 0.0891916 | 6.34987e+06 | 2.46352 | 10.2486 | 1.88945 | 0.00837192 | 1280 | 7182.45ms | 83958 |

----
### Discord Sparse Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2520.84 | 31762.7 | 0.157729 | 0.142493 | 3.21268e+06 | 1.45886 | 7.07008 | 1.21616 | 0.00167952 | 1280 | 6299.19ms | 83958 |
| simdjson (ondemand) | 2(Loss) | true | 1645.02 | 48673.3 | 0.125528 | 0.505158 | 9.55665e+06 | 2.22349 | 9.21912 | 1.66642 | 0.00822946 | 2560 | 7115.41ms | 83958 |

----
### Github Events Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1204.05 | 42241 | 0.203657 | 0.168481 | 4.73638e+06 | 3.04194 | 11.3531 | 2.29549 | 0.00220349 | 640 | 6611.46ms | 53331 |
| simdjson (ondemand) | 2(Loss) | true | 852.402 | 59667.2 | 0.0979203 | 0.09721 | 8.73888e+06 | 4.29703 | 17.1603 | 3.39709 | 0.00717464 | 2560 | 7525.96ms | 53331 |

----
### Github Events Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1518.33 | 33497.5 | 0.185969 | 0.249551 | 4.96724e+06 | 2.4091 | 9.15739 | 1.79202 | 0.00217575 | 1280 | 6485.66ms | 53331 |
| simdjson (ondemand) | 2(Loss) | true | 929.66 | 54708.6 | 0.103708 | 0.178738 | 8.24096e+06 | 3.94544 | 14.9842 | 2.89675 | 0.0149438 | 2560 | 7626.82ms | 53331 |

----
### Github Events Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1400.64 | 44327.8 | 0.186315 | 0.349121 | 4.36542e+06 | 2.62319 | 9.80401 | 1.97219 | 0.00235466 | 640 | 6738.48ms | 65103 |
| simdjson (ondemand) | 2(Loss) | true | 1016.96 | 61051.8 | 0.0951992 | 0.292506 | 8.64777e+06 | 3.6141 | 14.1659 | 2.78926 | 0.0074702 | 2560 | 7622.91ms | 65103 |

----
### Github Events Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1764.76 | 35181.6 | 0.152199 | 0.0227665 | 3.66998e+06 | 2.07912 | 7.97953 | 1.55198 | 0.00205871 | 1280 | 6559.18ms | 65103 |
| simdjson (ondemand) | 2(Loss) | true | 1199.75 | 51750 | 0.134311 | 0.235663 | 6.18379e+06 | 3.06115 | 12.3958 | 2.38209 | 0.0064908 | 1280 | 7381.89ms | 65103 |

----
### Github Events Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 723.986 | 70250.6 | 0.265062 | 0.034454 | 5.54773e+06 | 5.06484 | 17.9924 | 3.48536 | 0.0163949 | 160 | 8008.99ms | 53331 |
| simdjson (ondemand) | 2(Loss) | true | 356.292 | 142749 | 0.0831237 | 0.0321614 | 1.80221e+07 | 10.3208 | 37.7609 | 7.17294 | 0.0564659 | 1280 | 5856.61ms | 53331 |

----
### Github Events Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 858.019 | 59276.6 | 0.112426 | 0.418885 | 1.13696e+07 | 4.26451 | 15.6991 | 2.9581 | 0.0132113 | 2560 | 7863.04ms | 53331 |
| simdjson (ondemand) | 2(Loss) | true | 390.037 | 130399 | 0.176607 | 0.123783 | 1.69711e+07 | 9.36892 | 35.5329 | 6.66083 | 0.0511885 | 320 | 5634.12ms | 53331 |

----
### Github Events Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 841.263 | 73802.2 | 0.137522 | 0.0975822 | 1.31853e+07 | 4.34216 | 15.4701 | 3.01469 | 0.0134266 | 1280 | 8203.6ms | 65103 |
| simdjson (ondemand) | 2(Loss) | true | 437.634 | 141870 | 0.130967 | 0.0644795 | 2.20946e+07 | 8.34833 | 30.774 | 5.83528 | 0.0449799 | 640 | 5839.25ms | 65103 |

----
### Github Events Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 983.471 | 63130.6 | 0.198293 | 0.107853 | 2.00588e+07 | 3.72349 | 13.5872 | 2.58108 | 0.0113093 | 1280 | 8042.45ms | 65103 |
| simdjson (ondemand) | 2(Loss) | true | 482.603 | 128650 | 0.0909112 | 0.10578 | 1.75092e+07 | 7.57318 | 28.9321 | 5.41194 | 0.039609 | 1280 | 5720.81ms | 65103 |

----
### Github Events Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 6587.91 | 7720.26 | 0.196363 | 0.351128 | 1.12381e+06 | 0.565026 | 2.12436 | 0.343478 | 0.000932667 | 4890 | 9406.54ms | 53331 |
| simdjson (ondemand) | 2(Loss) | true | 5498.59 | 9249.72 | 0.297594 | 0.0134108 | 1.93975e+06 | 0.675338 | 2.43841 | 0.403593 | 0.00142344 | 2560 | 9554.68ms | 53331 |

----
### Github Events Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 7501.53 | 6780 | 0.264533 | 0.322655 | 1.573e+06 | 0.497851 | 1.94065 | 0.301457 | 0.000858665 | 4890 | 9315.48ms | 53331 |
| simdjson (ondemand) | 2(Loss) | true | 6092.98 | 8347.38 | 0.197797 | 0.146244 | 1.33306e+06 | 0.609866 | 2.27494 | 0.365454 | 0.00131144 | 4890 | 9473.35ms | 53331 |

----
### Github Events Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 7226 | 8592.17 | 0.219114 | 0.0156326 | 907373 | 0.516127 | 1.87744 | 0.291615 | 0.00069162 | 2560 | 9467.03ms | 65103 |
| simdjson (ondemand) | 2(Loss) | true | 6193.26 | 10024.9 | 0.187112 | 0.131153 | 900754 | 0.602203 | 2.14683 | 0.343011 | 0.00134458 | 2560 | 9612.95ms | 65103 |

----
### Github Events Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 7983.36 | 7777.06 | 0.201938 | 0.134082 | 1.20608e+06 | 0.465459 | 1.72511 | 0.256839 | 0.000646335 | 4890 | 9411.13ms | 65103 |
| simdjson (ondemand) | 2(Loss) | true | 6713.92 | 9247.51 | 0.154641 | 0.707939 | 1.00002e+06 | 0.552704 | 2.01292 | 0.311768 | 0.0012636 | 4890 | 9560.36ms | 65103 |

----
### Github Events Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 4421.4 | 11503.2 | 0.195729 | 0.0569593 | 1.29775e+06 | 0.83967 | 3.46961 | 0.521761 | 0.0014338 | 2560 | 9746.38ms | 53331 |
| simdjson (ondemand) | 2(Loss) | true | 3236.67 | 15713.8 | 0.197279 | 0.185691 | 38440.2 | 1.15701 | 4.93345 | 0.930641 | 0.00298326 | 40 | 5232.65ms | 53331 |

----
### Github Events Sparse Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 4772.41 | 10657.2 | 0.182688 | 0.0411609 | 1.85358e+06 | 0.775679 | 3.2837 | 0.479346 | 0.0013411 | 4890 | 9757.9ms | 53331 |
| simdjson (ondemand) | 2(Loss) | true | 3342.34 | 15217 | 0.238276 | 0.542534 | 1.6828e+06 | 1.11381 | 4.77002 | 0.892539 | 0.00305518 | 1280 | 5207.46ms | 53331 |

----
### Github Events Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 4852 | 12796.2 | 0.316011 | 0.105462 | 1.04651e+06 | 0.763147 | 3.0128 | 0.44213 | 0.00149705 | 640 | 5081.21ms | 65103 |
| simdjson (ondemand) | 2(Loss) | true | 3705.91 | 16753.5 | 0.157949 | 0.457798 | 56019.1 | 1.00922 | 4.19071 | 0.774757 | 0.00276831 | 80 | 5272.69ms | 65103 |

----
### Github Events Sparse Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 5294.37 | 11727 | 0.401165 | 0.211672 | 2.83289e+06 | 0.699307 | 2.8605 | 0.407386 | 0.00131864 | 1280 | 5028.51ms | 65103 |
| simdjson (ondemand) | 2(Loss) | true | 3946.85 | 15730.8 | 0.115092 | 0.522342 | 9833.54 | 0.950768 | 4.05683 | 0.743545 | 0.00267678 | 30 | 5251.34ms | 65103 |

----
### Google Maps Response Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1067.54 | 10552.1 | 0.282084 | 0.0993947 | 4.33253e+06 | 3.47162 | 14.6706 | 2.8259 | 0.00534928 | 4890 | 9684.33ms | 11812 |
| simdjson (ondemand) | 2(Loss) | true | 837.442 | 13451.4 | 0.202336 | 0.344013 | 948184 | 4.44201 | 17.7123 | 3.43861 | 0.0113718 | 1280 | 5078.92ms | 11812 |

----
### Google Maps Response Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1179.47 | 9550.7 | 0.15061 | 0.614819 | 529685 | 3.1688 | 13.5924 | 2.5828 | 0.00511411 | 2560 | 9645.33ms | 11812 |
| simdjson (ondemand) | 2(Loss) | true | 893.718 | 12604.4 | 0.175867 | 0.324504 | 1.25793e+06 | 4.15649 | 16.6693 | 3.20242 | 0.0107318 | 2560 | 5075.33ms | 11812 |

----
### Google Maps Response Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2050.06 | 11810.3 | 0.137772 | 0.227811 | 1.29465e+06 | 1.8115 | 7.57397 | 1.43235 | 0.00259592 | 4890 | 9763ms | 25388 |
| simdjson (ondemand) | 2(Loss) | true | 1682.44 | 14390.9 | 0.267457 | 0.132153 | 1.89625e+06 | 2.19234 | 8.64699 | 1.62971 | 0.00529307 | 1280 | 5155.71ms | 25388 |

----
### Google Maps Response Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2233.34 | 10841.1 | 0.1413 | 0.0980392 | 1.14746e+06 | 1.66268 | 7.0854 | 1.3222 | 0.00235163 | 4890 | 9796.1ms | 25388 |
| simdjson (ondemand) | 2(Loss) | true | 1793.64 | 13498.7 | 0.303657 | 0.0266881 | 4.3012e+06 | 2.06249 | 8.15444 | 1.51871 | 0.00496778 | 2560 | 5156.16ms | 25388 |

----
### Google Maps Response Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 616.022 | 18286.4 | 0.199272 | 0.079982 | 1.69963e+06 | 6.00253 | 28.3361 | 5.4586 | 0.0134728 | 1280 | 5367.83ms | 11812 |
| simdjson (ondemand) | 2(Loss) | true | 541.716 | 20794.6 | 0.263638 | 0.0534076 | 1.92354e+06 | 6.78358 | 30.0592 | 5.96783 | 0.0154463 | 640 | 5512.01ms | 11812 |

----
### Google Maps Response Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 642.127 | 17543 | 0.169833 | 0.167707 | 2.27242e+06 | 5.72685 | 27.2772 | 5.22139 | 0.0124779 | 2560 | 5357.39ms | 11812 |
| simdjson (ondemand) | 2(Loss) | true | 568.764 | 19805.8 | 0.152809 | 0.165137 | 2.34488e+06 | 6.52549 | 28.9954 | 5.72884 | 0.0152575 | 2560 | 5475.02ms | 11812 |

----
### Google Maps Response Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1254.23 | 19304.2 | 0.192737 | 0.428242 | 1.77192e+06 | 2.94296 | 13.5793 | 2.57088 | 0.00607158 | 1280 | 5413.09ms | 25388 |
| simdjson (ondemand) | 2(Loss) | true | 1123.17 | 21556.6 | 0.236089 | 0.0334544 | 3.31531e+06 | 3.27491 | 14.2436 | 2.78175 | 0.00723872 | 1280 | 5525.46ms | 25388 |

----
### Google Maps Response Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1329.47 | 18211.7 | 0.549333 | 0.15395 | 1.60138e+06 | 2.7989 | 13.0697 | 2.45656 | 0.00571013 | 160 | 5414.61ms | 25388 |
| simdjson (ondemand) | 2(Loss) | true | 1175.87 | 20590.6 | 0.145377 | 0.00788183 | 2.29389e+06 | 3.12605 | 13.7504 | 2.67111 | 0.00719894 | 2560 | 5523.82ms | 25388 |

----
### Google Maps Response Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1966.62 | 5728.01 | 0.388496 | 0.00670999 | 633856 | 1.89726 | 8.76939 | 1.69099 | 0.00258338 | 1280 | 9226.64ms | 11812 |
| simdjson (ondemand) | 2(Loss) | true | 1768.21 | 6370.73 | 0.210185 | 0.0208026 | 7172 | 2.12846 | 9.25449 | 1.76346 | 0.00385201 | 40 | 9260.73ms | 11812 |

----
### Google Maps Response Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2057.12 | 5476.01 | 0.345953 | 0.172248 | 1.75498e+06 | 1.81589 | 8.57992 | 1.64494 | 0.0019899 | 4890 | 9153.5ms | 11812 |
| simdjson (ondemand) | 2(Loss) | true | 1789.15 | 6296.18 | 0.188986 | 0.101165 | 692345 | 2.09703 | 9.06773 | 1.71749 | 0.00331762 | 4890 | 9265.88ms | 11812 |

----
### Google Maps Response Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3959.99 | 6114.13 | 0.276419 | 0.0596119 | 731215 | 0.943826 | 4.18639 | 0.78545 | 0.00114381 | 2560 | 9232.35ms | 25388 |
| simdjson (ondemand) | 2(Loss) | true | 3336.24 | 7257.24 | 0.178657 | 0.300981 | 822038 | 1.12128 | 4.72625 | 0.853672 | 0.00181898 | 4890 | 9321.81ms | 25388 |

----
### Google Maps Response Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 4187.36 | 5782.13 | 0.186202 | 0.0276638 | 3477.5 | 0.906871 | 4.09824 | 0.764022 | 0.000898062 | 30 | 9208.64ms | 25388 |
| simdjson (ondemand) | 2(Loss) | true | 3501.26 | 6915.2 | 0.172137 | 0.0260364 | 11335.7 | 1.07506 | 4.63936 | 0.832283 | 0.00155093 | 80 | 9303.61ms | 25388 |

----
### Google Maps Response Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1376.67 | 8182.65 | 0.582994 | 0.0257853 | 728226 | 2.70613 | 12.2467 | 2.27167 | 0.00688918 | 320 | 9439.04ms | 11812 |
| simdjson (ondemand) | 2(Loss) | true | 1331.29 | 8461.6 | 0.341255 | 0.163064 | 2.13454e+06 | 2.79961 | 12.1169 | 2.31087 | 0.00797464 | 2560 | 9463.85ms | 11812 |

----
### Google Maps Response Sparse Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1425.11 | 7904.51 | 0.181333 | 0.549037 | 525948 | 2.6156 | 12.0357 | 2.22139 | 0.00639091 | 2560 | 9412.64ms | 11812 |
| simdjson (ondemand) | 2(Loss) | true | 1358.63 | 8291.32 | 0.706599 | 0.113732 | 1.09836e+06 | 2.72483 | 11.8871 | 2.25644 | 0.00780589 | 320 | 9486.43ms | 11812 |

----
### Google Maps Response Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2780.88 | 8706.55 | 0.318799 | 0.212035 | 986137 | 1.34281 | 5.91673 | 1.06799 | 0.00325824 | 1280 | 9502.1ms | 25388 |
| simdjson (ondemand) | 2(Loss) | true | 2635.76 | 9185.93 | 0.201728 | 0.319059 | 879061 | 1.415 | 6.03801 | 1.10442 | 0.00383841 | 2560 | 9483.64ms | 25388 |

----
### Google Maps Response Sparse Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2878.07 | 8412.53 | 0.237785 | 0.245161 | 1.02438e+06 | 1.28924 | 5.80857 | 1.04262 | 0.00282725 | 2560 | 9458.07ms | 25388 |
| simdjson (ondemand) | 2(Loss) | true | 2686.84 | 9011.29 | 0.20429 | 0.21801 | 867578 | 1.38978 | 5.95112 | 1.08303 | 0.0036453 | 2560 | 9542.12ms | 25388 |

----
### Instruments Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1732.41 | 59625.2 | 0.119259 | 0.166346 | 6.47219e+06 | 2.12829 | 10.3182 | 2.05997 | 0.00288385 | 1280 | 7449.38ms | 108313 |
| simdjson (ondemand) | 2(Loss) | true | 1289.65 | 80095.8 | 0.103294 | 0.256926 | 8.76148e+06 | 2.8521 | 13.7894 | 2.2664 | 0.00338023 | 1280 | 8519.71ms | 108313 |

----
### Instruments Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1961.85 | 52652.1 | 0.0991499 | 0.0835853 | 6.97678e+06 | 1.87839 | 9.58296 | 1.88405 | 0.00243946 | 2560 | 7240.79ms | 108313 |
| simdjson (ondemand) | 2(Loss) | true | 1400.97 | 73731.4 | 0.11067 | 0.00465244 | 8.52266e+06 | 2.61704 | 13.0612 | 2.09193 | 0.00297657 | 1280 | 8332.45ms | 108313 |

----
### Instruments Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2553.01 | 68612.5 | 0.108895 | 0.102699 | 1.4291e+07 | 1.43678 | 6.92422 | 1.35806 | 0.00157096 | 2560 | 7937.52ms | 183677 |
| simdjson (ondemand) | 2(Loss) | true | 2082.75 | 84104.1 | 0.209353 | 0.03363 | 9.9207e+06 | 1.7543 | 8.43664 | 1.35832 | 0.00189507 | 320 | 8711.06ms | 183677 |

----
### Instruments Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2824.85 | 62009.7 | 0.156563 | 0.0861443 | 6.03226e+06 | 1.30125 | 6.49254 | 1.25485 | 0.00144508 | 640 | 7738.77ms | 183677 |
| simdjson (ondemand) | 2(Loss) | true | 2265.76 | 77310.8 | 0.112951 | 0.115318 | 9.76042e+06 | 1.62303 | 8.01167 | 1.25647 | 0.00166904 | 1280 | 8508.19ms | 183677 |

----
### Instruments Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 484.886 | 213030 | 0.133958 | 0.095002 | 2.60596e+07 | 7.54571 | 35.0124 | 6.39841 | 0.0135295 | 320 | 7671.24ms | 108313 |
| simdjson (ondemand) | 2(Loss) | true | 173.475 | 595447 | 0.161339 | 0.027615 | 5.90667e+08 | 21.0468 | 93.7641 | 17.6921 | 0.0850373 | 640 | 8674.15ms | 108313 |

----
### Instruments Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 504.989 | 204550 | 0.192192 | 0.0358052 | 9.8912e+07 | 7.2924 | 34.2947 | 6.22755 | 0.0129916 | 640 | 7495.59ms | 108313 |
| simdjson (ondemand) | 2(Loss) | true | 177.166 | 583042 | 0.121712 | 0.294192 | 1.61144e+08 | 20.8105 | 93.0465 | 17.5212 | 0.0837175 | 320 | 8577.87ms | 108313 |

----
### Instruments Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 764.148 | 229233 | 0.168871 | 0.157683 | 4.7953e+07 | 4.79442 | 21.4274 | 3.99578 | 0.00707313 | 320 | 8095.33ms | 183677 |
| simdjson (ondemand) | 2(Loss) | true | 294.157 | 595492 | 0.110887 | 0.123022 | 2.79058e+08 | 12.5509 | 54.9559 | 10.3439 | 0.051794 | 640 | 8705.64ms | 183677 |

----
### Instruments Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 787.268 | 222501 | 0.106029 | 0.051359 | 3.562e+07 | 4.64629 | 21.001 | 3.89428 | 0.00679556 | 640 | 7954.68ms | 183677 |
| simdjson (ondemand) | 2(Loss) | true | 297.893 | 588024 | 0.0829191 | 0.284252 | 1.52152e+08 | 12.3922 | 54.5324 | 10.243 | 0.0511179 | 640 | 8616.14ms | 183677 |

----
### Instruments Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 4828.31 | 21393.7 | 0.151746 | 0.0704266 | 2.69801e+06 | 0.762971 | 3.57163 | 0.486821 | 0.000968702 | 2560 | 5506.23ms | 108313 |
| simdjson (ondemand) | 2(Loss) | true | 4174.54 | 24744.1 | 0.263158 | 0.064147 | 2.71367e+06 | 0.880462 | 4.2427 | 0.701837 | 0.00100339 | 640 | 5710.6ms | 108313 |

----
### Instruments Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 5191.48 | 19897.1 | 0.175978 | 0.474233 | 3.13859e+06 | 0.709345 | 3.38849 | 0.435719 | 0.000784207 | 2560 | 5427.39ms | 108313 |
| simdjson (ondemand) | 2(Loss) | true | 4455.04 | 23186.2 | 0.146923 | 0.161027 | 2.97081e+06 | 0.824777 | 4.05957 | 0.650735 | 0.000829713 | 2560 | 5622.39ms | 108313 |

----
### Instruments Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 6925.86 | 25291.9 | 0.245836 | 0.0480531 | 2.47419e+06 | 0.529682 | 2.38041 | 0.311531 | 0.000387577 | 640 | 5732.67ms | 183677 |
| simdjson (ondemand) | 2(Loss) | true | 6005.76 | 29166.7 | 0.251731 | 0.456077 | 3.45007e+06 | 0.610039 | 2.80911 | 0.436789 | 0.000766725 | 640 | 5901.59ms | 183677 |

----
### Instruments Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 7424.46 | 23593.4 | 0.172196 | 0.107659 | 4.2254e+06 | 0.497898 | 2.27241 | 0.281396 | 0.000265926 | 2560 | 5612.84ms | 183677 |
| simdjson (ondemand) | 2(Loss) | true | 6303.56 | 27788.8 | 0.184833 | 0.33029 | 6.75361e+06 | 0.581132 | 2.70112 | 0.406654 | 0.000740016 | 2560 | 5837.85ms | 183677 |

----
### Instruments Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3137.38 | 32924.1 | 0.124924 | 0.201511 | 4.3307e+06 | 1.16772 | 6.24336 | 1.05086 | 0.000946166 | 2560 | 6107.77ms | 108313 |
| simdjson (ondemand) | 2(Loss) | true | 2178.84 | 47408.4 | 0.0908071 | 0.190379 | 4.74448e+06 | 1.6849 | 8.30103 | 1.51691 | 0.00398721 | 2560 | 6846.09ms | 108313 |

----
### Instruments Sparse Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3322.24 | 31092.1 | 0.246733 | 0.113821 | 3.76648e+06 | 1.10553 | 6.05805 | 0.99964 | 0.000699261 | 640 | 6025.53ms | 108313 |
| simdjson (ondemand) | 2(Loss) | true | 2269.86 | 45507.3 | 0.0928806 | 0.161934 | 4.57354e+06 | 1.62184 | 8.11573 | 1.46569 | 0.00379239 | 2560 | 6747.71ms | 108313 |

----
### Instruments Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 4486.61 | 39042.4 | 0.204563 | 0.501531 | 4.08232e+06 | 0.81388 | 4.00788 | 0.647011 | 0.000816345 | 640 | 6411.52ms | 183677 |
| simdjson (ondemand) | 2(Loss) | true | 3436.7 | 50969.9 | 0.0854379 | 0.173949 | 4.85477e+06 | 1.07437 | 5.19074 | 0.915341 | 0.00229801 | 2560 | 7009.27ms | 183677 |

----
### Instruments Sparse Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 4674.95 | 37469.5 | 0.118349 | 0.0470786 | 5.03415e+06 | 0.7856 | 3.8986 | 0.616806 | 0.00079239 | 2560 | 6338.35ms | 183677 |
| simdjson (ondemand) | 2(Loss) | true | 3537.88 | 49512.2 | 0.106605 | 0.107769 | 7.13215e+06 | 1.03466 | 5.08147 | 0.885136 | 0.00219328 | 2560 | 6979.55ms | 183677 |

----
### Marine IK Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (ondemand) | 1(Win) | true | 776.13 | 2.25378e+06 | 0.0841682 | 0.102815 | 5.75758e+08 | 4.66674 | 21.7779 | 3.71311 | 0.00891404 | 160 | 7308.01ms | 1834197 |
| Jsonifier (generic) | 2(Loss) | true | 732.151 | 2.38916e+06 | 0.0823516 | 0.0250538 | 6.19377e+08 | 4.94687 | 21.2921 | 4.3827 | 0.0244023 | 160 | 7752.35ms | 1834197 |

----
### Marine IK Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (ondemand) | 1(Win) | true | 829.228 | 2.10946e+06 | 0.164929 | 0.0771597 | 9.68346e+08 | 4.35791 | 20.5707 | 3.42395 | 0.00831458 | 80 | 7362.38ms | 1834197 |
| Jsonifier (generic) | 2(Loss) | true | 778.677 | 2.24641e+06 | 0.0780041 | 0.305516 | 4.91283e+08 | 4.66026 | 20.0852 | 4.09398 | 0.0235876 | 160 | 7744.03ms | 1834197 |

----
### Marine IK Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (ondemand) | 1(Win) | true | 2710.1 | 2.58708e+06 | 0.0965129 | 0.186315 | 9.97494e+08 | 1.34078 | 6.04239 | 0.976047 | 0.00200619 | 160 | 8368.13ms | 7351818 |
| Jsonifier (generic) | 2(Loss) | true | 2681.53 | 2.61464e+06 | 0.132455 | 0.177569 | 9.59522e+08 | 1.35043 | 5.59694 | 1.0848 | 0.00592884 | 80 | 8444.97ms | 7351818 |

----
### Marine IK Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (ondemand) STATISTICAL TIE | 1(Tie) | true | 2863.56 | 2.44843e+06 | 0.107913 | 0.31137 | 5.5849e+08 | 1.26307 | 5.74136 | 0.903966 | 0.00193013 | 80 | 8386.21ms | 7351818 |
| Jsonifier (generic) STATISTICAL TIE | 1(Tie) | true | 2856.15 | 2.45479e+06 | 0.178913 | 0.149836 | 7.71568e+08 | 1.26939 | 5.29587 | 1.01286 | 0.00570821 | 40 | 8427.17ms | 7351818 |

----
### Marine IK Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 284.164 | 6.1557e+06 | 0.272221 | 0.103327 | 2.24641e+10 | 12.7728 | 55.0815 | 10.6941 | 0.0431426 | 80 | 9380.55ms | 1834197 |
| simdjson (ondemand) | 2(Loss) | true | 190.235 | 9.19508e+06 | 0.200598 | 0.223031 | 1.02067e+10 | 19.0443 | 96.8456 | 19.9744 | 0.0154488 | 30 | 6520.41ms | 1834197 |

----
### Marine IK Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 300.889 | 5.81353e+06 | 0.260537 | 0.26485 | 1.83531e+10 | 12.06 | 52.1116 | 9.99927 | 0.0416029 | 80 | 9370.34ms | 1834197 |
| simdjson (ondemand) | 2(Loss) | true | 196.295 | 8.91121e+06 | 0.18227 | 0.257489 | 1.05527e+10 | 18.5237 | 93.8804 | 19.2804 | 0.0139214 | 40 | 6546.44ms | 1834197 |

----
### Marine IK Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1054.04 | 6.6518e+06 | 0.0579358 | 0.0246164 | 1.18813e+09 | 3.44525 | 14.3611 | 2.72419 | 0.010551 | 80 | 10142.4ms | 7351818 |
| simdjson (ondemand) | 2(Loss) | true | 632.952 | 1.10771e+07 | 0.0996779 | 0.522154 | 3.65736e+09 | 5.73189 | 24.7711 | 5.03321 | 0.00372378 | 30 | 7845.14ms | 7351818 |

----
### Marine IK Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1112.24 | 6.30372e+06 | 0.0508306 | 0.0800053 | 8.21361e+08 | 3.27042 | 13.6214 | 2.5512 | 0.0102171 | 80 | 10161.9ms | 7351818 |
| simdjson (ondemand) | 2(Loss) | true | 656.087 | 1.06864e+07 | 0.107714 | 0.127667 | 3.97498e+09 | 5.54433 | 24.0308 | 4.85985 | 0.00334183 | 30 | 7835.92ms | 7351818 |

----
### Marine IK Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (ondemand) | 1(Win) | true | 4423.62 | 395429 | 0.370661 | 0.119761 | 6.87447e+08 | 0.825203 | 4.06449 | 0.783687 | 0.000184527 | 320 | 6291.68ms | 1834197 |
| Jsonifier (generic) | 2(Loss) | true | 3666.96 | 477024 | 0.182303 | 0.0245449 | 2.42e+08 | 0.992766 | 3.7981 | 0.746508 | 9.04926e-05 | 320 | 7322.48ms | 1834197 |

----
### Marine IK Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (ondemand) | 1(Win) | true | 4434.04 | 394500 | 0.273964 | 0.176361 | 7.47582e+08 | 0.822797 | 4.06428 | 0.783638 | 0.000188759 | 640 | 6358.08ms | 1834197 |
| Jsonifier (generic) | 2(Loss) | true | 3662.26 | 477635 | 0.12761 | 0.334252 | 2.37763e+08 | 0.996183 | 3.79788 | 0.746458 | 8.90785e-05 | 640 | 7335.57ms | 1834197 |

----
### Marine IK Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 9231.46 | 759494 | 0.0780423 | 0.0274289 | 1.12424e+08 | 0.395813 | 1.42414 | 0.208166 | 2.82838e-06 | 320 | 5409.39ms | 7351818 |
| simdjson (ondemand) | 2(Loss) | true | 8435.95 | 831114 | 0.114445 | 0.0494618 | 1.44755e+08 | 0.431662 | 1.62343 | 0.245293 | 2.84538e-06 | 160 | 5888.4ms | 7351818 |

----
### Marine IK Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 9219.21 | 760504 | 0.114581 | 0.0187806 | 2.42982e+08 | 0.395623 | 1.42408 | 0.208154 | 2.54359e-06 | 320 | 5420.6ms | 7351818 |
| simdjson (ondemand) | 2(Loss) | true | 8435.82 | 831127 | 0.0974431 | 0.0851557 | 1.04944e+08 | 0.432455 | 1.62338 | 0.245281 | 2.58269e-06 | 160 | 5876.69ms | 7351818 |

----
### Marine IK Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2306.05 | 758538 | 0.219312 | 0.207821 | 8.85585e+08 | 1.58496 | 7.30403 | 1.44766 | 9.29068e-05 | 320 | 5409.24ms | 1834197 |
| simdjson (ondemand) | 2(Loss) | true | 1787.87 | 978384 | 0.419973 | 0.687742 | 5.40271e+09 | 2.03877 | 10.375 | 2.18596 | 0.000201198 | 320 | 6798.07ms | 1834197 |

----
### Marine IK Sparse Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2306.51 | 758387 | 0.335011 | 0.230243 | 1.03281e+09 | 1.5838 | 7.30381 | 1.44761 | 9.25337e-05 | 160 | 5395.86ms | 1834197 |
| simdjson (ondemand) | 2(Loss) | true | 1798.43 | 972640 | 0.417377 | 0.904339 | 5.27365e+09 | 2.03256 | 10.3748 | 2.18591 | 0.000201984 | 320 | 6755.09ms | 1834197 |

----
### Marine IK Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 6215.32 | 1.12806e+06 | 0.0634698 | 0.0945164 | 1.64039e+08 | 0.587281 | 2.29885 | 0.383099 | 3.68701e-06 | 320 | 7736.28ms | 7351818 |
| simdjson (ondemand) | 2(Loss) | true | 4493.9 | 1.56017e+06 | 0.0864717 | 0.0028718 | 2.91213e+08 | 0.812407 | 3.19783 | 0.595145 | 4.6009e-06 | 160 | 5164.34ms | 7351818 |

----
### Marine IK Sparse Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 6219.54 | 1.12729e+06 | 0.124479 | 0.0440064 | 1.57528e+08 | 0.587044 | 2.29879 | 0.383086 | 3.09107e-06 | 80 | 7729.11ms | 7351818 |
| simdjson (ondemand) | 2(Loss) | true | 4499.36 | 1.55828e+06 | 0.0766713 | 0.0368958 | 2.28388e+08 | 0.81026 | 3.19778 | 0.595132 | 4.16989e-06 | 160 | 5170.46ms | 7351818 |

----
### Mesh Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1159.01 | 535316 | 0.106535 | 0.00538788 | 1.04077e+08 | 3.15596 | 16.7016 | 2.86909 | 0.00122723 | 320 | 8063.4ms | 650573 |
| simdjson (ondemand) | 2(Loss) | true | 947.091 | 655095 | 0.191645 | 0.0337087 | 1.26094e+08 | 3.85587 | 19.901 | 3.12343 | 0.0017963 | 80 | 9545.35ms | 650573 |

----
### Mesh Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1280.56 | 484503 | 0.0824744 | 0.0229812 | 1.02191e+08 | 2.85788 | 15.5339 | 2.60614 | 0.000879119 | 640 | 7935.98ms | 650573 |
| simdjson (ondemand) | 2(Loss) | true | 1085.19 | 571729 | 0.105478 | 0.118064 | 1.16373e+08 | 3.37533 | 18.6848 | 2.85067 | 0.00128759 | 320 | 8986.24ms | 650573 |

----
### Mesh Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1808.27 | 562294 | 0.106083 | 0.0116345 | 1.1386e+08 | 2.02256 | 10.5009 | 1.76762 | 0.000714056 | 320 | 8412.4ms | 1066167 |
| simdjson (ondemand) | 2(Loss) | true | 1493.73 | 680697 | 0.104087 | 0.059733 | 1.60638e+08 | 2.44742 | 12.4495 | 1.92996 | 0.00108716 | 320 | 9891.4ms | 1066167 |

----
### Mesh Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1980.86 | 513300 | 0.0895515 | 0.0428993 | 1.35229e+08 | 1.84533 | 9.7878 | 1.60715 | 0.000524947 | 640 | 8323.19ms | 1066167 |
| simdjson (ondemand) | 2(Loss) | true | 1690.86 | 601337 | 0.14508 | 0.227187 | 4.87115e+08 | 2.16197 | 11.7077 | 1.76359 | 0.000773714 | 640 | 9414.26ms | 1066167 |

----
### Mesh Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1037 | 598297 | 0.0757817 | 0.0944611 | 1.31566e+08 | 3.52007 | 18.9304 | 3.33461 | 0.00128127 | 640 | 8878.56ms | 650573 |
| simdjson (ondemand) | 2(Loss) | true | 622.809 | 996188 | 0.146558 | 0.0678612 | 6.39473e+07 | 5.87972 | 32.6249 | 5.95059 | 0.00193168 | 30 | 6913.89ms | 650573 |

----
### Mesh Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1131.76 | 548204 | 0.135704 | 0.069518 | 1.77102e+08 | 3.2319 | 17.762 | 3.07178 | 0.000878043 | 320 | 8709.57ms | 650573 |
| simdjson (ondemand) | 2(Loss) | true | 683.239 | 908079 | 0.0714896 | 0.0532208 | 1.3486e+08 | 5.35112 | 31.4095 | 5.67822 | 0.00134212 | 320 | 6604.91ms | 650573 |

----
### Mesh Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1604.43 | 633732 | 0.144442 | 0.071731 | 1.34065e+08 | 2.27439 | 11.8627 | 2.05192 | 0.00077533 | 160 | 9316.44ms | 1066167 |
| simdjson (ondemand) | 2(Loss) | true | 939.759 | 1.08195e+06 | 0.0672118 | 0.134818 | 1.69223e+08 | 3.87444 | 20.2164 | 3.6557 | 0.00116946 | 320 | 7452.99ms | 1066167 |

----
### Mesh Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1739.67 | 584465 | 0.107693 | 0.204852 | 1.26778e+08 | 2.09282 | 11.1496 | 1.89188 | 0.000554882 | 320 | 9167.47ms | 1066167 |
| simdjson (ondemand) | 2(Loss) | true | 1049.44 | 968874 | 0.175178 | 0.0404697 | 1.15227e+08 | 3.48287 | 19.4739 | 3.48939 | 0.000829115 | 40 | 7003.17ms | 1066167 |

----
### Mesh Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2399.76 | 258541 | 0.246245 | 0.22845 | 2.59402e+08 | 1.5184 | 8.47247 | 1.3922 | 6.4239e-05 | 640 | 8985.58ms | 650573 |
| simdjson (ondemand) | 2(Loss) | true | 1923.69 | 322523 | 0.14975 | 0.0890432 | 1.49292e+08 | 1.90281 | 10.2139 | 1.49446 | 0.000117461 | 640 | 5336.65ms | 650573 |

----
### Mesh Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2438.55 | 254427 | 0.167819 | 0.0277219 | 5.83391e+07 | 1.50299 | 8.47055 | 1.39176 | 6.07301e-05 | 320 | 8944.36ms | 650573 |
| simdjson (ondemand) | 2(Loss) | true | 2087.79 | 297173 | 0.0888459 | 0.163836 | 8.92284e+07 | 1.75667 | 10.1912 | 1.4897 | 5.20383e-05 | 1280 | 9935.34ms | 650573 |

----
### Mesh Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3506.04 | 290007 | 0.0854908 | 0.23966 | 7.86802e+07 | 1.04044 | 5.44021 | 0.859263 | 3.81184e-05 | 1280 | 9873.61ms | 1066167 |
| simdjson (ondemand) | 2(Loss) | true | 2852.2 | 356488 | 0.217638 | 0.166464 | 9.63121e+07 | 1.28251 | 6.53917 | 0.936137 | 6.67813e-05 | 160 | 5786.73ms | 1066167 |

----
### Mesh Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3532.38 | 287845 | 0.166225 | 0.0102106 | 7.3259e+07 | 1.03432 | 5.43905 | 0.858996 | 3.29217e-05 | 320 | 9830.9ms | 1066167 |
| simdjson (ondemand) | 2(Loss) | true | 3102.5 | 327728 | 0.187135 | 0.0813472 | 6.01811e+07 | 1.18087 | 6.52533 | 0.933228 | 2.80502e-05 | 160 | 5413.13ms | 1066167 |

----
### Mesh Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2305.78 | 269078 | 0.161581 | 0.0760029 | 6.04907e+07 | 1.58802 | 8.90487 | 1.45879 | 6.67729e-05 | 320 | 9355.74ms | 650573 |
| simdjson (ondemand) | 2(Loss) | true | 1896.23 | 327193 | 0.110885 | 0.00369655 | 8.42431e+07 | 1.93037 | 10.5134 | 1.56101 | 0.000111966 | 640 | 5378.05ms | 650573 |

----
### Mesh Sparse Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2299.34 | 269831 | 0.133405 | 0.111615 | 1.6586e+08 | 1.59124 | 8.90292 | 1.45834 | 6.25422e-05 | 1280 | 9316.01ms | 650573 |
| simdjson (ondemand) | 2(Loss) | true | 2028.53 | 305854 | 0.212921 | 0.150744 | 6.78554e+07 | 1.80791 | 10.4907 | 1.55624 | 5.39813e-05 | 160 | 5059.98ms | 650573 |

----
### Mesh Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3375.49 | 301223 | 0.111166 | 0.127226 | 7.17624e+07 | 1.08478 | 5.7041 | 0.899902 | 4.11741e-05 | 640 | 5055.27ms | 1066167 |
| simdjson (ondemand) | 2(Loss) | true | 2808.04 | 362095 | 0.104529 | 0.0642457 | 9.16849e+07 | 1.30043 | 6.72195 | 0.976749 | 6.50651e-05 | 640 | 5861.5ms | 1066167 |

----
### Mesh Sparse Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3384.58 | 300414 | 0.109638 | 0.0384971 | 6.94294e+07 | 1.07979 | 5.70291 | 0.899629 | 3.60433e-05 | 640 | 5064.16ms | 1066167 |
| simdjson (ondemand) | 2(Loss) | true | 3024.3 | 336202 | 0.269798 | 0.112436 | 6.58218e+07 | 1.20903 | 6.70807 | 0.973828 | 2.95685e-05 | 80 | 5538.04ms | 1066167 |

----
### Semantic Scholar Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1114.45 | 7.34934e+06 | 0.0972769 | 0.0327702 | 2.04445e+09 | 3.26106 | 10.437 | 2.08446 | 0.0231532 | 40 | 5261.66ms | 8588350 |
| simdjson (ondemand) | 2(Loss) | true | 1025.96 | 7.98321e+06 | 0.0887054 | 0.0536384 | 1.50445e+09 | 3.55042 | 11.2661 | 2.23458 | 0.0249492 | 30 | 5682.46ms | 8588350 |

----
### Semantic Scholar Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1634.87 | 5.00988e+06 | 0.174945 | 0.00377269 | 2.3045e+09 | 2.22299 | 7.51725 | 1.39743 | 0.0145055 | 30 | 10528.2ms | 8588350 |
| simdjson (ondemand) | 2(Loss) | true | 1460.15 | 5.60934e+06 | 0.123763 | 0.0106109 | 1.44587e+09 | 2.4956 | 8.34624 | 1.54757 | 0.0160688 | 30 | 5351.44ms | 8588350 |

----
### Semantic Scholar Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1289.64 | 7.67431e+06 | 0.0776519 | 0.196155 | 1.06538e+09 | 2.82187 | 8.85876 | 1.73791 | 0.018127 | 30 | 5459.32ms | 10377903 |
| simdjson (ondemand) | 2(Loss) | true | 1226.74 | 8.06785e+06 | 0.0851404 | 0.041447 | 1.4155e+09 | 2.96143 | 9.46093 | 1.86003 | 0.0196307 | 30 | 5712.73ms | 10377903 |

----
### Semantic Scholar Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1864.02 | 5.30958e+06 | 0.115332 | 0.0807472 | 1.12498e+09 | 1.95213 | 6.44261 | 1.16934 | 0.01091 | 30 | 5131.33ms | 10377903 |
| simdjson (ondemand) | 2(Loss) | true | 1724.36 | 5.73959e+06 | 0.280146 | 0.302774 | 7.75626e+09 | 2.10193 | 7.04518 | 1.29166 | 0.0123396 | 30 | 5447.74ms | 10377903 |

----
### Semantic Scholar Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 545.99 | 1.50012e+07 | 0.081423 | 0.186382 | 5.96768e+09 | 6.68475 | 18.6009 | 3.5592 | 0.0547744 | 40 | 10604.6ms | 8588350 |
| simdjson (ondemand) | 2(Loss) | true | 419.713 | 1.95145e+07 | 0.0814081 | 0.427668 | 7.57131e+09 | 8.69171 | 29.233 | 5.54106 | 0.0638944 | 30 | 5913.22ms | 8588350 |

----
### Semantic Scholar Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 660.634 | 1.23979e+07 | 0.0794453 | 0.746191 | 2.91042e+09 | 5.5214 | 15.6775 | 2.87184 | 0.0463571 | 30 | 10147.7ms | 8588350 |
| simdjson (ondemand) | 2(Loss) | true | 476.073 | 1.72043e+07 | 0.131997 | 0.0433898 | 1.54711e+10 | 7.64562 | 26.3101 | 4.85386 | 0.0551737 | 30 | 5789.5ms | 8588350 |

----
### Semantic Scholar Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 651.18 | 1.51988e+07 | 0.0615416 | 0.0830671 | 2.62468e+09 | 5.59459 | 15.8584 | 3.04344 | 0.0445156 | 30 | 10751.2ms | 10377903 |
| simdjson (ondemand) | 2(Loss) | true | 515.274 | 1.92075e+07 | 0.125632 | 0.0121332 | 1.74689e+10 | 7.05632 | 23.944 | 4.52939 | 0.050714 | 30 | 5812.24ms | 10377903 |

----
### Semantic Scholar Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 772.433 | 1.28129e+07 | 0.0972485 | 0.610011 | 4.65785e+09 | 4.71388 | 13.4391 | 2.47461 | 0.037639 | 30 | 10412.4ms | 10377903 |
| simdjson (ondemand) | 2(Loss) | true | 588.083 | 1.68295e+07 | 0.163102 | 0.475695 | 2.26039e+10 | 6.18713 | 21.5251 | 3.9607 | 0.0437688 | 30 | 5679.09ms | 10377903 |

----
### Semantic Scholar Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 4891.04 | 1.67459e+06 | 0.0750664 | 0.140841 | 2.5283e+08 | 0.740556 | 2.24729 | 0.389606 | 0.00455123 | 160 | 5523.62ms | 8588350 |
| simdjson (ondemand) | 2(Loss) | true | 4320.97 | 1.89552e+06 | 0.103675 | 0.0318175 | 3.08956e+08 | 0.843857 | 2.48191 | 0.395462 | 0.0062769 | 80 | 6237.69ms | 8588350 |

----
### Semantic Scholar Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 5433.63 | 1.50737e+06 | 0.0977484 | 0.238406 | 3.4736e+08 | 0.666964 | 1.99158 | 0.333687 | 0.00434593 | 160 | 5367.73ms | 8588350 |
| simdjson (ondemand) | 2(Loss) | true | 4694.58 | 1.74467e+06 | 0.184089 | 0.157256 | 1.65044e+09 | 0.772992 | 2.22681 | 0.339706 | 0.006127 | 160 | 6128.09ms | 8588350 |

----
### Semantic Scholar Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 5461.15 | 1.81228e+06 | 0.104035 | 0.0317222 | 5.68762e+08 | 0.665614 | 2.06039 | 0.342697 | 0.00278321 | 160 | 5948.09ms | 10377903 |
| simdjson (ondemand) | 2(Loss) | true | 5050.81 | 1.95951e+06 | 0.0880433 | 0.0318845 | 4.76222e+08 | 0.719449 | 2.19243 | 0.338359 | 0.0043092 | 160 | 6397.42ms | 10377903 |

----
### Semantic Scholar Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 6050.01 | 1.63589e+06 | 0.0762374 | 0.108895 | 2.48865e+08 | 0.600812 | 1.84874 | 0.296416 | 0.00262919 | 160 | 5778.55ms | 10377903 |
| simdjson (ondemand) | 2(Loss) | true | 5545.16 | 1.78483e+06 | 0.0860463 | 0.265852 | 3.77377e+08 | 0.657176 | 1.98127 | 0.292205 | 0.00415106 | 160 | 6266.98ms | 10377903 |

----
### Semantic Scholar Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3824.83 | 2.1414e+06 | 0.102282 | 0.00823927 | 3.83782e+08 | 0.950496 | 3.12399 | 0.516101 | 0.00562065 | 80 | 6971.44ms | 8588350 |
| simdjson (ondemand) | 2(Loss) | true | 2944.94 | 2.78121e+06 | 0.0957088 | 0.09709 | 1.13368e+09 | 1.23251 | 4.11542 | 0.706941 | 0.00861577 | 160 | 8959.07ms | 8588350 |

----
### Semantic Scholar Sparse Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 4169.3 | 1.96447e+06 | 0.0625679 | 0.0831147 | 2.41722e+08 | 0.871791 | 2.86265 | 0.460233 | 0.00537322 | 160 | 6838.77ms | 8588350 |
| simdjson (ondemand) | 2(Loss) | true | 3123.05 | 2.6226e+06 | 0.246678 | 0.14441 | 3.34821e+09 | 1.162 | 3.85471 | 0.651239 | 0.00844921 | 80 | 8834.74ms | 8588350 |

----
### Semantic Scholar Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 4208.31 | 2.35181e+06 | 0.102715 | 0.226069 | 9.33669e+08 | 0.85868 | 2.82977 | 0.461401 | 0.00367411 | 160 | 7618.23ms | 10377903 |
| simdjson (ondemand) | 2(Loss) | true | 3478.07 | 2.84558e+06 | 0.192821 | 0.00797147 | 1.20423e+09 | 1.03887 | 3.56198 | 0.599118 | 0.00620589 | 40 | 9183.28ms | 10377903 |

----
### Semantic Scholar Sparse Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 4554.93 | 2.17284e+06 | 0.111884 | 0.00546777 | 4.72808e+08 | 0.795261 | 2.61326 | 0.415121 | 0.00352498 | 80 | 7473.08ms | 10377903 |
| simdjson (ondemand) | 2(Loss) | true | 3703.72 | 2.67222e+06 | 0.26425 | 0.11015 | 1.49588e+09 | 0.982646 | 3.34599 | 0.552977 | 0.00602659 | 30 | 9001.08ms | 10377903 |

----
### Twitter Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2578.14 | 172712 | 0.222793 | 0.27019 | 4.73804e+07 | 1.40994 | 5.36107 | 1.01231 | 0.00286213 | 320 | 6665.73ms | 466906 |
| simdjson (ondemand) | 2(Loss) | true | 2173.95 | 204824 | 0.0944726 | 0.00737503 | 4.79272e+07 | 1.68102 | 6.1936 | 1.13164 | 0.00376661 | 1280 | 7560.64ms | 466906 |

----
### Twitter Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3271.16 | 136122 | 0.175966 | 0.0612234 | 1.83597e+07 | 1.1143 | 4.50328 | 0.814695 | 0.00177103 | 320 | 6192.5ms | 466906 |
| simdjson (ondemand) | 2(Loss) | true | 2625.21 | 169615 | 0.125892 | 0.0417812 | 2.91813e+07 | 1.38819 | 5.33585 | 0.934341 | 0.00304903 | 640 | 7084.36ms | 466906 |

----
### Twitter Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3064.94 | 196499 | 0.230563 | 0.271071 | 3.28413e+07 | 1.19442 | 4.34532 | 0.804831 | 0.00346482 | 160 | 7321.06ms | 631514 |
| simdjson (ondemand) | 2(Loss) | true | 2749.68 | 219029 | 0.278509 | 0.0472859 | 5.9539e+07 | 1.32341 | 4.79218 | 0.854518 | 0.00345558 | 160 | 7932.17ms | 631514 |

----
### Twitter Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3920.48 | 153618 | 0.135904 | 0.093227 | 5.57908e+07 | 0.931348 | 3.71064 | 0.65855 | 0.00145176 | 1280 | 6617.17ms | 631514 |
| simdjson (ondemand) | 2(Loss) | true | 3322.99 | 181240 | 0.134328 | 0.153148 | 7.58664e+07 | 1.09754 | 4.16161 | 0.709719 | 0.00251429 | 1280 | 7426.89ms | 631514 |

----
### Twitter Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 714.486 | 623212 | 0.0743248 | 0.0204055 | 1.37316e+08 | 5.10268 | 20.0554 | 3.6767 | 0.0139099 | 640 | 9126.56ms | 466906 |
| simdjson (ondemand) | 2(Loss) | true | 327.019 | 1.36162e+06 | 0.109795 | 0.174636 | 3.57598e+08 | 11.1554 | 48.6198 | 9.31462 | 0.0465686 | 160 | 9217.22ms | 466906 |

----
### Twitter Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 760.993 | 585125 | 0.105642 | 0.35155 | 1.22271e+08 | 4.78213 | 19.1781 | 3.4739 | 0.0125489 | 320 | 8851.97ms | 466906 |
| simdjson (ondemand) | 2(Loss) | true | 339.967 | 1.30976e+06 | 0.115793 | 0.106403 | 3.6802e+08 | 10.7588 | 47.742 | 9.11169 | 0.0440558 | 160 | 9023.98ms | 466906 |

----
### Twitter Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 913.943 | 658968 | 0.119687 | 0.183435 | 1.99056e+08 | 3.97552 | 15.453 | 2.82938 | 0.00987278 | 320 | 9560.68ms | 631514 |
| simdjson (ondemand) | 2(Loss) | true | 447.418 | 1.34608e+06 | 0.118077 | 0.0205027 | 4.04196e+08 | 8.13717 | 35.8346 | 6.84729 | 0.0314367 | 160 | 9099.02ms | 631514 |

----
### Twitter Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 979.498 | 614865 | 0.0742219 | 0.00606497 | 1.33292e+08 | 3.71389 | 14.8019 | 2.67888 | 0.0086539 | 640 | 9271.45ms | 631514 |
| simdjson (ondemand) | 2(Loss) | true | 464.326 | 1.29706e+06 | 0.253901 | 0.0860489 | 4.3382e+08 | 7.87848 | 35.1858 | 6.69729 | 0.0300319 | 40 | 8897.02ms | 631514 |

----
### Twitter Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 8311.46 | 53573.8 | 0.309653 | 0.0436738 | 4.40326e+06 | 0.440455 | 1.89188 | 0.248397 | 0.00057205 | 160 | 7156.77ms | 466906 |
| simdjson (ondemand) | 2(Loss) | true | 6668.82 | 66769.9 | 0.16231 | 0.0558253 | 7.51681e+06 | 0.549567 | 2.24004 | 0.352418 | 0.00118942 | 640 | 7857.45ms | 466906 |

----
### Twitter Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 8560.3 | 52016.5 | 0.0896986 | 0.1267 | 5.57305e+06 | 0.428376 | 1.84529 | 0.237663 | 0.000562891 | 2560 | 7113.84ms | 466906 |
| simdjson (ondemand) | 2(Loss) | true | 6878.06 | 64738.7 | 0.117563 | 0.120596 | 7.41449e+06 | 0.534197 | 2.19354 | 0.34172 | 0.00115771 | 1280 | 7790.68ms | 466906 |

----
### Twitter Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 9143.14 | 65870 | 0.0795667 | 0.178422 | 7.03198e+06 | 0.400863 | 1.62171 | 0.200401 | 0.00044661 | 2560 | 7793.61ms | 631514 |
| simdjson (ondemand) | 2(Loss) | true | 7821.21 | 77003.2 | 0.166472 | 0.0265614 | 2.10335e+07 | 0.468925 | 1.86866 | 0.27795 | 0.00110823 | 1280 | 8361.2ms | 631514 |

----
### Twitter Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 9336.17 | 64508.1 | 0.262899 | 0.0602274 | 1.84071e+07 | 0.393261 | 1.58731 | 0.192476 | 0.000438594 | 640 | 7787.14ms | 631514 |
| simdjson (ondemand) | 2(Loss) | true | 8020.11 | 75093.5 | 0.0819302 | 0.344059 | 9.6902e+06 | 0.45634 | 1.83429 | 0.27004 | 0.00106676 | 2560 | 8275.57ms | 631514 |

----
### Twitter Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 5039.7 | 88353.7 | 0.204035 | 0.17021 | 1.03994e+07 | 0.725528 | 3.39201 | 0.422413 | 0.00111144 | 320 | 8891.91ms | 466906 |
| simdjson (ondemand) | 2(Loss) | true | 3989.38 | 111615 | 0.367487 | 0.0919054 | 6.72965e+06 | 0.924468 | 4.4269 | 0.816997 | 0.00234121 | 40 | 5105.52ms | 466906 |

----
### Twitter Sparse Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 5154.98 | 86377.9 | 0.142252 | 0.267698 | 9.66274e+06 | 0.709084 | 3.3479 | 0.412466 | 0.00104657 | 640 | 8896.82ms | 466906 |
| simdjson (ondemand) | 2(Loss) | true | 4034.08 | 110379 | 0.120078 | 0.345951 | 1.12429e+07 | 0.910763 | 4.38285 | 0.807073 | 0.00225986 | 640 | 5053.19ms | 466906 |

----
### Twitter Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 6155.55 | 97839.9 | 0.0873339 | 0.0553197 | 9.34561e+06 | 0.600179 | 2.67762 | 0.329336 | 0.000884104 | 1280 | 9410.49ms | 631514 |
| simdjson (ondemand) | 2(Loss) | true | 4890.81 | 123141 | 0.0896503 | 0.195305 | 1.55998e+07 | 0.748674 | 3.48972 | 0.622013 | 0.00189076 | 1280 | 5354.06ms | 631514 |

----
### Twitter Sparse Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 6210.12 | 96980.1 | 0.132788 | 0.100681 | 1.06135e+07 | 0.591674 | 2.64505 | 0.321993 | 0.000872672 | 640 | 9373.56ms | 631514 |
| simdjson (ondemand) | 2(Loss) | true | 4965.53 | 121288 | 0.175508 | 0.093091 | 1.45004e+07 | 0.736678 | 3.45727 | 0.614709 | 0.00184419 | 320 | 5338.03ms | 631514 |

----
### Update Center Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 712.746 | 713114 | 0.320361 | 0.0739699 | 1.56574e+08 | 5.08967 | 14.327 | 2.95 | 0.046885 | 30 | 5122.13ms | 532959 |
| simdjson (ondemand) | 2(Loss) | true | 618.851 | 821311 | 0.201287 | 0.0907147 | 4.37289e+08 | 5.88215 | 16.3654 | 3.25776 | 0.0474807 | 160 | 5808.22ms | 532959 |

----
### Update Center Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 970.929 | 523487 | 0.115036 | 0.0294315 | 2.32092e+08 | 3.74441 | 11.3325 | 2.2498 | 0.0342581 | 640 | 10071.2ms | 532959 |
| simdjson (ondemand) | 2(Loss) | true | 817.592 | 621666 | 0.358083 | 0.0312128 | 1.48663e+08 | 4.45166 | 13.3842 | 2.56153 | 0.0354384 | 30 | 5731.95ms | 532959 |

----
### Update Center Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 895.784 | 750332 | 0.10538 | 0.13824 | 2.00064e+08 | 4.07451 | 11.2287 | 2.27937 | 0.0350617 | 320 | 5360.45ms | 704785 |
| simdjson (ondemand) | 2(Loss) | true | 799.623 | 840565 | 0.135187 | 0.00542224 | 2.06602e+08 | 4.56202 | 12.5189 | 2.47079 | 0.0359617 | 160 | 5941.22ms | 704785 |

----
### Update Center Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1176.86 | 571124 | 0.449164 | 0.357935 | 1.05291e+09 | 3.08245 | 8.96857 | 1.751 | 0.0260291 | 160 | 5309.53ms | 704785 |
| simdjson (ondemand) | 2(Loss) | true | 1055.2 | 636976 | 0.15577 | 0.102173 | 1.57519e+08 | 3.46204 | 10.2619 | 1.94362 | 0.0267631 | 160 | 5815.07ms | 704785 |

----
### Update Center Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 509.535 | 997516 | 0.0685156 | 0.217638 | 7.47375e+07 | 7.19669 | 23.9591 | 4.86077 | 0.0506959 | 160 | 6924.79ms | 532959 |
| simdjson (ondemand) | 2(Loss) | true | 279.927 | 1.81572e+06 | 0.199962 | 0.385529 | 5.27297e+08 | 13.1258 | 40.0185 | 7.6503 | 0.106034 | 40 | 5961.21ms | 532959 |

----
### Update Center Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 620.738 | 818815 | 0.24855 | 0.0490298 | 1.24257e+08 | 5.88028 | 20.9731 | 4.16288 | 0.0383157 | 30 | 6877.2ms | 532959 |
| simdjson (ondemand) | 2(Loss) | true | 315.91 | 1.6089e+06 | 0.153045 | 0.107184 | 4.8505e+08 | 11.487 | 37.0314 | 6.95226 | 0.0920179 | 80 | 5924.76ms | 532959 |

----
### Update Center Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 615.956 | 1.09121e+06 | 0.140206 | 0.103476 | 3.74511e+08 | 5.89149 | 19.3019 | 3.94578 | 0.0373762 | 160 | 7501.87ms | 704785 |
| simdjson (ondemand) | 2(Loss) | true | 370.273 | 1.81524e+06 | 0.272561 | 0.0876408 | 7.34376e+08 | 9.84333 | 30.4241 | 5.79513 | 0.075999 | 30 | 5968.57ms | 704785 |

----
### Update Center Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 751.377 | 894538 | 0.225872 | 0.110988 | 1.22474e+08 | 4.85111 | 17.0444 | 3.41823 | 0.027972 | 30 | 7360.27ms | 704785 |
| simdjson (ondemand) | 2(Loss) | true | 420.854 | 1.59707e+06 | 0.11137 | 0.330211 | 5.06181e+08 | 8.67839 | 28.1654 | 5.2674 | 0.0660419 | 160 | 5927.85ms | 704785 |

----
### Update Center Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3411.11 | 149004 | 0.148319 | 0.0687945 | 3.12587e+07 | 1.07126 | 3.19893 | 0.584484 | 0.00837415 | 640 | 6020.39ms | 532959 |
| simdjson (ondemand) | 2(Loss) | true | 2831.09 | 179531 | 0.0753434 | 0.0936415 | 2.34197e+07 | 1.29745 | 3.8205 | 0.665154 | 0.0101359 | 1280 | 6817.77ms | 532959 |

----
### Update Center Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 4407.69 | 115314 | 0.354905 | 0.194118 | 1.33993e+07 | 0.832179 | 2.75253 | 0.482246 | 0.00562173 | 80 | 5649.96ms | 532959 |
| simdjson (ondemand) | 2(Loss) | true | 3476.64 | 146196 | 0.0902705 | 0.143883 | 2.22931e+07 | 1.05702 | 3.37169 | 0.562181 | 0.00748288 | 1280 | 6453.33ms | 532959 |

----
### Update Center Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 4190.9 | 160380 | 0.0807539 | 0.136162 | 2.14701e+07 | 0.874998 | 2.70427 | 0.49309 | 0.00548325 | 1280 | 6312.77ms | 704785 |
| simdjson (ondemand) | 2(Loss) | true | 3516.71 | 191126 | 0.229731 | 0.0366345 | 3.08459e+07 | 1.04475 | 3.09163 | 0.51998 | 0.00774064 | 160 | 7119.11ms | 704785 |

----
### Update Center Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 5143.85 | 130668 | 0.150718 | 0.0784272 | 2.48226e+07 | 0.71482 | 2.36752 | 0.41598 | 0.0040911 | 640 | 6036.55ms | 704785 |
| simdjson (ondemand) | 2(Loss) | true | 4200.37 | 160018 | 0.176896 | 0.0125673 | 2.56403e+07 | 0.873939 | 2.75234 | 0.442159 | 0.00604818 | 320 | 6838.12ms | 704785 |

----
### Update Center Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2603.22 | 195246 | 0.165858 | 0.0564449 | 3.35574e+07 | 1.40839 | 4.50266 | 0.84522 | 0.0110918 | 320 | 7203.69ms | 532959 |
| simdjson (ondemand) | 2(Loss) | true | 2115.05 | 240311 | 0.187257 | 0.0220915 | 6.47995e+07 | 1.72417 | 5.0359 | 0.903025 | 0.0134441 | 320 | 8286.17ms | 532959 |

----
### Update Center Sparse Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3155.51 | 161074 | 0.166262 | 0.0274931 | 2.29502e+07 | 1.16062 | 4.05632 | 0.743042 | 0.00816963 | 320 | 6811.02ms | 532959 |
| simdjson (ondemand) | 2(Loss) | true | 2478.91 | 205037 | 0.11865 | 1.02886 | 7.57546e+07 | 1.47841 | 4.58734 | 0.800139 | 0.0110531 | 1280 | 7953.31ms | 532959 |

----
### Update Center Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3131.96 | 214605 | 0.0938489 | 0.515014 | 5.19219e+07 | 1.17168 | 3.68815 | 0.675859 | 0.0078808 | 1280 | 7734.19ms | 704785 |
| simdjson (ondemand) | 2(Loss) | true | 2704.12 | 248559 | 0.156922 | 0.236914 | 9.73664e+07 | 1.35163 | 4.04358 | 0.705285 | 0.0102064 | 640 | 8598.32ms | 704785 |

----
### Update Center Sparse Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3629.13 | 185206 | 0.18845 | 0.00462177 | 3.89806e+07 | 1.01135 | 3.35101 | 0.598652 | 0.00655927 | 320 | 7471.38ms | 704785 |
| simdjson (ondemand) | 2(Loss) | true | 3145.71 | 213667 | 0.227351 | 0.117306 | 1.51025e+08 | 1.16199 | 3.70527 | 0.627666 | 0.00785464 | 640 | 8183.25ms | 704785 |

----
### Apache Builds Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1308.26 | 1918.63 | 0.422719 | 0.0970871 | 42098.7 | 3.00983 | 8.68427 | 1.66831 | 0.00563854 | 640 | 8804.62ms | 2632 |
| simdjson (ondemand) | 2(Loss) | true | 1121.03 | 2239.07 | 0.265931 | 0.093338 | 173373 | 3.48436 | 10.424 | 2.05395 | 0.00694683 | 4890 | 8838.22ms | 2632 |

----
### Apache Builds Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1663.55 | 1508.87 | 0.360088 | 0.2782 | 9446.46 | 2.40497 | 6.81345 | 1.22036 | 0.00455808 | 320 | 8800.25ms | 2632 |
| simdjson (ondemand) | 2(Loss) | true | 1289.88 | 1945.97 | 0.352953 | 0.110929 | 7547.89 | 3.04615 | 8.68845 | 1.64286 | 0.00721884 | 160 | 8868.43ms | 2632 |

----
### Apache Builds Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1638.64 | 1961.31 | 0.283451 | 0.207556 | 151133 | 2.38185 | 7.30742 | 1.4 | 0.00458909 | 4890 | 8863.53ms | 3370 |
| simdjson (ondemand) | 2(Loss) | true | 1360.63 | 2362.06 | 0.362674 | 0.177348 | 187869 | 2.84084 | 8.44303 | 1.64451 | 0.00618718 | 2560 | 8883.19ms | 3370 |

----
### Apache Builds Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2135.57 | 1504.93 | 0.348062 | 0.0385044 | 35120.1 | 1.86913 | 5.84629 | 1.05015 | 0.00346625 | 1280 | 8798.31ms | 3370 |
| simdjson (ondemand) | 2(Loss) | true | 1645.39 | 1953.27 | 0.317678 | 0.502598 | 1155.1 | 2.40796 | 6.96944 | 1.29822 | 0.00555885 | 30 | 8865.5ms | 3370 |

----
### Apache Builds Small Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 886.665 | 2830.91 | 0.300896 | 0.195105 | 5804.64 | 4.35247 | 15.1729 | 3.0057 | 0.00816394 | 80 | 8889.81ms | 2632 |
| simdjson (ondemand) | 2(Loss) | true | 519.315 | 4833.43 | 0.225154 | 0.106235 | 303187 | 7.28709 | 28.6258 | 5.79066 | 0.0166448 | 2560 | 9097.16ms | 2632 |

----
### Apache Builds Small Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1073.33 | 2338.59 | 0.297057 | 0.0285213 | 123546 | 3.609 | 13.1493 | 2.52432 | 0.00688907 | 2560 | 8853.29ms | 2632 |
| simdjson (ondemand) | 2(Loss) | true | 560.465 | 4478.55 | 0.220464 | 0.402643 | 476715 | 6.72236 | 26.8887 | 5.37842 | 0.0162995 | 4890 | 9052.52ms | 2632 |

----
### Apache Builds Small Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1107.05 | 2903.1 | 0.364549 | 0.514152 | 8960.34 | 3.45671 | 12.1955 | 2.40801 | 0.00679154 | 80 | 8892.02ms | 3370 |
| simdjson (ondemand) | 2(Loss) | true | 662.52 | 4851 | 0.222886 | 0.0946335 | 299273 | 5.71054 | 22.3065 | 4.49852 | 0.0130913 | 2560 | 9079.91ms | 3370 |

----
### Apache Builds Small Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1277.78 | 2515.21 | 0.409806 | 0.298281 | 271985 | 3.01529 | 10.7332 | 2.05727 | 0.00570324 | 2560 | 8887.74ms | 3370 |
| simdjson (ondemand) | 2(Loss) | true | 708.747 | 4534.6 | 0.355247 | 0.0744068 | 332161 | 5.33441 | 20.9499 | 4.17656 | 0.0133262 | 1280 | 9070.76ms | 3370 |

----
### Apache Builds Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1977.24 | 1269.48 | 0.427212 | 0.0300409 | 18824.4 | 2.06255 | 5.67021 | 1.03002 | 0.00491131 | 640 | 8704.87ms | 2632 |
| simdjson (ondemand) | 2(Loss) | true | 1678.95 | 1495.03 | 0.406638 | 0.191935 | 1478.33 | 2.39931 | 6.8655 | 1.32105 | 0.00568009 | 40 | 8747.88ms | 2632 |

----
### Apache Builds Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2541.37 | 987.684 | 0.472757 | 0.0147621 | 106616 | 1.63301 | 4.5984 | 0.764818 | 0.00343056 | 4890 | 8710.89ms | 2632 |
| simdjson (ondemand) | 2(Loss) | true | 1976.65 | 1269.86 | 0.340371 | 0.927263 | 23912.7 | 2.05188 | 5.79445 | 1.05585 | 0.00495435 | 1280 | 8794.98ms | 2632 |

----
### Apache Builds Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2585.71 | 1242.94 | 0.353217 | 0.0188529 | 6167.86 | 1.57173 | 4.56558 | 0.832047 | 0.00374629 | 320 | 8798.72ms | 3370 |
| simdjson (ondemand) | 2(Loss) | true | 2084.99 | 1541.44 | 0.205732 | 0.187677 | 1609.07 | 1.92358 | 5.37478 | 1.0184 | 0.00468843 | 160 | 8751.17ms | 3370 |

----
### Apache Builds Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3318.29 | 968.535 | 0.471982 | 0.0305006 | 102186 | 1.25061 | 3.72849 | 0.624928 | 0.00289054 | 4890 | 8724.57ms | 3370 |
| simdjson (ondemand) | 2(Loss) | true | 2486.41 | 1292.58 | 0.305028 | 0.336601 | 76016 | 1.62786 | 4.53828 | 0.811276 | 0.00424611 | 4890 | 8727.95ms | 3370 |

----
### Apache Builds Small Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1566.14 | 1602.71 | 0.428696 | 0.219021 | 60425.1 | 2.54705 | 8.41794 | 1.58511 | 0.00595228 | 1280 | 8719.29ms | 2632 |
| simdjson (ondemand) | 2(Loss) | true | 1399.78 | 1793.19 | 0.298439 | 0.143493 | 140046 | 2.81384 | 8.67781 | 1.68693 | 0.0085794 | 4890 | 8804.61ms | 2632 |

----
### Apache Builds Small Sparse Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1931.5 | 1299.54 | 0.372231 | 0.114302 | 59902.6 | 2.09907 | 7.34916 | 1.32257 | 0.00380711 | 2560 | 8752.63ms | 2632 |
| simdjson (ondemand) | 2(Loss) | true | 1698.62 | 1477.71 | 0.226743 | 0.644008 | 54897.9 | 2.35959 | 7.6098 | 1.42439 | 0.00573188 | 4890 | 8767.21ms | 2632 |

----
### Apache Builds Small Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1939.49 | 1657.07 | 0.229623 | 0.619884 | 70798 | 2.04884 | 6.78962 | 1.25846 | 0.00438653 | 4890 | 8765.28ms | 3370 |
| simdjson (ondemand) | 2(Loss) | true | 1766.81 | 1819.03 | 0.300576 | 0.0332185 | 146184 | 2.2309 | 6.79022 | 1.30416 | 0.00657953 | 4890 | 8796.83ms | 3370 |

----
### Apache Builds Small Sparse Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2350.2 | 1367.49 | 0.343706 | 0.0810137 | 108028 | 1.71114 | 5.95491 | 1.05341 | 0.00300814 | 4890 | 8720.34ms | 3370 |
| simdjson (ondemand) | 2(Loss) | true | 2110.29 | 1522.96 | 0.563868 | 0.048607 | 94393.4 | 1.89286 | 5.95608 | 1.09911 | 0.00479391 | 1280 | 8768.17ms | 3370 |

----
### Canada Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 618.454 | 7637.68 | 0.222071 | 0.10387 | 23014.2 | 6.07141 | 26.869 | 4.71048 | 0.00880527 | 80 | 9448.11ms | 4953 |
| simdjson (ondemand) | 2(Loss) | true | 554.717 | 8515.24 | 0.15709 | 0.0122443 | 874988 | 6.72532 | 28.0866 | 5.15405 | 0.0111024 | 4890 | 9418.98ms | 4953 |

----
### Canada Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 709.154 | 6660.82 | 0.159028 | 0.00766112 | 548672 | 5.27708 | 22.8841 | 3.78215 | 0.00815758 | 4890 | 9428.7ms | 4953 |
| simdjson (ondemand) | 2(Loss) | true | 637.411 | 7410.52 | 0.185975 | 0.0465138 | 486235 | 5.87946 | 24.0705 | 4.22068 | 0.0104499 | 2560 | 9478.18ms | 4953 |

----
### Canada Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1401.27 | 8100.26 | 0.208344 | 0.367551 | 729126 | 2.66799 | 11.6655 | 2.00059 | 0.00369397 | 2560 | 9388.87ms | 11902 |
| simdjson (ondemand) | 2(Loss) | true | 1282.18 | 8852.63 | 0.50489 | 0.062544 | 59932.2 | 2.9107 | 12.1301 | 2.17669 | 0.00465468 | 30 | 9489.11ms | 11902 |

----
### Canada Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1629.67 | 6965 | 0.24764 | 0.0646505 | 11899.9 | 2.32363 | 10.0054 | 1.61368 | 0.00328096 | 40 | 9451.94ms | 11902 |
| simdjson (ondemand) | 2(Loss) | true | 1443.36 | 7864.05 | 0.18104 | 0.879723 | 991172 | 2.5823 | 10.4612 | 1.78886 | 0.00428475 | 4890 | 9538.15ms | 11902 |

----
### Canada Small Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 566.509 | 8338 | 0.277326 | 0.0724994 | 684408 | 6.5978 | 29.3283 | 4.86211 | 0.00829106 | 1280 | 9464.78ms | 4953 |
| simdjson (ondemand) | 2(Loss) | true | 498.121 | 9482.73 | 0.146205 | 0.327022 | 939940 | 7.46337 | 31.9271 | 6.00949 | 0.0111436 | 4890 | 9566.14ms | 4953 |

----
### Canada Small Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 652.772 | 7236.14 | 0.153538 | 0.307219 | 603605 | 5.74375 | 25.3608 | 3.93762 | 0.00781262 | 4890 | 9495.29ms | 4953 |
| simdjson (ondemand) | 2(Loss) | true | 556.57 | 8486.9 | 0.20346 | 0.00968419 | 1.45802e+06 | 6.70152 | 28.0878 | 5.11246 | 0.0109905 | 4890 | 9608.02ms | 4953 |

----
### Canada Small Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1276.24 | 8893.8 | 0.152257 | 0.060693 | 896680 | 2.92238 | 12.6803 | 2.06134 | 0.00336867 | 4890 | 9502.16ms | 11902 |
| simdjson (ondemand) | 2(Loss) | true | 1140.25 | 9954.52 | 0.134386 | 0.0692487 | 875095 | 3.26858 | 13.7811 | 2.54327 | 0.00476777 | 4890 | 9621.1ms | 11902 |

----
### Canada Small Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1464.75 | 7749.18 | 0.155813 | 0.0616374 | 712898 | 2.55351 | 11.0292 | 1.67661 | 0.00315757 | 4890 | 9497.45ms | 11902 |
| simdjson (ondemand) | 2(Loss) | true | 1339.8 | 8471.87 | 0.187201 | 0.024708 | 321946 | 2.80395 | 11.9481 | 2.12393 | 0.00443144 | 1280 | 9559.95ms | 11902 |

----
### Canada Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 5509.92 | 857.281 | 0.376912 | 0.268297 | 3341.01 | 0.771206 | 2.12659 | 0.169796 | 0.00242277 | 320 | 8659.37ms | 4953 |
| simdjson (ondemand) | 2(Loss) | true | 4541.85 | 1040 | 0.313362 | 0.0622894 | 51936.6 | 0.913697 | 2.67757 | 0.435091 | 0.00323941 | 4890 | 8703.42ms | 4953 |

----
### Canada Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 6330.14 | 746.2 | 0.267207 | 0.559701 | 119.269 | 0.684945 | 2.09005 | 0.161922 | 0.00141328 | 30 | 8699.51ms | 4953 |
| simdjson (ondemand) | 2(Loss) | true | 4905.77 | 962.856 | 0.420958 | 0.00498705 | 80335.7 | 0.850611 | 2.64345 | 0.427621 | 0.00242422 | 4890 | 8695.94ms | 4953 |

----
### Canada Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 8960.38 | 1266.76 | 0.450842 | 1.05059 | 159494 | 0.451083 | 1.28021 | 0.0902375 | 0.00100009 | 4890 | 8739.43ms | 11902 |
| simdjson (ondemand) | 2(Loss) | true | 7840.52 | 1447.69 | 0.34906 | 0.322699 | 65371.7 | 0.514214 | 1.59973 | 0.221895 | 0.00134999 | 2560 | 8743.12ms | 11902 |

----
### Canada Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 9918.83 | 1144.35 | 0.474808 | 0.101586 | 144366 | 0.410982 | 1.265 | 0.0869603 | 0.000575422 | 4890 | 8706.52ms | 11902 |
| simdjson (ondemand) | 2(Loss) | true | 8224.82 | 1380.05 | 0.408528 | 0.0623503 | 155432 | 0.48967 | 1.58553 | 0.218787 | 0.00108753 | 4890 | 8727.65ms | 11902 |

----
### Canada Small Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3998.48 | 1181.34 | 0.217569 | 0.390504 | 2113.94 | 1.0278 | 3.41874 | 0.259035 | 0.00262467 | 320 | 8702.28ms | 4953 |
| simdjson (ondemand) | 2(Loss) | true | 3262.99 | 1447.61 | 0.37737 | 0.130445 | 145931 | 1.22691 | 4.06259 | 0.740765 | 0.00353189 | 4890 | 8737.36ms | 4953 |

----
### Canada Small Sparse Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 4331.38 | 1090.54 | 0.382418 | 0.559547 | 85049.2 | 0.948754 | 3.3822 | 0.251162 | 0.0016182 | 4890 | 8719.02ms | 4953 |
| simdjson (ondemand) | 2(Loss) | true | 3512.32 | 1344.85 | 0.161951 | 0.291005 | 379.496 | 1.15293 | 4.02847 | 0.733293 | 0.00280386 | 80 | 8723.52ms | 4953 |

----
### Canada Small Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 6796.87 | 1669.98 | 0.31669 | 0.400569 | 136773 | 0.584156 | 1.82423 | 0.128046 | 0.00102621 | 4890 | 8787.63ms | 11902 |
| simdjson (ondemand) | 2(Loss) | true | 6127.35 | 1852.45 | 0.436121 | 0.0596904 | 167090 | 0.643129 | 2.1761 | 0.349101 | 0.00142978 | 2560 | 8772.19ms | 11902 |

----
### Canada Small Sparse Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 7312.99 | 1552.12 | 0.563125 | 0.297745 | 97784.4 | 0.545339 | 1.80902 | 0.124769 | 0.000640517 | 1280 | 8796.84ms | 11902 |
| simdjson (ondemand) | 2(Loss) | true | 6591.44 | 1722.03 | 0.184535 | 0.0537447 | 403.922 | 0.606402 | 2.16191 | 0.345992 | 0.00109435 | 40 | 8766.4ms | 11902 |

----
### CitmCatalog Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 821.799 | 3740.2 | 0.150297 | 0.162161 | 2528.01 | 4.67684 | 15.1775 | 2.91157 | 0.00626357 | 80 | 9004.88ms | 3223 |
| simdjson (ondemand) | 2(Loss) | true | 727.386 | 4225.67 | 0.205524 | 0.111299 | 368830 | 5.21518 | 16.4086 | 3.07633 | 0.00833725 | 4890 | 9026.29ms | 3223 |

----
### CitmCatalog Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 987.147 | 3113.71 | 0.14791 | 0.0956365 | 3393.68 | 3.91601 | 13.3019 | 2.44524 | 0.00481112 | 160 | 8950.1ms | 3223 |
| simdjson (ondemand) | 2(Loss) | true | 849.546 | 3618.04 | 0.311681 | 0.69989 | 162771 | 4.49436 | 14.6941 | 2.64164 | 0.00766246 | 1280 | 8995.02ms | 3223 |

----
### CitmCatalog Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1419.58 | 3922.65 | 0.320268 | 0.023374 | 6313.16 | 2.69874 | 8.95924 | 1.69276 | 0.00354085 | 40 | 9022.48ms | 5839 |
| simdjson (ondemand) | 2(Loss) | true | 1292.21 | 4309.29 | 0.408331 | 0.0687942 | 24770 | 2.93824 | 9.4076 | 1.72581 | 0.00470115 | 80 | 9051.22ms | 5839 |

----
### CitmCatalog Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1613.47 | 3451.25 | 0.304484 | 0.192783 | 70674.3 | 2.37417 | 8.05446 | 1.46104 | 0.00302947 | 640 | 8969.56ms | 5839 |
| simdjson (ondemand) | 2(Loss) | true | 1481.92 | 3757.63 | 0.215932 | 0.318405 | 321937 | 2.55536 | 8.46121 | 1.48587 | 0.00407131 | 4890 | 9027.47ms | 5839 |

----
### CitmCatalog Small Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 494.031 | 6221.66 | 0.194545 | 0.107666 | 375052 | 7.61528 | 29.3304 | 5.64598 | 0.010391 | 2560 | 9223.87ms | 3223 |
| simdjson (ondemand) | 2(Loss) | true | 310.094 | 9912.13 | 0.294668 | 0.0631885 | 1.09197e+06 | 11.9548 | 51.1527 | 10.3115 | 0.0232431 | 1280 | 9637.42ms | 3223 |

----
### CitmCatalog Small Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 536.039 | 5734.09 | 0.410766 | 0.0622353 | 710114 | 6.99554 | 27.7657 | 5.24232 | 0.00956698 | 1280 | 9210.73ms | 3223 |
| simdjson (ondemand) | 2(Loss) | true | 333.881 | 9205.95 | 0.230014 | 0.201907 | 17935.1 | 11.2222 | 49.5126 | 9.89296 | 0.0232547 | 40 | 9648.09ms | 3223 |

----
### CitmCatalog Small Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 829.175 | 6715.72 | 0.167678 | 0.445523 | 620078 | 4.49641 | 16.8137 | 3.21511 | 0.00659212 | 4890 | 9311.38ms | 5839 |
| simdjson (ondemand) | 2(Loss) | true | 550.784 | 10110.1 | 0.227994 | 0.0180209 | 2.59819e+06 | 6.7213 | 28.4787 | 5.70098 | 0.0128961 | 4890 | 9641.75ms | 5839 |

----
### CitmCatalog Small Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 904.996 | 6153.07 | 0.276166 | 0.0029456 | 46200.3 | 4.14835 | 15.95 | 2.99229 | 0.00607339 | 160 | 9249.11ms | 5839 |
| simdjson (ondemand) | 2(Loss) | true | 583.949 | 9535.95 | 0.310354 | 0.153693 | 1.12112e+06 | 6.33231 | 27.5734 | 5.46995 | 0.0127503 | 1280 | 9620.19ms | 5839 |

----
### CitmCatalog Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3337.36 | 920.995 | 0.611102 | 0.405241 | 81092.8 | 1.24456 | 3.2597 | 0.587031 | 0.00506843 | 2560 | 8730.33ms | 3223 |
| simdjson (ondemand) | 2(Loss) | true | 2831.5 | 1085.53 | 0.263376 | 0.596176 | 245.223 | 1.46551 | 3.69531 | 0.633261 | 0.00623643 | 30 | 8723.15ms | 3223 |

----
### CitmCatalog Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 4086 | 752.25 | 0.20505 | 0.218862 | 190.342 | 1.05234 | 3.06547 | 0.544834 | 0.00355647 | 80 | 8701.53ms | 3223 |
| simdjson (ondemand) | 2(Loss) | true | 3123.23 | 984.138 | 0.609355 | 0.338141 | 92064.6 | 1.32825 | 3.50574 | 0.592616 | 0.00496323 | 2560 | 8699.21ms | 3223 |

----
### CitmCatalog Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 5374.63 | 1036.07 | 0.553045 | 0.538803 | 160550 | 0.764635 | 2.10396 | 0.34458 | 0.00277003 | 4890 | 8740.34ms | 5839 |
| simdjson (ondemand) | 2(Loss) | true | 4572 | 1217.96 | 0.383628 | 0.660029 | 106757 | 0.892705 | 2.38397 | 0.376263 | 0.0035031 | 4890 | 8757.94ms | 5839 |

----
### CitmCatalog Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 6328.32 | 879.934 | 0.700536 | 0.168977 | 12159.4 | 0.668343 | 1.99675 | 0.321288 | 0.00169068 | 320 | 8729.32ms | 5839 |
| simdjson (ondemand) | 2(Loss) | true | 4984.57 | 1117.15 | 0.505248 | 0.307883 | 155790 | 0.817206 | 2.27933 | 0.353829 | 0.00295212 | 4890 | 8741.55ms | 5839 |

----
### CitmCatalog Small Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2091.17 | 1469.84 | 0.221821 | 0.413236 | 51982.2 | 1.91088 | 6.04655 | 1.01272 | 0.00646034 | 4890 | 8775.56ms | 3223 |
| simdjson (ondemand) | 2(Loss) | true | 2004.53 | 1533.38 | 0.164528 | 0.163305 | 509.174 | 2.00923 | 6.31306 | 1.18647 | 0.00788086 | 80 | 8740.35ms | 3223 |

----
### CitmCatalog Small Sparse Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2376.32 | 1293.47 | 0.229298 | 0.043023 | 1407.45 | 1.7153 | 5.85231 | 0.970524 | 0.00466181 | 160 | 8714.4ms | 3223 |
| simdjson (ondemand) | 2(Loss) | true | 2166.17 | 1418.95 | 0.162911 | 0.16589 | 427.491 | 1.86897 | 6.12349 | 1.14583 | 0.00674449 | 80 | 8746.05ms | 3223 |

----
### CitmCatalog Small Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3443.54 | 1617.09 | 0.282145 | 0.01198 | 6661.37 | 1.1618 | 3.68197 | 0.584689 | 0.00367732 | 320 | 8742.83ms | 5839 |
| simdjson (ondemand) | 2(Loss) | true | 3157.95 | 1763.33 | 0.337459 | 0.0157933 | 173148 | 1.24984 | 3.87242 | 0.690188 | 0.0046141 | 4890 | 8800.56ms | 5839 |

----
### CitmCatalog Small Sparse Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3754.57 | 1483.13 | 0.360447 | 0.35104 | 139749 | 1.06188 | 3.57476 | 0.561398 | 0.00275322 | 4890 | 8739.07ms | 5839 |
| simdjson (ondemand) | 2(Loss) | true | 3572.29 | 1558.81 | 0.467391 | 0.153328 | 33972.3 | 1.12248 | 3.72427 | 0.659189 | 0.00394733 | 640 | 8711.25ms | 5839 |

----
### Discord Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1084.74 | 4270.14 | 0.204845 | 0.149745 | 195874 | 3.50409 | 11.5508 | 2.29339 | 0.00325143 | 2560 | 9030.01ms | 4857 |
| simdjson (ondemand) | 2(Loss) | true | 944.616 | 4903.58 | 0.254218 | 0.0499545 | 397811 | 3.99934 | 13.1793 | 2.45749 | 0.00508464 | 2560 | 9093.36ms | 4857 |

----
### Discord Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1515.19 | 3057.04 | 0.228991 | 0.163247 | 239635 | 2.52093 | 8.55219 | 1.62796 | 0.00264198 | 4890 | 8941.6ms | 4857 |
| simdjson (ondemand) | 2(Loss) | true | 1166.18 | 3971.95 | 0.231862 | 0.0772218 | 217124 | 3.26288 | 10.8662 | 1.94853 | 0.00635785 | 2560 | 9029.51ms | 4857 |

----
### Discord Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1435.57 | 4451.59 | 0.333155 | 0.360923 | 35191.8 | 2.6601 | 9.18714 | 1.83226 | 0.0028298 | 160 | 9007.69ms | 6701 |
| simdjson (ondemand) | 2(Loss) | true | 1244.51 | 5135.02 | 0.164001 | 0.0612996 | 346804 | 3.03715 | 9.78123 | 1.80003 | 0.00384025 | 4890 | 9104.36ms | 6701 |

----
### Discord Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1952.54 | 3272.95 | 0.215721 | 0.0645993 | 243765 | 1.95881 | 7.03418 | 1.35413 | 0.00227677 | 4890 | 8947.81ms | 6701 |
| simdjson (ondemand) | 2(Loss) | true | 1575.35 | 4056.6 | 0.259004 | 0.11929 | 4415.68 | 2.43415 | 8.10461 | 1.43113 | 0.00511491 | 40 | 9013.64ms | 6701 |

----
### Discord Small Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 512.932 | 9030.43 | 0.137663 | 0.0302045 | 755718 | 7.26542 | 28.6669 | 5.52214 | 0.00804805 | 4890 | 9486.82ms | 4857 |
| simdjson (ondemand) | 2(Loss) | true | 164.967 | 28078.3 | 0.338586 | 0.147328 | 2.8922e+06 | 22.4347 | 110.486 | 21.9932 | 0.051806 | 320 | 5849.89ms | 4857 |

----
### Discord Small Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 593.523 | 7804.24 | 0.141089 | 0.0719627 | 592867 | 6.2977 | 25.7243 | 4.8705 | 0.00809701 | 4890 | 9434.94ms | 4857 |
| simdjson (ondemand) | 2(Loss) | true | 171.69 | 26978.8 | 0.214173 | 0.0508528 | 2.13676e+06 | 21.533 | 108.136 | 21.4797 | 0.0517726 | 640 | 5788.95ms | 4857 |

----
### Discord Small Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 659.588 | 9688.73 | 0.192286 | 0.0636883 | 10412.4 | 5.70315 | 21.7778 | 4.25907 | 0.00766055 | 30 | 9539.34ms | 6701 |
| simdjson (ondemand) | 2(Loss) | true | 225.021 | 28399.9 | 0.313352 | 0.121601 | 5.06849e+06 | 16.3872 | 80.0888 | 15.922 | 0.0390019 | 640 | 5863.68ms | 6701 |

----
### Discord Small Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 756.885 | 8443.26 | 0.135483 | 0.0520623 | 639878 | 4.9429 | 19.6275 | 3.78347 | 0.00608416 | 4890 | 9492.72ms | 6701 |
| simdjson (ondemand) | 2(Loss) | true | 234.748 | 27223.1 | 0.165304 | 0.0622876 | 2.59211e+06 | 15.776 | 78.3673 | 15.5463 | 0.0386356 | 1280 | 5807.36ms | 6701 |

----
### Discord Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2960.13 | 1564.8 | 0.273752 | 0.0886484 | 11743.8 | 1.34999 | 3.82355 | 0.610459 | 0.00227861 | 640 | 8775.04ms | 4857 |
| simdjson (ondemand) | 2(Loss) | true | 2711.08 | 1708.54 | 0.328198 | 0.0231715 | 153756 | 1.45838 | 4.48199 | 0.790612 | 0.00269154 | 4890 | 8770.99ms | 4857 |

----
### Discord Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3514.61 | 1317.92 | 0.184003 | 0.213708 | 28756.8 | 1.15854 | 3.25386 | 0.477661 | 0.00217951 | 4890 | 8735.23ms | 4857 |
| simdjson (ondemand) | 2(Loss) | true | 3014.12 | 1536.76 | 0.429669 | 0.0653131 | 213202 | 1.31248 | 3.91497 | 0.659049 | 0.00324668 | 4890 | 8791.09ms | 4857 |

----
### Discord Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3963.16 | 1612.49 | 0.372269 | 0.318157 | 176204 | 1.0005 | 3.09133 | 0.490823 | 0.00164808 | 4890 | 8774.39ms | 6701 |
| simdjson (ondemand) | 2(Loss) | true | 3465.19 | 1844.22 | 0.419798 | 0.0236748 | 153442 | 1.13795 | 3.47187 | 0.590957 | 0.00228773 | 2560 | 8784.24ms | 6701 |

----
### Discord Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 4704.7 | 1358.34 | 0.408125 | 0.233517 | 150283 | 0.855006 | 2.67841 | 0.394569 | 0.00157517 | 4890 | 8745.01ms | 6701 |
| simdjson (ondemand) | 2(Loss) | true | 3837.56 | 1665.27 | 0.504836 | 0.381125 | 180930 | 1.03256 | 3.06089 | 0.495599 | 0.00268063 | 2560 | 8800.21ms | 6701 |

----
### Discord Small Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2293.76 | 2019.39 | 0.28434 | 0.203239 | 161223 | 1.71172 | 5.82047 | 1.02924 | 0.00290711 | 4890 | 8745.02ms | 4857 |
| simdjson (ondemand) | 2(Loss) | true | 1548.22 | 2991.82 | 0.384355 | 0.0301513 | 169257 | 2.47986 | 8.79638 | 1.5979 | 0.00630388 | 1280 | 8853.04ms | 4857 |

----
### Discord Small Sparse Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2608.87 | 1775.48 | 0.339914 | 0.233696 | 178106 | 1.50882 | 5.26807 | 0.904263 | 0.00250001 | 4890 | 8798.91ms | 4857 |
| simdjson (ondemand) | 2(Loss) | true | 1661.61 | 2787.65 | 0.213979 | 0.546325 | 91087.5 | 2.3225 | 8.24665 | 1.47416 | 0.00640836 | 2560 | 8918.77ms | 4857 |

----
### Discord Small Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2938.21 | 2174.99 | 0.304334 | 0.221318 | 214251 | 1.32134 | 4.53157 | 0.788242 | 0.0021016 | 4890 | 8834.51ms | 6701 |
| simdjson (ondemand) | 2(Loss) | true | 2063.34 | 3097.2 | 0.370294 | 0.0515826 | 168360 | 1.85883 | 6.53186 | 1.16445 | 0.00494761 | 1280 | 8922.46ms | 6701 |

----
### Discord Small Sparse Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3379.31 | 1891.09 | 0.257718 | 0.31688 | 116151 | 1.16239 | 4.13118 | 0.697658 | 0.00183466 | 4890 | 8789.56ms | 6701 |
| simdjson (ondemand) | 2(Loss) | true | 2211.94 | 2889.12 | 0.3514 | 0.106845 | 263860 | 1.73564 | 6.13341 | 1.07477 | 0.00508908 | 2560 | 8910.74ms | 6701 |

----
### Github Events Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 843.729 | 1911.35 | 0.356512 | 0.0770989 | 227059 | 4.62066 | 11.4234 | 2.25902 | 0.00864906 | 4890 | 8829.31ms | 1691 |
| simdjson (ondemand) | 2(Loss) | true | 730.743 | 2206.88 | 0.309376 | 0.466881 | 227950 | 5.30269 | 14.5689 | 2.72561 | 0.00967349 | 4890 | 8808.42ms | 1691 |

----
### Github Events Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1036.69 | 1555.59 | 0.354599 | 0.0665751 | 77894.6 | 3.84311 | 9.81313 | 1.86044 | 0.00672933 | 2560 | 8781.13ms | 1691 |
| simdjson (ondemand) | 2(Loss) | true | 851.774 | 1893.3 | 0.203067 | 0.242373 | 1182.52 | 4.6377 | 13.2206 | 2.38321 | 0.0084861 | 80 | 8787.33ms | 1691 |

----
### Github Events Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1036.14 | 1986.24 | 0.211692 | 0.353998 | 2828.74 | 3.79244 | 9.66728 | 1.9203 | 0.00699432 | 160 | 8803.1ms | 2158 |
| simdjson (ondemand) | 2(Loss) | true | 911.782 | 2257.15 | 0.14634 | 0.111992 | 1745.7 | 4.28593 | 11.74 | 2.18582 | 0.00785449 | 160 | 8846.1ms | 2158 |

----
### Github Events Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1240.36 | 1659.22 | 0.598607 | 0.380101 | 126270 | 3.20446 | 8.48656 | 1.62419 | 0.00511541 | 1280 | 8824.65ms | 2158 |
| simdjson (ondemand) | 2(Loss) | true | 1024.16 | 2009.48 | 0.267481 | 0.495675 | 141273 | 3.78327 | 10.5589 | 1.88972 | 0.00742451 | 4890 | 8876.58ms | 2158 |

----
### Github Events Small Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 619.988 | 2601.12 | 0.248789 | 0.0361234 | 204782 | 6.18271 | 18.8362 | 3.64518 | 0.00958763 | 4890 | 8871.05ms | 1691 |
| simdjson (ondemand) | 2(Loss) | true | 459.916 | 3506.43 | 0.327749 | 0.0778912 | 3962.19 | 8.24098 | 27.4264 | 5.23832 | 0.0144096 | 30 | 9004.17ms | 1691 |

----
### Github Events Small Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 707.44 | 2279.58 | 0.298863 | 0.137412 | 59410.5 | 5.48998 | 17.5677 | 3.31756 | 0.0064713 | 1280 | 8924ms | 1691 |
| simdjson (ondemand) | 2(Loss) | true | 501.416 | 3216.22 | 0.11201 | 0.0543821 | 4152.97 | 7.62065 | 25.919 | 4.85926 | 0.0128585 | 320 | 8978.5ms | 1691 |

----
### Github Events Small Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 723.028 | 2846.4 | 0.224913 | 0.245922 | 26230.3 | 5.3002 | 15.9203 | 3.11863 | 0.00777702 | 640 | 8946.04ms | 2158 |
| simdjson (ondemand) | 2(Loss) | true | 578.577 | 3557.06 | 0.190044 | 0.14615 | 7311.59 | 6.57762 | 21.5297 | 4.09778 | 0.0116225 | 160 | 8968.76ms | 2158 |

----
### Github Events Small Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 811.354 | 2536.54 | 0.280568 | 0.0335826 | 247666 | 4.73831 | 14.7396 | 2.8216 | 0.00639434 | 4890 | 8908.51ms | 2158 |
| simdjson (ondemand) | 2(Loss) | true | 636.202 | 3234.87 | 0.249318 | 0.0858093 | 166518 | 5.99346 | 20.3485 | 3.80074 | 0.00989161 | 2560 | 8978.91ms | 2158 |

----
### Github Events Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2434.66 | 662.378 | 0.165342 | 0.063886 | 1535.27 | 1.80744 | 3.46363 | 0.591366 | 0.00761384 | 1280 | 8701.69ms | 1691 |
| simdjson (ondemand) | 2(Loss) | true | 2141.22 | 753.151 | 0.153062 | 0.737848 | 1701.01 | 2.01367 | 3.9586 | 0.694264 | 0.00828513 | 1280 | 8724.35ms | 1691 |

----
### Github Events Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3045.21 | 529.573 | 0.187179 | 0.276285 | 628.849 | 1.52063 | 3.11946 | 0.512123 | 0.0047374 | 640 | 8680.94ms | 1691 |
| simdjson (ondemand) | 2(Loss) | true | 2410.02 | 669.15 | 0.310425 | 0.1666 | 172.592 | 1.83328 | 3.61384 | 0.615021 | 0.00765819 | 40 | 8731.49ms | 1691 |

----
### Github Events Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3082.34 | 667.684 | 0.365695 | 0.243357 | 29153.4 | 1.42397 | 2.83921 | 0.48054 | 0.00556345 | 4890 | 8707.66ms | 2158 |
| simdjson (ondemand) | 2(Loss) | true | 2563.32 | 802.875 | 0.645546 | 1.46355 | 2149.02 | 1.66824 | 3.25301 | 0.556534 | 0.00692192 | 80 | 8693.47ms | 2158 |

----
### Github Events Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3735.69 | 550.909 | 0.339355 | 0.187406 | 1118.46 | 1.21593 | 2.56951 | 0.418443 | 0.00370714 | 320 | 8722.49ms | 2158 |
| simdjson (ondemand) | 2(Loss) | true | 2922.73 | 704.147 | 0.220871 | 0.0176996 | 6192.17 | 1.49103 | 2.98285 | 0.494439 | 0.0055674 | 2560 | 8727.87ms | 2158 |

----
### Github Events Small Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1760.61 | 915.97 | 0.567784 | 0.151474 | 132263 | 2.36665 | 5.64163 | 0.927854 | 0.0080271 | 4890 | 8739.31ms | 1691 |
| simdjson (ondemand) | 2(Loss) | true | 1379.45 | 1169.06 | 0.356741 | 0.0943587 | 85052.8 | 2.95446 | 7.40509 | 1.4039 | 0.010881 | 4890 | 8697.17ms | 1691 |

----
### Github Events Small Sparse Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2067.42 | 780.038 | 0.347294 | 0.020828 | 1174.21 | 2.07974 | 5.29746 | 0.84861 | 0.0058804 | 160 | 8719.26ms | 1691 |
| simdjson (ondemand) | 2(Loss) | true | 1523.02 | 1058.86 | 0.188333 | 0.257424 | 636.275 | 2.71036 | 7.06032 | 1.32466 | 0.00950251 | 160 | 8758.42ms | 1691 |

----
### Github Events Small Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2162 | 951.911 | 0.44132 | 0.18657 | 45179.4 | 1.9283 | 4.61909 | 0.754402 | 0.00604365 | 2560 | 8748.37ms | 2158 |
| simdjson (ondemand) | 2(Loss) | true | 1749.88 | 1176.1 | 0.437478 | 0.0736356 | 1058.91 | 2.32866 | 5.95366 | 1.1126 | 0.00836423 | 40 | 8762.02ms | 2158 |

----
### Github Events Small Sparse Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2546.87 | 808.063 | 0.432096 | 0.123301 | 59615.4 | 1.66849 | 4.34941 | 0.69231 | 0.00417849 | 4890 | 8692.24ms | 2158 |
| simdjson (ondemand) | 2(Loss) | true | 1869.86 | 1100.63 | 0.32987 | 0.0662683 | 64458.4 | 2.19111 | 5.68351 | 1.05051 | 0.00752107 | 4890 | 8765.54ms | 2158 |

----
### Google Maps Response Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 994.531 | 4209.65 | 0.173422 | 0.120564 | 260622 | 3.80362 | 14.7697 | 2.83964 | 0.00420946 | 4890 | 9053.65ms | 4390 |
| simdjson (ondemand) | 2(Loss) | true | 782.025 | 5353.58 | 0.403043 | 0.107637 | 595937 | 4.78655 | 17.7262 | 3.42415 | 0.00873114 | 1280 | 9177.46ms | 4390 |

----
### Google Maps Response Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1105.94 | 3785.59 | 0.212355 | 0.538579 | 316010 | 3.41377 | 13.2888 | 2.5082 | 0.0053493 | 4890 | 9077.29ms | 4390 |
| simdjson (ondemand) | 2(Loss) | true | 875.054 | 4784.43 | 0.268139 | 0.0862917 | 6583.22 | 4.3121 | 16.1893 | 3.08132 | 0.00903189 | 40 | 9153.05ms | 4390 |

----
### Google Maps Response Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1944.51 | 4599.38 | 0.200088 | 0.0706851 | 414144 | 1.92849 | 7.68373 | 1.45116 | 0.00189642 | 4890 | 9119.85ms | 9378 |
| simdjson (ondemand) | 2(Loss) | true | 1565.74 | 5712.04 | 0.190514 | 0.000578573 | 579089 | 2.38733 | 8.71604 | 1.63585 | 0.00428347 | 4890 | 9196.17ms | 9378 |

----
### Google Maps Response Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2203.34 | 4059.09 | 0.252159 | 0.299772 | 268191 | 1.71242 | 6.96343 | 1.29068 | 0.00220704 | 2560 | 9084.2ms | 9378 |
| simdjson (ondemand) | 2(Loss) | true | 1735.12 | 5154.44 | 0.182839 | 0.260514 | 434317 | 2.15661 | 7.99659 | 1.47537 | 0.00420093 | 4890 | 9130.74ms | 9378 |

----
### Google Maps Response Small Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 574.019 | 7293.54 | 0.18035 | 0.32733 | 442946 | 6.50027 | 28.2282 | 5.43668 | 0.0142959 | 2560 | 9315.69ms | 4390 |
| simdjson (ondemand) | 2(Loss) | true | 514.187 | 8142.24 | 0.137641 | 0.233464 | 614173 | 7.26347 | 29.9683 | 5.93372 | 0.0172367 | 4890 | 9419.8ms | 4390 |

----
### Google Maps Response Small Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 624.765 | 6701.13 | 0.189951 | 0.0679694 | 414783 | 6.00224 | 26.6893 | 5.09363 | 0.0139349 | 2560 | 9334.2ms | 4390 |
| simdjson (ondemand) | 2(Loss) | true | 558.761 | 7492.7 | 0.166573 | 0.00133465 | 24923.2 | 6.74259 | 28.4312 | 5.59066 | 0.016287 | 160 | 9444.53ms | 4390 |

----
### Google Maps Response Small Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1177.12 | 7597.82 | 0.340555 | 0.0778503 | 856963 | 3.16923 | 13.6013 | 2.57411 | 0.00666987 | 1280 | 9304.36ms | 9378 |
| simdjson (ondemand) | 2(Loss) | true | 1068.85 | 8367.43 | 0.145619 | 0.294885 | 725987 | 3.49418 | 14.3086 | 2.78759 | 0.008037 | 4890 | 9447.75ms | 9378 |

----
### Google Maps Response Small Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1263.97 | 7075.76 | 0.163527 | 0.190131 | 654688 | 2.9579 | 12.8809 | 2.41352 | 0.00644252 | 4890 | 9358.95ms | 9378 |
| simdjson (ondemand) | 2(Loss) | true | 1143.52 | 7821.06 | 0.218347 | 0.00405539 | 746563 | 3.26396 | 13.589 | 2.627 | 0.00779767 | 2560 | 9446.54ms | 9378 |

----
### Google Maps Response Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1661.24 | 2520.18 | 0.136156 | 0.321608 | 1883.9 | 2.34368 | 8.95718 | 1.72323 | 0.00433229 | 160 | 8864.49ms | 4390 |
| simdjson (ondemand) | 2(Loss) | true | 1500.74 | 2789.71 | 0.23124 | 0.415326 | 203495 | 2.55714 | 9.46902 | 1.79499 | 0.00494142 | 4890 | 8866.13ms | 4390 |

----
### Google Maps Response Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1768.37 | 2367.51 | 0.177354 | 0.272486 | 11283.6 | 2.20107 | 8.60888 | 1.64191 | 0.00390127 | 640 | 8882.4ms | 4390 |
| simdjson (ondemand) | 2(Loss) | true | 1604.6 | 2609.15 | 0.164835 | 0.117033 | 1479.75 | 2.41294 | 9.12711 | 1.7139 | 0.00464692 | 80 | 8866.31ms | 4390 |

----
### Google Maps Response Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3352.99 | 2667.34 | 0.224681 | 0.0679099 | 91945.3 | 1.15764 | 4.30668 | 0.806462 | 0.00210208 | 2560 | 8884.12ms | 9378 |
| simdjson (ondemand) | 2(Loss) | true | 2906.22 | 3077.38 | 0.252094 | 0.391971 | 294304 | 1.3132 | 4.85072 | 0.873215 | 0.00238711 | 4890 | 8936.24ms | 9378 |

----
### Google Maps Response Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3607.89 | 2478.89 | 0.222609 | 0.131318 | 148905 | 1.07693 | 4.14364 | 0.768395 | 0.00187976 | 4890 | 8843.1ms | 9378 |
| simdjson (ondemand) | 2(Loss) | true | 3077.76 | 2905.87 | 0.245612 | 0.770528 | 249091 | 1.24171 | 4.69066 | 0.835254 | 0.0021555 | 4890 | 8903.25ms | 9378 |

----
### Google Maps Response Small Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1266.56 | 3305.51 | 0.24917 | 0.0383977 | 10853.9 | 3.02488 | 12.2929 | 2.27745 | 0.0063283 | 160 | 8945.06ms | 4390 |
| simdjson (ondemand) | 2(Loss) | true | 1214.03 | 3448.55 | 0.153796 | 0.0304569 | 1125.18 | 3.17304 | 12.2041 | 2.31754 | 0.00861617 | 40 | 8872.98ms | 4390 |

----
### Google Maps Response Small Sparse Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1328.52 | 3151.34 | 0.222162 | 0.0945469 | 239684 | 2.88493 | 11.9446 | 2.19613 | 0.00541988 | 4890 | 8870.02ms | 4390 |
| simdjson (ondemand) | 2(Loss) | true | 1277.08 | 3278.27 | 0.20441 | 0.197467 | 219585 | 2.9977 | 11.8622 | 2.23645 | 0.00728692 | 4890 | 8868.66ms | 4390 |

----
### Google Maps Response Small Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2563.84 | 3488.35 | 0.255844 | 0.0663675 | 3186.03 | 1.50167 | 5.96737 | 1.07528 | 0.00310834 | 40 | 8925.8ms | 9378 |
| simdjson (ondemand) | 2(Loss) | true | 2463.69 | 3630.15 | 0.210369 | 0.146 | 285181 | 1.54672 | 6.10397 | 1.1125 | 0.00344469 | 4890 | 8918.7ms | 9378 |

----
### Google Maps Response Small Sparse Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2660.24 | 3361.93 | 0.201051 | 0.169373 | 223408 | 1.43928 | 5.80433 | 1.03722 | 0.00255946 | 4890 | 8915.34ms | 9378 |
| simdjson (ondemand) | 2(Loss) | true | 2540.93 | 3519.79 | 0.182012 | 0.231931 | 200697 | 1.50525 | 5.971 | 1.07987 | 0.003405 | 4890 | 8934.49ms | 9378 |

----
### Instruments Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1416.55 | 3143.34 | 0.291473 | 0.128405 | 214892 | 2.70463 | 10.1039 | 2.01542 | 0.00403785 | 2560 | 8865.78ms | 4669 |
| simdjson (ondemand) | 2(Loss) | true | 1148.74 | 3876.17 | 0.108411 | 0.162831 | 5650.67 | 3.33308 | 13.5648 | 2.22146 | 0.00411491 | 320 | 8983.14ms | 4669 |

----
### Instruments Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1607.31 | 2770.29 | 0.174496 | 0.109063 | 114269 | 2.40369 | 9.38124 | 1.84686 | 0.00354625 | 4890 | 8824.12ms | 4669 |
| simdjson (ondemand) | 2(Loss) | true | 1236.27 | 3601.74 | 0.172581 | 0.255817 | 3091.01 | 3.10777 | 12.8426 | 2.05354 | 0.00492075 | 80 | 8944.85ms | 4669 |

----
### Instruments Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2153.16 | 3513.24 | 0.209987 | 0.0790114 | 266139 | 1.77095 | 6.80497 | 1.33321 | 0.00245481 | 4890 | 8916.36ms | 7932 |
| simdjson (ondemand) | 2(Loss) | true | 1854.31 | 4079.45 | 0.198228 | 0.0830049 | 2615.74 | 2.06388 | 8.30434 | 1.33296 | 0.00270739 | 40 | 9003.19ms | 7932 |

----
### Instruments Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2386.67 | 3169.5 | 0.388565 | 0.110006 | 194142 | 1.60586 | 6.3796 | 1.23399 | 0.00245298 | 1280 | 8894.58ms | 7932 |
| simdjson (ondemand) | 2(Loss) | true | 1980.65 | 3819.22 | 0.173806 | 0.311608 | 215470 | 1.92368 | 7.87923 | 1.23412 | 0.00287861 | 4890 | 8949.59ms | 7932 |

----
### Instruments Small Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 437.618 | 10174.9 | 0.112277 | 0.0198305 | 638193 | 8.53643 | 35.4211 | 6.42986 | 0.0146948 | 4890 | 9591.33ms | 4669 |
| simdjson (ondemand) | 2(Loss) | true | 160.527 | 27738 | 0.112641 | 0.0951097 | 2.49909e+06 | 23.0625 | 98.1283 | 18.4958 | 0.0918488 | 2560 | 5792.03ms | 4669 |

----
### Instruments Small Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 454.367 | 9799.8 | 0.137394 | 0.0269609 | 464101 | 8.23279 | 34.7004 | 6.26258 | 0.0152856 | 2560 | 9556.88ms | 4669 |
| simdjson (ondemand) | 2(Loss) | true | 162.745 | 27360.1 | 0.151575 | 0.139735 | 4.40281e+06 | 22.7038 | 97.408 | 18.3292 | 0.091755 | 2560 | 5806.08ms | 4669 |

----
### Instruments Small Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 684.399 | 11052.8 | 0.151924 | 0.194836 | 721834 | 5.44352 | 21.6815 | 4.02496 | 0.00851097 | 2560 | 9663.66ms | 7932 |
| simdjson (ondemand) | 2(Loss) | true | 269.479 | 28071 | 0.224294 | 0.0210936 | 1.01482e+07 | 13.6939 | 57.4008 | 10.7938 | 0.0585814 | 2560 | 5807.88ms | 7932 |

----
### Instruments Small Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 699.989 | 10806.7 | 0.163851 | 0.383353 | 802644 | 5.32042 | 21.2573 | 3.9265 | 0.00855081 | 2560 | 9642.86ms | 7932 |
| simdjson (ondemand) | 2(Loss) | true | 273.074 | 27701.5 | 0.138243 | 0.199222 | 3.75433e+06 | 13.5216 | 56.9768 | 10.6957 | 0.0579128 | 2560 | 5824.05ms | 7932 |

----
### Instruments Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3559.87 | 1250.81 | 0.281847 | 0.175479 | 60773.8 | 1.14443 | 3.1465 | 0.402013 | 0.00300306 | 4890 | 8712.04ms | 4669 |
| simdjson (ondemand) | 2(Loss) | true | 3136.74 | 1419.53 | 0.265389 | 0.297333 | 425.775 | 1.29158 | 3.8625 | 0.643393 | 0.00373385 | 30 | 8694.34ms | 4669 |

----
### Instruments Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 4159.39 | 1070.52 | 0.808812 | 0.137681 | 95960.7 | 0.992153 | 2.87387 | 0.339049 | 0.00215551 | 1280 | 8685.54ms | 4669 |
| simdjson (ondemand) | 2(Loss) | true | 3550.75 | 1254.02 | 0.271266 | 0.0260481 | 7405.9 | 1.14929 | 3.59028 | 0.580424 | 0.00323042 | 640 | 8730.66ms | 4669 |

----
### Instruments Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 5272.18 | 1434.8 | 0.374187 | 0.496929 | 140952 | 0.761578 | 2.17373 | 0.268786 | 0.00189765 | 4890 | 8741.52ms | 7932 |
| simdjson (ondemand) | 2(Loss) | true | 4617.14 | 1638.36 | 0.388143 | 0.0397134 | 103525 | 0.860378 | 2.57968 | 0.401791 | 0.00235897 | 2560 | 8779.32ms | 7932 |

----
### Instruments Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 6061.5 | 1247.97 | 0.532775 | 0.148932 | 113170 | 0.667765 | 2.01324 | 0.23172 | 0.00128573 | 2560 | 8711.38ms | 7932 |
| simdjson (ondemand) | 2(Loss) | true | 5154.53 | 1467.55 | 0.350533 | 0.451864 | 129406 | 0.775933 | 2.41944 | 0.364725 | 0.00211506 | 4890 | 8734.08ms | 7932 |

----
### Instruments Small Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2456.08 | 1812.93 | 0.273595 | 0.0349547 | 120306 | 1.6113 | 5.76248 | 0.939816 | 0.00346146 | 4890 | 8748.01ms | 4669 |
| simdjson (ondemand) | 2(Loss) | true | 1833.17 | 2428.97 | 0.215527 | 0.157867 | 134016 | 2.11673 | 7.86914 | 1.46627 | 0.00671386 | 4890 | 8829.85ms | 4669 |

----
### Instruments Small Sparse Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2762.91 | 1611.6 | 0.121077 | 0.0450066 | 304.597 | 1.45466 | 5.48983 | 0.876847 | 0.00259692 | 80 | 8761.47ms | 4669 |
| simdjson (ondemand) | 2(Loss) | true | 1993.73 | 2233.35 | 0.318936 | 0.102134 | 2029.46 | 1.96869 | 7.59692 | 1.4033 | 0.00562754 | 40 | 8818.57ms | 4669 |

----
### Instruments Small Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3837.53 | 1971.2 | 0.0784935 | 0.263105 | 71.8207 | 1.03195 | 3.72995 | 0.585224 | 0.00226929 | 30 | 8817.05ms | 7932 |
| simdjson (ondemand) | 2(Loss) | true | 2891.9 | 2615.77 | 0.241299 | 0.103484 | 194813 | 1.3342 | 4.92108 | 0.883133 | 0.00414361 | 4890 | 8812.81ms | 7932 |

----
### Instruments Small Sparse Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 4179.92 | 1809.73 | 0.225376 | 0.0537315 | 5323.47 | 0.944536 | 3.56947 | 0.548159 | 0.00175437 | 320 | 8771.86ms | 7932 |
| simdjson (ondemand) | 2(Loss) | true | 3117.42 | 2426.54 | 0.201838 | 0.670815 | 1918.99 | 1.25294 | 4.76084 | 0.846067 | 0.00384834 | 80 | 8837.21ms | 7932 |

----
### Marine IK Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 637.518 | 6887.21 | 0.334719 | 0.336514 | 340116 | 5.87198 | 22.0104 | 4.60013 | 0.00611459 | 640 | 9298.39ms | 4604 |
| simdjson (ondemand) | 2(Loss) | true | 527.945 | 8316.62 | 0.225473 | 0.157118 | 900169 | 7.07234 | 26.4033 | 5.03367 | 0.00823197 | 2560 | 9375.97ms | 4604 |

----
### Marine IK Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 747.822 | 5871.34 | 0.201676 | 0.0230077 | 358939 | 5.04385 | 19.3512 | 3.97329 | 0.00464516 | 2560 | 9274.48ms | 4604 |
| simdjson (ondemand) | 2(Loss) | true | 598.788 | 7332.67 | 0.163297 | 0.110737 | 701112 | 6.24411 | 23.5721 | 4.37164 | 0.00680017 | 4890 | 9404.14ms | 4604 |

----
### Marine IK Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2320.09 | 7499.62 | 0.301098 | 0.150358 | 652685 | 1.61616 | 6.01705 | 1.19419 | 0.00170963 | 1280 | 9366.53ms | 18245 |
| simdjson (ondemand) | 2(Loss) | true | 1934.36 | 8995.12 | 0.197258 | 0.0225173 | 12593.4 | 1.94813 | 7.26659 | 1.31899 | 0.0019567 | 40 | 9497.5ms | 18245 |

----
### Marine IK Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2678.12 | 6497.02 | 0.329088 | 0.064747 | 585145 | 1.40386 | 5.34716 | 1.03623 | 0.00129779 | 1280 | 9349.45ms | 18245 |
| simdjson (ondemand) | 2(Loss) | true | 2129.38 | 8171.27 | 0.154982 | 0.287062 | 784248 | 1.75462 | 6.55215 | 1.15193 | 0.00178755 | 4890 | 9533.49ms | 18245 |

----
### Marine IK Small Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 286.061 | 15348.9 | 0.14676 | 0.0489642 | 1.299e+06 | 12.9938 | 58.2911 | 11.351 | 0.0147442 | 2560 | 5182.42ms | 4604 |
| simdjson (ondemand) | 2(Loss) | true | 178.433 | 24607.1 | 0.183874 | 0.292834 | 2.6204e+06 | 20.6881 | 101.954 | 21.0641 | 0.028359 | 1280 | 5728.93ms | 4604 |

----
### Marine IK Small Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 311.024 | 14117 | 0.147483 | 0.00638597 | 1.1097e+06 | 11.9378 | 54.4001 | 10.4542 | 0.0133412 | 2560 | 5205.27ms | 4604 |
| simdjson (ondemand) | 2(Loss) | true | 192.498 | 22809.1 | 0.207411 | 0.059039 | 89524.3 | 19.3981 | 97.6896 | 20.0858 | 0.0274055 | 40 | 5665.67ms | 4604 |

----
### Marine IK Small Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1037.06 | 16777.9 | 0.33734 | 0.0797255 | 2.05018e+06 | 3.5814 | 15.3899 | 2.93357 | 0.00401266 | 640 | 5265.3ms | 18245 |
| simdjson (ondemand) | 2(Loss) | true | 684.377 | 25424.3 | 0.218907 | 0.0349384 | 1.98242e+06 | 5.39123 | 26.2596 | 5.34991 | 0.00691722 | 640 | 5732.77ms | 18245 |

----
### Marine IK Small Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1135.5 | 15323.5 | 0.356192 | 0.386815 | 1.90662e+06 | 3.24851 | 14.4141 | 2.70847 | 0.00387007 | 640 | 5287.15ms | 18245 |
| simdjson (ondemand) | 2(Loss) | true | 722.735 | 24074.9 | 0.131132 | 0.180774 | 2.55145e+06 | 5.11737 | 25.1883 | 5.10458 | 0.00673483 | 2560 | 5710.86ms | 18245 |

----
### Marine IK Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3493.05 | 1256.99 | 0.194244 | 0.178322 | 476.924 | 1.17015 | 4.24262 | 0.808645 | 0.00325804 | 80 | 8738.69ms | 4604 |
| simdjson (ondemand) | 2(Loss) | true | 3042.84 | 1442.97 | 0.467334 | 0.182248 | 14551.9 | 1.32502 | 4.59839 | 0.874891 | 0.00368633 | 320 | 8759.03ms | 4604 |

----
### Marine IK Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3832.72 | 1145.59 | 0.540468 | 0.451864 | 6133.61 | 1.07173 | 4.15465 | 0.788662 | 0.00218017 | 160 | 8748.16ms | 4604 |
| simdjson (ondemand) | 2(Loss) | true | 3253.89 | 1349.37 | 0.379665 | 0.241695 | 128343 | 1.23618 | 4.51238 | 0.855344 | 0.00299135 | 4890 | 8760.75ms | 4604 |

----
### Marine IK Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 9112.54 | 1909.43 | 0.069709 | 0.386053 | 53.1506 | 0.435255 | 1.54141 | 0.226473 | 0.000712524 | 30 | 8851.64ms | 18245 |
| simdjson (ondemand) | 2(Loss) | true | 7601.06 | 2289.13 | 0.351188 | 0.300809 | 316030 | 0.510129 | 1.76816 | 0.270321 | 0.000825001 | 4890 | 8807.47ms | 18245 |

----
### Marine IK Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 9307.46 | 1869.44 | 0.360422 | 1.01708 | 222002 | 0.421862 | 1.51921 | 0.221431 | 0.000548723 | 4890 | 8800.29ms | 18245 |
| simdjson (ondemand) | 2(Loss) | true | 7823.41 | 2224.07 | 1.09597 | 0.574234 | 380252 | 0.494389 | 1.74645 | 0.265388 | 0.000714151 | 640 | 8825.74ms | 18245 |

----
### Marine IK Small Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2065.65 | 2125.59 | 0.0635813 | 0.201303 | 146.119 | 1.90629 | 7.82884 | 1.52911 | 0.00367344 | 80 | 8792.96ms | 4604 |
| simdjson (ondemand) | 2(Loss) | true | 1687.07 | 2602.56 | 0.222482 | 0.10118 | 21457.2 | 2.30647 | 10.9544 | 2.26455 | 0.00486975 | 640 | 8844.23ms | 4604 |

----
### Marine IK Small Sparse Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2151.95 | 2040.34 | 0.568319 | 0.363274 | 86053.7 | 1.82519 | 7.74088 | 1.50912 | 0.0028389 | 640 | 8801.3ms | 4604 |
| simdjson (ondemand) | 2(Loss) | true | 1723.93 | 2546.92 | 0.18313 | 0.109449 | 6961.49 | 2.26084 | 10.8684 | 2.245 | 0.00457143 | 320 | 8866.77ms | 4604 |

----
### Marine IK Small Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 6363.24 | 2734.42 | 0.446054 | 0.290824 | 380844 | 0.603582 | 2.45509 | 0.409264 | 0.000881791 | 2560 | 8838.73ms | 18245 |
| simdjson (ondemand) | 2(Loss) | true | 4978.29 | 3495.13 | 0.541694 | 0.347578 | 458823 | 0.761163 | 3.37243 | 0.620992 | 0.00121711 | 1280 | 8944.96ms | 18245 |

----
### Marine IK Small Sparse Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 6791.04 | 2562.17 | 0.134632 | 0.290573 | 356.971 | 0.574113 | 2.43289 | 0.40422 | 0.000714351 | 30 | 8849.16ms | 18245 |
| simdjson (ondemand) | 2(Loss) | true | 5249.7 | 3314.44 | 0.118188 | 0.141627 | 1227.59 | 0.734279 | 3.35073 | 0.616059 | 0.00105714 | 80 | 8976.97ms | 18245 |

----
### Mesh Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 567.156 | 2049.75 | 0.362565 | 0.129269 | 70694.4 | 6.91867 | 21.7777 | 4.15012 | 0.0143073 | 1280 | 8816.93ms | 1219 |
| simdjson (ondemand) | 2(Loss) | true | 484.246 | 2400.7 | 0.205755 | 0.30291 | 1951.93 | 8.07986 | 27.6702 | 4.99016 | 0.0165299 | 80 | 8851.38ms | 1219 |

----
### Mesh Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 693.98 | 1675.16 | 0.209493 | 0.112177 | 3940.95 | 5.7457 | 18.1198 | 3.31911 | 0.00953907 | 320 | 8819.38ms | 1219 |
| simdjson (ondemand) | 2(Loss) | true | 620.224 | 1874.37 | 0.0876448 | 0.0936191 | 1727.2 | 6.38653 | 21.5513 | 3.56358 | 0.0129768 | 640 | 8791.73ms | 1219 |

----
### Mesh Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 941.734 | 2184.35 | 0.249619 | 0.401345 | 145382 | 4.13662 | 12.7752 | 2.39129 | 0.00944232 | 4890 | 8820.13ms | 2157 |
| simdjson (ondemand) | 2(Loss) | true | 836.879 | 2458.03 | 0.372596 | 0.0856151 | 107364 | 4.61708 | 15.9625 | 2.84562 | 0.00851697 | 1280 | 8865.42ms | 2157 |

----
### Mesh Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1137.75 | 1808.02 | 0.380824 | 0.0592333 | 121365 | 3.45575 | 10.7079 | 1.92165 | 0.00652382 | 2560 | 8827.39ms | 2157 |
| simdjson (ondemand) | 2(Loss) | true | 1061.68 | 1937.57 | 0.320262 | 0.127577 | 49287.2 | 3.7117 | 12.5044 | 2.03941 | 0.00734744 | 1280 | 8807.38ms | 2157 |

----
### Mesh Small Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 476.72 | 2438.6 | 0.291603 | 0.589738 | 1517.01 | 8.18718 | 26.9762 | 5.24528 | 0.0180749 | 30 | 8879.75ms | 1219 |
| simdjson (ondemand) | 2(Loss) | true | 318.582 | 3649.07 | 0.203831 | 0.387042 | 270530 | 11.9628 | 42.9319 | 8.25349 | 0.0332392 | 4890 | 8936.91ms | 1219 |

----
### Mesh Small Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 562.111 | 2068.15 | 0.325725 | 0.0104753 | 1815.21 | 7.02258 | 23.3191 | 4.41427 | 0.0149098 | 40 | 8857.61ms | 1219 |
| simdjson (ondemand) | 2(Loss) | true | 384.036 | 3027.13 | 0.269287 | 0.0715237 | 1993.5 | 10.0931 | 36.8138 | 6.82691 | 0.0291769 | 30 | 8900.48ms | 1219 |

----
### Mesh Small Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 790.485 | 2602.3 | 0.43283 | 0.0379316 | 162390 | 4.86984 | 15.7251 | 3.0153 | 0.0107981 | 1280 | 8854.2ms | 2157 |
| simdjson (ondemand) | 2(Loss) | true | 570.455 | 3606.03 | 0.155102 | 0.322719 | 2502.56 | 6.73929 | 24.5874 | 4.68985 | 0.0178836 | 80 | 8958.19ms | 2157 |

----
### Mesh Small Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 942.691 | 2182.13 | 0.429099 | 0.0572506 | 224449 | 4.11551 | 13.6583 | 2.54567 | 0.00790033 | 2560 | 8865.93ms | 2157 |
| simdjson (ondemand) | 2(Loss) | true | 662.821 | 3103.52 | 0.0584486 | 0.409018 | 4211.79 | 5.83099 | 21.1298 | 3.88363 | 0.0165942 | 1280 | 8963.46ms | 2157 |

----
### Mesh Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1543.25 | 753.3 | 0.250192 | 0.075168 | 106.562 | 2.79907 | 6.33798 | 1.11731 | 0.0106645 | 30 | 8653.86ms | 1219 |
| simdjson (ondemand) | 2(Loss) | true | 1302.65 | 892.431 | 0.368407 | 0.031525 | 1729.52 | 3.2549 | 8.31501 | 1.41674 | 0.0123513 | 160 | 8674.01ms | 1219 |

----
### Mesh Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1719.29 | 676.169 | 0.200526 | 0.0655841 | 588.304 | 2.56148 | 6.17555 | 1.07301 | 0.00808808 | 320 | 8640.91ms | 1219 |
| simdjson (ondemand) | 2(Loss) | true | 1676.64 | 693.367 | 0.331952 | 0.0163486 | 25905.2 | 2.61263 | 7.14603 | 1.12715 | 0.0082214 | 4890 | 8637.35ms | 1219 |

----
### Mesh Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2512.75 | 818.656 | 0.255255 | 0.0297655 | 698.667 | 1.70956 | 3.83438 | 0.635211 | 0.00701205 | 160 | 8642.91ms | 2157 |
| simdjson (ondemand) | 2(Loss) | true | 2182.63 | 942.475 | 0.271065 | 0.364722 | 522.126 | 1.93113 | 5.02411 | 0.826147 | 0.00751623 | 80 | 8663.3ms | 2157 |

----
### Mesh Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2884.8 | 713.075 | 0.261526 | 0.228407 | 278.222 | 1.51679 | 3.74223 | 0.610107 | 0.00463607 | 80 | 8634.23ms | 2157 |
| simdjson (ondemand) | 2(Loss) | true | 2718.12 | 756.8 | 0.160618 | 0.546375 | 236.413 | 1.59627 | 4.36347 | 0.662494 | 0.00511416 | 160 | 8642.61ms | 2157 |

----
### Mesh Small Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1395.68 | 832.95 | 0.374304 | 0.285315 | 388.818 | 3.06587 | 7.15587 | 1.26497 | 0.0114848 | 40 | 8655.26ms | 1219 |
| simdjson (ondemand) | 2(Loss) | true | 1220.89 | 952.2 | 0.271273 | 0.122674 | 200.166 | 3.44307 | 8.90976 | 1.53979 | 0.0140005 | 30 | 8682.36ms | 1219 |

----
### Mesh Small Sparse Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1572.94 | 739.081 | 0.125577 | 0.0988426 | 137.824 | 2.7676 | 6.99344 | 1.22067 | 0.00820345 | 160 | 8625.85ms | 1219 |
| simdjson (ondemand) | 2(Loss) | true | 1555.18 | 747.519 | 0.253597 | 0.12776 | 574.981 | 2.79734 | 7.74077 | 1.25021 | 0.0101825 | 160 | 8656.32ms | 1219 |

----
### Mesh Small Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2267.8 | 907.081 | 0.380809 | 0.808524 | 1909.09 | 1.86561 | 4.31479 | 0.720909 | 0.00789001 | 160 | 8695.5ms | 2157 |
| simdjson (ondemand) | 2(Loss) | true | 2050.97 | 1002.98 | 0.240896 | 0.124785 | 467.012 | 2.04168 | 5.36022 | 0.895688 | 0.00789291 | 80 | 8702.44ms | 2157 |

----
### Mesh Small Sparse Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (ondemand) | 1(Win) | true | 2586.38 | 795.35 | 0.160459 | 0.526851 | 260.594 | 1.66497 | 4.69958 | 0.732035 | 0.00557197 | 160 | 8655.11ms | 2157 |
| Jsonifier (generic) | 2(Loss) | true | 2543.84 | 808.65 | 0.128678 | 0.498339 | 43.3103 | 1.68981 | 4.22299 | 0.695874 | 0.00602689 | 40 | 8690.48ms | 2157 |

----
### Semantic Scholar Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1454.25 | 2262.46 | 0.282039 | 0.0349272 | 199107 | 2.67653 | 8.00261 | 1.5142 | 0.00411665 | 4890 | 8785.75ms | 3450 |
| simdjson (ondemand) | 2(Loss) | true | 1239.48 | 2654.48 | 0.191723 | 0.176058 | 126654 | 3.12032 | 9.07159 | 1.71304 | 0.00594209 | 4890 | 8882.6ms | 3450 |

----
### Semantic Scholar Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1841.75 | 1786.44 | 0.241632 | 0.0291454 | 91115.6 | 2.14811 | 6.67565 | 1.17536 | 0.00378987 | 4890 | 8799.44ms | 3450 |
| simdjson (ondemand) | 2(Loss) | true | 1537.5 | 2139.95 | 0.157796 | 0.374767 | 912.2 | 2.56299 | 7.74435 | 1.3742 | 0.00609783 | 80 | 8839.7ms | 3450 |

----
### Semantic Scholar Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1748.76 | 2356.43 | 0.392805 | 0.059509 | 54833.4 | 2.23422 | 6.66512 | 1.22634 | 0.00299555 | 640 | 8808.72ms | 4321 |
| simdjson (ondemand) | 2(Loss) | true | 1559.58 | 2642.27 | 0.285571 | 0.0176585 | 1708.06 | 2.49629 | 7.40963 | 1.38093 | 0.00479827 | 30 | 8828.01ms | 4321 |

----
### Semantic Scholar Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2106.16 | 1956.56 | 0.305529 | 0.605729 | 174744 | 1.86177 | 5.60565 | 0.955798 | 0.00279365 | 4890 | 8757.81ms | 4321 |
| simdjson (ondemand) | 2(Loss) | true | 1882.4 | 2189.13 | 0.23486 | 0.578297 | 793.016 | 2.08631 | 6.34992 | 1.11039 | 0.00514541 | 30 | 8798.94ms | 4321 |

----
### Semantic Scholar Small Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 818.141 | 4021.53 | 0.174213 | 0.13339 | 240023 | 4.64859 | 16.9475 | 3.13391 | 0.00613319 | 4890 | 9020.11ms | 3450 |
| simdjson (ondemand) | 2(Loss) | true | 456.366 | 7209.51 | 0.150463 | 0.104873 | 18827.5 | 8.28531 | 32.9626 | 6.00261 | 0.0149801 | 160 | 9326.01ms | 3450 |

----
### Semantic Scholar Small Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 924.088 | 3560.46 | 0.221575 | 0.123952 | 9957.99 | 4.15878 | 15.6203 | 2.79333 | 0.00649457 | 160 | 8951.52ms | 3450 |
| simdjson (ondemand) | 2(Loss) | true | 479.614 | 6860.05 | 0.129327 | 0.127496 | 384895 | 7.83705 | 31.6351 | 5.66203 | 0.015053 | 4890 | 9316.58ms | 3450 |

----
### Semantic Scholar Small Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 966.718 | 4262.7 | 0.56711 | 0.295358 | 187005 | 3.93398 | 14.2145 | 2.65587 | 0.00503066 | 320 | 8957.71ms | 4321 |
| simdjson (ondemand) | 2(Loss) | true | 569.271 | 7238.78 | 0.19841 | 0.13303 | 528076 | 6.58103 | 25.9669 | 4.71558 | 0.0118234 | 2560 | 9268.98ms | 4321 |

----
### Semantic Scholar Small Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1071.45 | 3846.03 | 0.253839 | 0.204986 | 7624.86 | 3.57882 | 13.1548 | 2.38394 | 0.0051377 | 80 | 8972.68ms | 4321 |
| simdjson (ondemand) | 2(Loss) | true | 603.59 | 6827.2 | 0.533488 | 0.278569 | 424506 | 6.21831 | 24.907 | 4.44365 | 0.0120133 | 320 | 9312.89ms | 4321 |

----
### Semantic Scholar Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3737.35 | 880.35 | 0.302004 | 0.32269 | 282.746 | 1.13451 | 2.71942 | 0.485797 | 0.00376087 | 40 | 8643.39ms | 3450 |
| simdjson (ondemand) | 2(Loss) | true | 3275.15 | 1004.59 | 0.60684 | 0.690063 | 95140.5 | 1.26405 | 2.99478 | 0.476232 | 0.00455763 | 2560 | 8681.13ms | 3450 |

----
### Semantic Scholar Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 4451.75 | 739.075 | 0.189688 | 0.765332 | 157.235 | 0.977953 | 2.45884 | 0.427246 | 0.0026087 | 80 | 8665.78ms | 3450 |
| simdjson (ondemand) | 2(Loss) | true | 3686.47 | 892.5 | 0.197125 | 0.329443 | 495.245 | 1.14883 | 2.73855 | 0.41913 | 0.00460688 | 160 | 8652.46ms | 3450 |

----
### Semantic Scholar Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 4262.62 | 966.735 | 0.423588 | 0.0140577 | 81999.6 | 0.978828 | 2.41496 | 0.416803 | 0.00316214 | 4890 | 8655.67ms | 4321 |
| simdjson (ondemand) | 2(Loss) | true | 4054.04 | 1016.48 | 0.365683 | 0.166148 | 552.666 | 1.02932 | 2.55774 | 0.393427 | 0.00384749 | 40 | 8717.95ms | 4321 |

----
### Semantic Scholar Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 4942.37 | 833.775 | 0.323666 | 0.309793 | 291.307 | 0.866634 | 2.2069 | 0.370053 | 0.00247628 | 40 | 8669.45ms | 4321 |
| simdjson (ondemand) | 2(Loss) | true | 4459.08 | 924.144 | 0.390877 | 0.235229 | 8351.02 | 0.945703 | 2.35316 | 0.347836 | 0.003304 | 640 | 8651.81ms | 4321 |

----
### Semantic Scholar Small Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2940.59 | 1118.88 | 0.347046 | 0.119675 | 4824.97 | 1.4031 | 3.84609 | 0.657101 | 0.00449819 | 320 | 8682.11ms | 3450 |
| simdjson (ondemand) | 2(Loss) | true | 2289.53 | 1437.05 | 0.406105 | 0.151286 | 166544 | 1.73962 | 5.14812 | 0.878553 | 0.00523956 | 4890 | 8765.1ms | 3450 |

----
### Semantic Scholar Small Sparse Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3277.68 | 1003.81 | 0.711095 | 0.153401 | 4076.15 | 1.27403 | 3.58087 | 0.598551 | 0.00361594 | 80 | 8702.72ms | 3450 |
| simdjson (ondemand) | 2(Loss) | true | 2464.4 | 1335.08 | 0.371614 | 0.79825 | 120368 | 1.63586 | 4.88725 | 0.821451 | 0.00465878 | 4890 | 8724.05ms | 3450 |

----
### Semantic Scholar Small Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3300.55 | 1248.53 | 0.436738 | 0.518164 | 9514.54 | 1.23779 | 3.37746 | 0.57371 | 0.00361534 | 320 | 8765.6ms | 4321 |
| simdjson (ondemand) | 2(Loss) | true | 2794.54 | 1474.6 | 1.04121 | 0.0161035 | 75435.9 | 1.44115 | 4.30201 | 0.718815 | 0.00439496 | 320 | 8736.29ms | 4321 |

----
### Semantic Scholar Small Sparse Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3563.81 | 1156.3 | 0.414585 | 0.171401 | 58831.1 | 1.14368 | 3.1657 | 0.526962 | 0.0029621 | 2560 | 8710.14ms | 4321 |
| simdjson (ondemand) | 2(Loss) | true | 2986.43 | 1379.85 | 0.412676 | 0.0109848 | 158559 | 1.34698 | 4.09373 | 0.673224 | 0.00389163 | 4890 | 8765.95ms | 4321 |

----
### Twitter Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1445.6 | 1905.9 | 0.275736 | 0.0664161 | 1104.71 | 2.7379 | 6.71443 | 1.23468 | 0.00513153 | 40 | 8812.48ms | 2889 |
| simdjson (ondemand) | 2(Loss) | true | 1256.42 | 2192.87 | 0.269333 | 0.0486189 | 1046.46 | 3.07619 | 8.10488 | 1.45275 | 0.00553825 | 30 | 8824.12ms | 2889 |

----
### Twitter Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1654.33 | 1665.42 | 0.370477 | 0.743538 | 1522.76 | 2.41215 | 6.12496 | 1.08584 | 0.00446521 | 40 | 8792.39ms | 2889 |
| simdjson (ondemand) | 2(Loss) | true | 1330.52 | 2070.75 | 0.285049 | 0.0608966 | 170374 | 2.93644 | 7.64002 | 1.3368 | 0.0057167 | 4890 | 8848.18ms | 2889 |

----
### Twitter Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1781.59 | 2038.4 | 0.294267 | 0.547703 | 175941 | 2.19243 | 5.65888 | 1.04123 | 0.00343159 | 4890 | 8827.04ms | 3808 |
| simdjson (ondemand) | 2(Loss) | true | 1596.73 | 2274.39 | 0.382363 | 0.187178 | 193608 | 2.42759 | 6.34928 | 1.1187 | 0.00439904 | 2560 | 8833.08ms | 3808 |

----
### Twitter Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2038.13 | 1781.82 | 0.769546 | 0.112994 | 120331 | 1.93175 | 5.21166 | 0.928309 | 0.00275079 | 640 | 8856.62ms | 3808 |
| simdjson (ondemand) | 2(Loss) | true | 1721.27 | 2109.84 | 0.245008 | 0.0550687 | 2137.71 | 2.26007 | 5.99659 | 1.03072 | 0.00475315 | 80 | 8900.23ms | 3808 |

----
### Twitter Small Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 524.617 | 5251.76 | 0.172732 | 0.0430622 | 6583.3 | 7.25207 | 25.1703 | 4.56179 | 0.0104015 | 80 | 9171.49ms | 2889 |
| simdjson (ondemand) | 2(Loss) | true | 249.724 | 11032.8 | 0.169149 | 0.07167 | 891563 | 14.8123 | 59.3039 | 10.7629 | 0.0351481 | 2560 | 9726.49ms | 2889 |

----
### Twitter Small Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 550.936 | 5000.88 | 0.162419 | 0.239445 | 21111.4 | 6.86894 | 24.5822 | 4.41225 | 0.00938257 | 320 | 9142.7ms | 2889 |
| simdjson (ondemand) | 2(Loss) | true | 251.929 | 10936.3 | 0.197855 | 0.748538 | 2.28951e+06 | 14.6404 | 58.8404 | 10.6462 | 0.0347454 | 4890 | 9699.41ms | 2889 |

----
### Twitter Small Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 632.719 | 5739.66 | 0.24994 | 0.384334 | 32927.9 | 5.92004 | 20.0378 | 3.65546 | 0.00910747 | 160 | 9227.87ms | 3808 |
| simdjson (ondemand) | 2(Loss) | true | 330.069 | 11002.5 | 0.270109 | 0.0408809 | 1.1305e+06 | 11.237 | 44.5977 | 8.078 | 0.0283363 | 1280 | 9714.73ms | 3808 |

----
### Twitter Small Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 670.987 | 5412.31 | 0.487052 | 0.00444608 | 222365 | 5.624 | 19.5917 | 3.54202 | 0.0080193 | 320 | 9180.41ms | 3808 |
| simdjson (ondemand) | 2(Loss) | true | 333.045 | 10904.2 | 0.169349 | 0.176828 | 872960 | 11.1088 | 44.2461 | 7.9895 | 0.0286334 | 2560 | 9703.29ms | 3808 |

----
### Twitter Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3633.03 | 758.367 | 0.371862 | 0.0922185 | 238.585 | 1.19022 | 2.28384 | 0.27172 | 0.00444214 | 30 | 8633.95ms | 2889 |
| simdjson (ondemand) | 2(Loss) | true | 3472.71 | 793.375 | 0.398858 | 0.019953 | 400.548 | 1.24144 | 2.57252 | 0.405331 | 0.00484597 | 40 | 8661.81ms | 2889 |

----
### Twitter Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 4030.38 | 683.6 | 0.236356 | 0.27717 | 78.3172 | 1.09709 | 2.20388 | 0.253375 | 0.00335756 | 30 | 8638.2ms | 2889 |
| simdjson (ondemand) | 2(Loss) | true | 3669.69 | 750.791 | 0.50794 | 0.555681 | 37230.8 | 1.17751 | 2.49706 | 0.388024 | 0.00418992 | 2560 | 8645.94ms | 2889 |

----
### Twitter Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 4559.29 | 796.525 | 0.194545 | 0.0679575 | 96.0506 | 0.944006 | 1.9614 | 0.229517 | 0.00340074 | 40 | 8647.72ms | 3808 |
| simdjson (ondemand) | 2(Loss) | true | 4280.64 | 848.375 | 0.413086 | 0.0520874 | 491.266 | 0.993389 | 2.15205 | 0.324055 | 0.00382747 | 40 | 8670.43ms | 3808 |

----
### Twitter Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 4965.61 | 731.349 | 0.596915 | 1.10788 | 48788.1 | 0.869038 | 1.90074 | 0.215599 | 0.00241094 | 2560 | 8715.8ms | 3808 |
| simdjson (ondemand) | 2(Loss) | true | 4656.11 | 779.962 | 0.162179 | 0.190351 | 256.011 | 0.928227 | 2.0948 | 0.310924 | 0.00334493 | 160 | 8667.39ms | 3808 |

----
### Twitter Small Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2670.83 | 1031.58 | 0.445282 | 0.00566762 | 103177 | 1.54423 | 3.892 | 0.508827 | 0.00485227 | 4890 | 8705.99ms | 2889 |
| simdjson (ondemand) | 2(Loss) | true | 2411.1 | 1142.7 | 0.357461 | 0.0759013 | 667.395 | 1.71092 | 4.62513 | 0.827968 | 0.00659398 | 40 | 8742.84ms | 2889 |

----
### Twitter Small Sparse Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2914.29 | 945.4 | 0.304213 | 0.0105787 | 330.862 | 1.44555 | 3.81239 | 0.490827 | 0.0038162 | 40 | 8714.83ms | 2889 |
| simdjson (ondemand) | 2(Loss) | true | 2458.38 | 1120.72 | 0.269413 | 0.348455 | 364.666 | 1.66221 | 4.55002 | 0.811007 | 0.00684493 | 40 | 8779.04ms | 2889 |

----
### Twitter Small Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3342.66 | 1086.44 | 0.291814 | 0.215592 | 49150.9 | 1.22595 | 3.15074 | 0.409403 | 0.00370552 | 4890 | 8730.87ms | 3808 |
| simdjson (ondemand) | 2(Loss) | true | 3021.12 | 1202.07 | 0.361451 | 0.328288 | 566.34 | 1.35695 | 3.71875 | 0.646271 | 0.00503326 | 30 | 8734.94ms | 3808 |

----
### Twitter Small Sparse Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3593.17 | 1010.69 | 0.313143 | 0.584228 | 25642.8 | 1.15637 | 3.09034 | 0.395746 | 0.00288948 | 2560 | 8717.04ms | 3808 |
| simdjson (ondemand) | 2(Loss) | true | 3156.37 | 1150.56 | 0.442515 | 0.475812 | 126760 | 1.28767 | 3.66177 | 0.633404 | 0.0043745 | 4890 | 8748.84ms | 3808 |

----
### Update Center Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1606.4 | 2705.36 | 0.26611 | 0.233075 | 253444 | 2.39067 | 7.09721 | 1.38732 | 0.0035915 | 4890 | 8884.15ms | 4557 |
| simdjson (ondemand) | 2(Loss) | true | 1446.93 | 3003.53 | 0.217307 | 0.330004 | 208316 | 2.65223 | 7.8431 | 1.45754 | 0.00534183 | 4890 | 8879.71ms | 4557 |

----
### Update Center Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2015.72 | 2156 | 0.184629 | 0.335144 | 5070.48 | 1.94746 | 5.84485 | 1.09392 | 0.0033705 | 320 | 8857.5ms | 4557 |
| simdjson (ondemand) | 2(Loss) | true | 1629.96 | 2666.26 | 0.218571 | 0.00703182 | 2716.96 | 2.38684 | 7.27738 | 1.30941 | 0.00476739 | 80 | 8825.7ms | 4557 |

----
### Update Center Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1727.53 | 2932.47 | 0.395176 | 0.389502 | 4028.74 | 2.24606 | 6.35843 | 1.22628 | 0.00344503 | 30 | 8945.01ms | 5312 |
| simdjson (ondemand) | 2(Loss) | true | 1685 | 3006.48 | 0.114842 | 0.506838 | 3814.75 | 2.29616 | 6.84413 | 1.26167 | 0.00492576 | 320 | 8930.91ms | 5312 |

----
### Update Center Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2067.63 | 2450.1 | 0.231086 | 0.127463 | 156757 | 1.87464 | 5.38385 | 0.994918 | 0.00298025 | 4890 | 8918.38ms | 5312 |
| simdjson (ondemand) | 2(Loss) | true | 1813.52 | 2793.41 | 0.260977 | 0.239245 | 259887 | 2.11679 | 6.31025 | 1.12481 | 0.00481789 | 4890 | 8926.06ms | 5312 |

----
### Update Center Small Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1129.08 | 3849.05 | 0.578815 | 0.00466814 | 317663 | 3.35406 | 11.7834 | 2.30173 | 0.00456921 | 640 | 8972.61ms | 4557 |
| simdjson (ondemand) | 2(Loss) | true | 748.437 | 5806.63 | 0.154085 | 0.0942206 | 391450 | 5.00191 | 19.5311 | 3.60259 | 0.00615534 | 4890 | 9181.29ms | 4557 |

----
### Update Center Small Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1262.22 | 3443.05 | 0.25027 | 0.0138473 | 363090 | 3.00017 | 10.5883 | 2.01997 | 0.00395688 | 4890 | 8986.2ms | 4557 |
| simdjson (ondemand) | 2(Loss) | true | 803.532 | 5408.49 | 0.192386 | 0.419332 | 17322.7 | 4.71717 | 18.9954 | 3.46061 | 0.00575351 | 160 | 9208.31ms | 4557 |

----
### Update Center Small Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1174.44 | 4313.47 | 0.198279 | 0.235572 | 357695 | 3.21414 | 10.9145 | 2.15211 | 0.00369272 | 4890 | 9038.41ms | 5312 |
| simdjson (ondemand) | 2(Loss) | true | 877.344 | 5774.15 | 0.155442 | 0.470572 | 6444.69 | 4.32597 | 16.8483 | 3.09657 | 0.0061747 | 80 | 9190.49ms | 5312 |

----
### Update Center Small Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1329.87 | 3809.35 | 0.19781 | 0.103897 | 277656 | 2.86251 | 9.89194 | 1.91115 | 0.00315718 | 4890 | 9020ms | 5312 |
| simdjson (ondemand) | 2(Loss) | true | 933.197 | 5428.56 | 0.179153 | 0.194195 | 7566.73 | 4.06286 | 16.3635 | 2.96969 | 0.0053558 | 80 | 9206.26ms | 5312 |

----
### Update Center Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 4828.91 | 899.975 | 0.456277 | 0.104061 | 2697.97 | 0.873609 | 1.7878 | 0.27957 | 0.00329438 | 160 | 8685.42ms | 4557 |
| simdjson (ondemand) | 2(Loss) | true | 3991.53 | 1088.78 | 0.19608 | 0.353074 | 5833.84 | 1.03543 | 2.19728 | 0.337722 | 0.00415244 | 1280 | 8754.68ms | 4557 |

----
### Update Center Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 5491.19 | 791.431 | 0.236099 | 1.01583 | 17073.5 | 0.780727 | 1.69761 | 0.256748 | 0.00219483 | 4890 | 8688.94ms | 4557 |
| simdjson (ondemand) | 2(Loss) | true | 4408.01 | 985.909 | 0.465172 | 0.625655 | 102851 | 0.938861 | 2.10687 | 0.3149 | 0.00327221 | 4890 | 8718.69ms | 4557 |

----
### Update Center Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 5109.95 | 991.384 | 0.433101 | 0.554135 | 90151.1 | 0.808402 | 1.7148 | 0.269202 | 0.00282591 | 4890 | 8695.99ms | 5312 |
| simdjson (ondemand) | 2(Loss) | true | 4403.55 | 1150.42 | 0.639623 | 1.07017 | 264769 | 0.910378 | 1.99172 | 0.298005 | 0.00347656 | 4890 | 8770.06ms | 5312 |

----
### Update Center Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 5899.13 | 858.756 | 0.939459 | 0.131905 | 20827.9 | 0.719217 | 1.63742 | 0.249623 | 0.00188488 | 320 | 8737.69ms | 5312 |
| simdjson (ondemand) | 2(Loss) | true | 5163.33 | 981.133 | 0.29454 | 0.432988 | 250.533 | 0.81474 | 1.91416 | 0.278426 | 0.002874 | 30 | 8697.69ms | 5312 |

----
### Update Center Small Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 4116.89 | 1055.62 | 0.371528 | 0.318697 | 615.266 | 1.00829 | 2.40882 | 0.406847 | 0.00347817 | 40 | 8717.48ms | 4557 |
| simdjson (ondemand) | 2(Loss) | true | 3502.42 | 1240.83 | 0.55216 | 0.386015 | 1877.64 | 1.14951 | 2.77705 | 0.44898 | 0.0040926 | 40 | 8774.02ms | 4557 |

----
### Update Center Small Sparse Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 4612.03 | 942.296 | 0.361512 | 0.179322 | 56745 | 0.903186 | 2.31864 | 0.384026 | 0.00219631 | 4890 | 8744.9ms | 4557 |
| simdjson (ondemand) | 2(Loss) | true | 3809.1 | 1140.92 | 0.333208 | 0.210484 | 70673.1 | 1.06978 | 2.68664 | 0.426159 | 0.00327436 | 4890 | 8757.06ms | 4557 |

----
### Update Center Small Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 4337.16 | 1168.03 | 0.478119 | 0.391795 | 152506 | 0.9341 | 2.25716 | 0.371424 | 0.00282918 | 4890 | 8798.62ms | 5312 |
| simdjson (ondemand) | 2(Loss) | true | 3767.5 | 1344.64 | 0.328565 | 0.256798 | 95446.5 | 1.07089 | 2.55723 | 0.406251 | 0.00348903 | 4890 | 8705.47ms | 5312 |

----
### Update Center Small Sparse Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 5062.04 | 1000.77 | 0.259849 | 0.183529 | 202.875 | 0.829355 | 2.17978 | 0.351845 | 0.00188253 | 30 | 8723.19ms | 5312 |
| simdjson (ondemand) | 2(Loss) | true | 4303.08 | 1177.28 | 0.710883 | 0.0244267 | 89653 | 0.944971 | 2.43185 | 0.377259 | 0.00273658 | 1280 | 8747.09ms | 5312 |

----
### Amazon Cellphones Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Amazon%20Cellphones%20Test%20%28NDJSON%29.ndjson):

<p align="left"><a href="./graphs/Linux-Clang/Amazon%20Cellphones%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Amazon%20Cellphones%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3872.73 | 68378 | 0.0771487 | 0.103297 | 7.12411e+06 | 0.945939 | 3.51755 | 0.597966 | 0.00293065 | 2560 | 7949.19ms | 277673 |
| simdjson (ondemand) | 2(Loss) | true | 3299.11 | 80267 | 0.148871 | 0.093272 | 1.82769e+07 | 1.10871 | 3.8125 | 0.72643 | 0.00303286 | 1280 | 8496.44ms | 277673 |

----
### Large Amazon Cellphones Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Amazon%20Cellphones%20Test%20%28NDJSON%29.ndjson):

<p align="left"><a href="./graphs/Linux-Clang/Large%20Amazon%20Cellphones%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Large%20Amazon%20Cellphones%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3507.24 | 2.8683e+06 | 0.21189 | 0.105225 | 1.10813e+09 | 1.03718 | 3.51446 | 0.597464 | 0.00540686 | 30 | 9219.5ms | 10548466 |
| simdjson (ondemand) | 2(Loss) | true | 2950.43 | 3.4096e+06 | 0.124663 | 0.234057 | 1.44536e+09 | 1.23471 | 3.80869 | 0.725963 | 0.00700253 | 80 | 5297.81ms | 10548466 |

----
### Stream Formats Small Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Stream%20Formats%20Small%20Test%20%28NDJSON%29.ndjson):

<p align="left"><a href="./graphs/Linux-Clang/Stream%20Formats%20Small%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Stream%20Formats%20Small%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3272.28 | 4.66381e+06 | 0.220652 | 0.0758971 | 4.23601e+09 | 1.10909 | 5.88452 | 0.835754 | 0.000594815 | 40 | 7146.6ms | 16002592 |
| simdjson (ondemand) | 2(Loss) | true | 3000.68 | 5.08594e+06 | 0.0841502 | 0.126423 | 7.32677e+08 | 1.21011 | 6.44346 | 1.14866 | 0.000475818 | 40 | 7823.27ms | 16002592 |

----
### Stream Formats Small Test (Comma-Separated) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Stream%20Formats%20Small%20Test%20%28Comma-Separated%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Stream%20Formats%20Small%20Test%20%28Comma-Separated%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Stream%20Formats%20Small%20Test%20%28Comma-Separated%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3575.94 | 4.26777e+06 | 0.108975 | 0.00424987 | 6.48904e+08 | 1.01386 | 5.57944 | 1.14319 | 0.000512127 | 30 | 6607.32ms | 16002591 |
| simdjson (ondemand) | 2(Loss) | true | 1624.61 | 9.39379e+06 | 0.189337 | 0.27515 | 9.49018e+09 | 2.23331 | 10.5693 | 2.00834 | 0.000491295 | 30 | 6668.43ms | 16002591 |

----
### Stream Formats Large Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Stream%20Formats%20Large%20Test%20%28NDJSON%29.ndjson):

<p align="left"><a href="./graphs/Linux-Clang/Stream%20Formats%20Large%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Stream%20Formats%20Large%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (ondemand) | 1(Win) | true | 17194.5 | 898355 | 0.211222 | 0.0769804 | 1.44023e+08 | 0.211963 | 0.771647 | 0.0732379 | 0.000268791 | 40 | 6314.91ms | 16197086 |
| Jsonifier (generic) | 2(Loss) | true | 16693.2 | 925334 | 0.0927169 | 0.195579 | 2.3554e+08 | 0.217434 | 0.72567 | 0.0466473 | 3.68205e-05 | 320 | 6473.04ms | 16197086 |

----
### Stream Formats Large Test (Comma-Separated) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Stream%20Formats%20Large%20Test%20%28Comma-Separated%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Stream%20Formats%20Large%20Test%20%28Comma-Separated%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Stream%20Formats%20Large%20Test%20%28Comma-Separated%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 16712.5 | 924265 | 0.149226 | 0.0770394 | 1.52184e+08 | 0.216666 | 0.720328 | 0.0516823 | 3.21493e-05 | 80 | 6453.86ms | 16197085 |
| simdjson (ondemand) | 2(Loss) | true | 15817.1 | 976584 | 0.0922108 | 0.110246 | 1.29749e+08 | 0.229374 | 0.83994 | 0.0874735 | 0.000275823 | 160 | 6813.14ms | 16197085 |

----
### Apache Builds Stream Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Stream%20Test%20%28NDJSON%29.ndjson):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Stream%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Stream%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1654.72 | 2.42753e+06 | 0.123932 | 0.193937 | 7.24072e+08 | 2.19158 | 9.72503 | 1.88972 | 0.00673609 | 80 | 5043.85ms | 4212000 |
| simdjson (ondemand) | 2(Loss) | true | 1229.42 | 3.2673e+06 | 0.152012 | 0.0556569 | 7.40045e+08 | 2.97075 | 11.7826 | 2.29637 | 0.00867096 | 30 | 6350.65ms | 4212000 |

----
### Apache Builds Stream Test (Comma-Separated) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Stream%20Test%20%28Comma-Separated%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Stream%20Test%20%28Comma-Separated%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Stream%20Test%20%28Comma-Separated%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1541.05 | 2.60658e+06 | 0.124743 | 0.136109 | 4.229e+08 | 2.34932 | 10.6225 | 2.10472 | 0.00706533 | 40 | 5293.14ms | 4211999 |
| simdjson (ondemand) | 2(Loss) | true | 1051.84 | 3.8189e+06 | 0.19977 | 0.0416448 | 1.74605e+09 | 3.46149 | 13.8397 | 2.72653 | 0.00863371 | 30 | 7134.2ms | 4211999 |

----
### Apache Builds Stream Reverse Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Stream%20Test%20%28NDJSON%29.ndjson):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Stream%20Reverse%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Stream%20Reverse%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1239.93 | 3.2396e+06 | 0.201576 | 0.252653 | 1.27933e+09 | 2.92839 | 13.7643 | 2.64711 | 0.00744336 | 30 | 6275.01ms | 4212000 |
| simdjson (ondemand) | 2(Loss) | true | 1012.84 | 3.96596e+06 | 0.344878 | 0.343165 | 1.49664e+10 | 3.58733 | 14.6618 | 2.81053 | 0.00891803 | 80 | 7420.49ms | 4212000 |

----
### Apache Builds Stream Reverse Test (Comma-Separated) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Stream%20Test%20%28Comma-Separated%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Stream%20Reverse%20Test%20%28Comma-Separated%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Stream%20Reverse%20Test%20%28Comma-Separated%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1248.66 | 3.21696e+06 | 0.0939811 | 0.212831 | 7.31242e+08 | 2.92252 | 13.5679 | 2.78732 | 0.00724127 | 80 | 6190.95ms | 4211999 |
| simdjson (ondemand) | 2(Loss) | true | 886.416 | 4.53159e+06 | 0.19284 | 0.233686 | 6.10919e+09 | 4.11644 | 16.7184 | 3.24059 | 0.00890385 | 80 | 8273.05ms | 4211999 |

----
### CitmCatalog Stream Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Stream%20Test%20%28NDJSON%29.ndjson):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Stream%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Stream%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1258.35 | 3.4295e+06 | 0.111725 | 0.143794 | 1.1745e+09 | 2.88178 | 13.9493 | 2.4778 | 0.00697986 | 80 | 5806.3ms | 4525120 |
| simdjson (ondemand) | 2(Loss) | true | 1163.72 | 3.70836e+06 | 0.104688 | 0.260043 | 1.20573e+09 | 3.13124 | 14.5024 | 2.45969 | 0.00802659 | 80 | 6250.83ms | 4525120 |

----
### CitmCatalog Stream Test (Comma-Separated) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Stream%20Test%20%28Comma-Separated%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Stream%20Test%20%28Comma-Separated%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Stream%20Test%20%28Comma-Separated%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1077.87 | 4.00373e+06 | 0.10315 | 0.18304 | 1.36445e+09 | 3.38781 | 16.1716 | 3.03173 | 0.00763556 | 80 | 6694.81ms | 4525119 |
| simdjson (ondemand) | 2(Loss) | true | 839.858 | 5.13836e+06 | 0.118752 | 0.0936012 | 1.48933e+09 | 4.34144 | 19.0365 | 3.39839 | 0.0109697 | 40 | 8406.82ms | 4525119 |

----
### CitmCatalog Stream Reverse Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Stream%20Test%20%28NDJSON%29.ndjson):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Stream%20Reverse%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Stream%20Reverse%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 587.204 | 7.34922e+06 | 0.0727019 | 0.323536 | 1.14191e+09 | 6.19424 | 30.7327 | 5.56079 | 0.0132953 | 40 | 5507.94ms | 4525120 |
| simdjson (ondemand) | 2(Loss) | true | 477.006 | 9.04704e+06 | 0.0960422 | 0.13976 | 2.26495e+09 | 7.6508 | 39.9204 | 7.91751 | 0.0177054 | 30 | 6704.14ms | 4525120 |

----
### CitmCatalog Stream Reverse Test (Comma-Separated) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Stream%20Test%20%28Comma-Separated%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Stream%20Reverse%20Test%20%28Comma-Separated%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Stream%20Reverse%20Test%20%28Comma-Separated%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 590.131 | 7.31277e+06 | 0.0885927 | 0.394112 | 1.67888e+09 | 6.18006 | 30.6439 | 5.97295 | 0.0131817 | 40 | 5449.21ms | 4525119 |
| simdjson (ondemand) | 2(Loss) | true | 409.045 | 1.05502e+07 | 0.12891 | 0.167009 | 7.39865e+09 | 8.89268 | 44.4549 | 8.8563 | 0.0208277 | 40 | 7762.44ms | 4525119 |

----
### Google Maps Response Stream Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Stream%20Test%20%28NDJSON%29.ndjson):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Stream%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Stream%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1017.55 | 3.93923e+06 | 0.066442 | 0.14996 | 5.48022e+08 | 3.58206 | 15.0514 | 2.94673 | 0.0163708 | 80 | 6589.69ms | 4203059 |
| simdjson (ondemand) | 2(Loss) | true | 834.332 | 4.80426e+06 | 0.169428 | 0.0589979 | 5.30045e+09 | 4.37079 | 17.2019 | 3.33531 | 0.0189197 | 80 | 7855.4ms | 4203059 |

----
### Google Maps Response Stream Test (Comma-Separated) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Stream%20Test%20%28Comma-Separated%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Stream%20Test%20%28Comma-Separated%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Stream%20Test%20%28Comma-Separated%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 884.003 | 4.53432e+06 | 0.0927359 | 0.0142978 | 7.0726e+08 | 4.12526 | 17.1898 | 3.48182 | 0.017356 | 40 | 7470.32ms | 4203058 |
| simdjson (ondemand) | 2(Loss) | true | 671.465 | 5.96956e+06 | 0.168956 | 0.0259495 | 4.06903e+09 | 5.42608 | 21.4849 | 4.21868 | 0.0201096 | 40 | 9627.21ms | 4203058 |

----
### Google Maps Response Stream Reverse Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Stream%20Test%20%28NDJSON%29.ndjson):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Stream%20Reverse%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Stream%20Reverse%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 644.624 | 6.21812e+06 | 0.0965328 | 0.0313067 | 1.44121e+09 | 5.65449 | 25.714 | 4.93821 | 0.0221636 | 40 | 10010.6ms | 4203059 |
| simdjson (ondemand) | 2(Loss) | true | 606.932 | 6.60428e+06 | 0.153296 | 0.0278611 | 8.19973e+09 | 5.98804 | 25.188 | 4.89009 | 0.0228332 | 80 | 10603.8ms | 4203059 |

----
### Google Maps Response Stream Reverse Test (Comma-Separated) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Stream%20Test%20%28Comma-Separated%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Stream%20Reverse%20Test%20%28Comma-Separated%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Stream%20Reverse%20Test%20%28Comma-Separated%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 583.65 | 6.86773e+06 | 0.146448 | 0.0671179 | 4.04625e+09 | 6.2399 | 27.851 | 5.47281 | 0.0230762 | 40 | 5131.92ms | 4203058 |
| simdjson (ondemand) | 2(Loss) | true | 519.635 | 7.71378e+06 | 0.160343 | 0.226688 | 6.1192e+09 | 7.01087 | 29.47 | 5.77325 | 0.0239168 | 40 | 5725.73ms | 4203058 |

----
### Instruments Stream Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Stream%20Test%20%28NDJSON%29.ndjson):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Stream%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Stream%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1703.98 | 2.34924e+06 | 0.139811 | 0.0307447 | 8.63036e+08 | 2.12433 | 11.681 | 2.38269 | 0.000361474 | 80 | 8153.12ms | 4197496 |
| simdjson (ondemand) | 2(Loss) | true | 1260.33 | 3.1762e+06 | 0.0992156 | 0.134935 | 7.94447e+08 | 2.8694 | 15.2726 | 2.48305 | 0.000802023 | 80 | 5201.32ms | 4197496 |

----
### Instruments Stream Test (Comma-Separated) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Stream%20Test%20%28Comma-Separated%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Stream%20Test%20%28Comma-Separated%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Stream%20Test%20%28Comma-Separated%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1405.72 | 2.84767e+06 | 0.144135 | 0.637565 | 2.6955e+09 | 2.59089 | 13.8981 | 2.91669 | 0.000681771 | 160 | 9689.39ms | 4197495 |
| simdjson (ondemand) | 2(Loss) | true | 918.08 | 4.36024e+06 | 0.100701 | 0.341476 | 5.78373e+08 | 3.9633 | 19.9883 | 3.46717 | 0.00102702 | 30 | 6998.45ms | 4197495 |

----
### Instruments Stream Reverse Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Stream%20Test%20%28NDJSON%29.ndjson):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Stream%20Reverse%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Stream%20Reverse%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 886.018 | 4.51802e+06 | 0.139289 | 0.0536836 | 1.18809e+09 | 4.11535 | 23.6768 | 4.67453 | 0.000924861 | 30 | 7206.82ms | 4197496 |
| simdjson (ondemand) | 2(Loss) | true | 654.889 | 6.11255e+06 | 0.428911 | 0.0719052 | 2.74941e+10 | 5.56305 | 29.8255 | 4.95137 | 0.00155383 | 40 | 9543.05ms | 4197496 |

----
### Instruments Stream Reverse Test (Comma-Separated) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Stream%20Test%20%28Comma-Separated%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Stream%20Reverse%20Test%20%28Comma-Separated%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Stream%20Reverse%20Test%20%28Comma-Separated%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 882.883 | 4.53406e+06 | 0.599816 | 0.472131 | 2.95849e+10 | 4.10441 | 23.4246 | 5.0466 | 0.00104608 | 40 | 7182.26ms | 4197495 |
| simdjson (ondemand) | 2(Loss) | true | 547.306 | 7.31409e+06 | 0.345982 | 0.0843543 | 2.56145e+10 | 6.66442 | 34.5411 | 5.93546 | 0.00175967 | 40 | 5302.68ms | 4197495 |

----
### Semantic Scholar Stream Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Stream%20Test%20%28NDJSON%29.ndjson):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Stream%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Stream%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1565.69 | 5.23123e+06 | 0.0994934 | 0.0199408 | 1.08357e+09 | 2.32899 | 7.6703 | 1.4118 | 0.0141753 | 40 | 5098.26ms | 8588349 |
| simdjson (ondemand) | 2(Loss) | true | 1462.97 | 5.59853e+06 | 0.0942887 | 0.0821332 | 1.11462e+09 | 2.49208 | 8.38492 | 1.55548 | 0.0159375 | 40 | 5330.25ms | 8588349 |

----
### Semantic Scholar Stream Test (Comma-Separated) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Stream%20Test%20%28Comma-Separated%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Stream%20Test%20%28Comma-Separated%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Stream%20Test%20%28Comma-Separated%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1451.84 | 5.64144e+06 | 0.137552 | 0.039075 | 1.80648e+09 | 2.51274 | 8.3189 | 1.57379 | 0.014961 | 30 | 5368.89ms | 8588348 |
| simdjson (ondemand) | 2(Loss) | true | 1256.24 | 6.51985e+06 | 0.139177 | 0.176557 | 3.29361e+09 | 2.89591 | 9.70392 | 1.83112 | 0.0184117 | 40 | 6003.46ms | 8588348 |

----
### Semantic Scholar Stream Reverse Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Stream%20Test%20%28NDJSON%29.ndjson):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Stream%20Reverse%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Stream%20Reverse%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 850.204 | 9.63355e+06 | 0.0968063 | 0.312901 | 3.47888e+09 | 4.27075 | 14.6548 | 2.72872 | 0.0219506 | 40 | 8140.48ms | 8588349 |
| simdjson (ondemand) | 2(Loss) | true | 464.261 | 1.7642e+07 | 0.197686 | 0.570621 | 3.64896e+10 | 7.86757 | 26.2664 | 4.85942 | 0.0547906 | 30 | 5972.32ms | 8588349 |

----
### Semantic Scholar Stream Reverse Test (Comma-Separated) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Stream%20Test%20%28Comma-Separated%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Stream%20Reverse%20Test%20%28Comma-Separated%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Stream%20Reverse%20Test%20%28Comma-Separated%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 863.166 | 9.48889e+06 | 0.0808305 | 0.532244 | 1.76483e+09 | 4.22889 | 14.6215 | 2.84707 | 0.0216602 | 30 | 8038.42ms | 8588348 |
| simdjson (ondemand) | 2(Loss) | true | 430.799 | 1.90123e+07 | 0.23222 | 1.79624 | 5.84776e+10 | 8.44231 | 27.5855 | 5.13521 | 0.0581188 | 30 | 6264.43ms | 8588348 |

----
### Twitter Stream Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Stream%20Test%20%28NDJSON%29.ndjson):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Stream%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Stream%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2711.08 | 1.4771e+06 | 0.0972068 | 0.0641391 | 3.29864e+08 | 1.3444 | 4.85599 | 0.890001 | 0.00455571 | 160 | 5685.56ms | 4199076 |
| simdjson (ondemand) | 2(Loss) | true | 2399.14 | 1.66916e+06 | 0.103705 | 0.504287 | 2.39709e+08 | 1.51405 | 5.39946 | 0.945784 | 0.00512626 | 80 | 6227.38ms | 4199076 |

----
### Twitter Stream Test (Comma-Separated) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Stream%20Test%20%28Comma-Separated%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Stream%20Test%20%28Comma-Separated%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Stream%20Test%20%28Comma-Separated%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2383.43 | 1.68016e+06 | 0.160775 | 0.300157 | 2.18908e+08 | 1.52542 | 5.79594 | 1.12437 | 0.00483433 | 30 | 6298.59ms | 4199075 |
| simdjson (ondemand) | 2(Loss) | true | 1783.04 | 2.24591e+06 | 0.10199 | 0.135385 | 4.19751e+08 | 2.04109 | 7.26358 | 1.33234 | 0.00804691 | 80 | 8031.95ms | 4199075 |

----
### Twitter Stream Reverse Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Stream%20Test%20%28NDJSON%29.ndjson):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Stream%20Reverse%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Stream%20Reverse%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 774.47 | 5.1707e+06 | 0.0732975 | 0.0562707 | 1.14912e+09 | 4.71055 | 18.6486 | 3.38075 | 0.0109887 | 80 | 8351.39ms | 4199076 |
| simdjson (ondemand) | 2(Loss) | true | 336.255 | 1.19093e+07 | 0.117424 | 0.484461 | 5.86682e+09 | 10.8723 | 46.6358 | 8.88772 | 0.0440803 | 30 | 8601.24ms | 4199076 |

----
### Twitter Stream Reverse Test (Comma-Separated) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Stream%20Test%20%28Comma-Separated%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Stream%20Reverse%20Test%20%28Comma-Separated%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Stream%20Reverse%20Test%20%28Comma-Separated%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 778.023 | 5.14708e+06 | 0.125898 | 0.047339 | 1.25973e+09 | 4.68431 | 18.6169 | 3.55596 | 0.0107529 | 30 | 8285.15ms | 4199075 |
| simdjson (ondemand) | 2(Loss) | true | 323.939 | 1.2362e+07 | 0.148068 | 0.120151 | 1.34018e+10 | 11.3183 | 48.4998 | 9.27428 | 0.0476836 | 40 | 8924.54ms | 4199075 |

----
### Update Center Stream Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Stream%20Test%20%28NDJSON%29.ndjson):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Stream%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Stream%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1053.42 | 4.23798e+06 | 0.0657502 | 0.0940486 | 6.21157e+08 | 3.46146 | 11.0816 | 2.17232 | 0.0206906 | 80 | 8060.96ms | 4681224 |
| simdjson (ondemand) | 2(Loss) | true | 942.699 | 4.73572e+06 | 0.203321 | 0.123747 | 3.70849e+09 | 3.86917 | 12.9013 | 2.45106 | 0.0209011 | 40 | 8850.3ms | 4681224 |

----
### Update Center Stream Test (Comma-Separated) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Stream%20Test%20%28Comma-Separated%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Stream%20Test%20%28Comma-Separated%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Stream%20Test%20%28Comma-Separated%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1003.51 | 4.44874e+06 | 0.0861133 | 0.106254 | 1.1741e+09 | 3.62912 | 12.0047 | 2.40278 | 0.0218468 | 80 | 8363.74ms | 4681223 |
| simdjson (ondemand) | 2(Loss) | true | 818.136 | 5.45675e+06 | 0.18008 | 0.110036 | 2.89681e+09 | 4.46254 | 14.7822 | 2.843 | 0.0249075 | 30 | 9948.94ms | 4681223 |

----
### Update Center Stream Reverse Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Stream%20Test%20%28NDJSON%29.ndjson):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Stream%20Reverse%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Stream%20Reverse%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 684.7 | 6.52018e+06 | 0.128561 | 0.0714822 | 2.10795e+09 | 5.32002 | 19.7241 | 3.94589 | 0.0225586 | 30 | 5407.77ms | 4681224 |
| simdjson (ondemand) | 2(Loss) | true | 366.209 | 1.21907e+07 | 0.101818 | 0.0360384 | 4.62205e+09 | 9.98487 | 32.6342 | 5.97559 | 0.0727406 | 30 | 9386.93ms | 4681224 |

----
### Update Center Stream Reverse Test (Comma-Separated) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Stream%20Test%20%28Comma-Separated%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Stream%20Reverse%20Test%20%28Comma-Separated%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Stream%20Reverse%20Test%20%28Comma-Separated%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 689.958 | 6.47049e+06 | 0.142525 | 0.1164 | 2.55138e+09 | 5.26825 | 19.6581 | 4.11326 | 0.0219485 | 30 | 5376.62ms | 4681223 |
| simdjson (ondemand) | 2(Loss) | true | 345.272 | 1.293e+07 | 0.119626 | 0.0242011 | 9.57e+09 | 10.5981 | 34.515 | 6.3675 | 0.0772029 | 40 | 9927.74ms | 4681223 |
