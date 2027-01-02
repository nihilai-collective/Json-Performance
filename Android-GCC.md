# Json-Performance: Generic Parsing & Streaming vs simdjson On Demand (SVE2, Pixel 10)
Just a bit of performance profiling of some JSON libraries (compiled and run on Android 16 using the GCC 16.2.0 compiler).  

Latest results: (Jan 01, 2027)
#### Here are the commits we used:
----
| Jsonifier (Generic): [951e1d3](https://github.com/nihilai-collective/Jsonifier/commit/951e1d3)  
| simdjson: [e14847559](https://github.com/simdjson/simdjson/commit/e14847559)  

#### How We Benchmarked & What We Tested

| Library | Active Implementation |
| :--- | :--- |
| **Jsonifier (generic)** | `SVE2` |
| **simdjson (ondemand)** | `arm64` |

> SIMD paths above are whatever each library picked at build/run time on this box.

> **Sampling (Google Tensor G5 (Cortex-X4)-SVE2):**  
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
*Generated with BenchmarkSuite commit: [32342cd](https://github.com/nihilai-collective/benchmarksuite/commit/32342cd)*

----
### Bool Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Android-GCC/Bool%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Bool%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) DID NOT CONVERGE | 517.67 | 0.40022 | 5648.69ms | 477723 | 80 | 9.92509e+08 | 880083 | 2.81038 | -(Win) | false |
| simdjson (ondemand) | 455.798 | 0.541463 | 6336.5ms | 477723 | 80 | 2.34334e+09 | 999548 | 0.148318 | 2(Loss) | true |

----
### Double Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Android-GCC/Double%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Double%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 550.477 | 0.0845775 | 7668.38ms | 1427089 | 80 | 3.49803e+08 | 2.47236e+06 | 0.0261969 | 1(Win) | true |
| simdjson (ondemand) | 372.307 | 0.122936 | 5487.35ms | 1427089 | 80 | 1.61565e+09 | 3.65553e+06 | 0.0790136 | 2(Loss) | true |

----
### Int64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Android-GCC/Int64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Int64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 355.647 | 0.174134 | 8482.14ms | 501648 | 320 | 1.75581e+09 | 1.34518e+06 | 0.155736 | 1(Win) | true |
| simdjson (ondemand) | 217.599 | 0.198459 | 6807.48ms | 501648 | 160 | 3.04612e+09 | 2.19858e+06 | 0.263876 | 2(Loss) | true |

----
### String Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Android-GCC/String%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/String%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1073.23 | 0.311234 | 8166.85ms | 6127099 | 40 | 1.14857e+10 | 5.44454e+06 | 0.141575 | 1(Win) | true |
| simdjson (ondemand) | 937.569 | 0.0853825 | 9381.49ms | 6127099 | 80 | 2.26533e+09 | 6.23235e+06 | 0.0431292 | 2(Loss) | true |

----
### String Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Android-GCC/String%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/String%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1927.63 | 0.0920516 | 9390.34ms | 6127099 | 160 | 1.24579e+09 | 3.03131e+06 | 0.0125986 | 1(Win) | true |
| simdjson (ondemand) | 959.992 | 0.354215 | 9136.21ms | 6127099 | 40 | 1.85939e+10 | 6.08678e+06 | 0.553181 | 2(Loss) | true |

----
### Uint64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Android-GCC/Uint64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Uint64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 366.916 | 0.171593 | 8211.85ms | 501973 | 160 | 8.01946e+08 | 1.30471e+06 | 0.0498368 | 1(Win) | true |
| simdjson (ondemand) | 229.224 | 0.183959 | 6481.95ms | 501973 | 160 | 2.36157e+09 | 2.08843e+06 | 0.0636314 | 2(Loss) | true |

----
### Apache Builds Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 954.39 | 0.071896 | 9589.04ms | 94653 | 2560 | 1.18377e+07 | 94582 | 0.00644282 | 1(Win) | true |
| simdjson (ondemand) | 910.476 | 0.0549763 | 5063.91ms | 94653 | 2560 | 7.60541e+06 | 99143.9 | 0.0286567 | 2(Loss) | true |

----
### Apache Builds Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Apache%20Builds%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Apache%20Builds%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1304.48 | 0.0931281 | 8756.59ms | 94653 | 1280 | 5.31572e+06 | 69198.3 | 0.0259772 | 1(Win) | true |
| simdjson (ondemand) | 1198.01 | 0.063741 | 9333.39ms | 94653 | 320 | 738133 | 75348.3 | 0.000501838 | 2(Loss) | true |

----
### Apache Builds Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1187.95 | 0.0743263 | 5103.31ms | 124597 | 2560 | 1.41496e+07 | 100025 | 0.0266316 | 1(Win) | true |
| simdjson (ondemand) | 1167.04 | 0.152861 | 5237.16ms | 124597 | 160 | 3.87572e+06 | 101817 | 0.00985934 | 2(Loss) | true |

----
### Apache Builds Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1581.76 | 0.0687873 | 9333.11ms | 124597 | 1280 | 3.41792e+06 | 75122.1 | 0.0386097 | 1(Win) | true |
| simdjson (ondemand) | 1507.65 | 0.0275902 | 9683.62ms | 124597 | 4890 | 2.31226e+06 | 78814.9 | 0.0169565 | 2(Loss) | true |

----
### Apache Builds Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Apache%20Builds%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Apache%20Builds%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 717.215 | 0.0771354 | 6418.96ms | 94653 | 1280 | 1.20639e+07 | 125859 | 0.093076 | 1(Win) | true |
| simdjson (ondemand) | 490.718 | 0.0421974 | 9386.89ms | 94653 | 2560 | 1.54247e+07 | 183951 | 0.00467771 | 2(Loss) | true |

----
### Apache Builds Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Apache%20Builds%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Apache%20Builds%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 927.084 | 0.0276097 | 5911.57ms | 94653 | 2560 | 1.85009e+06 | 97367.8 | 0.00658508 | 1(Win) | true |
| simdjson (ondemand) | 566.196 | 0.0276169 | 9051.45ms | 94653 | 1280 | 2.48139e+06 | 159429 | 0.0933893 | 2(Loss) | true |

----
### Apache Builds Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Apache%20Builds%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Apache%20Builds%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 935.541 | 0.0787816 | 6498.56ms | 124597 | 1280 | 1.28159e+07 | 127012 | 0.0482298 | 1(Win) | true |
| simdjson (ondemand) | 637.619 | 0.118321 | 9518.63ms | 124597 | 320 | 1.55584e+07 | 186357 | 0.0190245 | 2(Loss) | true |

----
### Apache Builds Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Apache%20Builds%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Apache%20Builds%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1153.35 | 0.0172806 | 6184.47ms | 124597 | 2560 | 811426 | 103026 | 0.0269797 | 1(Win) | true |
| simdjson (ondemand) | 731.105 | 0.0960453 | 9314.47ms | 124597 | 160 | 3.89877e+06 | 162528 | 0.0249673 | 2(Loss) | true |

----
### Apache Builds Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Apache%20Builds%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Apache%20Builds%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1599.58 | 0.0827939 | 5709.82ms | 94653 | 640 | 1.39713e+06 | 56432.6 | 0.0785874 | 1(Win) | true |
| simdjson (ondemand) | 1368.06 | 0.0727655 | 6571.36ms | 94653 | 4890 | 1.12725e+07 | 65982.8 | 0.024614 | 2(Loss) | true |

----
### Apache Builds Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Apache%20Builds%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Apache%20Builds%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1977.5 | 0.0294835 | 5319.2ms | 94653 | 4890 | 885735 | 45647.7 | 0.0531913 | 1(Win) | true |
| simdjson (ondemand) | 1628.01 | 0.0625592 | 6304.93ms | 94653 | 1280 | 1.5401e+06 | 55447 | 0.00918586 | 2(Loss) | true |

----
### Apache Builds Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Apache%20Builds%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Apache%20Builds%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1998.36 | 0.110287 | 5920.44ms | 124597 | 2560 | 1.10092e+07 | 59461.4 | 0.0864866 | 1(Win) | true |
| simdjson (ondemand) | 1727.16 | 0.142485 | 6863.44ms | 124597 | 1280 | 1.22999e+07 | 68798 | 0.00971121 | 2(Loss) | true |

----
### Apache Builds Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Apache%20Builds%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Apache%20Builds%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 2492.95 | 0.0375346 | 5528.63ms | 124597 | 4890 | 1.56517e+06 | 47664.5 | 0.00678783 | 1(Win) | true |
| simdjson (ondemand) | 2046.73 | 0.0333332 | 6568.62ms | 124597 | 4890 | 1.83129e+06 | 58056 | 0.0458145 | 2(Loss) | true |

----
### Apache Builds Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Apache%20Builds%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Apache%20Builds%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1228.23 | 0.0842752 | 7336.42ms | 94653 | 2560 | 9.82092e+06 | 73494.8 | 0.00340012 | 1(Win) | true |
| simdjson (ondemand) | 1186.77 | 0.0626217 | 7597.87ms | 94653 | 4890 | 1.10942e+07 | 76062.2 | 0.116478 | 2(Loss) | true |

----
### Apache Builds Sparse Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Apache%20Builds%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Apache%20Builds%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1449.85 | 0.0291376 | 6980.02ms | 94653 | 4890 | 1.60932e+06 | 62260.5 | 0.0317446 | 1(Win) | true |
| simdjson (ondemand) | 1383.39 | 0.0282092 | 7290.05ms | 94653 | 4890 | 1.65681e+06 | 65251.5 | 0.00523707 | 2(Loss) | true |

----
### Apache Builds Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Apache%20Builds%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Apache%20Builds%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1525.56 | 0.0827219 | 7768.69ms | 124597 | 2560 | 1.06277e+07 | 77889.6 | 0.143263 | 1(Win) | true |
| simdjson (ondemand) | 1520.41 | 0.0607957 | 7806.4ms | 124597 | 4890 | 1.10394e+07 | 78153.1 | 0.0670157 | 2(Loss) | true |

----
### Apache Builds Sparse Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Apache%20Builds%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Apache%20Builds%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1780.33 | 0.069885 | 7414.65ms | 124597 | 640 | 1.3924e+06 | 66743.3 | 0.0282833 | 1(Win) | true |
| simdjson (ondemand) | 1772.63 | 0.0974165 | 7500.66ms | 124597 | 320 | 1.36457e+06 | 67033.3 | 0.0915729 | 2(Loss) | true |

----
### Canada Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Canada%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Canada%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 636.507 | 0.210481 | 5053.39ms | 2251027 | 30 | 1.51182e+09 | 3.3727e+06 | 0.0963462 | 1(Win) | true |
| simdjson (ondemand) | 526.838 | 0.124547 | 6111.65ms | 2251027 | 80 | 2.06048e+09 | 4.07478e+06 | 0.0541451 | 2(Loss) | true |

----
### Canada Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Canada%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Canada%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 821.064 | 0.109361 | 10140.7ms | 2251027 | 160 | 1.30813e+09 | 2.61459e+06 | 0.0513218 | 1(Win) | true |
| simdjson (ondemand) | 639.857 | 0.158416 | 6021.41ms | 2251027 | 80 | 2.25986e+09 | 3.35504e+06 | 0.0103714 | 2(Loss) | true |

----
### Canada Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Canada%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Canada%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1342.46 | 0.435767 | 5723.22ms | 5373214 | 30 | 8.30032e+09 | 3.81709e+06 | 0.110393 | 1(Win) | true |
| simdjson (ondemand) | 1122.68 | 0.258676 | 6925.22ms | 5373214 | 30 | 4.1821e+09 | 4.56436e+06 | 0.282987 | 2(Loss) | true |

----
### Canada Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Canada%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Canada%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1680.13 | 0.466182 | 5581.33ms | 5373214 | 40 | 8.08635e+09 | 3.04994e+06 | 0.190332 | 1(Win) | true |
| simdjson (ondemand) | 1305.54 | 0.32937 | 6885.95ms | 5373214 | 40 | 6.68524e+09 | 3.92504e+06 | 0.00802604 | 2(Loss) | true |

----
### Canada Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Canada%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Canada%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 582.745 | 0.10605 | 5534.78ms | 2251027 | 40 | 6.10494e+08 | 3.68385e+06 | 0.219333 | 1(Win) | true |
| simdjson (ondemand) | 469.926 | 0.103104 | 6841.01ms | 2251027 | 80 | 1.77476e+09 | 4.56826e+06 | 0.142357 | 2(Loss) | true |

----
### Canada Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Canada%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Canada%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 727.776 | 0.104251 | 5442.61ms | 2251027 | 80 | 7.56512e+08 | 2.94974e+06 | 0.166875 | 1(Win) | true |
| simdjson (ondemand) | 559.88 | 0.193655 | 6723.29ms | 2251027 | 30 | 1.65405e+09 | 3.8343e+06 | 0.0292154 | 2(Loss) | true |

----
### Canada Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Canada%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Canada%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1222.18 | 0.302754 | 6299.18ms | 5373214 | 80 | 1.28904e+10 | 4.19274e+06 | 0.315326 | 1(Win) | true |
| simdjson (ondemand) | 981.515 | 0.203451 | 7838.78ms | 5373214 | 80 | 9.02574e+09 | 5.2208e+06 | 0.109357 | 2(Loss) | true |

----
### Canada Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Canada%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Canada%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1489.41 | 0.538923 | 6192.79ms | 5373214 | 30 | 1.03138e+10 | 3.4405e+06 | 0.175301 | 1(Win) | true |
| simdjson (ondemand) | 1148.82 | 0.232951 | 7727.19ms | 5373214 | 80 | 8.63743e+09 | 4.46049e+06 | 0.0127771 | 2(Loss) | true |

----
### Canada Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Canada%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Canada%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 5129.13 | 0.167224 | 5429.81ms | 2251027 | 160 | 7.83779e+07 | 418540 | 0.0517706 | 1(Win) | true |
| simdjson (ondemand) | 4072.12 | 0.22168 | 6680.89ms | 2251027 | 30 | 4.09729e+07 | 527181 | 0.0418024 | 2(Loss) | true |

----
### Canada Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Canada%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Canada%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 5117.77 | 0.194003 | 5355.57ms | 2251027 | 40 | 2.64896e+07 | 419469 | 0.164097 | 1(Win) | true |
| simdjson (ondemand) | 4195.09 | 0.0696282 | 6513.54ms | 2251027 | 640 | 8.12509e+07 | 511728 | 0.133992 | 2(Loss) | true |

----
### Canada Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Canada%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Canada%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 6992.02 | 0.129586 | 9302.03ms | 5373214 | 640 | 5.77246e+08 | 732878 | 0.12272 | 1(Win) | true |
| simdjson (ondemand) | 5011.15 | 0.329321 | 6414.04ms | 5373214 | 80 | 9.0724e+08 | 1.02258e+06 | 0.233584 | 2(Loss) | true |

----
### Canada Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Canada%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Canada%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 7022.07 | 0.12548 | 9280.9ms | 5373214 | 640 | 5.36624e+08 | 729741 | 0.149058 | 1(Win) | true |
| simdjson (ondemand) | 5075.45 | 0.163242 | 6371.66ms | 5373214 | 320 | 8.69224e+08 | 1.00962e+06 | 0.006605 | 2(Loss) | true |

----
### Canada Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Canada%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Canada%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 3856.75 | 0.0909383 | 7071.22ms | 2251027 | 320 | 8.19902e+07 | 556620 | 0.0539563 | 1(Win) | true |
| simdjson (ondemand) | 3214.1 | 0.0954272 | 8632.84ms | 2251027 | 320 | 1.29998e+08 | 667914 | 0.0525904 | 2(Loss) | true |

----
### Canada Sparse Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Canada%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Canada%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 3852.35 | 0.189609 | 7153.02ms | 2251027 | 80 | 8.93135e+07 | 557257 | 0.106406 | 1(Win) | true |
| simdjson (ondemand) | 3205.63 | 0.053348 | 8587.76ms | 2251027 | 640 | 8.16869e+07 | 669681 | 0.290054 | 2(Loss) | true |

----
### Canada Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Canada%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Canada%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 5775.73 | 0.152617 | 5605.56ms | 5373214 | 160 | 2.93347e+08 | 887212 | 0.162992 | 1(Win) | true |
| simdjson (ondemand) | 4270.95 | 0.165526 | 7563.45ms | 5373214 | 320 | 1.26212e+09 | 1.1998e+06 | 0.0351301 | 2(Loss) | true |

----
### Canada Sparse Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Canada%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Canada%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 5827.14 | 0.149617 | 5591.21ms | 5373214 | 160 | 2.76975e+08 | 879385 | 0.0125565 | 1(Win) | true |
| simdjson (ondemand) | 4261.73 | 0.171036 | 7543.52ms | 5373214 | 320 | 1.35338e+09 | 1.2024e+06 | 0.0460352 | 2(Loss) | true |

----
### CitmCatalog Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 852.062 | 0.0466829 | 7116.94ms | 500299 | 640 | 4.37334e+07 | 559962 | 0.0155702 | 1(Win) | true |
| simdjson (ondemand) | 832.925 | 0.0687064 | 7287.63ms | 500299 | 320 | 4.95669e+07 | 572827 | 0.0299078 | 2(Loss) | true |

----
### CitmCatalog Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/CitmCatalog%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/CitmCatalog%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 943.305 | 0.0549778 | 7000.56ms | 500299 | 640 | 4.94892e+07 | 505799 | 0.0637075 | 1(Win) | true |
| simdjson (ondemand) | 921.418 | 0.0656676 | 7149.02ms | 500299 | 320 | 3.69997e+07 | 517813 | 0.0387011 | 2(Loss) | true |

----
### CitmCatalog Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1844.94 | 0.0708846 | 7563.78ms | 1151920 | 320 | 5.70078e+07 | 595444 | 0.054478 | 1(Win) | true |
| simdjson (ondemand) | 1726.36 | 0.0736357 | 8077.02ms | 1151920 | 320 | 7.02601e+07 | 636342 | 0.158455 | 2(Loss) | true |

----
### CitmCatalog Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/CitmCatalog%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/CitmCatalog%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 2037.64 | 0.0580664 | 7447.55ms | 1151920 | 640 | 6.27219e+07 | 539131 | 0.0683928 | 1(Win) | true |
| simdjson (ondemand) | 1909.68 | 0.0485838 | 7896.44ms | 1151920 | 640 | 4.99902e+07 | 575256 | 0.0374767 | 2(Loss) | true |

----
### CitmCatalog Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/CitmCatalog%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/CitmCatalog%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 493.339 | 0.0506227 | 6096.8ms | 500299 | 320 | 7.67025e+07 | 967129 | 0.0442548 | 1(Win) | true |
| simdjson (ondemand) | 266.569 | 0.107998 | 5641.94ms | 500299 | 30 | 1.12096e+08 | 1.78986e+06 | 0.0964654 | 2(Loss) | true |

----
### CitmCatalog Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/CitmCatalog%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/CitmCatalog%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 522.606 | 0.0914354 | 6055.21ms | 500299 | 40 | 2.78739e+07 | 912967 | 0.0669127 | 1(Win) | true |
| simdjson (ondemand) | 275.035 | 0.110177 | 5585.67ms | 500299 | 40 | 1.46126e+08 | 1.73477e+06 | 0.613527 | 2(Loss) | true |

----
### CitmCatalog Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/CitmCatalog%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/CitmCatalog%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1053.63 | 0.188521 | 6777.61ms | 1151920 | 30 | 1.15908e+08 | 1.04264e+06 | 0.170794 | 1(Win) | true |
| simdjson (ondemand) | 604.788 | 0.138604 | 5624.97ms | 1151920 | 80 | 5.07082e+08 | 1.81643e+06 | 0.164241 | 2(Loss) | true |

----
### CitmCatalog Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/CitmCatalog%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/CitmCatalog%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1124.98 | 0.060864 | 6451.4ms | 1151920 | 320 | 1.13038e+08 | 976512 | 0.0899141 | 1(Win) | true |
| simdjson (ondemand) | 629.586 | 0.0986839 | 5569.55ms | 1151920 | 160 | 4.74403e+08 | 1.74489e+06 | 0.0950814 | 2(Loss) | true |

----
### CitmCatalog Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/CitmCatalog%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/CitmCatalog%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 2974.75 | 0.033784 | 8198.26ms | 500299 | 2560 | 7.5166e+06 | 160391 | 0.00788151 | 1(Win) | true |
| simdjson (ondemand) | 2594.18 | 0.0485653 | 9390.67ms | 500299 | 1280 | 1.02123e+07 | 183920 | 0.034528 | 2(Loss) | true |

----
### CitmCatalog Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/CitmCatalog%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/CitmCatalog%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 3007.97 | 0.0500057 | 8111.97ms | 500299 | 1280 | 8.05306e+06 | 158619 | 0.0128642 | 1(Win) | true |
| simdjson (ondemand) | 2620.73 | 0.0632739 | 9311.84ms | 500299 | 640 | 8.49268e+06 | 182057 | 0.00618662 | 2(Loss) | true |

----
### CitmCatalog Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/CitmCatalog%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/CitmCatalog%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 5396.72 | 0.0521679 | 5193.17ms | 1151920 | 1280 | 1.44345e+07 | 203560 | 0.04583 | 1(Win) | true |
| simdjson (ondemand) | 4636.97 | 0.0808832 | 6041.27ms | 1151920 | 320 | 1.17501e+07 | 236913 | 0.0242778 | 2(Loss) | true |

----
### CitmCatalog Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/CitmCatalog%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/CitmCatalog%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 5446.12 | 0.0551307 | 5149.29ms | 1151920 | 1280 | 1.58295e+07 | 201713 | 0.0325754 | 1(Win) | true |
| simdjson (ondemand) | 4685.61 | 0.116464 | 5993.38ms | 1151920 | 160 | 1.19294e+07 | 234453 | 0.0461899 | 2(Loss) | true |

----
### CitmCatalog Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/CitmCatalog%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/CitmCatalog%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1850.93 | 0.0354005 | 6571.33ms | 500299 | 1280 | 1.06588e+07 | 257774 | 0.0225042 | 1(Win) | true |
| simdjson (ondemand) | 1612.42 | 0.0313446 | 7545.37ms | 500299 | 1280 | 1.10113e+07 | 295905 | 0.00455863 | 2(Loss) | true |

----
### CitmCatalog Sparse Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/CitmCatalog%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/CitmCatalog%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1864.83 | 0.0355874 | 6528.29ms | 500299 | 1280 | 1.06116e+07 | 255852 | 0.0286533 | 1(Win) | true |
| simdjson (ondemand) | 1623.6 | 0.0288873 | 7498.1ms | 500299 | 1280 | 9.22412e+06 | 293867 | 0.00309016 | 2(Loss) | true |

----
### CitmCatalog Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/CitmCatalog%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/CitmCatalog%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 3618.78 | 0.0560602 | 7741.53ms | 1151920 | 640 | 1.85357e+07 | 303571 | 0.0329057 | 1(Win) | true |
| simdjson (ondemand) | 3142.83 | 0.0384045 | 8918.41ms | 1151920 | 1280 | 2.30663e+07 | 349544 | 0.0775001 | 2(Loss) | true |

----
### CitmCatalog Sparse Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/CitmCatalog%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/CitmCatalog%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 3647.89 | 0.0560804 | 7682.73ms | 1151920 | 640 | 1.82542e+07 | 301149 | 0.0117132 | 1(Win) | true |
| simdjson (ondemand) | 3164.06 | 0.03287 | 8862.12ms | 1151920 | 1280 | 1.6671e+07 | 347198 | 0.0701707 | 2(Loss) | true |

----
### Discord Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Discord%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Discord%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1054.07 | 0.119504 | 5173.09ms | 56369 | 80 | 297169 | 51000.3 | 0.066989 | 1(Win) | true |
| simdjson (ondemand) | 913.867 | 0.0768284 | 5859.51ms | 56369 | 4890 | 9.98774e+06 | 58824.4 | 0.0862815 | 2(Loss) | true |

----
### Discord Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Discord%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Discord%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1313.84 | 0.0329241 | 4628.75ms | 56369 | 4890 | 887422 | 40916.3 | 0.00345251 | 1(Win) | true |
| simdjson (ondemand) | 1095.64 | 0.0339748 | 5448.05ms | 56369 | 4890 | 1.35885e+06 | 49065.2 | 0.0192582 | 2(Loss) | true |

----
### Discord Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Discord%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Discord%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1441.53 | 0.104784 | 5542.54ms | 83958 | 2560 | 8.67174e+06 | 55544.2 | 0.0293729 | 1(Win) | true |
| simdjson (ondemand) | 1312.26 | 0.0718994 | 6086.35ms | 83958 | 4890 | 9.41123e+06 | 61016 | 0.0386117 | 2(Loss) | true |

----
### Discord Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Discord%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Discord%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1788.16 | 0.0351534 | 5021.3ms | 83958 | 4890 | 1.21159e+06 | 44777.1 | 0.056073 | 1(Win) | true |
| simdjson (ondemand) | 1569.8 | 0.0521448 | 5627.93ms | 83958 | 1280 | 905457 | 51005.6 | 0.0155966 | 2(Loss) | true |

----
### Discord Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Discord%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Discord%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 523.162 | 0.087079 | 5248.08ms | 56369 | 320 | 2.56204e+06 | 102755 | 0.153067 | 1(Win) | true |
| simdjson (ondemand) | 138.988 | 0.0497011 | 9851.68ms | 56369 | 640 | 2.36503e+07 | 386778 | 0.0740753 | 2(Loss) | true |

----
### Discord Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Discord%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Discord%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 586.361 | 0.0268714 | 5072.19ms | 56369 | 2560 | 1.55371e+06 | 91680.2 | 0.0134408 | 1(Win) | true |
| simdjson (ondemand) | 142.458 | 0.0667206 | 9837.18ms | 56369 | 160 | 1.01425e+07 | 377357 | 0.11119 | 2(Loss) | true |

----
### Discord Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Discord%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Discord%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 716.048 | 0.0611365 | 5707.87ms | 83958 | 2560 | 1.19641e+07 | 111820 | 0.0309885 | 1(Win) | true |
| simdjson (ondemand) | 204.454 | 0.0300212 | 9980.7ms | 83958 | 1280 | 1.76928e+07 | 391621 | 0.118033 | 2(Loss) | true |

----
### Discord Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Discord%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Discord%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 793.71 | 0.0334459 | 5521.81ms | 83958 | 1280 | 1.45712e+06 | 100879 | 0.0269534 | 1(Win) | true |
| simdjson (ondemand) | 209.809 | 0.0308288 | 9936.99ms | 83958 | 640 | 8.85873e+06 | 381627 | 0.0214586 | 2(Loss) | true |

----
### Discord Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Discord%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Discord%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (ondemand) | 1451.38 | 0.226368 | 3769.87ms | 56369 | 160 | 1.12479e+06 | 37039.1 | 0.0494655 | 1(Win) | true |
| Jsonifier (generic) | 1420.36 | 0.114095 | 3752.89ms | 56369 | 4890 | 9.11855e+06 | 37847.9 | 0.114914 | 2(Loss) | true |

----
### Discord Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Discord%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Discord%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1767.88 | 0.0345717 | 3555.35ms | 56369 | 4890 | 540414 | 30408 | 0.00762421 | 1(Win) | true |
| simdjson (ondemand) | 1724.87 | 0.0654749 | 3622.86ms | 56369 | 640 | 266501 | 31166.2 | 0.0369527 | 2(Loss) | true |

----
### Discord Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Discord%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Discord%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (ondemand) | 2047.2 | 0.0980359 | 3997.29ms | 83958 | 40 | 58807.7 | 39111.3 | 0.196721 | 1(Win) | true |
| Jsonifier (generic) | 2033.68 | 0.148482 | 3919.04ms | 83958 | 2560 | 8.74881e+06 | 39371.3 | 0.120811 | 2(Loss) | true |

----
### Discord Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Discord%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Discord%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 2473.2 | 0.0412809 | 3763.26ms | 83958 | 2560 | 457240 | 32374.5 | 0.0791168 | 1(Win) | true |
| simdjson (ondemand) | 2423.61 | 0.0315518 | 3801.01ms | 83958 | 4890 | 531319 | 33036.9 | 0.0062885 | 2(Loss) | true |

----
### Discord Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Discord%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Discord%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1217.06 | 0.0977298 | 4392.97ms | 56369 | 4890 | 9.11212e+06 | 44170.1 | 0.00885276 | 1(Win) | true |
| simdjson (ondemand) | 984.681 | 0.117093 | 5433.89ms | 56369 | 2560 | 1.04615e+07 | 54594 | 0.021384 | 2(Loss) | true |

----
### Discord Sparse Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Discord%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Discord%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1446.8 | 0.0664801 | 4194.57ms | 56369 | 1280 | 781012 | 37156.3 | 0.029287 | 1(Win) | true |
| simdjson (ondemand) | 1128.23 | 0.0560743 | 5232.12ms | 56369 | 1280 | 913743 | 47647.8 | 0.0449216 | 2(Loss) | true |

----
### Discord Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Discord%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Discord%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1703.75 | 0.0895258 | 4687.35ms | 83958 | 4890 | 8.65597e+06 | 46995.4 | 0.0997804 | 1(Win) | true |
| simdjson (ondemand) | 1423 | 0.0804034 | 5603.49ms | 83958 | 4890 | 1.00085e+07 | 56267.3 | 0.102393 | 2(Loss) | true |

----
### Discord Sparse Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Discord%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Discord%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 2009.64 | 0.0364978 | 4476.54ms | 83958 | 2560 | 541331 | 39842.3 | 0.0309229 | 1(Win) | true |
| simdjson (ondemand) | 1625.08 | 0.0307851 | 5392.65ms | 83958 | 4890 | 1.12503e+06 | 49270.5 | 0.0491488 | 2(Loss) | true |

----
### Github Events Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Github%20Events%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Github%20Events%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 986.845 | 0.0785786 | 5144.84ms | 53331 | 4890 | 8.0201e+06 | 51538.4 | 0.0334666 | 1(Win) | true |
| simdjson (ondemand) | 805.358 | 0.0680667 | 6303.73ms | 53331 | 4890 | 9.03565e+06 | 63152.5 | 0.0244474 | 2(Loss) | true |

----
### Github Events Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Github%20Events%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Github%20Events%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1245 | 0.0414701 | 4843.31ms | 53331 | 4890 | 1.40347e+06 | 40851.8 | 0.0459477 | 1(Win) | true |
| simdjson (ondemand) | 969.306 | 0.030261 | 6004.15ms | 53331 | 4890 | 1.23286e+06 | 52471 | 0.00603169 | 2(Loss) | true |

----
### Github Events Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1141.59 | 0.0991498 | 5430.05ms | 65103 | 2560 | 7.44402e+06 | 54386.6 | 0.0146255 | 1(Win) | true |
| simdjson (ondemand) | 961.789 | 0.0651074 | 6444.6ms | 65103 | 4890 | 8.63798e+06 | 64553.7 | 0.0273148 | 2(Loss) | true |

----
### Github Events Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Github%20Events%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Github%20Events%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1418.77 | 0.0335773 | 5146.85ms | 65103 | 4890 | 1.05579e+06 | 43761.1 | 0.073194 | 1(Win) | true |
| simdjson (ondemand) | 1156.46 | 0.0423302 | 6128.48ms | 65103 | 2560 | 1.32216e+06 | 53687.4 | 0.000375439 | 2(Loss) | true |

----
### Github Events Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Github%20Events%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Github%20Events%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 718.311 | 0.058354 | 7074.01ms | 53331 | 4890 | 8.34806e+06 | 70805.6 | 0.0268871 | 1(Win) | true |
| simdjson (ondemand) | 444.963 | 0.0580916 | 5836.67ms | 53331 | 2560 | 1.1287e+07 | 114303 | 0.0353227 | 2(Loss) | true |

----
### Github Events Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Github%20Events%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Github%20Events%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 848.086 | 0.0538552 | 6768.13ms | 53331 | 1280 | 1.3352e+06 | 59970.8 | 0.000732133 | 1(Win) | true |
| simdjson (ondemand) | 490.662 | 0.0578231 | 5705.27ms | 53331 | 1280 | 4.59842e+06 | 103657 | 0.0122927 | 2(Loss) | true |

----
### Github Events Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Github%20Events%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Github%20Events%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 832.505 | 0.122226 | 7421.85ms | 65103 | 1280 | 1.06358e+07 | 74578.6 | 0.0508206 | 1(Win) | true |
| simdjson (ondemand) | 544.869 | 0.0874482 | 5811.88ms | 65103 | 1280 | 1.27095e+07 | 113949 | 0.157225 | 2(Loss) | true |

----
### Github Events Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Github%20Events%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Github%20Events%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 974.606 | 0.0806853 | 7135.88ms | 65103 | 640 | 1.69088e+06 | 63704.8 | 0.00672491 | 1(Win) | true |
| simdjson (ondemand) | 603.17 | 0.0354985 | 5673.25ms | 65103 | 2560 | 3.41809e+06 | 102935 | 0.0151659 | 2(Loss) | true |

----
### Github Events Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Github%20Events%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Github%20Events%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 5073.5 | 0.041003 | 1019.43ms | 53331 | 80 | 1351.65 | 10024.7 | 0.130223 | 1(Win) | true |
| simdjson (ondemand) | 4094.26 | 0.0772058 | 1253.51ms | 53331 | 1280 | 117738 | 12422.4 | 0.0499542 | 2(Loss) | true |

----
### Github Events Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Github%20Events%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Github%20Events%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 5368.91 | 0.173283 | 969.678ms | 53331 | 640 | 172456 | 9473.13 | 0.0166067 | 1(Win) | true |
| simdjson (ondemand) | 4174.64 | 0.136935 | 1230.69ms | 53331 | 4890 | 1.36099e+06 | 12183.2 | 0.0698758 | 2(Loss) | true |

----
### Github Events Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Github%20Events%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Github%20Events%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 5492.91 | 0.0723235 | 1143.91ms | 65103 | 2560 | 171079 | 11303.1 | 0.115201 | 1(Win) | true |
| simdjson (ondemand) | 4486.98 | 0.051935 | 1409.88ms | 65103 | 40 | 2065.74 | 13837.2 | 0.0275301 | 2(Loss) | true |

----
### Github Events Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Github%20Events%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Github%20Events%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 5821.39 | 0.0417975 | 1103.63ms | 65103 | 40 | 794.892 | 10665.3 | 0.0691015 | 1(Win) | true |
| simdjson (ondemand) | 4578.79 | 0.251692 | 1396.71ms | 65103 | 640 | 745449 | 13559.7 | 0.233078 | 2(Loss) | true |

----
### Github Events Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Github%20Events%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Github%20Events%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 3813.22 | 0.0431086 | 1355.13ms | 53331 | 40 | 1322.4 | 13337.9 | 0.11885 | 1(Win) | true |
| simdjson (ondemand) | 2667.37 | 0.0379195 | 1952.76ms | 53331 | 80 | 4182.23 | 19067.6 | 0.0543756 | 2(Loss) | true |

----
### Github Events Sparse Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Github%20Events%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Github%20Events%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 3995.07 | 0.058481 | 1313.28ms | 53331 | 80 | 4434.36 | 12730.8 | 0.0682915 | 1(Win) | true |
| simdjson (ondemand) | 2733.67 | 0.109896 | 1916.43ms | 53331 | 320 | 133777 | 18605.2 | 0.00362816 | 2(Loss) | true |

----
### Github Events Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Github%20Events%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Github%20Events%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 4185.28 | 0.0566484 | 1510.17ms | 65103 | 40 | 2824.8 | 14834.6 | 0.196717 | 1(Win) | true |
| simdjson (ondemand) | 3018.7 | 0.185086 | 2101.8ms | 65103 | 160 | 231862 | 20567.5 | 0.113018 | 2(Loss) | true |

----
### Github Events Sparse Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Github%20Events%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Github%20Events%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 4370.31 | 0.0746356 | 1465.57ms | 65103 | 30 | 3372.81 | 14206.6 | 0.0187671 | 1(Win) | true |
| simdjson (ondemand) | 3110.34 | 0.0827725 | 2062.35ms | 65103 | 40 | 10919.9 | 19961.5 | 0.0835911 | 2(Loss) | true |

----
### Google Maps Response Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 877.464 | 0.03888 | 1322.2ms | 11812 | 40 | 996.554 | 12837.9 | 0.0926084 | 1(Win) | true |
| simdjson (ondemand) | 801.351 | 0.0953429 | 1456.6ms | 11812 | 30 | 5388.89 | 14057.3 | 0.0317647 | 2(Loss) | true |

----
### Google Maps Response Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 936.296 | 0.0540348 | 1319.24ms | 11812 | 30 | 1267.91 | 12031.2 | 0.0578713 | 1(Win) | true |
| simdjson (ondemand) | 810.832 | 0.324646 | 1441.19ms | 11812 | 2560 | 5.20767e+06 | 13892.9 | 0.407714 | 2(Loss) | true |

----
### Google Maps Response Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1831.45 | 0.0355865 | 1352.64ms | 25388 | 80 | 1770.63 | 13220 | 0.00548379 | 1(Win) | true |
| simdjson (ondemand) | 1571.92 | 0.0871443 | 1588.68ms | 25388 | 30 | 5405.01 | 15402.8 | 0.0620715 | 2(Loss) | true |

----
### Google Maps Response Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1936.49 | 0.0388566 | 1344.62ms | 25388 | 80 | 1888.19 | 12503 | 0.0913618 | 1(Win) | true |
| simdjson (ondemand) | 1642.44 | 0.334316 | 1576.49ms | 25388 | 320 | 777215 | 14741.4 | 0.0996277 | 2(Loss) | true |

----
### Google Maps Response Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Google%20Maps%20Response%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Google%20Maps%20Response%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 579.162 | 0.024416 | 2028.3ms | 11812 | 80 | 1804.2 | 19450.2 | 0.0651882 | 1(Win) | true |
| simdjson (ondemand) | 552.609 | 0.073685 | 2117.52ms | 11812 | 40 | 9024.64 | 20384.8 | 0.034883 | 2(Loss) | true |

----
### Google Maps Response Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Google%20Maps%20Response%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Google%20Maps%20Response%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 605.722 | 0.0213032 | 2046.39ms | 11812 | 80 | 1255.68 | 18597.3 | 0.0123659 | 1(Win) | true |
| simdjson (ondemand) | 573.65 | 0.042562 | 2120.23ms | 11812 | 80 | 5588.4 | 19637.1 | 0.335479 | 2(Loss) | true |

----
### Google Maps Response Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Google%20Maps%20Response%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Google%20Maps%20Response%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1173.89 | 0.0317253 | 2128.31ms | 25388 | 80 | 3425.34 | 20625.3 | 0.0019394 | 1(Win) | true |
| simdjson (ondemand) | 1123.38 | 0.0399615 | 2191.87ms | 25388 | 80 | 5934.42 | 21552.7 | 0.301313 | 2(Loss) | true |

----
### Google Maps Response Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Google%20Maps%20Response%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Google%20Maps%20Response%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1226.3 | 0.0429742 | 2131.1ms | 25388 | 30 | 2159.75 | 19743.9 | 0.105575 | 1(Win) | true |
| simdjson (ondemand) | 1148.44 | 0.135284 | 2213.39ms | 25388 | 4890 | 3.97781e+06 | 21082.4 | 0.00995313 | 2(Loss) | true |

----
### Google Maps Response Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Google%20Maps%20Response%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Google%20Maps%20Response%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (ondemand) | 1479.39 | 0.104411 | 805.014ms | 11812 | 40 | 2528.36 | 7614.5 | 0.0902602 | 1(Win) | true |
| Jsonifier (generic) | 1465.64 | 0.0267557 | 837.808ms | 11812 | 80 | 338.309 | 7685.91 | 0.0463296 | 2(Loss) | true |

----
### Google Maps Response Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Google%20Maps%20Response%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Google%20Maps%20Response%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (ondemand) | 1524.53 | 0.071403 | 801.174ms | 11812 | 80 | 2226.87 | 7389.01 | 0.0390936 | 1(Win) | true |
| Jsonifier (generic) | 1497.29 | 0.038358 | 813.56ms | 11812 | 30 | 249.844 | 7523.47 | 0.0686269 | 2(Loss) | true |

----
### Google Maps Response Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Google%20Maps%20Response%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Google%20Maps%20Response%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 2955.06 | 0.042034 | 853.502ms | 25388 | 40 | 474.446 | 8193.38 | 0.0348737 | 1(Win) | true |
| simdjson (ondemand) | 2750.72 | 0.237003 | 904.349ms | 25388 | 640 | 278518 | 8802.01 | 0.231282 | 2(Loss) | true |

----
### Google Maps Response Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Google%20Maps%20Response%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Google%20Maps%20Response%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 3029.58 | 0.0180759 | 826.937ms | 25388 | 160 | 333.898 | 7991.84 | 0.0168894 | 1(Win) | true |
| simdjson (ondemand) | 2832.29 | 0.0422519 | 882.476ms | 25388 | 160 | 2087.35 | 8548.51 | 0.0602081 | 2(Loss) | true |

----
### Google Maps Response Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Google%20Maps%20Response%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Google%20Maps%20Response%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (ondemand) | 1204.18 | 0.0578104 | 973.189ms | 11812 | 40 | 1169.87 | 9354.77 | 0.0764621 | 1(Win) | true |
| Jsonifier (generic) | 1141.04 | 0.0622945 | 1058.27ms | 11812 | 30 | 1134.66 | 9872.4 | 0.0175604 | 2(Loss) | true |

----
### Google Maps Response Sparse Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Google%20Maps%20Response%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Google%20Maps%20Response%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (ondemand) | 1232.74 | 0.0392328 | 977.345ms | 11812 | 30 | 385.586 | 9138 | 0.0193295 | 1(Win) | true |
| Jsonifier (generic) | 1162.37 | 0.0207076 | 1043.04ms | 11812 | 160 | 644.371 | 9691.24 | 0.685582 | 2(Loss) | true |

----
### Google Maps Response Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Google%20Maps%20Response%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Google%20Maps%20Response%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (ondemand) | 2307.32 | 0.0213287 | 1076.7ms | 25388 | 160 | 801.472 | 10493.5 | 0.0436771 | 1(Win) | true |
| Jsonifier (generic) | 2285.12 | 0.0435869 | 1094.45ms | 25388 | 30 | 639.844 | 10595.5 | 0.0157325 | 2(Loss) | true |

----
### Google Maps Response Sparse Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Google%20Maps%20Response%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Google%20Maps%20Response%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (ondemand) | 2358.55 | 0.0304527 | 1057.29ms | 25388 | 40 | 390.913 | 10265.6 | 0.0227348 | 1(Win) | true |
| Jsonifier (generic) | 2271.56 | 0.176488 | 1071.39ms | 25388 | 4890 | 1.73039e+06 | 10658.7 | 0.0547356 | 2(Loss) | true |

----
### Instruments Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Instruments%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Instruments%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1290.38 | 0.0791327 | 7988.48ms | 108313 | 2560 | 1.02726e+07 | 80050.5 | 0.0305252 | 1(Win) | true |
| simdjson (ondemand) | 1022.79 | 0.0612217 | 5181.59ms | 108313 | 1280 | 4.89343e+06 | 100994 | 0.0746415 | 2(Loss) | true |

----
### Instruments Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Instruments%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Instruments%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1426.84 | 0.0268228 | 7535.04ms | 108313 | 4890 | 1.84386e+06 | 72394.5 | 0.0258951 | 1(Win) | true |
| simdjson (ondemand) | 1091.54 | 0.0215513 | 9785.3ms | 108313 | 4890 | 2.03394e+06 | 94632.6 | 0.00952632 | 2(Loss) | true |

----
### Instruments Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Instruments%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Instruments%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1923.51 | 0.0519911 | 9088.86ms | 183677 | 4890 | 1.0962e+07 | 91066.9 | 0.00572063 | 1(Win) | true |
| simdjson (ondemand) | 1639.83 | 0.0603822 | 5443.89ms | 183677 | 2560 | 1.06504e+07 | 106821 | 0.0536469 | 2(Loss) | true |

----
### Instruments Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Instruments%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Instruments%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 2101.59 | 0.0269024 | 8654.93ms | 183677 | 4890 | 2.45869e+06 | 83350.2 | 0.0958919 | 1(Win) | true |
| simdjson (ondemand) | 1764.92 | 0.0482734 | 5231.55ms | 183677 | 1280 | 2.93823e+06 | 99250 | 0.00183725 | 2(Loss) | true |

----
### Instruments Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Instruments%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Instruments%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 490.195 | 0.048695 | 5369.54ms | 108313 | 1280 | 1.34773e+07 | 210723 | 0.00342805 | 1(Win) | true |
| simdjson (ondemand) | 205.545 | 0.0649275 | 6388.59ms | 108313 | 160 | 1.70344e+07 | 502544 | 0.132064 | 2(Loss) | true |

----
### Instruments Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Instruments%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Instruments%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 510.318 | 0.0374406 | 5245.03ms | 108313 | 640 | 3.67574e+06 | 202413 | 0.0501901 | 1(Win) | true |
| simdjson (ondemand) | 208.631 | 0.0702198 | 6328.5ms | 108313 | 160 | 1.93393e+07 | 495109 | 0.00709515 | 2(Loss) | true |

----
### Instruments Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Instruments%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Instruments%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 763.512 | 0.0487879 | 5844.33ms | 183677 | 1280 | 1.60366e+07 | 229424 | 0.000970832 | 1(Win) | true |
| simdjson (ondemand) | 353.413 | 0.0675147 | 6312.29ms | 183677 | 80 | 8.95843e+06 | 495647 | 0.0908163 | 2(Loss) | true |

----
### Instruments Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Instruments%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Instruments%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 792.985 | 0.0267091 | 5717.71ms | 183677 | 1280 | 4.45561e+06 | 220897 | 0.016505 | 1(Win) | true |
| simdjson (ondemand) | 356.347 | 0.0475748 | 6289.63ms | 183677 | 320 | 1.75012e+07 | 491566 | 0.0171311 | 2(Loss) | true |

----
### Instruments Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Instruments%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Instruments%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 2772.41 | 0.166388 | 3713.72ms | 108313 | 2560 | 9.83853e+06 | 37258.3 | 0.223904 | 1(Win) | true |
| simdjson (ondemand) | 2537.64 | 0.104893 | 4039.25ms | 108313 | 4890 | 8.91467e+06 | 40705.3 | 0.0508325 | 2(Loss) | true |

----
### Instruments Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Instruments%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Instruments%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 2912.77 | 0.130103 | 3536.11ms | 108313 | 4890 | 1.04095e+07 | 35462.9 | 0.146674 | 1(Win) | true |
| simdjson (ondemand) | 2659.6 | 0.111813 | 3876.45ms | 108313 | 4890 | 9.22198e+06 | 38838.7 | 0.0704667 | 2(Loss) | true |

----
### Instruments Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Instruments%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Instruments%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 4062.68 | 0.198181 | 4290.11ms | 183677 | 1280 | 9.34588e+06 | 43116.4 | 0.0302434 | 1(Win) | true |
| simdjson (ondemand) | 3904.99 | 0.0626452 | 4565.57ms | 183677 | 80 | 63173.5 | 44857.5 | 0.0578164 | 2(Loss) | true |

----
### Instruments Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Instruments%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Instruments%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 4262.55 | 0.100255 | 4113.09ms | 183677 | 4890 | 8.3002e+06 | 41094.6 | 0.0166959 | 1(Win) | true |
| simdjson (ondemand) | 4072.34 | 0.139145 | 4379.47ms | 183677 | 80 | 286579 | 43014.1 | 0.0492523 | 2(Loss) | true |

----
### Instruments Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Instruments%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Instruments%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 2144.5 | 0.128652 | 4787.87ms | 108313 | 2560 | 9.83065e+06 | 48167.6 | 0.0911737 | 1(Win) | true |
| simdjson (ondemand) | 1653.71 | 0.0692192 | 6228.04ms | 108313 | 4890 | 9.14121e+06 | 62462.8 | 0.0468242 | 2(Loss) | true |

----
### Instruments Sparse Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Instruments%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Instruments%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 2275.81 | 0.102675 | 4621.6ms | 108313 | 160 | 347487 | 45388.3 | 0.0861508 | 1(Win) | true |
| simdjson (ondemand) | 1725.33 | 0.0764885 | 6103.9ms | 108313 | 30 | 62911.3 | 59869.8 | 0.0319685 | 2(Loss) | true |

----
### Instruments Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Instruments%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Instruments%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 3185.82 | 0.0798722 | 5472.55ms | 183677 | 4890 | 9.43122e+06 | 54983.7 | 0.113853 | 1(Win) | true |
| simdjson (ondemand) | 2621.79 | 0.0840241 | 6758.33ms | 183677 | 160 | 504244 | 66812.3 | 0.0328359 | 2(Loss) | true |

----
### Instruments Sparse Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Instruments%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Instruments%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 3286.16 | 0.226724 | 5339.32ms | 183677 | 640 | 9.34777e+06 | 53304.7 | 0.0330449 | 1(Win) | true |
| simdjson (ondemand) | 2656.76 | 0.0607896 | 6602.41ms | 183677 | 4890 | 7.85549e+06 | 65933 | 0.143641 | 2(Loss) | true |

----
### Marine IK Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 693.61 | 0.0895646 | 7809.59ms | 1834197 | 160 | 8.16308e+08 | 2.52192e+06 | 0.0854724 | 1(Win) | true |
| simdjson (ondemand) | 645.058 | 0.256924 | 8382.47ms | 1834197 | 30 | 1.45621e+09 | 2.71174e+06 | 0.0325123 | 2(Loss) | true |

----
### Marine IK Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Marine%20IK%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Marine%20IK%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 738.535 | 0.0997868 | 7805.49ms | 1834197 | 160 | 8.93751e+08 | 2.36851e+06 | 0.198447 | 1(Win) | true |
| simdjson (ondemand) | 690.938 | 0.144359 | 8337.2ms | 1834197 | 80 | 1.06854e+09 | 2.53167e+06 | 0.0520768 | 2(Loss) | true |

----
### Marine IK Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 2197.03 | 0.0794138 | 9905.87ms | 7351818 | 160 | 1.02761e+09 | 3.19124e+06 | 0.00479618 | 1(Win) | true |
| simdjson (ondemand) | 1976.43 | 0.0970869 | 5331.74ms | 7351818 | 80 | 9.48939e+08 | 3.54743e+06 | 0.0611407 | 2(Loss) | true |

----
### Marine IK Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Marine%20IK%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Marine%20IK%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 2338.09 | 0.0865554 | 9869.82ms | 7351818 | 160 | 1.07789e+09 | 2.9987e+06 | 0.0122752 | 1(Win) | true |
| simdjson (ondemand) | 2100.86 | 0.100812 | 5304.97ms | 7351818 | 80 | 9.05543e+08 | 3.33733e+06 | 0.0454465 | 2(Loss) | true |

----
### Marine IK Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 307.927 | 0.131809 | 8525.37ms | 1834197 | 80 | 4.48514e+09 | 5.68066e+06 | 0.0164712 | 1(Win) | true |
| simdjson (ondemand) | 173.787 | 0.164581 | 7048.46ms | 1834197 | 30 | 8.23264e+09 | 1.00654e+07 | 0.120876 | 2(Loss) | true |

----
### Marine IK Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 329.633 | 0.148351 | 8509ms | 1834197 | 80 | 4.95791e+09 | 5.30658e+06 | 0.194725 | 1(Win) | true |
| simdjson (ondemand) | 180.174 | 0.172611 | 7055.29ms | 1834197 | 30 | 8.425e+09 | 9.70856e+06 | 0.0292649 | 2(Loss) | true |

----
### Marine IK Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 990.004 | 0.0591874 | 10617.8ms | 7351818 | 80 | 1.40561e+09 | 7.08203e+06 | 0.186776 | 1(Win) | true |
| simdjson (ondemand) | 572.189 | 0.215988 | 8558.89ms | 7351818 | 40 | 2.80175e+10 | 1.22534e+07 | 0.0849038 | 2(Loss) | true |

----
### Marine IK Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1065.36 | 0.0970467 | 10589.2ms | 7351818 | 80 | 3.26321e+09 | 6.58107e+06 | 0.0858781 | 1(Win) | true |
| simdjson (ondemand) | 600.99 | 0.215303 | 8561.56ms | 7351818 | 30 | 1.89269e+10 | 1.16662e+07 | 0.0738978 | 2(Loss) | true |

----
### Marine IK Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Marine%20IK%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Marine%20IK%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 2407.21 | 0.104185 | 9212.12ms | 1834197 | 320 | 1.83413e+08 | 726662 | 0.0263685 | 1(Win) | true |
| simdjson (ondemand) | 2211.55 | 0.543648 | 9970.18ms | 1834197 | 40 | 7.39596e+08 | 790951 | 0.0959683 | 2(Loss) | true |

----
### Marine IK Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Marine%20IK%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Marine%20IK%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 2407.29 | 0.247323 | 9215.65ms | 1834197 | 40 | 1.29189e+08 | 726637 | 0.0692779 | 1(Win) | true |
| simdjson (ondemand) | 2234.54 | 0.11416 | 9949.47ms | 1834197 | 640 | 5.11124e+08 | 782813 | 0.199594 | 2(Loss) | true |

----
### Marine IK Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Marine%20IK%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Marine%20IK%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 5082.68 | 0.502917 | 8648.33ms | 7351818 | 160 | 7.70044e+09 | 1.37944e+06 | 0.287813 | 1(Win) | true |
| simdjson (ondemand) | 4100.65 | 0.702232 | 5314.22ms | 7351818 | 80 | 1.15328e+10 | 1.70979e+06 | 0.398795 | 2(Loss) | true |

----
### Marine IK Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Marine%20IK%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Marine%20IK%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 5103.79 | 0.373195 | 8643.01ms | 7351818 | 320 | 8.4106e+09 | 1.37373e+06 | 0.0526136 | 1(Win) | true |
| simdjson (ondemand) | 4119.24 | 0.499435 | 5302.4ms | 7351818 | 160 | 1.1562e+10 | 1.70207e+06 | 0.18578 | 2(Loss) | true |

----
### Marine IK Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Marine%20IK%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Marine%20IK%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1816.35 | 0.0801013 | 6074.9ms | 1834197 | 320 | 1.90424e+08 | 963043 | 0.00377853 | 1(Win) | true |
| simdjson (ondemand) | 1285.55 | 0.150126 | 8613.59ms | 1834197 | 80 | 3.33824e+08 | 1.36068e+06 | 0.0733872 | 2(Loss) | true |

----
### Marine IK Sparse Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Marine%20IK%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Marine%20IK%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1810.58 | 0.214117 | 6064.23ms | 1834197 | 40 | 1.71167e+08 | 966114 | 0.0383979 | 1(Win) | true |
| simdjson (ondemand) | 1280.48 | 0.119149 | 8606.75ms | 1834197 | 160 | 4.23884e+08 | 1.36607e+06 | 0.135197 | 2(Loss) | true |

----
### Marine IK Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Marine%20IK%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Marine%20IK%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 4097.08 | 0.633379 | 5245.95ms | 7351818 | 80 | 9.39849e+09 | 1.71128e+06 | 0.312832 | 1(Win) | true |
| simdjson (ondemand) | 2815.96 | 0.42245 | 7746.97ms | 7351818 | 160 | 1.77014e+10 | 2.48982e+06 | 0.385523 | 2(Loss) | true |

----
### Marine IK Sparse Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Marine%20IK%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Marine%20IK%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 4094.82 | 0.473244 | 5277.68ms | 7351818 | 160 | 1.05053e+10 | 1.71222e+06 | 0.180672 | 1(Win) | true |
| simdjson (ondemand) | 2797.96 | 0.919233 | 7735.52ms | 7351818 | 40 | 2.12235e+10 | 2.50584e+06 | 0.480198 | 2(Loss) | true |

----
### Mesh Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Mesh%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Mesh%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1099.18 | 0.0571848 | 7174.09ms | 650573 | 640 | 6.66804e+07 | 564454 | 0.0603632 | 1(Win) | true |
| simdjson (ondemand) | 781.949 | 0.0682948 | 10074.4ms | 650573 | 320 | 9.3964e+07 | 793447 | 0.0313608 | 2(Loss) | true |

----
### Mesh Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Mesh%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Mesh%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1211.64 | 0.0560358 | 7065.21ms | 650573 | 640 | 5.26932e+07 | 512061 | 0.0844456 | 1(Win) | true |
| simdjson (ondemand) | 850.565 | 0.0518964 | 9816.35ms | 650573 | 640 | 9.17132e+07 | 729439 | 0.00813916 | 2(Loss) | true |

----
### Mesh Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Mesh%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Mesh%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1674.35 | 0.107733 | 7714.02ms | 1066167 | 160 | 6.84814e+07 | 607267 | 0.00584141 | 1(Win) | true |
| simdjson (ondemand) | 1236.86 | 0.0755944 | 5178.44ms | 1066167 | 320 | 1.23578e+08 | 822064 | 0.0967927 | 2(Loss) | true |

----
### Mesh Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Mesh%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Mesh%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1836.55 | 0.0516827 | 7608.49ms | 1066167 | 640 | 5.23983e+07 | 553634 | 0.0371824 | 1(Win) | true |
| simdjson (ondemand) | 1339.34 | 0.105556 | 5061.01ms | 1066167 | 160 | 1.02744e+08 | 759163 | 0.100917 | 2(Loss) | true |

----
### Mesh Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Mesh%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Mesh%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 988.66 | 0.0511223 | 7976.94ms | 650573 | 640 | 6.58716e+07 | 627551 | 0.0125528 | 1(Win) | true |
| simdjson (ondemand) | 473.021 | 0.137072 | 8186.94ms | 650573 | 40 | 1.29296e+08 | 1.31164e+06 | 0.0668194 | 2(Loss) | true |

----
### Mesh Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Mesh%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Mesh%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1078.9 | 0.0471972 | 7864.5ms | 650573 | 640 | 4.71454e+07 | 575061 | 0.0290586 | 1(Win) | true |
| simdjson (ondemand) | 501.229 | 0.163625 | 7636.09ms | 650573 | 40 | 1.64089e+08 | 1.23783e+06 | 0.0390413 | 2(Loss) | true |

----
### Mesh Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Mesh%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Mesh%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1509.62 | 0.0844039 | 8553.79ms | 1066167 | 320 | 1.03416e+08 | 673531 | 0.0289078 | 1(Win) | true |
| simdjson (ondemand) | 809.366 | 0.0595023 | 7915.3ms | 1066167 | 320 | 1.78804e+08 | 1.25626e+06 | 0.130477 | 2(Loss) | true |

----
### Mesh Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Mesh%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Mesh%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1639.38 | 0.0517913 | 8434.31ms | 1066167 | 640 | 6.60363e+07 | 620219 | 0.0780353 | 1(Win) | true |
| simdjson (ondemand) | 857.801 | 0.0531751 | 7748.38ms | 1066167 | 320 | 1.27129e+08 | 1.18533e+06 | 0.031172 | 2(Loss) | true |

----
### Mesh Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Mesh%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Mesh%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1953.9 | 0.0388639 | 8097.69ms | 650573 | 1280 | 1.94936e+07 | 317537 | 0.0476347 | 1(Win) | true |
| simdjson (ondemand) | 1384.72 | 0.15175 | 5690.39ms | 650573 | 40 | 1.84921e+07 | 448058 | 0.00462201 | 2(Loss) | true |

----
### Mesh Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Mesh%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Mesh%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1952.66 | 0.087277 | 8098.9ms | 650573 | 320 | 2.46086e+07 | 317738 | 0.0199358 | 1(Win) | true |
| simdjson (ondemand) | 1429.05 | 0.0512351 | 5515.99ms | 650573 | 640 | 3.16673e+07 | 434159 | 0.0736925 | 2(Loss) | true |

----
### Mesh Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Mesh%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Mesh%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 2900.54 | 0.0853143 | 8926.05ms | 1066167 | 320 | 2.8621e+07 | 350547 | 0.0241564 | 1(Win) | true |
| simdjson (ondemand) | 2126.96 | 0.0767406 | 6049.06ms | 1066167 | 320 | 4.30658e+07 | 478042 | 0.222261 | 2(Loss) | true |

----
### Mesh Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Mesh%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Mesh%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 2906.83 | 0.0656577 | 8913.55ms | 1066167 | 640 | 3.37568e+07 | 349788 | 0.00918899 | 1(Win) | true |
| simdjson (ondemand) | 2184.57 | 0.0629266 | 5913.46ms | 1066167 | 320 | 2.74497e+07 | 465435 | 0.093635 | 2(Loss) | true |

----
### Mesh Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Mesh%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Mesh%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1902.73 | 0.0418526 | 8319.97ms | 650573 | 1280 | 2.38393e+07 | 326077 | 0.101893 | 1(Win) | true |
| simdjson (ondemand) | 1359.69 | 0.14962 | 5805.76ms | 650573 | 80 | 3.72889e+07 | 456306 | 0.0057113 | 2(Loss) | true |

----
### Mesh Sparse Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Mesh%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Mesh%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1899.64 | 0.0665549 | 8320.73ms | 650573 | 640 | 3.02407e+07 | 326607 | 0.000381286 | 1(Win) | true |
| simdjson (ondemand) | 1395.54 | 0.0597051 | 5627.33ms | 650573 | 640 | 4.50934e+07 | 444585 | 0.0991777 | 2(Loss) | true |

----
### Mesh Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Mesh%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Mesh%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 2831.8 | 0.0434481 | 9156.78ms | 1066167 | 1280 | 3.11514e+07 | 359057 | 0.0473069 | 1(Win) | true |
| simdjson (ondemand) | 2095.73 | 0.0553256 | 6167.55ms | 1066167 | 640 | 4.61116e+07 | 485165 | 0.0072029 | 2(Loss) | true |

----
### Mesh Sparse Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Mesh%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Mesh%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 2830.06 | 0.0726688 | 9152.17ms | 1066167 | 640 | 4.36249e+07 | 359277 | 0.0253557 | 1(Win) | true |
| simdjson (ondemand) | 2143.79 | 0.0502563 | 5998.99ms | 1066167 | 640 | 3.63618e+07 | 474288 | 0.111275 | 2(Loss) | true |

----
### Semantic Scholar Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Semantic%20Scholar%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Semantic%20Scholar%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 748.57 | 0.133602 | 7654.79ms | 8588350 | 40 | 8.54759e+09 | 1.09415e+07 | 0.176543 | 1(Win) | true |
| simdjson (ondemand) | 706.29 | 0.183319 | 8115.37ms | 8588350 | 40 | 1.8077e+10 | 1.15965e+07 | 0.0240397 | 2(Loss) | true |

----
### Semantic Scholar Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Semantic%20Scholar%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Semantic%20Scholar%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1125.69 | 0.103264 | 6878.81ms | 8588350 | 40 | 2.25807e+09 | 7.27596e+06 | 0.0851465 | 1(Win) | true |
| simdjson (ondemand) DID NOT CONVERGE | 1045.55 | 0.161192 | 7338.53ms | 8588350 | 40 | 6.37791e+09 | 7.83367e+06 | 3.93719 | -(Loss) | false |

----
### Semantic Scholar Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Semantic%20Scholar%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Semantic%20Scholar%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 860.616 | 0.123375 | 8059.54ms | 10377903 | 40 | 8.05219e+09 | 1.15001e+07 | 0.00355898 | 1(Win) | true |
| simdjson (ondemand) | 825.257 | 0.120041 | 8374.06ms | 10377903 | 30 | 6.21756e+09 | 1.19928e+07 | 0.167735 | 2(Loss) | true |

----
### Semantic Scholar Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Semantic%20Scholar%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Semantic%20Scholar%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1249.03 | 0.0892913 | 7353.53ms | 10377903 | 40 | 2.00242e+09 | 7.92389e+06 | 0.132902 | 1(Win) | true |
| simdjson (ondemand) | 1194.96 | 0.142196 | 7614.45ms | 10377903 | 40 | 5.54814e+09 | 8.28242e+06 | 0.0100714 | 2(Loss) | true |

----
### Semantic Scholar Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Semantic%20Scholar%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Semantic%20Scholar%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 447.272 | 0.0887906 | 5491ms | 8588350 | 30 | 7.93105e+09 | 1.83121e+07 | 0.118474 | 1(Win) | true |
| simdjson (ondemand) | 387.856 | 0.0931719 | 6348.02ms | 8588350 | 30 | 1.16137e+10 | 2.11174e+07 | 0.437092 | 2(Loss) | true |

----
### Semantic Scholar Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Semantic%20Scholar%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Semantic%20Scholar%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 559.516 | 0.0868325 | 5161.2ms | 8588350 | 30 | 4.84709e+09 | 1.46385e+07 | 0.0692904 | 1(Win) | true |
| simdjson (ondemand) | 470.934 | 0.0865851 | 5998.16ms | 8588350 | 30 | 6.80311e+09 | 1.7392e+07 | 0.103857 | 2(Loss) | true |

----
### Semantic Scholar Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Semantic%20Scholar%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Semantic%20Scholar%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 519.725 | 0.0733243 | 5720.72ms | 10377903 | 30 | 5.8491e+09 | 1.9043e+07 | 0.140901 | 1(Win) | true |
| simdjson (ondemand) | 465.92 | 0.084748 | 6358.57ms | 10377903 | 30 | 9.72247e+09 | 2.12421e+07 | 0.281773 | 2(Loss) | true |

----
### Semantic Scholar Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Semantic%20Scholar%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Semantic%20Scholar%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 639.702 | 0.106267 | 5416.55ms | 10377903 | 30 | 8.10926e+09 | 1.54715e+07 | 0.016654 | 1(Win) | true |
| simdjson (ondemand) | 565.687 | 0.130767 | 6023.25ms | 10377903 | 30 | 1.57031e+10 | 1.74958e+07 | 0.0899113 | 2(Loss) | true |

----
### Semantic Scholar Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Semantic%20Scholar%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Semantic%20Scholar%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 3065.59 | 0.091676 | 8287.75ms | 8588350 | 160 | 9.59894e+08 | 2.67175e+06 | 0.0187071 | 1(Win) | true |
| simdjson (ondemand) | 2744.67 | 0.112987 | 9259.9ms | 8588350 | 160 | 1.81893e+09 | 2.98414e+06 | 0.0527983 | 2(Loss) | true |

----
### Semantic Scholar Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Semantic%20Scholar%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Semantic%20Scholar%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 3311.95 | 0.150925 | 8116.8ms | 8588350 | 160 | 2.22891e+09 | 2.47301e+06 | 0.0558414 | 1(Win) | true |
| simdjson (ondemand) | 2946.91 | 0.117724 | 9056.89ms | 8588350 | 160 | 1.71293e+09 | 2.77935e+06 | 0.260349 | 2(Loss) | true |

----
### Semantic Scholar Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Semantic%20Scholar%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Semantic%20Scholar%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 3116.42 | 0.152892 | 9856.07ms | 10377903 | 160 | 3.7722e+09 | 3.1758e+06 | 0.0153597 | 1(Win) | true |
| simdjson (ondemand) | 2918.66 | 0.203122 | 5085.71ms | 10377903 | 80 | 3.79539e+09 | 3.39099e+06 | 0.0502782 | 2(Loss) | true |

----
### Semantic Scholar Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Semantic%20Scholar%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Semantic%20Scholar%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 3382.64 | 0.162576 | 9545.7ms | 10377903 | 160 | 3.62025e+09 | 2.92587e+06 | 0.027353 | 1(Win) | true |
| simdjson (ondemand) | 3159.01 | 0.220013 | 10185.6ms | 10377903 | 80 | 3.80107e+09 | 3.13299e+06 | 0.0425989 | 2(Loss) | true |

----
### Semantic Scholar Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Semantic%20Scholar%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Semantic%20Scholar%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 2663.71 | 0.0703686 | 9531.08ms | 8588350 | 160 | 7.49074e+08 | 3.07485e+06 | 0.101432 | 1(Win) | true |
| simdjson (ondemand) | 2218.2 | 0.0906471 | 5543.83ms | 8588350 | 80 | 8.9622e+08 | 3.6924e+06 | 0.0107923 | 2(Loss) | true |

----
### Semantic Scholar Sparse Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Semantic%20Scholar%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Semantic%20Scholar%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 2842.32 | 0.161392 | 9366.91ms | 8588350 | 80 | 1.73033e+09 | 2.88162e+06 | 0.0583897 | 1(Win) | true |
| simdjson (ondemand) | 2342 | 0.187008 | 5460.43ms | 8588350 | 30 | 1.28318e+09 | 3.49722e+06 | 0.0754745 | 2(Loss) | true |

----
### Semantic Scholar Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Semantic%20Scholar%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Semantic%20Scholar%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 2754.14 | 0.25247 | 5388.11ms | 10377903 | 40 | 3.29252e+09 | 3.59356e+06 | 0.0947239 | 1(Win) | true |
| simdjson (ondemand) | 2431.05 | 0.160416 | 6114.62ms | 10377903 | 80 | 3.41206e+09 | 4.07113e+06 | 0.0859308 | 2(Loss) | true |

----
### Semantic Scholar Sparse Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Semantic%20Scholar%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Semantic%20Scholar%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 2965.15 | 0.232903 | 5237.33ms | 10377903 | 40 | 2.41733e+09 | 3.33782e+06 | 0.0350462 | 1(Win) | true |
| simdjson (ondemand) | 2597.32 | 0.13912 | 5959.68ms | 10377903 | 80 | 2.24823e+09 | 3.81052e+06 | 0.0532478 | 2(Loss) | true |

----
### Twitter Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Twitter%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Twitter%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 2018.34 | 0.0485938 | 5632.37ms | 466906 | 1280 | 1.47109e+07 | 220615 | 0.0210518 | 1(Win) | true |
| simdjson (ondemand) | 1723.99 | 0.106786 | 6515.28ms | 466906 | 320 | 2.43428e+07 | 258282 | 0.0158839 | 2(Loss) | true |

----
### Twitter Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Twitter%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Twitter%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 2423.53 | 0.0599115 | 5166.66ms | 466906 | 640 | 7.75468e+06 | 183731 | 0.0265893 | 1(Win) | true |
| simdjson (ondemand) | 2016.03 | 0.0340943 | 6160.97ms | 466906 | 1280 | 7.25838e+06 | 220868 | 0.0973884 | 2(Loss) | true |

----
### Twitter Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Twitter%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Twitter%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 2482.97 | 0.0491932 | 6191.43ms | 631514 | 1280 | 1.82241e+07 | 242556 | 0.0925793 | 1(Win) | true |
| simdjson (ondemand) | 2174.19 | 0.1548 | 6943.79ms | 631514 | 80 | 1.47098e+07 | 277004 | 0.0351472 | 2(Loss) | true |

----
### Twitter Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Twitter%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Twitter%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 2929.95 | 0.0372252 | 5727.32ms | 631514 | 1280 | 7.49427e+06 | 205552 | 0.035246 | 1(Win) | true |
| simdjson (ondemand) | 2486.38 | 0.10554 | 6687.85ms | 631514 | 160 | 1.04565e+07 | 242223 | 0.0116743 | 2(Loss) | true |

----
### Twitter Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Twitter%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Twitter%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 757.757 | 0.0523785 | 7468.67ms | 466906 | 320 | 3.03148e+07 | 587624 | 0.0192981 | 1(Win) | true |
| simdjson (ondemand) | 378.014 | 0.0415876 | 7425.63ms | 466906 | 320 | 7.67931e+07 | 1.17794e+06 | 0.00571981 | 2(Loss) | true |

----
### Twitter Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Twitter%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Twitter%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 805.427 | 0.0669009 | 7282.78ms | 466906 | 80 | 1.09436e+07 | 552845 | 0.0255743 | 1(Win) | true |
| simdjson (ondemand) | 390.901 | 0.0302886 | 7318.82ms | 466906 | 320 | 3.80922e+07 | 1.1391e+06 | 0.0315269 | 2(Loss) | true |

----
### Twitter Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Twitter%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Twitter%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 960.75 | 0.0436269 | 7974.18ms | 631514 | 640 | 4.78666e+07 | 626863 | 0.0637041 | 1(Win) | true |
| simdjson (ondemand) | 511.024 | 0.0420141 | 7421.38ms | 631514 | 320 | 7.84557e+07 | 1.17853e+06 | 0.0915291 | 2(Loss) | true |

----
### Twitter Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Twitter%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Twitter%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1021.18 | 0.0375977 | 7777.02ms | 631514 | 640 | 3.14679e+07 | 589770 | 0.0413107 | 1(Win) | true |
| simdjson (ondemand) | 528.526 | 0.0770393 | 7312.9ms | 631514 | 40 | 3.08261e+07 | 1.13951e+06 | 0.0325524 | 2(Loss) | true |

----
### Twitter Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Twitter%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Twitter%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 4873.25 | 0.04745 | 9140.6ms | 466906 | 2560 | 4.8121e+06 | 91371.5 | 0.029376 | 1(Win) | true |
| simdjson (ondemand) | 3715.81 | 0.0602339 | 6110.93ms | 466906 | 2560 | 1.33375e+07 | 119833 | 0.0268896 | 2(Loss) | true |

----
### Twitter Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Twitter%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Twitter%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 4980.5 | 0.0435334 | 9064.86ms | 466906 | 1280 | 1.93896e+06 | 89404 | 0.000891327 | 1(Win) | true |
| simdjson (ondemand) | 3799.32 | 0.02484 | 6071.67ms | 466906 | 2560 | 2.16966e+06 | 117199 | 0.0675474 | 2(Loss) | true |

----
### Twitter Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Twitter%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Twitter%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 5526.08 | 0.0475266 | 5575.16ms | 631514 | 1280 | 3.43412e+06 | 108985 | 0.0722227 | 1(Win) | true |
| simdjson (ondemand) | 4384.34 | 0.0543407 | 7022.41ms | 631514 | 1280 | 7.13211e+06 | 137366 | 0.018897 | 2(Loss) | true |

----
### Twitter Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Twitter%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Twitter%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 5608.71 | 0.0296192 | 5549.71ms | 631514 | 2560 | 2.58956e+06 | 107379 | 0.051055 | 1(Win) | true |
| simdjson (ondemand) | 4442.41 | 0.0249872 | 6991.37ms | 631514 | 2560 | 2.93768e+06 | 135570 | 0.0252737 | 2(Loss) | true |

----
### Twitter Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Twitter%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Twitter%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 3722.51 | 0.119533 | 6152.55ms | 466906 | 160 | 3.271e+06 | 119617 | 0.0367339 | 1(Win) | true |
| simdjson (ondemand) | 2611.44 | 0.0439897 | 8697.79ms | 466906 | 2560 | 1.44026e+07 | 170510 | 0.0515661 | 2(Loss) | true |

----
### Twitter Sparse Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Twitter%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Twitter%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 3772.97 | 0.0250413 | 6118.93ms | 466906 | 2560 | 2.23587e+06 | 118018 | 0.026435 | 1(Win) | true |
| simdjson (ondemand) | 2653.6 | 0.0241881 | 8662.84ms | 466906 | 2560 | 4.21726e+06 | 167801 | 0.0316416 | 2(Loss) | true |

----
### Twitter Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Twitter%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Twitter%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 4338.44 | 0.0407082 | 7091.97ms | 631514 | 2560 | 8.17529e+06 | 138819 | 0.0119631 | 1(Win) | true |
| simdjson (ondemand) | 3188.74 | 0.0335445 | 9647.29ms | 631514 | 2560 | 1.02757e+07 | 188870 | 0.0235236 | 2(Loss) | true |

----
### Twitter Sparse Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Twitter%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Twitter%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 4397.24 | 0.0282494 | 7064.42ms | 631514 | 2560 | 3.83233e+06 | 136963 | 0.0122822 | 1(Win) | true |
| simdjson (ondemand) | 3224.72 | 0.0418842 | 9608.87ms | 631514 | 640 | 3.91618e+06 | 186763 | 0.00799539 | 2(Loss) | true |

----
### Update Center Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Update%20Center%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Update%20Center%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 689.853 | 0.0877288 | 9365.76ms | 532959 | 160 | 6.68465e+07 | 736779 | 0.00731509 | 1(Win) | true |
| simdjson (ondemand) | 688.374 | 0.0459892 | 9392.4ms | 532959 | 640 | 7.37958e+07 | 738363 | 0.101161 | 2(Loss) | true |

----
### Update Center Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Update%20Center%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Update%20Center%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (ondemand) | 876 | 0.0773349 | 9143.59ms | 532959 | 320 | 6.44289e+07 | 580216 | 0.0194841 | 1(Win) | true |
| Jsonifier (generic) | 870.904 | 0.0508658 | 9187.65ms | 532959 | 640 | 5.64e+07 | 583611 | 0.0628726 | 2(Loss) | true |

----
### Update Center Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Update%20Center%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Update%20Center%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (ondemand) | 882.889 | 0.070237 | 9663.59ms | 704785 | 320 | 9.1492e+07 | 761291 | 0.0188823 | 1(Win) | true |
| Jsonifier (generic) | 829.294 | 0.0627731 | 5110.16ms | 704785 | 320 | 8.2831e+07 | 810491 | 0.12236 | 2(Loss) | true |

----
### Update Center Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Update%20Center%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Update%20Center%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (ondemand) | 1114.03 | 0.0622855 | 9427.6ms | 704785 | 640 | 9.03803e+07 | 603337 | 0.0258649 | 1(Win) | true |
| Jsonifier (generic) | 1030.09 | 0.0520932 | 10084.7ms | 704785 | 640 | 7.39444e+07 | 652502 | 0.125906 | 2(Loss) | true |

----
### Update Center Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Update%20Center%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Update%20Center%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 528.775 | 0.0589724 | 6068.97ms | 532959 | 320 | 1.02824e+08 | 961220 | 0.103852 | 1(Win) | true |
| simdjson (ondemand) | 342.941 | 0.0588751 | 9337.75ms | 532959 | 320 | 2.43648e+08 | 1.48209e+06 | 0.00320145 | 2(Loss) | true |

----
### Update Center Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Update%20Center%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Update%20Center%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 632.628 | 0.0602014 | 5971.45ms | 532959 | 320 | 7.48608e+07 | 803426 | 0.0915324 | 1(Win) | true |
| simdjson (ondemand) | 386.183 | 0.0612587 | 9221.65ms | 532959 | 320 | 2.08011e+08 | 1.31613e+06 | 0.0129819 | 2(Loss) | true |

----
### Update Center Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Update%20Center%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Update%20Center%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 644.904 | 0.0528576 | 6576.76ms | 704785 | 320 | 9.71154e+07 | 1.04223e+06 | 0.0589147 | 1(Win) | true |
| simdjson (ondemand) | 449.407 | 0.113299 | 9421.47ms | 704785 | 80 | 2.29708e+08 | 1.49561e+06 | 0.0464237 | 2(Loss) | true |

----
### Update Center Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Update%20Center%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Update%20Center%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 760.15 | 0.0645104 | 6484.46ms | 704785 | 320 | 1.04118e+08 | 884215 | 0.278161 | 1(Win) | true |
| simdjson (ondemand) | 506.295 | 0.0627449 | 9310.46ms | 704785 | 320 | 2.22031e+08 | 1.32756e+06 | 0.0701233 | 2(Loss) | true |

----
### Update Center Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Update%20Center%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Update%20Center%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 2651.06 | 0.122751 | 9796.52ms | 532959 | 320 | 1.77234e+07 | 191723 | 0.00791608 | 1(Win) | true |
| simdjson (ondemand) | 2418.42 | 0.0848347 | 5353.3ms | 532959 | 320 | 1.01724e+07 | 210166 | 0.0872407 | 2(Loss) | true |

----
### Update Center Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Update%20Center%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Update%20Center%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 3118.47 | 0.0935423 | 9187.49ms | 532959 | 320 | 7.43823e+06 | 162987 | 0.00075159 | 1(Win) | true |
| simdjson (ondemand) | 2732.94 | 0.040884 | 5179.22ms | 532959 | 1280 | 7.40025e+06 | 185979 | 0.109363 | 2(Loss) | true |

----
### Update Center Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Update%20Center%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Update%20Center%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 3244.9 | 0.10344 | 5269.47ms | 704785 | 320 | 1.46906e+07 | 207136 | 0.0892707 | 1(Win) | true |
| simdjson (ondemand) | 2800.99 | 0.0455621 | 6133.32ms | 704785 | 1280 | 1.53005e+07 | 239963 | 0.102165 | 2(Loss) | true |

----
### Update Center Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Update%20Center%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Update%20Center%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 3617.64 | 0.0357552 | 5204.04ms | 704785 | 1280 | 5.64876e+06 | 185794 | 0.0801141 | 1(Win) | true |
| simdjson (ondemand) | 3212.78 | 0.0431621 | 5781.59ms | 704785 | 1280 | 1.04368e+07 | 209207 | 0.0504852 | 2(Loss) | true |

----
### Update Center Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Update%20Center%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Update%20Center%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 2371.67 | 0.0434367 | 5484.04ms | 532959 | 1280 | 1.10919e+07 | 214309 | 0.176593 | 1(Win) | true |
| simdjson (ondemand) | 2033.07 | 0.044953 | 6369.38ms | 532959 | 1280 | 1.61664e+07 | 250001 | 0.0321098 | 2(Loss) | true |

----
### Update Center Sparse Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Update%20Center%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Update%20Center%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 2641.68 | 0.0338933 | 5349.79ms | 532959 | 1280 | 5.44335e+06 | 192404 | 0.0816906 | 1(Win) | true |
| simdjson (ondemand) | 2343.48 | 0.0313277 | 5946.94ms | 532959 | 1280 | 5.90926e+06 | 216887 | 0.0133109 | 2(Loss) | true |

----
### Update Center Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Update%20Center%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Update%20Center%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 2700.71 | 0.0652595 | 6352.12ms | 704785 | 640 | 1.6882e+07 | 248873 | 0.0331165 | 1(Win) | true |
| simdjson (ondemand) | 2443.01 | 0.0440231 | 7024.16ms | 704785 | 1280 | 1.87774e+07 | 275126 | 0.00471652 | 2(Loss) | true |

----
### Update Center Sparse Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Update%20Center%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Update%20Center%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 3072.25 | 0.0415379 | 6036.46ms | 704785 | 1280 | 1.05706e+07 | 218776 | 0.223402 | 1(Win) | true |
| simdjson (ondemand) | 2810.09 | 0.0433094 | 6465.01ms | 704785 | 640 | 6.86777e+06 | 239186 | 0.0400789 | 2(Loss) | true |

----
### Apache Builds Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (ondemand) | 1115.26 | 0.221539 | 239.321ms | 2632 | 640 | 15911.2 | 2250.67 | 0.154714 | 1(Win) | true |
| Jsonifier (generic) | 1079.97 | 0.0964035 | 249.539ms | 2632 | 160 | 803.263 | 2324.21 | 0.0832921 | 2(Loss) | true |

----
### Apache Builds Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (ondemand) | 1279.47 | 0.300228 | 220.865ms | 2632 | 30 | 1040.72 | 1961.8 | 0.223081 | 1(Win) | true |
| Jsonifier (generic) | 1240.47 | 0.343786 | 207.719ms | 2632 | 4890 | 236638 | 2023.49 | 0.213807 | 2(Loss) | true |

----
### Apache Builds Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (ondemand) | 1396.09 | 0.385511 | 246.743ms | 3370 | 30 | 2362.82 | 2302.07 | 0.950126 | 1(Win) | true |
| Jsonifier (generic) | 1367.46 | 0.0780585 | 249.873ms | 3370 | 160 | 538.503 | 2350.25 | 0.208055 | 2(Loss) | true |

----
### Apache Builds Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (ondemand) | 1607.5 | 0.174599 | 226.778ms | 3370 | 160 | 1949.67 | 1999.3 | 0.039998 | 1(Win) | true |
| Jsonifier (generic) | 1569.67 | 0.0730851 | 229.115ms | 3370 | 80 | 179.139 | 2047.49 | 0.0299237 | 2(Loss) | true |

----
### Apache Builds Small Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Apache%20Builds%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Apache%20Builds%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 884.303 | 0.0988523 | 303.223ms | 2632 | 40 | 314.922 | 2838.47 | 0.182649 | 1(Win) | true |
| simdjson (ondemand) | 583.361 | 0.100811 | 481.052ms | 2632 | 80 | 1505.24 | 4302.77 | 0.270602 | 2(Loss) | true |

----
### Apache Builds Small Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Apache%20Builds%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Apache%20Builds%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 987.391 | 0.0527899 | 280.897ms | 2632 | 160 | 288.148 | 2542.12 | 0.263267 | 1(Win) | true |
| simdjson (ondemand) | 625.22 | 0.128528 | 458.138ms | 2632 | 30 | 798.769 | 4014.7 | 0.00166054 | 2(Loss) | true |

----
### Apache Builds Small Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Apache%20Builds%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Apache%20Builds%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1091.67 | 0.0449249 | 313.235ms | 3370 | 160 | 279.88 | 2944.01 | 0.0235593 | 1(Win) | true |
| simdjson (ondemand) | 739.438 | 0.10413 | 490.398ms | 3370 | 80 | 1638.7 | 4346.39 | 0.0905105 | 2(Loss) | true |

----
### Apache Builds Small Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Apache%20Builds%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Apache%20Builds%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1222.51 | 0.0631059 | 289.989ms | 3370 | 80 | 220.182 | 2628.91 | 0.0242437 | 1(Win) | true |
| simdjson (ondemand) | 796.532 | 0.068501 | 458.244ms | 3370 | 160 | 1222.27 | 4034.84 | 0.0162619 | 2(Loss) | true |

----
### Apache Builds Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Apache%20Builds%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Apache%20Builds%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 2043.69 | 0.0771809 | 135.1ms | 2632 | 160 | 143.775 | 1228.21 | 0.108507 | 1(Win) | true |
| simdjson (ondemand) | 1839.42 | 0.253404 | 149.142ms | 2632 | 40 | 478.297 | 1364.6 | 0 | 2(Loss) | true |

----
### Apache Builds Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Apache%20Builds%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Apache%20Builds%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 2271.77 | 0.858283 | 116.916ms | 2632 | 1280 | 115110 | 1104.89 | 2.17024 | 1(Win) | true |
| simdjson (ondemand) | 2030.22 | 0.122283 | 139.237ms | 2632 | 160 | 365.715 | 1236.36 | 0.102515 | 2(Loss) | true |

----
### Apache Builds Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Apache%20Builds%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Apache%20Builds%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 2580.12 | 0.176662 | 137.061ms | 3370 | 30 | 145.275 | 1245.63 | 0.206479 | 1(Win) | true |
| simdjson (ondemand) | 2276.52 | 0.121652 | 154.424ms | 3370 | 80 | 235.962 | 1411.75 | 0.0194832 | 2(Loss) | true |

----
### Apache Builds Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Apache%20Builds%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Apache%20Builds%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 2983.73 | 0.130457 | 122.375ms | 3370 | 80 | 157.968 | 1077.14 | 0.151793 | 1(Win) | true |
| simdjson (ondemand) | 2490.56 | 0.193665 | 144.396ms | 3370 | 80 | 499.64 | 1290.42 | 0.0484571 | 2(Loss) | true |

----
### Apache Builds Small Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Apache%20Builds%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Apache%20Builds%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1698.01 | 0.203038 | 160.432ms | 2632 | 1280 | 11530.8 | 1478.25 | 0.954023 | 1(Win) | true |
| simdjson (ondemand) | 1516.77 | 0.254113 | 168.087ms | 2632 | 4890 | 86476 | 1654.88 | 1.41515 | 2(Loss) | true |

----
### Apache Builds Small Sparse Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Apache%20Builds%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Apache%20Builds%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1950.25 | 0.112355 | 143.185ms | 2632 | 80 | 167.289 | 1287.05 | 0.0505286 | 1(Win) | true |
| simdjson (ondemand) | 1712.49 | 0.376122 | 157.331ms | 2632 | 1280 | 38903 | 1465.74 | 1.29098 | 2(Loss) | true |

----
### Apache Builds Small Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Apache%20Builds%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Apache%20Builds%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 2106.91 | 0.172168 | 166.253ms | 3370 | 40 | 275.887 | 1525.4 | 0.0721643 | 1(Win) | true |
| simdjson (ondemand) | 1987.9 | 0.209192 | 173.089ms | 3370 | 1280 | 14641 | 1616.72 | 0.0462665 | 2(Loss) | true |

----
### Apache Builds Small Sparse Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Apache%20Builds%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Apache%20Builds%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 2329.94 | 0.0820386 | 151.995ms | 3370 | 320 | 409.786 | 1379.38 | 0.0337674 | 1(Win) | true |
| simdjson (ondemand) | 2172.29 | 0.150582 | 163.296ms | 3370 | 80 | 397.063 | 1479.49 | 0.108872 | 2(Loss) | true |

----
### Canada Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Canada%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Canada%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 694.439 | 0.0746966 | 711.221ms | 4953 | 30 | 774.447 | 6801.97 | 0.0783473 | 1(Win) | true |
| simdjson (ondemand) | 568.18 | 0.0729968 | 863.675ms | 4953 | 80 | 2946.2 | 8313.48 | 0.595163 | 2(Loss) | true |

----
### Canada Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Canada%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Canada%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 828.216 | 0.0624981 | 751.828ms | 4953 | 4890 | 62128.7 | 5703.28 | 0.00840609 | 1(Win) | true |
| simdjson (ondemand) | 661.731 | 0.100205 | 918.708ms | 4953 | 160 | 8186.01 | 7138.18 | 0.0659747 | 2(Loss) | true |

----
### Canada Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Canada%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Canada%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1528.13 | 0.0462413 | 773.069ms | 11902 | 80 | 943.772 | 7427.77 | 0.0360005 | 1(Win) | true |
| simdjson (ondemand) | 1199.86 | 0.0709254 | 971.944ms | 11902 | 80 | 3601.42 | 9459.98 | 0.0586338 | 2(Loss) | true |

----
### Canada Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Canada%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Canada%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1813.37 | 0.0363827 | 805.517ms | 11902 | 80 | 414.906 | 6259.43 | 0.0675438 | 1(Win) | true |
| simdjson (ondemand) | 1367.69 | 0.0705294 | 1032.7ms | 11902 | 1280 | 43854.5 | 8299.12 | 0.127036 | 2(Loss) | true |

----
### Canada Small Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Canada%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Canada%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 622.404 | 0.0599801 | 785.797ms | 4953 | 40 | 828.831 | 7589.2 | 0.237743 | 1(Win) | true |
| simdjson (ondemand) | 499.866 | 0.0707356 | 975.407ms | 4953 | 30 | 1340.38 | 9449.63 | 0.20277 | 2(Loss) | true |

----
### Canada Small Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Canada%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Canada%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 736.557 | 0.03225 | 775.902ms | 4953 | 640 | 2737.55 | 6413.01 | 0.0820168 | 1(Win) | true |
| simdjson (ondemand) | 571.888 | 0.0759332 | 998.237ms | 4953 | 30 | 1180.05 | 8259.57 | 0.0209902 | 2(Loss) | true |

----
### Canada Small Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Canada%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Canada%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1371.83 | 0.0426866 | 874.028ms | 11902 | 80 | 997.965 | 8274.1 | 0.1644 | 1(Win) | true |
| simdjson (ondemand) | 1094.9 | 0.0519914 | 1068.62ms | 11902 | 80 | 2324.04 | 10366.8 | 0.185345 | 2(Loss) | true |

----
### Canada Small Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Canada%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Canada%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1605.39 | 0.0459549 | 842.938ms | 11902 | 30 | 316.713 | 7070.33 | 0.0485833 | 1(Win) | true |
| simdjson (ondemand) | 1236.67 | 0.0702289 | 1055.38ms | 11902 | 2560 | 106367 | 9178.42 | 0.0343953 | 2(Loss) | true |

----
### Canada Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Canada%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Canada%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 4670.37 | 0.1162 | 112.289ms | 4953 | 80 | 110.494 | 1011.39 | 0.0333811 | 1(Win) | true |
| simdjson (ondemand) | 3912.33 | 0.122905 | 132.796ms | 4953 | 80 | 176.154 | 1207.35 | 0.024854 | 2(Loss) | true |

----
### Canada Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Canada%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Canada%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 4725.14 | 0.142894 | 111.185ms | 4953 | 80 | 163.239 | 999.663 | 0.230794 | 1(Win) | true |
| simdjson (ondemand) | 3945.33 | 0.122608 | 130.8ms | 4953 | 40 | 86.1923 | 1197.25 | 0.0236709 | 2(Loss) | true |

----
### Canada Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Canada%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Canada%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 7170.27 | 0.0952909 | 171.493ms | 11902 | 80 | 182.038 | 1583.01 | 0.103549 | 1(Win) | true |
| simdjson (ondemand) | 5360.35 | 0.0451874 | 228.365ms | 11902 | 160 | 146.49 | 2117.52 | 0.0439977 | 2(Loss) | true |

----
### Canada Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Canada%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Canada%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 7247.82 | 0.0768884 | 169.293ms | 11902 | 80 | 115.994 | 1566.08 | 0.0207482 | 1(Win) | true |
| simdjson (ondemand) | 5394.42 | 0.0449935 | 226.882ms | 11902 | 160 | 143.407 | 2104.14 | 0.0145567 | 2(Loss) | true |

----
### Canada Small Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Canada%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Canada%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 3598.89 | 0.0758147 | 143.923ms | 4953 | 320 | 316.853 | 1312.5 | 0.0130969 | 1(Win) | true |
| simdjson (ondemand) | 3095.3 | 0.0941665 | 165.753ms | 4953 | 80 | 165.201 | 1526.04 | 0.125168 | 2(Loss) | true |

----
### Canada Small Sparse Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Canada%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Canada%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 3630.39 | 0.0970829 | 142.691ms | 4953 | 80 | 127.645 | 1301.11 | 0.0240237 | 1(Win) | true |
| simdjson (ondemand) | 3117.6 | 0.0566524 | 164.511ms | 4953 | 160 | 117.884 | 1515.12 | 0.0552454 | 2(Loss) | true |

----
### Canada Small Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Canada%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Canada%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 6028.57 | 0.0532384 | 203.504ms | 11902 | 160 | 160.761 | 1882.81 | 0.0335383 | 1(Win) | true |
| simdjson (ondemand) | 4644.09 | 0.0897333 | 260.774ms | 11902 | 40 | 192.4 | 2444.1 | 0.0177329 | 2(Loss) | true |

----
### Canada Small Sparse Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Canada%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Canada%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 6064.22 | 0.0837535 | 202.052ms | 11902 | 80 | 196.601 | 1871.74 | 0.175331 | 1(Win) | true |
| simdjson (ondemand) | 4676.17 | 0.0527765 | 259.7ms | 11902 | 80 | 131.29 | 2427.34 | 0.0910662 | 2(Loss) | true |

----
### CitmCatalog Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 748.448 | 0.0905094 | 457.98ms | 3223 | 160 | 2210.58 | 4106.76 | 0.0479623 | 1(Win) | true |
| simdjson (ondemand) | 695.933 | 0.139313 | 484.486ms | 3223 | 80 | 3028.74 | 4416.65 | 0.0742062 | 2(Loss) | true |

----
### CitmCatalog Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 867.938 | 0.116503 | 401.714ms | 3223 | 80 | 1361.78 | 3541.38 | 0.155548 | 1(Win) | true |
| simdjson (ondemand) | 788.643 | 0.102044 | 426.949ms | 3223 | 160 | 2530.8 | 3897.44 | 0.167537 | 2(Loss) | true |

----
### CitmCatalog Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1310.44 | 0.108878 | 468.413ms | 5839 | 80 | 1712.42 | 4249.32 | 0.122223 | 1(Win) | true |
| simdjson (ondemand) | 1204.5 | 0.183771 | 508.314ms | 5839 | 40 | 2887.22 | 4623.1 | 0.0590885 | 2(Loss) | true |

----
### CitmCatalog Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1492.19 | 0.201096 | 424.114ms | 5839 | 30 | 1689.5 | 3731.77 | 0.13826 | 1(Win) | true |
| simdjson (ondemand) | 1328.37 | 0.184086 | 484.651ms | 5839 | 40 | 2381.97 | 4191.98 | 0.0431566 | 2(Loss) | true |

----
### CitmCatalog Small Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/CitmCatalog%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/CitmCatalog%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 504.565 | 0.0829684 | 658.51ms | 3223 | 80 | 2043.63 | 6091.76 | 0.417668 | 1(Win) | true |
| simdjson (ondemand) | 313.521 | 0.115302 | 1034.48ms | 3223 | 30 | 3833.41 | 9803.8 | 0.0966545 | 2(Loss) | true |

----
### CitmCatalog Small Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/CitmCatalog%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/CitmCatalog%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 553.746 | 0.119523 | 632.035ms | 3223 | 40 | 1760.61 | 5550.73 | 0.337104 | 1(Win) | true |
| simdjson (ondemand) | 330.687 | 0.10356 | 1000.16ms | 3223 | 40 | 3706.21 | 9294.88 | 0.183682 | 2(Loss) | true |

----
### CitmCatalog Small Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/CitmCatalog%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/CitmCatalog%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 856.136 | 0.0902648 | 676.725ms | 5839 | 80 | 2757.52 | 6504.23 | 0.0357332 | 1(Win) | true |
| simdjson (ondemand) | 554.63 | 0.0851986 | 1059.34ms | 5839 | 80 | 5853.63 | 10040 | 0.106812 | 2(Loss) | true |

----
### CitmCatalog Small Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/CitmCatalog%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/CitmCatalog%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 937.988 | 0.0774097 | 675.265ms | 5839 | 80 | 1689.52 | 5936.65 | 0.0311526 | 1(Win) | true |
| simdjson (ondemand) | 586.598 | 0.0686001 | 1021.32ms | 5839 | 80 | 3392.62 | 9492.88 | 0.0350385 | 2(Loss) | true |

----
### CitmCatalog Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/CitmCatalog%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/CitmCatalog%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 3090.32 | 0.0884514 | 110.382ms | 3223 | 160 | 123.835 | 994.619 | 0.0144549 | 1(Win) | true |
| simdjson (ondemand) | 2724.3 | 0.147281 | 124.228ms | 3223 | 80 | 220.899 | 1128.25 | 0.11509 | 2(Loss) | true |

----
### CitmCatalog Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/CitmCatalog%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/CitmCatalog%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 3196.52 | 0.125389 | 107.345ms | 3223 | 80 | 116.298 | 961.575 | 0.0624366 | 1(Win) | true |
| simdjson (ondemand) | 2851.82 | 0.143687 | 119.36ms | 3223 | 160 | 383.733 | 1077.8 | 0.090544 | 2(Loss) | true |

----
### CitmCatalog Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/CitmCatalog%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/CitmCatalog%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 4653.22 | 0.108632 | 132.186ms | 5839 | 40 | 67.6 | 1196.7 | 0.0362238 | 1(Win) | true |
| simdjson (ondemand) | 4092.96 | 0.125807 | 148.526ms | 5839 | 160 | 468.742 | 1360.51 | 0.202079 | 2(Loss) | true |

----
### CitmCatalog Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/CitmCatalog%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/CitmCatalog%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 4852.83 | 0.101197 | 126.268ms | 5839 | 80 | 107.873 | 1147.47 | 0.084897 | 1(Win) | true |
| simdjson (ondemand) | 4230.26 | 0.172474 | 144.086ms | 5839 | 40 | 206.182 | 1316.35 | 0.0392345 | 2(Loss) | true |

----
### CitmCatalog Small Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/CitmCatalog%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/CitmCatalog%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 2234.63 | 0.0729642 | 150.918ms | 3223 | 160 | 161.157 | 1375.48 | 0.107574 | 1(Win) | true |
| simdjson (ondemand) | 2015.44 | 0.0998916 | 164.566ms | 3223 | 80 | 185.665 | 1525.08 | 0.152684 | 2(Loss) | true |

----
### CitmCatalog Small Sparse Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/CitmCatalog%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/CitmCatalog%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 2315.86 | 0.148187 | 145.368ms | 3223 | 30 | 116.047 | 1327.23 | 0.0702723 | 1(Win) | true |
| simdjson (ondemand) | 2121.02 | 0.0514143 | 158.39ms | 3223 | 320 | 177.643 | 1449.16 | 0.0958371 | 2(Loss) | true |

----
### CitmCatalog Small Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/CitmCatalog%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/CitmCatalog%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 3505.43 | 0.0828229 | 171.333ms | 5839 | 80 | 138.48 | 1588.54 | 0.204957 | 1(Win) | true |
| simdjson (ondemand) | 3180.84 | 0.0751629 | 188.577ms | 5839 | 80 | 138.512 | 1750.64 | 0.0364286 | 2(Loss) | true |

----
### CitmCatalog Small Sparse Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/CitmCatalog%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/CitmCatalog%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 3634.97 | 0.133562 | 166.537ms | 5839 | 40 | 167.456 | 1531.92 | 0.180817 | 1(Win) | true |
| simdjson (ondemand) | 3277.97 | 0.122106 | 180.738ms | 5839 | 30 | 129.082 | 1698.77 | 0.100173 | 2(Loss) | true |

----
### Discord Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Discord%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Discord%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1044.87 | 0.21925 | 457.104ms | 4857 | 30 | 2834.09 | 4433.1 | 0.119412 | 1(Win) | true |
| simdjson (ondemand) | 924.555 | 0.151002 | 500.314ms | 4857 | 4890 | 279864 | 5009.97 | 0.0833034 | 2(Loss) | true |

----
### Discord Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Discord%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Discord%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1248.7 | 0.206552 | 394.28ms | 4857 | 4890 | 287068 | 3709.45 | 0.172887 | 1(Win) | true |
| simdjson (ondemand) | 1119.42 | 0.160454 | 462.166ms | 4857 | 160 | 7053.02 | 4137.87 | 0.305283 | 2(Loss) | true |

----
### Discord Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Discord%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Discord%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1376.79 | 0.151847 | 478.581ms | 6701 | 80 | 3974.18 | 4641.65 | 0.19157 | 1(Win) | true |
| simdjson (ondemand) | 1263.42 | 0.258681 | 520.987ms | 6701 | 30 | 5136.05 | 5058.13 | 0.223241 | 2(Loss) | true |

----
### Discord Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Discord%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Discord%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1732.43 | 0.11733 | 416.669ms | 6701 | 40 | 749.292 | 3688.8 | 1.05748 | 1(Win) | true |
| simdjson (ondemand) | 1487.19 | 0.157818 | 479.46ms | 6701 | 160 | 7358.28 | 4297.07 | 0.139388 | 2(Loss) | true |

----
### Discord Small Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Discord%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Discord%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 554.289 | 0.0558548 | 853.502ms | 4857 | 80 | 1742.91 | 8356.65 | 0.0928266 | 1(Win) | true |
| simdjson (ondemand) | 168.102 | 0.113618 | 2744.54ms | 4857 | 4890 | 4.79283e+06 | 27554.7 | 0.21319 | 2(Loss) | true |

----
### Discord Small Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Discord%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Discord%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 646.209 | 0.1383 | 800.321ms | 4857 | 40 | 3930.92 | 7167.95 | 0.198407 | 1(Win) | true |
| simdjson (ondemand) | 176.143 | 0.0413341 | 2801.4ms | 4857 | 40 | 4725.89 | 26296.8 | 0.0400712 | 2(Loss) | true |

----
### Discord Small Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Discord%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Discord%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 710.782 | 0.108724 | 922.593ms | 6701 | 40 | 3822.25 | 8990.9 | 0.129962 | 1(Win) | true |
| simdjson (ondemand) | 236.449 | 0.055168 | 2742.83ms | 6701 | 40 | 8892.83 | 27027.3 | 0.0272638 | 2(Loss) | true |

----
### Discord Small Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Discord%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Discord%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 817.618 | 0.0882157 | 874.921ms | 6701 | 80 | 3803.3 | 7816.09 | 0.000799626 | 1(Win) | true |
| simdjson (ondemand) | 243.378 | 0.0321558 | 2787.19ms | 6701 | 80 | 5703.3 | 26257.8 | 0.0321229 | 2(Loss) | true |

----
### Discord Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Discord%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Discord%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (ondemand) | 2562.68 | 0.0714102 | 172.849ms | 4857 | 320 | 533.109 | 1807.48 | 0.0302654 | 1(Win) | true |
| Jsonifier (generic) | 2509.39 | 0.0963319 | 195.524ms | 4857 | 160 | 505.893 | 1845.86 | 0.0088027 | 2(Loss) | true |

----
### Discord Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Discord%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Discord%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (ondemand) | 2855.03 | 0.157064 | 181.273ms | 4857 | 30 | 194.8 | 1622.4 | 0.0574949 | 1(Win) | true |
| Jsonifier (generic) | 2783.69 | 0.159916 | 183.382ms | 4857 | 80 | 566.455 | 1663.97 | 0.228892 | 2(Loss) | true |

----
### Discord Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Discord%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Discord%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 3304.22 | 0.0581007 | 210.885ms | 6701 | 160 | 202.034 | 1934.06 | 0.094272 | 1(Win) | true |
| simdjson (ondemand) | 3265.99 | 0.0617947 | 212.299ms | 6701 | 160 | 233.922 | 1956.7 | 0.168295 | 2(Loss) | true |

----
### Discord Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Discord%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Discord%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (ondemand) | 3593.03 | 0.108014 | 198.385ms | 6701 | 40 | 147.631 | 1778.6 | 0.0018741 | 1(Win) | true |
| Jsonifier (generic) | 3552.64 | 0.0800596 | 199.646ms | 6701 | 80 | 165.918 | 1798.83 | 0.0347328 | 2(Loss) | true |

----
### Discord Small Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Discord%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Discord%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 2206.29 | 0.070331 | 225.477ms | 4857 | 320 | 697.678 | 2099.45 | 0.115967 | 1(Win) | true |
| simdjson (ondemand) | 1684.48 | 0.0901648 | 292.388ms | 4857 | 160 | 983.553 | 2749.81 | 0.46896 | 2(Loss) | true |

----
### Discord Small Sparse Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Discord%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Discord%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 2426.6 | 0.0980806 | 211.949ms | 4857 | 160 | 560.824 | 1908.84 | 0.086692 | 1(Win) | true |
| simdjson (ondemand) | 1804.4 | 0.0506422 | 279.359ms | 4857 | 160 | 270.406 | 2567.06 | 0.0635052 | 2(Loss) | true |

----
### Discord Small Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Discord%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Discord%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 2785.06 | 0.0607569 | 244.899ms | 6701 | 80 | 155.486 | 2294.59 | 0.0724007 | 1(Win) | true |
| simdjson (ondemand) | 2220.53 | 0.082839 | 306.567ms | 6701 | 160 | 909.399 | 2877.94 | 0.0792039 | 2(Loss) | true |

----
### Discord Small Sparse Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Discord%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Discord%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 3029.12 | 0.0913903 | 232.597ms | 6701 | 80 | 297.397 | 2109.71 | 0.0159949 | 1(Win) | true |
| simdjson (ondemand) | 2341.01 | 0.0692981 | 293.367ms | 6701 | 80 | 286.29 | 2729.84 | 0.0481029 | 2(Loss) | true |

----
### Github Events Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 953.304 | 0.0454147 | 183.178ms | 1691 | 320 | 188.872 | 1691.66 | 0.120219 | 1(Win) | true |
| simdjson (ondemand) | 942.923 | 0.114189 | 185.929ms | 1691 | 160 | 610.241 | 1710.28 | 0.0574065 | 2(Loss) | true |

----
### Github Events Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1096.91 | 0.0785534 | 169.222ms | 1691 | 160 | 213.402 | 1470.19 | 0.035272 | 1(Win) | true |
| simdjson (ondemand) | 1061.26 | 0.149671 | 173.48ms | 1691 | 80 | 413.817 | 1519.58 | 0 | 2(Loss) | true |

----
### Github Events Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (ondemand) STATISTICAL TIE | 1159.26 | 0.301412 | 190.084ms | 2158 | 320 | 9162.51 | 1775.3 | 0.159735 | 1(Tie) | true |
| Jsonifier (generic) STATISTICAL TIE | 1158.36 | 0.134127 | 191.609ms | 2158 | 40 | 227.148 | 1776.67 | 0.0595327 | 1(Tie) | true |

----
### Github Events Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (ondemand) STATISTICAL TIE | 1316.19 | 0.0984917 | 178.938ms | 2158 | 160 | 379.48 | 1563.63 | 0.177555 | 1(Tie) | true |
| Jsonifier (generic) STATISTICAL TIE | 1314.13 | 0.120833 | 178.455ms | 2158 | 80 | 286.475 | 1566.08 | 0.0207568 | 1(Tie) | true |

----
### Github Events Small Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Github%20Events%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Github%20Events%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 692.806 | 0.090576 | 246.894ms | 1691 | 320 | 1422.46 | 2327.73 | 0.0436506 | 1(Win) | true |
| simdjson (ondemand) | 585.03 | 0.141774 | 294.472ms | 1691 | 40 | 610.921 | 2756.55 | 0.0441178 | 2(Loss) | true |

----
### Github Events Small Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Github%20Events%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Github%20Events%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 766.411 | 0.0525216 | 235.13ms | 1691 | 160 | 195.416 | 2104.18 | 0.0308814 | 1(Win) | true |
| simdjson (ondemand) | 642.384 | 0.19652 | 276.202ms | 1691 | 30 | 730.185 | 2510.43 | 0.103675 | 2(Loss) | true |

----
### Github Events Small Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Github%20Events%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Github%20Events%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 829.754 | 0.101792 | 263.9ms | 2158 | 160 | 1019.89 | 2480.29 | 0.136764 | 1(Win) | true |
| simdjson (ondemand) | 736.526 | 0.124474 | 295.929ms | 2158 | 80 | 967.778 | 2794.24 | 0.141114 | 2(Loss) | true |

----
### Github Events Small Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Github%20Events%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Github%20Events%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 913.827 | 0.047961 | 249.328ms | 2158 | 160 | 186.669 | 2252.1 | 0.0499284 | 1(Win) | true |
| simdjson (ondemand) | 813.249 | 0.142404 | 280.473ms | 2158 | 40 | 519.471 | 2530.62 | 0.127934 | 2(Loss) | true |

----
### Github Events Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Github%20Events%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Github%20Events%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 3063.57 | 0.245713 | 61.4466ms | 1691 | 80 | 133.838 | 526.4 | 0.185564 | 1(Win) | true |
| simdjson (ondemand) | 2801.65 | 0.153444 | 67.3145ms | 1691 | 320 | 249.636 | 575.612 | 0.188197 | 2(Loss) | true |

----
### Github Events Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Github%20Events%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Github%20Events%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 3309.32 | 0.592972 | 58.2483ms | 1691 | 320 | 2671.95 | 487.309 | 0.164537 | 1(Win) | true |
| simdjson (ondemand) | 2966.64 | 0.139142 | 64.0976ms | 1691 | 160 | 91.5371 | 543.6 | 0.23171 | 2(Loss) | true |

----
### Github Events Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Github%20Events%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Github%20Events%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 3669.73 | 0.2649 | 65.4504ms | 2158 | 80 | 176.559 | 560.812 | 0.495027 | 1(Win) | true |
| simdjson (ondemand) | 3274.12 | 0.176348 | 72.5023ms | 2158 | 80 | 98.2981 | 628.575 | 0.155354 | 2(Loss) | true |

----
### Github Events Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Github%20Events%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Github%20Events%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 3930.58 | 0.294445 | 62.6707ms | 2158 | 160 | 380.293 | 523.594 | 0.0346046 | 1(Win) | true |
| simdjson (ondemand) | 3455.75 | 0.0992283 | 69.9005ms | 2158 | 320 | 111.748 | 595.538 | 0.13767 | 2(Loss) | true |

----
### Github Events Small Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Github%20Events%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Github%20Events%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 2308.42 | 0.295933 | 79.6481ms | 1691 | 40 | 170.964 | 698.6 | 0.0238515 | 1(Win) | true |
| simdjson (ondemand) | 1890.91 | 0.21319 | 94.9627ms | 1691 | 40 | 132.233 | 852.85 | 0.154623 | 2(Loss) | true |

----
### Github Events Small Sparse Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Github%20Events%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Github%20Events%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 2519.98 | 0.321605 | 75.7766ms | 1691 | 40 | 169.433 | 639.95 | 0.505286 | 1(Win) | true |
| simdjson (ondemand) | 2031.25 | 0.183649 | 90.7704ms | 1691 | 80 | 170.07 | 793.925 | 0.0440653 | 2(Loss) | true |

----
### Github Events Small Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Github%20Events%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Github%20Events%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 2776.59 | 0.133556 | 84.8425ms | 2158 | 640 | 627.176 | 741.208 | 0.175063 | 1(Win) | true |
| simdjson (ondemand) | 2268.52 | 0.113773 | 101.165ms | 2158 | 160 | 170.458 | 907.212 | 0.360916 | 2(Loss) | true |

----
### Github Events Small Sparse Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Github%20Events%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Github%20Events%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 2933.13 | 0.106028 | 81.8827ms | 2158 | 320 | 177.106 | 701.65 | 0.0231651 | 1(Win) | true |
| simdjson (ondemand) | 2420.46 | 0.189373 | 96.7295ms | 2158 | 80 | 207.411 | 850.263 | 0.385183 | 2(Loss) | true |

----
### Google Maps Response Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 864.979 | 0.0483138 | 518.673ms | 4390 | 80 | 437.471 | 4840.15 | 0.0335846 | 1(Win) | true |
| simdjson (ondemand) | 804.336 | 0.126987 | 562.44ms | 4390 | 40 | 1747.56 | 5205.07 | 0.103371 | 2(Loss) | true |

----
### Google Maps Response Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 941.808 | 0.0340142 | 512.838ms | 4390 | 160 | 365.801 | 4445.31 | 0.0374129 | 1(Win) | true |
| simdjson (ondemand) | 874.095 | 0.11468 | 545.858ms | 4390 | 40 | 1206.84 | 4789.68 | 0.123508 | 2(Loss) | true |

----
### Google Maps Response Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1819.98 | 0.0637118 | 507.39ms | 9378 | 40 | 392.092 | 4914.1 | 0.000678316 | 1(Win) | true |
| simdjson (ondemand) | 1500.24 | 0.168138 | 587.405ms | 9378 | 4890 | 491295 | 5961.43 | 0.0805103 | 2(Loss) | true |

----
### Google Maps Response Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1986.46 | 0.0462839 | 511.728ms | 9378 | 80 | 347.386 | 4502.26 | 0.0930954 | 1(Win) | true |
| simdjson (ondemand) | 1668.06 | 0.111048 | 563.575ms | 9378 | 4890 | 173351 | 5361.65 | 0.0514667 | 2(Loss) | true |

----
### Google Maps Response Small Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Google%20Maps%20Response%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Google%20Maps%20Response%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 582.631 | 0.0570676 | 765.544ms | 4390 | 30 | 504.478 | 7185.73 | 0.0607317 | 1(Win) | true |
| simdjson (ondemand) | 549.961 | 0.073735 | 800.375ms | 4390 | 40 | 1260.3 | 7612.6 | 0.082252 | 2(Loss) | true |

----
### Google Maps Response Small Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Google%20Maps%20Response%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Google%20Maps%20Response%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 614.161 | 0.0473241 | 774.715ms | 4390 | 30 | 312.213 | 6816.83 | 0.024932 | 1(Win) | true |
| simdjson (ondemand) | 580.752 | 0.0638606 | 812.038ms | 4390 | 80 | 1695.52 | 7208.98 | 0.0481806 | 2(Loss) | true |

----
### Google Maps Response Small Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Google%20Maps%20Response%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Google%20Maps%20Response%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1189.06 | 0.0494879 | 771.378ms | 9378 | 40 | 554.204 | 7521.52 | 0.0553164 | 1(Win) | true |
| simdjson (ondemand) | 1123.2 | 0.0793885 | 836.341ms | 9378 | 30 | 1198.8 | 7962.6 | 0.0318255 | 2(Loss) | true |

----
### Google Maps Response Small Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Google%20Maps%20Response%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Google%20Maps%20Response%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1256.61 | 0.0436534 | 806.346ms | 9378 | 40 | 386.113 | 7117.2 | 0.0252972 | 1(Win) | true |
| simdjson (ondemand) | 1187.12 | 0.054463 | 844.985ms | 9378 | 80 | 1346.86 | 7533.81 | 0.00945647 | 2(Loss) | true |

----
### Google Maps Response Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (ondemand) STATISTICAL TIE | 1436.68 | 0.156577 | 309.308ms | 4390 | 30 | 624.576 | 2914.1 | 0.117679 | 1(Tie) | true |
| Jsonifier (generic) STATISTICAL TIE | 1432.7 | 0.0466543 | 308.704ms | 4390 | 80 | 148.694 | 2922.2 | 0.0984817 | 1(Tie) | true |

----
### Google Maps Response Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (ondemand) | 1502.54 | 0.0709026 | 294.692ms | 4390 | 320 | 1248.97 | 2786.37 | 0.218557 | 1(Win) | true |
| Jsonifier (generic) | 1469.86 | 0.0783575 | 303.666ms | 4390 | 40 | 199.251 | 2848.32 | 0.128603 | 2(Loss) | true |

----
### Google Maps Response Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 2897.52 | 0.0796264 | 329.023ms | 9378 | 40 | 241.625 | 3086.62 | 0.0358947 | 1(Win) | true |
| simdjson (ondemand) | 2688.32 | 0.104115 | 359.491ms | 9378 | 40 | 479.892 | 3326.82 | 0.0137788 | 2(Loss) | true |

----
### Google Maps Response Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 2983.85 | 0.0686592 | 324.353ms | 9378 | 40 | 169.404 | 2997.32 | 0.145751 | 1(Win) | true |
| simdjson (ondemand) | 2799.67 | 0.138057 | 346.803ms | 9378 | 30 | 583.5 | 3194.5 | 0.00208696 | 2(Loss) | true |

----
### Google Maps Response Small Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Google%20Maps%20Response%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Google%20Maps%20Response%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (ondemand) | 1183.85 | 0.0805728 | 377.752ms | 4390 | 40 | 324.767 | 3536.45 | 0.0740461 | 1(Win) | true |
| Jsonifier (generic) | 1133.2 | 0.0938323 | 395.903ms | 4390 | 30 | 360.533 | 3694.53 | 0.0378795 | 2(Loss) | true |

----
### Google Maps Response Small Sparse Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Google%20Maps%20Response%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Google%20Maps%20Response%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (ondemand) | 1232.88 | 0.0712427 | 367.03ms | 4390 | 40 | 234.113 | 3395.8 | 0.0274774 | 1(Win) | true |
| Jsonifier (generic) | 1169.21 | 0.068144 | 386.03ms | 4390 | 30 | 178.616 | 3580.73 | 0.0242095 | 2(Loss) | true |

----
### Google Maps Response Small Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Google%20Maps%20Response%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Google%20Maps%20Response%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (ondemand) STATISTICAL TIE | 2252.02 | 0.0620505 | 430.475ms | 9378 | 40 | 242.9 | 3971.35 | 0.000419674 | 1(Tie) | true |
| Jsonifier (generic) STATISTICAL TIE | 2250.16 | 0.0554426 | 431.851ms | 9378 | 40 | 194.24 | 3974.62 | 0.0923761 | 1(Tie) | true |

----
### Google Maps Response Small Sparse Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Google%20Maps%20Response%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Google%20Maps%20Response%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (ondemand) | 2343.04 | 0.0449985 | 413.188ms | 9378 | 80 | 236.02 | 3817.07 | 0.0157164 | 1(Win) | true |
| Jsonifier (generic) | 2324.69 | 0.0720078 | 420.407ms | 9378 | 30 | 230.234 | 3847.2 | 0.0225323 | 2(Loss) | true |

----
### Instruments Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Instruments%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Instruments%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1357.83 | 0.185314 | 350.7ms | 4669 | 40 | 1477.18 | 3279.28 | 0.339895 | 1(Win) | true |
| simdjson (ondemand) | 1053.21 | 0.048052 | 468.793ms | 4669 | 160 | 660.324 | 4227.73 | 0.0119759 | 2(Loss) | true |

----
### Instruments Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Instruments%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Instruments%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1475.67 | 0.0773195 | 327.745ms | 4669 | 160 | 870.898 | 3017.41 | 0.0111838 | 1(Win) | true |
| simdjson (ondemand) | 1117.08 | 0.0652585 | 440.422ms | 4669 | 80 | 541.304 | 3986.01 | 0.25181 | 2(Loss) | true |

----
### Instruments Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 2064.05 | 0.0897502 | 394.442ms | 7932 | 30 | 324.576 | 3664.9 | 0.143 | 1(Win) | true |
| simdjson (ondemand) | 1689.31 | 0.0738854 | 493.901ms | 7932 | 80 | 875.696 | 4477.89 | 0.289753 | 2(Loss) | true |

----
### Instruments Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 2203.29 | 0.0918864 | 371.639ms | 7932 | 80 | 796.182 | 3433.29 | 0.122545 | 1(Win) | true |
| simdjson (ondemand) | 1785.64 | 0.071115 | 477.048ms | 7932 | 40 | 363.046 | 4236.32 | 0.332957 | 2(Loss) | true |

----
### Instruments Small Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Instruments%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Instruments%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 480.608 | 0.086175 | 991.045ms | 4669 | 30 | 1912.27 | 9264.73 | 0.243809 | 1(Win) | true |
| simdjson (ondemand) | 184.213 | 0.191957 | 2320.64ms | 4669 | 4890 | 1.05275e+07 | 24171.5 | 0.0519591 | 2(Loss) | true |

----
### Instruments Small Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Instruments%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Instruments%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 498.35 | 0.0361151 | 957.417ms | 4669 | 80 | 833.003 | 8934.9 | 0.0436681 | 1(Win) | true |
| simdjson (ondemand) | 202.737 | 0.0344705 | 2320.19ms | 4669 | 80 | 4585.27 | 21962.9 | 0.176974 | 2(Loss) | true |

----
### Instruments Small Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Instruments%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Instruments%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 768.815 | 0.0428684 | 1048.91ms | 7932 | 80 | 1423.27 | 9839.23 | 0.033042 | 1(Win) | true |
| simdjson (ondemand) | 316.048 | 0.188168 | 2311.78ms | 7932 | 4890 | 9.9188e+06 | 23934.8 | 0.176153 | 2(Loss) | true |

----
### Instruments Small Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Instruments%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Instruments%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 787.769 | 0.0411235 | 1029.42ms | 7932 | 80 | 1247.49 | 9602.49 | 0.08299 | 1(Win) | true |
| simdjson (ondemand) | 348.315 | 0.0386753 | 2301.91ms | 7932 | 40 | 2821.95 | 21717.5 | 0.336876 | 2(Loss) | true |

----
### Instruments Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Instruments%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Instruments%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 3016.25 | 0.097513 | 160.913ms | 4669 | 80 | 165.778 | 1476.24 | 0.0228569 | 1(Win) | true |
| simdjson (ondemand) | 2741.53 | 0.143383 | 175.796ms | 4669 | 30 | 162.695 | 1624.17 | 0.0533322 | 2(Loss) | true |

----
### Instruments Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Instruments%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Instruments%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 3227.62 | 0.0952895 | 150.205ms | 4669 | 80 | 138.249 | 1379.56 | 0.046189 | 1(Win) | true |
| simdjson (ondemand) | 2901.35 | 0.141836 | 167.783ms | 4669 | 30 | 142.148 | 1534.7 | 0.00217193 | 2(Loss) | true |

----
### Instruments Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Instruments%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Instruments%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 4453.5 | 0.0766173 | 184.841ms | 7932 | 80 | 135.49 | 1698.56 | 0.040459 | 1(Win) | true |
| simdjson (ondemand) | 4099.91 | 0.0641397 | 198.751ms | 7932 | 160 | 224.073 | 1845.05 | 0.141116 | 2(Loss) | true |

----
### Instruments Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Instruments%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Instruments%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 4741.37 | 0.13307 | 174.16ms | 7932 | 30 | 135.22 | 1595.43 | 0.173111 | 1(Win) | true |
| simdjson (ondemand) | 4306.6 | 0.117332 | 191.085ms | 7932 | 40 | 169.897 | 1756.5 | 0.612976 | 2(Loss) | true |

----
### Instruments Small Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Instruments%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Instruments%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 2335.45 | 0.0757134 | 207.305ms | 4669 | 80 | 166.703 | 1906.58 | 0.0853041 | 1(Win) | true |
| simdjson (ondemand) | 1786.78 | 0.0654978 | 265.48ms | 4669 | 160 | 426.264 | 2492.03 | 0.111231 | 2(Loss) | true |

----
### Instruments Small Sparse Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Instruments%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Instruments%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 2443.49 | 0.0673936 | 196.881ms | 4669 | 80 | 120.658 | 1822.28 | 0.031544 | 1(Win) | true |
| simdjson (ondemand) | 1834.88 | 0.0858321 | 258.734ms | 4669 | 80 | 347.073 | 2426.7 | 0.100858 | 2(Loss) | true |

----
### Instruments Small Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Instruments%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Instruments%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 3445.71 | 0.0880937 | 235.867ms | 7932 | 80 | 299.218 | 2195.35 | 0.0307563 | 1(Win) | true |
| simdjson (ondemand) | 2791.23 | 0.0624923 | 287.292ms | 7932 | 160 | 458.931 | 2710.11 | 0.186687 | 2(Loss) | true |

----
### Instruments Small Sparse Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Instruments%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Instruments%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 3553.93 | 0.10136 | 228.783ms | 7932 | 30 | 139.638 | 2128.5 | 0.00156607 | 1(Win) | true |
| simdjson (ondemand) | 2852.69 | 0.0713694 | 280.296ms | 7932 | 80 | 286.531 | 2651.72 | 0.0245184 | 2(Loss) | true |

----
### Marine IK Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 674.902 | 0.163626 | 659.95ms | 4604 | 1280 | 145045 | 6505.71 | 0.119557 | 1(Win) | true |
| simdjson (ondemand) | 537.277 | 0.0714441 | 839.286ms | 4604 | 80 | 2727.07 | 8172.16 | 0.298699 | 2(Loss) | true |

----
### Marine IK Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 774.101 | 0.0608369 | 671.258ms | 4604 | 320 | 3810.31 | 5672.02 | 0.00881443 | 1(Win) | true |
| simdjson (ondemand) | 595.535 | 0.0934605 | 829.647ms | 4604 | 4890 | 232178 | 7372.73 | 0.0367493 | 2(Loss) | true |

----
### Marine IK Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 2180.22 | 0.251368 | 787.814ms | 18245 | 2560 | 1.03026e+06 | 7980.76 | 0.122142 | 1(Win) | true |
| simdjson (ondemand) | 1825.19 | 0.345644 | 976.525ms | 18245 | 80 | 86860.6 | 9533.16 | 0.0331847 | 2(Loss) | true |

----
### Marine IK Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 2597.02 | 0.0940505 | 781.931ms | 18245 | 80 | 3176.51 | 6699.91 | 0.048671 | 1(Win) | true |
| simdjson (ondemand) | 2002.82 | 0.0598778 | 954.879ms | 18245 | 4890 | 132325 | 8687.63 | 0.084115 | 2(Loss) | true |

----
### Marine IK Small Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Marine%20IK%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Marine%20IK%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 310.119 | 0.0716286 | 1440.75ms | 4604 | 40 | 4113.84 | 14158.2 | 0.054062 | 1(Win) | true |
| simdjson (ondemand) | 172.405 | 0.0864275 | 2614.58ms | 4604 | 40 | 19379.1 | 25467.4 | 0.185807 | 2(Loss) | true |

----
### Marine IK Small Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Marine%20IK%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Marine%20IK%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 337.666 | 0.0345081 | 1434.29ms | 4604 | 4890 | 98457.4 | 13003.2 | 0.0803037 | 1(Win) | true |
| simdjson (ondemand) | 181.764 | 0.0618681 | 2614.66ms | 4604 | 40 | 8934.11 | 24156.2 | 0.00703803 | 2(Loss) | true |

----
### Marine IK Small Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Marine%20IK%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Marine%20IK%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1115.07 | 0.183546 | 1583.38ms | 18245 | 30 | 24609 | 15604.2 | 0.0495347 | 1(Win) | true |
| simdjson (ondemand) | 625.457 | 0.148651 | 2746.37ms | 18245 | 4890 | 8.36256e+06 | 27819.3 | 0.0646465 | 2(Loss) | true |

----
### Marine IK Small Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Marine%20IK%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Marine%20IK%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1208.99 | 0.0575327 | 1592.08ms | 18245 | 40 | 2742.41 | 14392 | 0.00856884 | 1(Win) | true |
| simdjson (ondemand) | 683.413 | 0.0422161 | 2745ms | 18245 | 4890 | 564920 | 25460.1 | 0.0359708 | 2(Loss) | true |

----
### Marine IK Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Marine%20IK%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Marine%20IK%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 2277.48 | 0.0580063 | 207.748ms | 4604 | 160 | 200.093 | 1927.88 | 0.0924796 | 1(Win) | true |
| simdjson (ondemand) | 2057.36 | 0.328533 | 229.073ms | 4604 | 40 | 1966.39 | 2134.15 | 0.0164027 | 2(Loss) | true |

----
### Marine IK Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Marine%20IK%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Marine%20IK%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 2313.22 | 0.0530047 | 206.89ms | 4604 | 160 | 161.952 | 1898.1 | 0.0658987 | 1(Win) | true |
| simdjson (ondemand) | 2096.09 | 0.137905 | 227.714ms | 4604 | 160 | 1335.16 | 2094.72 | 0.124265 | 2(Loss) | true |

----
### Marine IK Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Marine%20IK%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Marine%20IK%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 6261.59 | 0.038585 | 293.31ms | 18245 | 160 | 183.939 | 2778.81 | 0.0638354 | 1(Win) | true |
| simdjson (ondemand) | 5075.88 | 0.322192 | 366.887ms | 18245 | 30 | 3659.44 | 3427.93 | 0.0252889 | 2(Loss) | true |

----
### Marine IK Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Marine%20IK%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Marine%20IK%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 6326.75 | 0.0467995 | 295.63ms | 18245 | 160 | 265.05 | 2750.19 | 0.0320535 | 1(Win) | true |
| simdjson (ondemand) | 5107.44 | 0.131161 | 368.812ms | 18245 | 160 | 3194.58 | 3406.76 | 0.147535 | 2(Loss) | true |

----
### Marine IK Small Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Marine%20IK%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Marine%20IK%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1723.95 | 0.0503292 | 271.546ms | 4604 | 160 | 262.893 | 2546.89 | 0.0122714 | 1(Win) | true |
| simdjson (ondemand) | 1252.59 | 0.178095 | 377.195ms | 4604 | 40 | 1558.88 | 3505.3 | 0.120624 | 2(Loss) | true |

----
### Marine IK Small Sparse Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Marine%20IK%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Marine%20IK%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1742.45 | 0.0694148 | 268.705ms | 4604 | 80 | 244.762 | 2519.85 | 0.0119069 | 1(Win) | true |
| simdjson (ondemand) | 1255.91 | 0.207595 | 375.159ms | 4604 | 40 | 2106.92 | 3496.05 | 0.0605812 | 2(Loss) | true |

----
### Marine IK Small Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Marine%20IK%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Marine%20IK%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 5163.71 | 0.0368776 | 360.194ms | 18245 | 160 | 247.064 | 3369.63 | 0.190496 | 1(Win) | true |
| simdjson (ondemand) | 3617.01 | 0.073494 | 529.06ms | 18245 | 160 | 1999.92 | 4810.55 | 0.0607669 | 2(Loss) | true |

----
### Marine IK Small Sparse Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Marine%20IK%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Marine%20IK%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 5161.97 | 0.0889514 | 361.482ms | 18245 | 30 | 269.702 | 3370.77 | 0.102951 | 1(Win) | true |
| simdjson (ondemand) | 3639.67 | 0.148664 | 524.948ms | 18245 | 40 | 2020.4 | 4780.6 | 0.0404576 | 2(Loss) | true |

----
### Mesh Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Mesh%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Mesh%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 781.466 | 0.113806 | 162.957ms | 1219 | 80 | 229.301 | 1487.62 | 0.129234 | 1(Win) | true |
| simdjson (ondemand) | 549.5 | 0.112166 | 229.062ms | 1219 | 80 | 450.494 | 2115.61 | 0.10565 | 2(Loss) | true |

----
### Mesh Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Mesh%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Mesh%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 948.529 | 0.0950729 | 150.759ms | 1219 | 80 | 108.62 | 1225.61 | 0.0275297 | 1(Win) | true |
| simdjson (ondemand) | 694.514 | 0.13573 | 192.215ms | 1219 | 40 | 206.471 | 1673.88 | 0.0890352 | 2(Loss) | true |

----
### Mesh Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Mesh%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Mesh%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1300.63 | 0.191624 | 172.077ms | 2157 | 30 | 275.559 | 1581.6 | 0.0589772 | 1(Win) | true |
| simdjson (ondemand) | 942.203 | 0.0964797 | 233.613ms | 2157 | 80 | 354.956 | 2183.26 | 0.192169 | 2(Loss) | true |

----
### Mesh Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Mesh%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Mesh%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1559.56 | 0.105847 | 160.88ms | 2157 | 80 | 155.937 | 1319.01 | 0.194652 | 1(Win) | true |
| simdjson (ondemand) | 1206.47 | 0.0978868 | 197.516ms | 2157 | 80 | 222.847 | 1705.04 | 0.0374032 | 2(Loss) | true |

----
### Mesh Small Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Mesh%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Mesh%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 646.635 | 0.0981249 | 193.225ms | 1219 | 80 | 248.964 | 1797.81 | 0.60225 | 1(Win) | true |
| simdjson (ondemand) | 385.722 | 0.124354 | 320.74ms | 1219 | 30 | 421.403 | 3013.9 | 0.173942 | 2(Loss) | true |

----
### Mesh Small Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Mesh%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Mesh%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 754.705 | 0.0743194 | 184.303ms | 1219 | 80 | 104.845 | 1540.38 | 0.0454228 | 1(Win) | true |
| simdjson (ondemand) | 454.406 | 0.0600918 | 285.666ms | 1219 | 320 | 756.309 | 2558.35 | 0.0485168 | 2(Loss) | true |

----
### Mesh Small Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Mesh%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Mesh%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1086.17 | 0.0982968 | 204.269ms | 2157 | 40 | 138.625 | 1893.88 | 0.0611247 | 1(Win) | true |
| simdjson (ondemand) | 670.348 | 0.122434 | 329.712ms | 2157 | 30 | 423.471 | 3068.67 | 0.0282504 | 2(Loss) | true |

----
### Mesh Small Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Mesh%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Mesh%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1250.12 | 0.125265 | 194.397ms | 2157 | 40 | 169.949 | 1645.5 | 0.200146 | 1(Win) | true |
| simdjson (ondemand) | 796.313 | 0.0820685 | 291.129ms | 2157 | 40 | 179.782 | 2583.25 | 0.0702754 | 2(Loss) | true |

----
### Mesh Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Mesh%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Mesh%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1897.58 | 0.238692 | 70.675ms | 1219 | 80 | 171.069 | 612.638 | 0.21378 | 1(Win) | true |
| simdjson (ondemand) | 1462.48 | 0.182628 | 90.8977ms | 1219 | 80 | 168.597 | 794.9 | 0.0817045 | 2(Loss) | true |

----
### Mesh Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Mesh%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Mesh%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1961.16 | 0.21007 | 68.5237ms | 1219 | 80 | 124.05 | 592.775 | 0.0547968 | 1(Win) | true |
| simdjson (ondemand) | 1645.01 | 0.120072 | 80.5966ms | 1219 | 160 | 115.205 | 706.7 | 0.460224 | 2(Loss) | true |

----
### Mesh Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Mesh%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Mesh%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 3080.95 | 0.211506 | 76.8815ms | 2157 | 80 | 159.539 | 667.675 | 0.142083 | 1(Win) | true |
| simdjson (ondemand) | 2458.41 | 0.103759 | 94.2393ms | 2157 | 160 | 120.604 | 836.75 | 0.0538084 | 2(Loss) | true |

----
### Mesh Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Mesh%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Mesh%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 3164.08 | 0.233532 | 74.6967ms | 2157 | 30 | 69.154 | 650.133 | 0.401524 | 1(Win) | true |
| simdjson (ondemand) | 2751.56 | 0.0649862 | 84.7382ms | 2157 | 640 | 151.066 | 747.605 | 0.0152547 | 2(Loss) | true |

----
### Mesh Small Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Mesh%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Mesh%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1777.64 | 0.173494 | 75.3734ms | 1219 | 80 | 102.987 | 653.975 | 0.152678 | 1(Win) | true |
| simdjson (ondemand) | 1407.41 | 0.0599476 | 94.1806ms | 1219 | 640 | 156.923 | 826.003 | 0.314157 | 2(Loss) | true |

----
### Mesh Small Sparse Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Mesh%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Mesh%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1820.18 | 0.229369 | 74.0536ms | 1219 | 80 | 171.686 | 638.688 | 0.103621 | 1(Win) | true |
| simdjson (ondemand) | 1579.31 | 0.289568 | 83.59ms | 1219 | 30 | 136.3 | 736.1 | 0.122117 | 2(Loss) | true |

----
### Mesh Small Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Mesh%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Mesh%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 2914.81 | 0.20426 | 80.9591ms | 2157 | 30 | 62.3402 | 705.733 | 0.249706 | 1(Win) | true |
| simdjson (ondemand) | 2363.72 | 0.117142 | 98.0599ms | 2157 | 160 | 166.286 | 870.269 | 0.0352027 | 2(Loss) | true |

----
### Mesh Small Sparse Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Mesh%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Mesh%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 2979.78 | 0.10553 | 80.0758ms | 2157 | 320 | 169.838 | 690.344 | 0.436463 | 1(Win) | true |
| simdjson (ondemand) | 2640.79 | 0.121562 | 88.303ms | 2157 | 80 | 71.7328 | 778.962 | 0.0369217 | 2(Loss) | true |

----
### Semantic Scholar Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1384.03 | 0.257761 | 257.645ms | 3450 | 80 | 3003.81 | 2377.25 | 0.557397 | 1(Win) | true |
| simdjson (ondemand) | 1325.57 | 0.196181 | 265.651ms | 3450 | 80 | 1896.86 | 2482.07 | 0.251173 | 2(Loss) | true |

----
### Semantic Scholar Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1568.97 | 0.514115 | 241.077ms | 3450 | 40 | 4649.31 | 2097.03 | 1.3969 | 1(Win) | true |
| simdjson (ondemand) | 1467.16 | 0.309042 | 254.488ms | 3450 | 160 | 7684.93 | 2242.55 | 0.512637 | 2(Loss) | true |

----
### Semantic Scholar Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (ondemand) STATISTICAL TIE | 1581.39 | 0.25502 | 275.946ms | 4321 | 640 | 28263 | 2605.83 | 1.0266 | 1(Tie) | true |
| Jsonifier (generic) STATISTICAL TIE | 1571.99 | 0.259807 | 279.594ms | 4321 | 160 | 7421.5 | 2621.41 | 0.186573 | 1(Tie) | true |

----
### Semantic Scholar Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1672.15 | 0.738279 | 262.121ms | 4321 | 640 | 211854 | 2464.38 | 0.0410388 | 1(Win) | true |
| simdjson (ondemand) | 1589.91 | 0.242372 | 265.559ms | 4321 | 4890 | 192974 | 2591.87 | 0.580819 | 2(Loss) | true |

----
### Semantic Scholar Small Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Semantic%20Scholar%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Semantic%20Scholar%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 771.192 | 0.132968 | 476.813ms | 3450 | 40 | 1287.26 | 4266.35 | 0.383131 | 1(Win) | true |
| simdjson (ondemand) | 538.081 | 0.0848577 | 658.735ms | 3450 | 80 | 2153.85 | 6114.65 | 0.0845612 | 2(Loss) | true |

----
### Semantic Scholar Small Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Semantic%20Scholar%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Semantic%20Scholar%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 799.256 | 0.203168 | 472.032ms | 3450 | 40 | 2797.95 | 4116.55 | 0.0295642 | 1(Win) | true |
| simdjson (ondemand) | 575.03 | 0.100882 | 634.153ms | 3450 | 80 | 2665.48 | 5721.75 | 0.140929 | 2(Loss) | true |

----
### Semantic Scholar Small Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Semantic%20Scholar%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Semantic%20Scholar%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 851.552 | 0.663605 | 497.495ms | 4321 | 640 | 660003 | 4839.2 | 1.22218 | 1(Win) | true |
| simdjson (ondemand) | 676.745 | 0.069277 | 653.016ms | 4321 | 80 | 1423.6 | 6089.19 | 0.0531398 | 2(Loss) | true |

----
### Semantic Scholar Small Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Semantic%20Scholar%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Semantic%20Scholar%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 971.98 | 0.215042 | 479.506ms | 4321 | 160 | 13299.1 | 4239.62 | 0.0228447 | 1(Win) | true |
| simdjson (ondemand) | 724.987 | 0.0790493 | 632.378ms | 4321 | 30 | 605.655 | 5684 | 0.0755938 | 2(Loss) | true |

----
### Semantic Scholar Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 3783.66 | 0.115259 | 98.2118ms | 3450 | 160 | 160.724 | 869.575 | 0.223746 | 1(Win) | true |
| simdjson (ondemand) | 3152.79 | 0.163539 | 113.815ms | 3450 | 40 | 116.507 | 1043.58 | 0.0630447 | 2(Loss) | true |

----
### Semantic Scholar Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 4099.59 | 0.114657 | 93.0508ms | 3450 | 160 | 135.48 | 802.562 | 0.141935 | 1(Win) | true |
| simdjson (ondemand) | 3384.41 | 0.071837 | 110.136ms | 3450 | 320 | 156.07 | 972.156 | 0.133902 | 2(Loss) | true |

----
### Semantic Scholar Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 4141.66 | 0.0901086 | 111.238ms | 4321 | 160 | 128.609 | 994.969 | 0.1474 | 1(Win) | true |
| simdjson (ondemand) | 3637.57 | 0.185232 | 124.089ms | 4321 | 40 | 176.131 | 1132.85 | 0.157668 | 2(Loss) | true |

----
### Semantic Scholar Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 4448.86 | 0.172149 | 105.572ms | 4321 | 640 | 1627.28 | 926.266 | 0.000337377 | 1(Win) | true |
| simdjson (ondemand) | 3899.85 | 0.136998 | 118.674ms | 4321 | 80 | 167.644 | 1056.66 | 0.246631 | 2(Loss) | true |

----
### Semantic Scholar Small Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Semantic%20Scholar%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Semantic%20Scholar%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 3142.86 | 0.160759 | 116.963ms | 3450 | 40 | 113.292 | 1046.88 | 0.0787439 | 1(Win) | true |
| simdjson (ondemand) | 2439.97 | 0.0741149 | 147.852ms | 3450 | 160 | 159.809 | 1348.45 | 0.178299 | 2(Loss) | true |

----
### Semantic Scholar Small Sparse Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Semantic%20Scholar%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Semantic%20Scholar%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 3362.41 | 0.104417 | 110.845ms | 3450 | 160 | 167.031 | 978.519 | 0.0990998 | 1(Win) | true |
| simdjson (ondemand) | 2581.42 | 0.0683895 | 141.743ms | 3450 | 160 | 121.568 | 1274.56 | 0.0127511 | 2(Loss) | true |

----
### Semantic Scholar Small Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Semantic%20Scholar%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Semantic%20Scholar%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 3458.47 | 0.0840945 | 130.803ms | 4321 | 160 | 160.641 | 1191.52 | 0.169714 | 1(Win) | true |
| simdjson (ondemand) | 2865.94 | 0.0650719 | 156.368ms | 4321 | 160 | 140.069 | 1437.86 | 0.163705 | 2(Loss) | true |

----
### Semantic Scholar Small Sparse Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Semantic%20Scholar%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Semantic%20Scholar%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 3679.42 | 0.0755434 | 125.87ms | 4321 | 320 | 229.062 | 1119.97 | 0.0745556 | 1(Win) | true |
| simdjson (ondemand) | 3005.49 | 0.160468 | 151.311ms | 4321 | 40 | 193.631 | 1371.1 | 0.097151 | 2(Loss) | true |

----
### Twitter Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Twitter%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Twitter%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1699.54 | 0.149168 | 178.562ms | 2889 | 40 | 233.907 | 1621.12 | 0.0303379 | 1(Win) | true |
| simdjson (ondemand) | 1421.78 | 0.175265 | 209.504ms | 2889 | 160 | 1845.63 | 1937.83 | 0.170908 | 2(Loss) | true |

----
### Twitter Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Twitter%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Twitter%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1731.54 | 0.605408 | 179.933ms | 2889 | 30 | 2783.87 | 1591.17 | 0.437646 | 1(Win) | true |
| simdjson (ondemand) | 1458.89 | 0.117107 | 209.547ms | 2889 | 320 | 1565.17 | 1888.53 | 0.16256 | 2(Loss) | true |

----
### Twitter Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 2042.93 | 0.283946 | 193.769ms | 3808 | 80 | 2038.21 | 1777.64 | 1.8517 | 1(Win) | true |
| simdjson (ondemand) | 1795.77 | 0.152986 | 217.768ms | 3808 | 160 | 1531.49 | 2022.3 | 0.40752 | 2(Loss) | true |

----
### Twitter Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 2064.89 | 0.322209 | 194.36ms | 3808 | 30 | 963.375 | 1758.73 | 0.00758064 | 1(Win) | true |
| simdjson (ondemand) | 1851.8 | 0.133784 | 216.716ms | 3808 | 160 | 1101.38 | 1961.12 | 0.174631 | 2(Loss) | true |

----
### Twitter Small Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Twitter%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Twitter%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 593.483 | 0.103859 | 503.226ms | 2889 | 30 | 697.413 | 4642.37 | 0.0201006 | 1(Win) | true |
| simdjson (ondemand) | 332.944 | 0.0735338 | 892.34ms | 2889 | 30 | 1110.83 | 8275.17 | 0.010472 | 2(Loss) | true |

----
### Twitter Small Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Twitter%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Twitter%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 611.86 | 0.0408033 | 509.702ms | 2889 | 160 | 540.134 | 4502.94 | 0.115347 | 1(Win) | true |
| simdjson (ondemand) | 337.797 | 0.054588 | 877.115ms | 2889 | 80 | 1585.87 | 8156.27 | 0.0226768 | 2(Loss) | true |

----
### Twitter Small Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Twitter%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Twitter%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 739.21 | 0.0671991 | 538.878ms | 3808 | 40 | 435.959 | 4912.8 | 0.0461593 | 1(Win) | true |
| simdjson (ondemand) | 446.107 | 0.0501025 | 873.186ms | 3808 | 80 | 1330.84 | 8140.64 | 0.103846 | 2(Loss) | true |

----
### Twitter Small Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Twitter%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Twitter%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 761.805 | 0.0306952 | 540.737ms | 3808 | 160 | 342.583 | 4767.09 | 0.0241296 | 1(Win) | true |
| simdjson (ondemand) | 451.709 | 0.0676664 | 874.682ms | 3808 | 40 | 1183.81 | 8039.68 | 0.0175204 | 2(Loss) | true |

----
### Twitter Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Twitter%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Twitter%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 3821.11 | 0.18858 | 82.0298ms | 2889 | 80 | 147.91 | 721.038 | 0.314772 | 1(Win) | true |
| simdjson (ondemand) | 3299.85 | 0.139848 | 94.0228ms | 2889 | 80 | 109.072 | 834.938 | 0.118133 | 2(Loss) | true |

----
### Twitter Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Twitter%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Twitter%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 3911.23 | 0.130093 | 80.4253ms | 2889 | 80 | 67.1842 | 704.425 | 0.00354887 | 1(Win) | true |
| simdjson (ondemand) | 3362.67 | 0.177929 | 92.3559ms | 2889 | 80 | 170.024 | 819.337 | 0.038126 | 2(Loss) | true |

----
### Twitter Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Twitter%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Twitter%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 4448.44 | 0.171126 | 92.6034ms | 3808 | 80 | 156.136 | 816.375 | 0.795941 | 1(Win) | true |
| simdjson (ondemand) | 3919.27 | 0.110372 | 103.353ms | 3808 | 160 | 167.348 | 926.6 | 0.0864118 | 2(Loss) | true |

----
### Twitter Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Twitter%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Twitter%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 4522.11 | 0.0758322 | 91.2029ms | 3808 | 320 | 118.678 | 803.075 | 0.0241318 | 1(Win) | true |
| simdjson (ondemand) | 3990.21 | 0.142891 | 102.079ms | 3808 | 40 | 67.6506 | 910.125 | 0.0467187 | 2(Loss) | true |

----
### Twitter Small Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Twitter%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Twitter%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 3036.65 | 0.0688773 | 101.381ms | 2889 | 320 | 124.971 | 907.303 | 0.0272024 | 1(Win) | true |
| simdjson (ondemand) | 2472.65 | 0.0837618 | 122.221ms | 2889 | 160 | 139.374 | 1114.26 | 0.0297372 | 2(Loss) | true |

----
### Twitter Small Sparse Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Twitter%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Twitter%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 3080.58 | 0.0697748 | 100.571ms | 2889 | 640 | 249.234 | 894.366 | 0.220263 | 1(Win) | true |
| simdjson (ondemand) | 2514.53 | 0.132224 | 121.351ms | 2889 | 40 | 83.959 | 1095.7 | 0.0212999 | 2(Loss) | true |

----
### Twitter Small Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Twitter%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Twitter%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 3559.69 | 0.0804791 | 113.119ms | 3808 | 160 | 107.859 | 1020.2 | 0.0587774 | 1(Win) | true |
| simdjson (ondemand) | 3009.31 | 0.0895496 | 132.393ms | 3808 | 320 | 373.712 | 1206.78 | 0.0478833 | 2(Loss) | true |

----
### Twitter Small Sparse Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Twitter%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Twitter%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 3618.52 | 0.145027 | 112.084ms | 3808 | 80 | 169.481 | 1003.61 | 0.233452 | 1(Win) | true |
| simdjson (ondemand) | 3062.44 | 0.129377 | 130.756ms | 3808 | 80 | 188.306 | 1185.85 | 0.126652 | 2(Loss) | true |

----
### Update Center Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Update%20Center%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Update%20Center%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (ondemand) | 1534.28 | 0.143409 | 301.102ms | 4557 | 160 | 2640.11 | 2832.53 | 0.316751 | 1(Win) | true |
| Jsonifier (generic) | 1503.66 | 0.249107 | 302.899ms | 4557 | 320 | 16587.4 | 2890.2 | 0.0169726 | 2(Loss) | true |

----
### Update Center Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Update%20Center%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Update%20Center%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1658.45 | 0.372808 | 297.047ms | 4557 | 1280 | 122162 | 2620.46 | 0.671224 | 1(Win) | true |
| simdjson (ondemand) | 1603.68 | 0.210377 | 298.472ms | 4557 | 2560 | 83206.2 | 2709.94 | 0.0568617 | 2(Loss) | true |

----
### Update Center Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Update%20Center%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Update%20Center%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (ondemand) | 1752.34 | 0.141262 | 300.862ms | 5312 | 160 | 2668.41 | 2890.94 | 0.168131 | 1(Win) | true |
| Jsonifier (generic) | 1565.25 | 0.683732 | 327.443ms | 5312 | 640 | 313400 | 3236.49 | 0.0180043 | 2(Loss) | true |

----
### Update Center Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Update%20Center%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Update%20Center%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (ondemand) | 1863.79 | 0.187547 | 306.289ms | 5312 | 80 | 2078.91 | 2718.07 | 0.119713 | 1(Win) | true |
| Jsonifier (generic) | 1783.19 | 0.406972 | 328.94ms | 5312 | 80 | 10694.1 | 2840.94 | 0.234845 | 2(Loss) | true |

----
### Update Center Small Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Update%20Center%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Update%20Center%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1122.99 | 0.234608 | 390.678ms | 4557 | 2560 | 211023 | 3869.93 | 0.245854 | 1(Win) | true |
| simdjson (ondemand) | 852.697 | 0.0763493 | 537.086ms | 4557 | 160 | 2422.7 | 5096.64 | 0.0754742 | 2(Loss) | true |

----
### Update Center Small Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Update%20Center%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Update%20Center%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1271.28 | 0.166053 | 395.869ms | 4557 | 160 | 5155.67 | 3418.51 | 0.09717 | 1(Win) | true |
| simdjson (ondemand) | 890.673 | 0.0807746 | 563.173ms | 4557 | 160 | 2485.37 | 4879.34 | 0.144278 | 2(Loss) | true |

----
### Update Center Small Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Update%20Center%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Update%20Center%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1250.59 | 0.282488 | 428.77ms | 5312 | 40 | 5237.79 | 4050.82 | 0.0137851 | 1(Win) | true |
| simdjson (ondemand) | 982.668 | 0.140101 | 536.579ms | 5312 | 30 | 1564.96 | 5155.27 | 0.0478704 | 2(Loss) | true |

----
### Update Center Small Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Update%20Center%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Update%20Center%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1358.24 | 0.130351 | 427.265ms | 5312 | 80 | 1890.96 | 3729.78 | 0.0335253 | 1(Win) | true |
| simdjson (ondemand) | 1020.46 | 0.0749853 | 566.606ms | 5312 | 160 | 2217.14 | 4964.32 | 0.0430387 | 2(Loss) | true |

----
### Update Center Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Update%20Center%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Update%20Center%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 4798.12 | 0.164988 | 101.439ms | 4557 | 160 | 357.308 | 905.75 | 0.232391 | 1(Win) | true |
| simdjson (ondemand) | 3804.29 | 0.340729 | 126.144ms | 4557 | 30 | 454.516 | 1142.37 | 0.231048 | 2(Loss) | true |

----
### Update Center Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Update%20Center%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Update%20Center%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 5082.73 | 0.111771 | 97.1779ms | 4557 | 160 | 146.131 | 855.031 | 0.0241277 | 1(Win) | true |
| simdjson (ondemand) | 3970.42 | 0.2107 | 120.906ms | 4557 | 30 | 159.564 | 1094.57 | 0.0821568 | 2(Loss) | true |

----
### Update Center Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Update%20Center%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Update%20Center%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 4939.59 | 0.109923 | 114.304ms | 5312 | 320 | 406.69 | 1025.58 | 0.0164569 | 1(Win) | true |
| simdjson (ondemand) | 4161.26 | 0.168618 | 134.248ms | 5312 | 80 | 337.104 | 1217.4 | 0.268294 | 2(Loss) | true |

----
### Update Center Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Update%20Center%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Update%20Center%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 5183.19 | 0.11072 | 110.198ms | 5312 | 160 | 187.368 | 977.375 | 0.0166234 | 1(Win) | true |
| simdjson (ondemand) | 4318.26 | 0.0928943 | 130.488ms | 5312 | 160 | 190.019 | 1173.14 | 0.041538 | 2(Loss) | true |

----
### Update Center Small Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Update%20Center%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Update%20Center%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 4276.94 | 0.114626 | 113.394ms | 4557 | 320 | 434.12 | 1016.12 | 0.443651 | 1(Win) | true |
| simdjson (ondemand) | 3485.56 | 0.245495 | 137.737ms | 4557 | 320 | 2998.12 | 1246.83 | 0.0458454 | 2(Loss) | true |

----
### Update Center Small Sparse Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Update%20Center%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Update%20Center%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 4493.24 | 0.0821555 | 109.018ms | 4557 | 320 | 202.051 | 967.206 | 0.0400799 | 1(Win) | true |
| simdjson (ondemand) | 3639.82 | 0.0932757 | 133.105ms | 4557 | 160 | 198.453 | 1193.99 | 0.113983 | 2(Loss) | true |

----
### Update Center Small Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Update%20Center%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Update%20Center%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 4350.15 | 0.115958 | 129.327ms | 5312 | 160 | 291.76 | 1164.54 | 0.156469 | 1(Win) | true |
| simdjson (ondemand) | 3810.54 | 0.183478 | 146.268ms | 5312 | 40 | 237.997 | 1329.45 | 0.164498 | 2(Loss) | true |

----
### Update Center Small Sparse Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-GCC/Update%20Center%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-GCC/Update%20Center%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 4563.07 | 0.260322 | 124.551ms | 5312 | 30 | 250.579 | 1110.2 | 0.0780031 | 1(Win) | true |
| simdjson (ondemand) | 3962.45 | 0.0739409 | 142.159ms | 5312 | 160 | 142.981 | 1278.48 | 0.0650609 | 2(Loss) | true |

----
### Amazon Cellphones Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Amazon%20Cellphones%20Test%20%28NDJSON%29.ndjson):

<p align="left"><a href="./graphs/Android-GCC/Amazon%20Cellphones%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Amazon%20Cellphones%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 4284.14 | 0.0180192 | 6260.91ms | 277673 | 30 | 3721.62 | 61811.6 | 0.0475412 | 1(Win) | true |
| simdjson (ondemand) | 3102.47 | 0.0498974 | 8510.19ms | 277673 | 4890 | 8.8699e+06 | 85354.6 | 0.0565898 | 2(Loss) | true |

----
### Large Amazon Cellphones Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Amazon%20Cellphones%20Test%20%28NDJSON%29.ndjson):

<p align="left"><a href="./graphs/Android-GCC/Large%20Amazon%20Cellphones%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Large%20Amazon%20Cellphones%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 3274.65 | 0.574091 | 9356.1ms | 10548466 | 160 | 4.97657e+10 | 3.07202e+06 | 0.386571 | 1(Win) | true |
| simdjson (ondemand) | 2660.36 | 0.771228 | 5665.33ms | 10548466 | 80 | 6.80384e+10 | 3.78137e+06 | 0.131718 | 2(Loss) | true |

----
### Stream Formats Small Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Stream%20Formats%20Small%20Test%20%28NDJSON%29.ndjson):

<p align="left"><a href="./graphs/Android-GCC/Stream%20Formats%20Small%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Stream%20Formats%20Small%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 2092.54 | 0.214417 | 5105.07ms | 16002592 | 40 | 9.78166e+09 | 7.29319e+06 | 0.0109686 | 1(Win) | true |
| simdjson (ondemand) | 2026.8 | 0.132115 | 5335.96ms | 16002592 | 30 | 2.9688e+09 | 7.52972e+06 | 1.30415 | 2(Loss) | true |

----
### Stream Formats Small Test (Comma-Separated) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Stream%20Formats%20Small%20Test%20%28Comma-Separated%29.json):

<p align="left"><a href="./graphs/Android-GCC/Stream%20Formats%20Small%20Test%20%28Comma-Separated%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Stream%20Formats%20Small%20Test%20%28Comma-Separated%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 2097.79 | 0.182738 | 5079.18ms | 16002591 | 40 | 7.06929e+09 | 7.27492e+06 | 0.0898512 | 1(Win) | true |
| simdjson (ondemand) | 1298.74 | 0.226292 | 8208.39ms | 16002591 | 40 | 2.82835e+10 | 1.17508e+07 | 0.00152503 | 2(Loss) | true |

----
### Stream Formats Large Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Stream%20Formats%20Large%20Test%20%28NDJSON%29.ndjson):

<p align="left"><a href="./graphs/Android-GCC/Stream%20Formats%20Large%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Stream%20Formats%20Large%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 10833 | 0.0538978 | 8968.57ms | 16197086 | 320 | 1.89002e+08 | 1.42589e+06 | 0.0045524 | 1(Win) | true |
| simdjson (ondemand) | 7322.15 | 0.0645207 | 6541.68ms | 16197086 | 160 | 2.96425e+08 | 2.10959e+06 | 0.078608 | 2(Loss) | true |

----
### Stream Formats Large Test (Comma-Separated) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Stream%20Formats%20Large%20Test%20%28Comma-Separated%29.json):

<p align="left"><a href="./graphs/Android-GCC/Stream%20Formats%20Large%20Test%20%28Comma-Separated%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Stream%20Formats%20Large%20Test%20%28Comma-Separated%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 10916.3 | 0.0946795 | 8929.91ms | 16197085 | 80 | 1.4359e+08 | 1.41502e+06 | 0.0402881 | 1(Win) | true |
| simdjson (ondemand) | 7098.61 | 0.0788906 | 6749.13ms | 16197085 | 160 | 4.71517e+08 | 2.17602e+06 | 0.00199299 | 2(Loss) | true |

----
### Apache Builds Stream Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Stream%20Test%20%28NDJSON%29.ndjson):

<p align="left"><a href="./graphs/Android-GCC/Apache%20Builds%20Stream%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Apache%20Builds%20Stream%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1212.76 | 0.109124 | 6280.13ms | 4212000 | 80 | 1.0451e+09 | 3.31218e+06 | 0.0369503 | 1(Win) | true |
| simdjson (ondemand) | 1176.85 | 0.137914 | 6411.54ms | 4212000 | 80 | 1.77272e+09 | 3.41324e+06 | 0.0205481 | 2(Loss) | true |

----
### Apache Builds Stream Test (Comma-Separated) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Stream%20Test%20%28Comma-Separated%29.json):

<p align="left"><a href="./graphs/Android-GCC/Apache%20Builds%20Stream%20Test%20%28Comma-Separated%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Apache%20Builds%20Stream%20Test%20%28Comma-Separated%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1144.58 | 0.150319 | 6575.23ms | 4211999 | 40 | 1.11319e+09 | 3.50947e+06 | 0.0519023 | 1(Win) | true |
| simdjson (ondemand) | 1016.4 | 0.119971 | 7254.3ms | 4211999 | 80 | 1.79841e+09 | 3.95206e+06 | 0.041595 | 2(Loss) | true |

----
### Apache Builds Stream Reverse Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Stream%20Test%20%28NDJSON%29.ndjson):

<p align="left"><a href="./graphs/Android-GCC/Apache%20Builds%20Stream%20Reverse%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Apache%20Builds%20Stream%20Reverse%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (ondemand) | 1059.53 | 0.100178 | 6967.06ms | 4212000 | 80 | 1.15393e+09 | 3.79117e+06 | 0.0683384 | 1(Win) | true |
| Jsonifier (generic) | 994.967 | 0.117584 | 7355.48ms | 4212000 | 40 | 9.014e+08 | 4.0372e+06 | 0.0806754 | 2(Loss) | true |

----
### Apache Builds Stream Reverse Test (Comma-Separated) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Stream%20Test%20%28Comma-Separated%29.json):

<p align="left"><a href="./graphs/Android-GCC/Apache%20Builds%20Stream%20Reverse%20Test%20%28Comma-Separated%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Apache%20Builds%20Stream%20Reverse%20Test%20%28Comma-Separated%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 982.377 | 0.0887498 | 7445.31ms | 4211999 | 80 | 1.05353e+09 | 4.08893e+06 | 0.0421244 | 1(Win) | true |
| simdjson (ondemand) | 925.503 | 0.110468 | 7822.7ms | 4211999 | 80 | 1.839e+09 | 4.34021e+06 | 0.0308309 | 2(Loss) | true |

----
### CitmCatalog Stream Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Stream%20Test%20%28NDJSON%29.ndjson):

<p align="left"><a href="./graphs/Android-GCC/CitmCatalog%20Stream%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/CitmCatalog%20Stream%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 955.992 | 0.0880591 | 7318.27ms | 4525120 | 80 | 1.26413e+09 | 4.51415e+06 | 0.0155301 | 1(Win) | true |
| simdjson (ondemand) | 951.157 | 0.122336 | 7328.02ms | 4525120 | 40 | 1.23232e+09 | 4.5371e+06 | 0.0560523 | 2(Loss) | true |

----
### CitmCatalog Stream Test (Comma-Separated) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Stream%20Test%20%28Comma-Separated%29.json):

<p align="left"><a href="./graphs/Android-GCC/CitmCatalog%20Stream%20Test%20%28Comma-Separated%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/CitmCatalog%20Stream%20Test%20%28Comma-Separated%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 831.26 | 0.175057 | 8361.26ms | 4525119 | 30 | 2.4778e+09 | 5.19151e+06 | 0.0564162 | 1(Win) | true |
| simdjson (ondemand) | 746.556 | 0.162894 | 9229.28ms | 4525119 | 40 | 3.54656e+09 | 5.78053e+06 | 0.0552505 | 2(Loss) | true |

----
### CitmCatalog Stream Reverse Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Stream%20Test%20%28NDJSON%29.ndjson):

<p align="left"><a href="./graphs/Android-GCC/CitmCatalog%20Stream%20Reverse%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/CitmCatalog%20Stream%20Reverse%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 555.145 | 0.203993 | 5699.8ms | 4525120 | 30 | 7.54397e+09 | 7.77363e+06 | 0.0707909 | 1(Win) | true |
| simdjson (ondemand) | 416.44 | 0.200757 | 7529.61ms | 4525120 | 40 | 1.73124e+10 | 1.03628e+07 | 0.227586 | 2(Loss) | true |

----
### CitmCatalog Stream Reverse Test (Comma-Separated) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Stream%20Test%20%28Comma-Separated%29.json):

<p align="left"><a href="./graphs/Android-GCC/CitmCatalog%20Stream%20Reverse%20Test%20%28Comma-Separated%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/CitmCatalog%20Stream%20Reverse%20Test%20%28Comma-Separated%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 546.968 | 0.164874 | 5798.35ms | 4525119 | 40 | 6.7686e+09 | 7.88984e+06 | 0.0372309 | 1(Win) | true |
| simdjson (ondemand) | 370.556 | 0.196135 | 8459.94ms | 4525119 | 40 | 2.08701e+10 | 1.1646e+07 | 0.0432648 | 2(Loss) | true |

----
### Google Maps Response Stream Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Stream%20Test%20%28NDJSON%29.ndjson):

<p align="left"><a href="./graphs/Android-GCC/Google%20Maps%20Response%20Stream%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Google%20Maps%20Response%20Stream%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 800.239 | 0.12787 | 8149.24ms | 4203059 | 80 | 3.28184e+09 | 5.00894e+06 | 0.0390332 | 1(Win) | true |
| simdjson (ondemand) | 749.215 | 0.0949202 | 8649.62ms | 4203059 | 80 | 2.06312e+09 | 5.35006e+06 | 0.0304497 | 2(Loss) | true |

----
### Google Maps Response Stream Test (Comma-Separated) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Stream%20Test%20%28Comma-Separated%29.json):

<p align="left"><a href="./graphs/Android-GCC/Google%20Maps%20Response%20Stream%20Test%20%28Comma-Separated%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Google%20Maps%20Response%20Stream%20Test%20%28Comma-Separated%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 725.626 | 0.148175 | 8920.64ms | 4203058 | 80 | 5.35973e+09 | 5.52398e+06 | 0.0168084 | 1(Win) | true |
| simdjson (ondemand) | 616.933 | 0.167848 | 10408.6ms | 4203058 | 30 | 3.56785e+09 | 6.49722e+06 | 0.0747766 | 2(Loss) | true |

----
### Google Maps Response Stream Reverse Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Stream%20Test%20%28NDJSON%29.ndjson):

<p align="left"><a href="./graphs/Android-GCC/Google%20Maps%20Response%20Stream%20Reverse%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Google%20Maps%20Response%20Stream%20Reverse%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (ondemand) | 594.856 | 0.156721 | 5024.53ms | 4203059 | 30 | 3.34569e+09 | 6.73835e+06 | 0.192748 | 1(Win) | true |
| Jsonifier (generic) | 545.289 | 0.207674 | 5464.31ms | 4203059 | 30 | 6.99137e+09 | 7.35087e+06 | 0.000213581 | 2(Loss) | true |

----
### Google Maps Response Stream Reverse Test (Comma-Separated) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Stream%20Test%20%28Comma-Separated%29.json):

<p align="left"><a href="./graphs/Android-GCC/Google%20Maps%20Response%20Stream%20Reverse%20Test%20%28Comma-Separated%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Google%20Maps%20Response%20Stream%20Reverse%20Test%20%28Comma-Separated%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 514.577 | 0.169919 | 5760.7ms | 4203058 | 30 | 5.25575e+09 | 7.7896e+06 | 0.0958155 | 1(Win) | true |
| simdjson (ondemand) | 504.287 | 0.180073 | 5883.44ms | 4203058 | 40 | 8.19468e+09 | 7.94854e+06 | 0.0603239 | 2(Loss) | true |

----
### Instruments Stream Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Stream%20Test%20%28NDJSON%29.ndjson):

<p align="left"><a href="./graphs/Android-GCC/Instruments%20Stream%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Instruments%20Stream%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1128.21 | 0.281426 | 5541.14ms | 4197496 | 80 | 7.97658e+09 | 3.54812e+06 | 0.147333 | 1(Win) | true |
| simdjson (ondemand) | 925.665 | 0.218298 | 6709.81ms | 4197496 | 80 | 7.12953e+09 | 4.32451e+06 | 0.0731022 | 2(Loss) | true |

----
### Instruments Stream Test (Comma-Separated) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Stream%20Test%20%28Comma-Separated%29.json):

<p align="left"><a href="./graphs/Android-GCC/Instruments%20Stream%20Test%20%28Comma-Separated%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Instruments%20Stream%20Test%20%28Comma-Separated%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 980.403 | 0.270346 | 6317.91ms | 4197495 | 80 | 9.74769e+09 | 4.08306e+06 | 0.110239 | 1(Win) | true |
| simdjson (ondemand) | 728.788 | 0.16631 | 8474.67ms | 4197495 | 80 | 6.67586e+09 | 5.49274e+06 | 0.213597 | 2(Loss) | true |

----
### Instruments Stream Reverse Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Stream%20Test%20%28NDJSON%29.ndjson):

<p align="left"><a href="./graphs/Android-GCC/Instruments%20Stream%20Reverse%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Instruments%20Stream%20Reverse%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 724.144 | 0.230544 | 8494.17ms | 4197496 | 80 | 1.29936e+10 | 5.52797e+06 | 0.0456758 | 1(Win) | true |
| simdjson (ondemand) | 593.279 | 0.260744 | 10294.4ms | 4197496 | 40 | 1.23809e+10 | 6.74733e+06 | 0.108695 | 2(Loss) | true |

----
### Instruments Stream Reverse Test (Comma-Separated) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Stream%20Test%20%28Comma-Separated%29.json):

<p align="left"><a href="./graphs/Android-GCC/Instruments%20Stream%20Reverse%20Test%20%28Comma-Separated%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Instruments%20Stream%20Reverse%20Test%20%28Comma-Separated%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 722.703 | 0.224872 | 8497.23ms | 4197495 | 80 | 1.24114e+10 | 5.53899e+06 | 0.0502587 | 1(Win) | true |
| simdjson (ondemand) | 508.892 | 0.211154 | 5617.51ms | 4197495 | 30 | 8.27653e+09 | 7.86619e+06 | 0.207882 | 2(Loss) | true |

----
### Semantic Scholar Stream Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Stream%20Test%20%28NDJSON%29.ndjson):

<p align="left"><a href="./graphs/Android-GCC/Semantic%20Scholar%20Stream%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Semantic%20Scholar%20Stream%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) STATISTICAL TIE | 1104.57 | 0.112756 | 6998.99ms | 8588349 | 30 | 2.09715e+09 | 7.41506e+06 | 0.0706445 | 1(Tie) | true |
| simdjson (ondemand) STATISTICAL TIE | 1101.98 | 0.105484 | 7004.28ms | 8588349 | 40 | 2.45869e+09 | 7.43251e+06 | 0.0125736 | 1(Tie) | true |

----
### Semantic Scholar Stream Test (Comma-Separated) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Stream%20Test%20%28Comma-Separated%29.json):

<p align="left"><a href="./graphs/Android-GCC/Semantic%20Scholar%20Stream%20Test%20%28Comma-Separated%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Semantic%20Scholar%20Stream%20Test%20%28Comma-Separated%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 999.346 | 0.129185 | 7562.52ms | 8588348 | 40 | 4.48406e+09 | 8.19584e+06 | 0.0282187 | 1(Win) | true |
| simdjson (ondemand) | 960.187 | 0.116169 | 7838.08ms | 8588348 | 40 | 3.92778e+09 | 8.5301e+06 | 0.0564344 | 2(Loss) | true |

----
### Semantic Scholar Stream Reverse Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Stream%20Test%20%28NDJSON%29.ndjson):

<p align="left"><a href="./graphs/Android-GCC/Semantic%20Scholar%20Stream%20Reverse%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Semantic%20Scholar%20Stream%20Reverse%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 676.963 | 0.112119 | 10244.3ms | 8588349 | 30 | 5.52038e+09 | 1.20989e+07 | 0.0704984 | 1(Win) | true |
| simdjson (ondemand) | 472.893 | 0.101067 | 5972.53ms | 8588349 | 30 | 9.19243e+09 | 1.732e+07 | 0.152449 | 2(Loss) | true |

----
### Semantic Scholar Stream Reverse Test (Comma-Separated) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Stream%20Test%20%28Comma-Separated%29.json):

<p align="left"><a href="./graphs/Android-GCC/Semantic%20Scholar%20Stream%20Reverse%20Test%20%28Comma-Separated%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Semantic%20Scholar%20Stream%20Reverse%20Test%20%28Comma-Separated%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 680.266 | 0.106554 | 10231ms | 8588348 | 30 | 4.93766e+09 | 1.20401e+07 | 0.238573 | 1(Win) | true |
| simdjson (ondemand) | 451.02 | 0.0860156 | 6234.43ms | 8588348 | 30 | 7.31987e+09 | 1.81599e+07 | 0.068919 | 2(Loss) | true |

----
### Twitter Stream Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Stream%20Test%20%28NDJSON%29.ndjson):

<p align="left"><a href="./graphs/Android-GCC/Twitter%20Stream%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Twitter%20Stream%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1878.21 | 0.201207 | 7307.04ms | 4199076 | 160 | 2.9446e+09 | 2.13211e+06 | 0.198878 | 1(Win) | true |
| simdjson (ondemand) | 1750.76 | 0.266164 | 7729.34ms | 4199076 | 80 | 2.96512e+09 | 2.28732e+06 | 0.250839 | 2(Loss) | true |

----
### Twitter Stream Test (Comma-Separated) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Stream%20Test%20%28Comma-Separated%29.json):

<p align="left"><a href="./graphs/Android-GCC/Twitter%20Stream%20Test%20%28Comma-Separated%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Twitter%20Stream%20Test%20%28Comma-Separated%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1694.34 | 0.220633 | 8043.13ms | 4199075 | 160 | 4.35081e+09 | 2.36349e+06 | 0.320183 | 1(Win) | true |
| simdjson (ondemand) | 1449.97 | 0.179555 | 9196.37ms | 4199075 | 160 | 3.93462e+09 | 2.76181e+06 | 0.0917827 | 2(Loss) | true |

----
### Twitter Stream Reverse Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Stream%20Test%20%28NDJSON%29.ndjson):

<p align="left"><a href="./graphs/Android-GCC/Twitter%20Stream%20Reverse%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Twitter%20Stream%20Reverse%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 734.478 | 0.405792 | 8521.47ms | 4199076 | 30 | 1.46852e+10 | 5.45224e+06 | 0.0815293 | 1(Win) | true |
| simdjson (ondemand) | 378.976 | 0.205716 | 7566.56ms | 4199076 | 40 | 1.89009e+10 | 1.05668e+07 | 0.0273938 | 2(Loss) | true |

----
### Twitter Stream Reverse Test (Comma-Separated) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Stream%20Test%20%28Comma-Separated%29.json):

<p align="left"><a href="./graphs/Android-GCC/Twitter%20Stream%20Reverse%20Test%20%28Comma-Separated%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Twitter%20Stream%20Reverse%20Test%20%28Comma-Separated%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 727.978 | 0.397977 | 8611.39ms | 4199075 | 40 | 1.91711e+10 | 5.50092e+06 | 0.149514 | 1(Win) | true |
| simdjson (ondemand) | 363.151 | 0.214747 | 7898.06ms | 4199075 | 40 | 2.24308e+10 | 1.10272e+07 | 0.0361154 | 2(Loss) | true |

----
### Update Center Stream Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Stream%20Test%20%28NDJSON%29.ndjson):

<p align="left"><a href="./graphs/Android-GCC/Update%20Center%20Stream%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Update%20Center%20Stream%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (ondemand) | 943.76 | 0.084942 | 8581.24ms | 4681224 | 80 | 1.29161e+09 | 4.7304e+06 | 0.154866 | 1(Win) | true |
| Jsonifier (generic) | 841.277 | 0.101429 | 9518.28ms | 4681224 | 80 | 2.31767e+09 | 5.30665e+06 | 0.316948 | 2(Loss) | true |

----
### Update Center Stream Test (Comma-Separated) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Stream%20Test%20%28Comma-Separated%29.json):

<p align="left"><a href="./graphs/Android-GCC/Update%20Center%20Stream%20Test%20%28Comma-Separated%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Update%20Center%20Stream%20Test%20%28Comma-Separated%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (ondemand) | 820.765 | 0.121175 | 9726.8ms | 4681223 | 40 | 1.73767e+09 | 5.43927e+06 | 0.0164301 | 1(Win) | true |
| Jsonifier (generic) | 809.058 | 0.101957 | 9807.82ms | 4681223 | 80 | 2.53212e+09 | 5.51797e+06 | 0.0468201 | 2(Loss) | true |

----
### Update Center Stream Reverse Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Stream%20Test%20%28NDJSON%29.ndjson):

<p align="left"><a href="./graphs/Android-GCC/Update%20Center%20Stream%20Reverse%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Update%20Center%20Stream%20Reverse%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 638.837 | 0.141846 | 5617.33ms | 4681224 | 40 | 3.93039e+09 | 6.98826e+06 | 0.0826639 | 1(Win) | true |
| simdjson (ondemand) | 420.347 | 0.257432 | 8168.22ms | 4681224 | 30 | 2.24259e+10 | 1.06207e+07 | 0.0771577 | 2(Loss) | true |

----
### Update Center Stream Reverse Test (Comma-Separated) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Stream%20Test%20%28Comma-Separated%29.json):

<p align="left"><a href="./graphs/Android-GCC/Update%20Center%20Stream%20Reverse%20Test%20%28Comma-Separated%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-GCC/Update%20Center%20Stream%20Reverse%20Test%20%28Comma-Separated%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 634.85 | 0.119559 | 5654.99ms | 4681223 | 40 | 2.82751e+09 | 7.03215e+06 | 0.298556 | 1(Win) | true |
| simdjson (ondemand) | 394.565 | 0.291858 | 8678.74ms | 4681223 | 30 | 3.2715e+10 | 1.13147e+07 | 0.00549318 | 2(Loss) | true |
