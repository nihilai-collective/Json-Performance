# Json-Performance: Generic Parsing & Streaming vs simdjson On Demand
Just a bit of performance profiling of some JSON libraries (compiled and run on Linux 7.0.0-56-generic using the Clang 24.0.0 compiler).  

Latest results: (Jan 01, 2027)
#### Here are the commits we used:
----
| Jsonifier (Generic): [951e1d3](https://github.com/nihilai-collective/Jsonifier/commit/951e1d3)  
| simdjson: [e14847559](https://github.com/simdjson/simdjson/commit/e14847559)  

#### How We Benchmarked & What We Tested

| Library | Active Implementation |
| :--- | :--- |
| **Jsonifier (generic)** | `AVX2` |
| **simdjson (ondemand)** | `haswell` |

> SIMD paths above are whatever each library picked at build/run time on this box.

> **Sampling (Intel(R) Core(TM) i9-14900KF-AVX2):**  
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

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 648.748 | 702264 | 0.0355341 | 0.0652605 | 1.9927e+07 | 7.93618 | 29.1196 | 5.39595 | 0.0648132 | 0.371299 | 0.000678427 | 320 | 9044.89ms | 477723 |
| simdjson (ondemand) | 2(Loss) | true | 592.795 | 768549 | 0.0339485 | 0.0665059 | 4.35676e+07 | 8.6768 | 39.1663 | 8.34932 | 0.0550409 | 0.371412 | 0.000515473 | 640 | 9872.27ms | 477723 |

----
### Double Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Double%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Double%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 646.913 | 2.1038e+06 | 0.121273 | 0.0736511 | 1.95282e+08 | 7.95587 | 28.7862 | 5.80232 | 0.0648724 | 0.14917 | 0.000797007 | 30 | 6543.51ms | 1427089 |
| simdjson (ondemand) | 2(Loss) | true | 512.626 | 2.65491e+06 | 0.0770924 | 0.0352165 | 3.3513e+08 | 10.0418 | 38.8044 | 7.43084 | 0.0930807 | 0.149136 | 0.00242758 | 80 | 8277.61ms | 1427089 |

----
### Int64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Int64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Int64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 442.245 | 1.08177e+06 | 0.0424603 | 0.0144928 | 3.37566e+07 | 11.6352 | 46.0292 | 8.04315 | 0.11004 | 0.383934 | 0.00344613 | 160 | 6873.88ms | 501648 |
| simdjson (ondemand) | 2(Loss) | true | 303.887 | 1.5743e+06 | 0.235805 | 0.0932695 | 1.10248e+09 | 16.9609 | 64.6695 | 12.679 | 0.110032 | 0.383863 | 0.00313098 | 80 | 9975.94ms | 501648 |

----
### String Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/String%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/String%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1765.19 | 3.31026e+06 | 0.135765 | 0.121948 | 6.0593e+08 | 2.9038 | 9.65209 | 1.88853 | 0.0280942 | 0.113133 | 0.0057912 | 30 | 5004.97ms | 6127099 |
| simdjson (ondemand) | 2(Loss) | true | 1625.89 | 3.59388e+06 | 0.131933 | 0.181837 | 8.99274e+08 | 3.16002 | 11.2772 | 2.00771 | 0.0259994 | 0.113513 | 0.00660981 | 40 | 5421.97ms | 6127099 |

----
### String Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/String%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/String%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3248.98 | 1.79849e+06 | 0.110313 | 0.0598624 | 6.29779e+08 | 1.58076 | 4.76904 | 0.75969 | 0.0178552 | 0.0757744 | 0.00554125 | 160 | 5622.05ms | 6127099 |
| simdjson (ondemand) | 2(Loss) | true | 2159.37 | 2.706e+06 | 0.11808 | 0.339737 | 1.63354e+09 | 2.3713 | 7.82184 | 1.26247 | 0.017169 | 0.109417 | 0.00924901 | 160 | 8439.9ms | 6127099 |

----
### Uint64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Uint64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Uint64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 468.963 | 1.0208e+06 | 0.0794247 | 0.0508964 | 1.05175e+08 | 10.9609 | 45.2054 | 7.65993 | 0.10673 | 0.423101 | 0.00531294 | 160 | 6479.79ms | 501973 |
| simdjson (ondemand) | 2(Loss) | true | 309.046 | 1.54902e+06 | 0.055428 | 0.101532 | 1.17949e+08 | 16.6417 | 62.6885 | 12.8912 | 0.108061 | 0.421158 | 0.00731892 | 160 | 9824.28ms | 501973 |

----
### Apache Builds Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1455.6 | 62014.5 | 0.0410601 | 0.0692654 | 207480 | 3.53938 | 14.6779 | 2.72581 | 0.0109825 | 2.60821e-05 | 1.25788e-05 | 320 | 6924.51ms | 94653 |
| simdjson (ondemand) | 2(Loss) | true | 1181.53 | 76399.5 | 0.0957766 | 0.0414262 | 428341 | 4.35721 | 16.7088 | 3.15318 | 0.0158752 | 1.13573e-05 | 5.8107e-06 | 80 | 8266.74ms | 94653 |

----
### Apache Builds Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2140.53 | 42170.9 | 0.0649328 | 0.0830156 | 119970 | 2.40736 | 10.7693 | 1.86311 | 0.00690608 | 5.28245e-06 | 2.31107e-06 | 160 | 6212.5ms | 94653 |
| simdjson (ondemand) | 2(Loss) | true | 1623.74 | 55592.6 | 0.0245299 | 0.141238 | 238032 | 3.17289 | 12.8451 | 2.30249 | 0.00995278 | 8.46843e-06 | 3.14471e-06 | 1280 | 7628.71ms | 94653 |

----
### Apache Builds Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1865.29 | 63703.2 | 0.0202567 | 0.190836 | 213143 | 2.76083 | 12.064 | 2.18017 | 0.00798634 | 6.78437e-06 | 2.77144e-06 | 1280 | 7115.96ms | 124597 |
| simdjson (ondemand) | 2(Loss) | true | 1551.28 | 76597.8 | 0.0347679 | 0.0163217 | 453908 | 3.31848 | 12.9942 | 2.41172 | 0.0110324 | 1.37694e-05 | 6.53356e-06 | 640 | 8369.94ms | 124597 |

----
### Apache Builds Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2696.76 | 44062 | 0.0156078 | 0.0167193 | 121074 | 1.91091 | 9.09501 | 1.52573 | 0.00498091 | 1.65784e-05 | 1.1023e-05 | 2560 | 6419.25ms | 124597 |
| simdjson (ondemand) | 2(Loss) | true | 1966.27 | 60431.7 | 0.0797143 | 0.0263658 | 371297 | 2.6194 | 10.059 | 1.76507 | 0.0122176 | 1.55e-05 | 9.33008e-06 | 160 | 7736.91ms | 124597 |

----
### Apache Builds Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1062.28 | 84975.9 | 0.0130847 | 0.086523 | 604548 | 4.84778 | 21.2081 | 3.94598 | 0.0191401 | 2.71382e-05 | 1.46029e-05 | 4890 | 9227.16ms | 94653 |
| simdjson (ondemand) | 2(Loss) | true | 716.862 | 125921 | 0.063869 | 0.141815 | 2.0698e+06 | 7.18117 | 35.0849 | 7.11069 | 0.0156601 | 2.32098e-05 | 1.3008e-05 | 320 | 6834.86ms | 94653 |

----
### Apache Builds Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1455.3 | 62027.1 | 0.0249303 | 0.156579 | 306076 | 3.53982 | 17.3528 | 3.10973 | 0.00941062 | 5.65388e-06 | 2.65773e-06 | 1280 | 8257.45ms | 94653 |
| simdjson (ondemand) | 2(Loss) | true | 822.572 | 109739 | 0.125287 | 0.0412514 | 3.02451e+06 | 6.26055 | 31.2704 | 6.28326 | 0.017384 | 6.14085e-06 | 2.70726e-06 | 160 | 6720.7ms | 94653 |

----
### Apache Builds Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1321.24 | 89934.1 | 0.0535312 | 0.0498172 | 370836 | 3.89699 | 16.7879 | 3.05555 | 0.0144861 | 1.44466e-05 | 5.81876e-06 | 160 | 9687.65ms | 124597 |
| simdjson (ondemand) | 2(Loss) | true | 942.123 | 126125 | 0.0807653 | 0.0386707 | 2.65638e+07 | 5.46199 | 26.6006 | 5.33963 | 0.0116277 | 5.5297e-05 | 3.18213e-05 | 2560 | 6809.26ms | 124597 |

----
### Apache Builds Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1788.06 | 66454.8 | 0.0319016 | 0.0139259 | 143823 | 2.88072 | 13.8569 | 2.41956 | 0.00715472 | 3.91261e-06 | 1.37945e-06 | 320 | 8664.15ms | 124597 |
| simdjson (ondemand) | 2(Loss) | true | 1113.2 | 106742 | 0.0298549 | 0.244561 | 2.59981e+06 | 4.62659 | 23.688 | 4.70769 | 0.00876599 | 1.83435e-05 | 1.18413e-05 | 2560 | 6500.77ms | 124597 |

----
### Apache Builds Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2386.82 | 37819.5 | 0.0196498 | 0.0544793 | 141380 | 2.15946 | 9.3606 | 1.62752 | 0.00605573 | 2.21657e-05 | 1.41141e-05 | 2560 | 4507.02ms | 94653 |
| simdjson (ondemand) | 2(Loss) | true | 1776.43 | 50814.3 | 0.155692 | 0.0653293 | 1.00145e+06 | 2.89657 | 11.0575 | 2.00387 | 0.0122866 | 1.35363e-05 | 9.24429e-06 | 160 | 5796.47ms | 94653 |

----
### Apache Builds Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3149.04 | 28665.3 | 0.0232301 | 0.0494827 | 56757.8 | 1.63752 | 7.46069 | 1.18883 | 0.00429653 | 3.76375e-06 | 1.24633e-06 | 1280 | 4081.24ms | 94653 |
| simdjson (ondemand) | 2(Loss) | true | 2263.95 | 39872 | 0.0724708 | 0.00866368 | 534372 | 2.27681 | 9.18561 | 1.572 | 0.00785696 | 1.28925e-05 | 8.66652e-06 | 640 | 5239.81ms | 94653 |

----
### Apache Builds Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3134.05 | 37914.1 | 0.0510772 | 0.00831369 | 1.83386e+06 | 1.64341 | 7.46156 | 1.26406 | 0.00398158 | 1.18763e-05 | 6.46501e-06 | 4890 | 4510.76ms | 124597 |
| simdjson (ondemand) | 2(Loss) | true | 2366.48 | 50211.7 | 0.0365162 | 0.00906869 | 215159 | 2.17665 | 8.3489 | 1.46012 | 0.00898453 | 6.85962e-06 | 1.63026e-06 | 640 | 5736.52ms | 124597 |

----
### Apache Builds Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 4096.59 | 29005.8 | 0.0407657 | 0.089858 | 44741.6 | 1.25883 | 6.01907 | 0.931028 | 0.00284873 | 2.65857e-06 | 7.02264e-07 | 320 | 4131.43ms | 124597 |
| simdjson (ondemand) | 2(Loss) | true | 2974.79 | 39943.9 | 0.0430233 | 0.038471 | 378024 | 1.73196 | 6.93115 | 1.13269 | 0.00608861 | 2.40149e-06 | 3.38592e-07 | 1280 | 5232.7ms | 124597 |

----
### Apache Builds Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1864.29 | 48419.6 | 0.0308498 | 0.0309274 | 285599 | 2.76208 | 12.959 | 2.29651 | 0.00791793 | 6.69386e-06 | 2.8063e-06 | 1280 | 5567.23ms | 94653 |
| simdjson (ondemand) | 2(Loss) | true | 1612.97 | 55964 | 0.0478385 | 0.0207331 | 917449 | 3.21464 | 13.585 | 2.50972 | 0.0110121 | 5.04309e-06 | 1.65077e-06 | 1280 | 6346.2ms | 94653 |

----
### Apache Builds Sparse Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2315.27 | 38988.2 | 0.0208404 | 0.0881 | 84506.1 | 2.22784 | 11.0937 | 1.87922 | 0.00593257 | 4.83675e-06 | 1.32061e-06 | 1280 | 5118.21ms | 94653 |
| simdjson (ondemand) | 2(Loss) | true | 1940.99 | 46506.3 | 0.034978 | 0.00653516 | 169354 | 2.65448 | 11.7477 | 2.09893 | 0.0079392 | 5.29896e-06 | 2.5917e-06 | 640 | 5868.24ms | 94653 |

----
### Apache Builds Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2322.59 | 51160.5 | 0.0191271 | 0.0208242 | 122569 | 2.21712 | 10.2733 | 1.76662 | 0.00565314 | 6.18243e-06 | 3.37338e-06 | 1280 | 5840.78ms | 124597 |
| simdjson (ondemand) | 2(Loss) | true | 2140.89 | 55502.5 | 0.0313783 | 0.00970583 | 194117 | 2.4064 | 10.2628 | 1.84277 | 0.00754165 | 1.93123e-05 | 1.33305e-05 | 640 | 6276.82ms | 124597 |

----
### Apache Builds Sparse Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2802.62 | 42397.8 | 0.017555 | 0.00264384 | 270893 | 1.83813 | 8.85352 | 1.44902 | 0.00484861 | 4.89595e-06 | 1.90717e-06 | 4890 | 5484.71ms | 124597 |
| simdjson (ondemand) | 2(Loss) | true | 2558.27 | 46447.4 | 0.014098 | 0.0319866 | 209676 | 2.01464 | 8.86589 | 1.53057 | 0.00621958 | 7.27581e-06 | 4.6514e-06 | 4890 | 5875.59ms | 124597 |

----
### Canada Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 897.529 | 2.39184e+06 | 0.0586787 | 0.0687731 | 1.57585e+08 | 5.7354 | 27.933 | 4.86514 | 0.0147563 | 0.115668 | 3.2674e-05 | 80 | 7452.24ms | 2251027 |
| simdjson (ondemand) | 2(Loss) | true | 861.544 | 2.49174e+06 | 0.0196804 | 0.0290905 | 3.84762e+07 | 5.97206 | 29.2477 | 5.28914 | 0.0144833 | 0.116243 | 5.15876e-06 | 160 | 7754.88ms | 2251027 |

----
### Canada Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1065.52 | 2.01475e+06 | 0.0825074 | 0.0946465 | 2.21064e+08 | 4.83753 | 23.0292 | 3.68811 | 0.0135661 | 0.086876 | 0.000203979 | 80 | 7468.19ms | 2251027 |
| simdjson (ondemand) | 2(Loss) | true | 1014.17 | 2.11675e+06 | 0.0230036 | 0.0171684 | 1.89681e+07 | 5.07336 | 24.3443 | 4.11237 | 0.01332 | 0.0873891 | 3.51728e-05 | 80 | 7779ms | 2251027 |

----
### Canada Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2012.7 | 2.54598e+06 | 0.0743597 | 0.0147693 | 1.07524e+08 | 2.55554 | 12.3915 | 2.0805 | 0.00637198 | 0.0678653 | 0.000123104 | 30 | 7923.82ms | 5373214 |
| simdjson (ondemand) | 2(Loss) | true | 1933.37 | 2.65044e+06 | 0.0506334 | 0.0856715 | 5.40297e+07 | 2.65972 | 12.9392 | 2.24904 | 0.00648142 | 0.0678225 | 3.96349e-05 | 30 | 8252.97ms | 5373214 |

----
### Canada Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2365.16 | 2.16658e+06 | 0.0416082 | 0.0731016 | 1.30025e+08 | 2.17694 | 10.3369 | 1.58738 | 0.0058847 | 0.0557532 | 0.000197979 | 160 | 7949.51ms | 5373214 |
| simdjson (ondemand) | 2(Loss) | true | 2255.53 | 2.27188e+06 | 0.0625941 | 0.0904613 | 8.08905e+07 | 2.27948 | 10.8852 | 1.75603 | 0.00585636 | 0.0557336 | 0.000176487 | 40 | 8257.99ms | 5373214 |

----
### Canada Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 833.352 | 2.57604e+06 | 0.106504 | 0.0694506 | 2.25817e+08 | 6.17169 | 30.3841 | 5.01334 | 0.0146485 | 0.165744 | 0.000362324 | 30 | 8022.89ms | 2251027 |
| simdjson (ondemand) | 2(Loss) | true | 775.582 | 2.76792e+06 | 0.0405256 | 0.00308658 | 2.0132e+08 | 6.63043 | 33.2581 | 6.18039 | 0.0144804 | 0.190485 | 0.000368526 | 160 | 8599.8ms | 2251027 |

----
### Canada Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 975.182 | 2.20138e+06 | 0.0585693 | 0.0820986 | 1.32991e+08 | 5.27683 | 25.4789 | 3.83626 | 0.0135748 | 0.136664 | 0.000229917 | 80 | 8051.04ms | 2251027 |
| simdjson (ondemand) | 2(Loss) | true | 899.333 | 2.38704e+06 | 0.0344146 | 0.0477744 | 5.39878e+07 | 5.72332 | 28.3557 | 5.00374 | 0.0134532 | 0.161277 | 0.000189708 | 80 | 8633.79ms | 2251027 |

----
### Canada Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1838.88 | 2.78664e+06 | 0.0718919 | 0.122754 | 3.21079e+08 | 2.79765 | 13.4182 | 2.14261 | 0.00638963 | 0.107191 | 0.000110665 | 80 | 8648.08ms | 5373214 |
| simdjson (ondemand) | 2(Loss) | true | 1717.06 | 2.98435e+06 | 0.0441245 | 0.0556861 | 6.93613e+07 | 2.99539 | 14.6197 | 2.62233 | 0.00638617 | 0.126737 | 2.57295e-05 | 40 | 9294.12ms | 5373214 |

----
### Canada Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2138.42 | 2.3963e+06 | 0.0800247 | 0.183332 | 5.88372e+08 | 2.41586 | 11.3636 | 1.64956 | 0.00585698 | 0.0948771 | 9.73637e-05 | 160 | 8667.28ms | 5373214 |
| simdjson (ondemand) | 2(Loss) | true | 1968.2 | 2.60355e+06 | 0.0335061 | 0.00973895 | 3.04395e+07 | 2.61527 | 12.5646 | 2.12919 | 0.00586011 | 0.114475 | 4.98072e-05 | 40 | 9338ms | 5373214 |

----
### Canada Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 8829.3 | 243139 | 0.0574011 | 0.0810309 | 779131 | 0.583274 | 2.80183 | 0.151109 | 0.00179289 | 0.0495997 | 1.83472e-05 | 40 | 6365.86ms | 2251027 |
| simdjson (ondemand) | 2(Loss) | true | 7289.18 | 294511 | 0.105156 | 0.00112263 | 1.53458e+07 | 0.706145 | 3.49156 | 0.393451 | 0.00196025 | 0.0494291 | 0.000121222 | 160 | 7700.6ms | 2251027 |

----
### Canada Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 8907.1 | 241015 | 0.0667095 | 0.0933319 | 8.27207e+06 | 0.578207 | 2.80175 | 0.151092 | 0.00156158 | 0.0495316 | 4.65079e-05 | 320 | 6374.95ms | 2251027 |
| simdjson (ondemand) | 2(Loss) | true | 7330.6 | 292848 | 0.0474104 | 0.0148589 | 2.4674e+07 | 0.701878 | 3.49148 | 0.393434 | 0.00194958 | 0.0493522 | 2.81542e-05 | 1280 | 7693.63ms | 2251027 |

----
### Canada Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 12768.5 | 401324 | 0.124125 | 0.136997 | 3.97036e+07 | 0.402949 | 1.78051 | 0.085062 | 0.000784485 | 0.0391784 | 1.59472e-05 | 160 | 5215.52ms | 5373214 |
| simdjson (ondemand) | 2(Loss) | true | 11141.8 | 459917 | 0.0652704 | 0.109435 | 3.60455e+06 | 0.461614 | 2.14886 | 0.197936 | 0.000987807 | 0.0392636 | 4.68528e-06 | 40 | 5886.01ms | 5373214 |

----
### Canada Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 12780.9 | 400934 | 0.0571812 | 0.00917266 | 3.36381e+07 | 0.402747 | 1.78047 | 0.0850548 | 0.000779372 | 0.0391457 | 1.48401e-05 | 640 | 5209.52ms | 5373214 |
| simdjson (ondemand) | 2(Loss) | true | 11300.1 | 453472 | 0.0647537 | 0.0835506 | 5.51836e+07 | 0.455477 | 2.14882 | 0.197929 | 0.00097263 | 0.03921 | 2.53119e-05 | 640 | 5866.17ms | 5373214 |

----
### Canada Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 6463.11 | 332154 | 0.0244443 | 0.0303908 | 527380 | 0.796239 | 4.02737 | 0.225407 | 0.00163214 | 0.074232 | 5.55302e-08 | 80 | 8683.53ms | 2251027 |
| simdjson (ondemand) | 2(Loss) | true | 5631.39 | 381211 | 0.132284 | 0.00237232 | 4.06879e+07 | 0.914087 | 4.82843 | 0.690529 | 0.0019554 | 0.0725907 | 5.84178e-05 | 160 | 9926.85ms | 2251027 |

----
### Canada Sparse Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 6485.27 | 331019 | 0.0539849 | 0.0921756 | 958012 | 0.793612 | 4.02729 | 0.22539 | 0.001562 | 0.074187 | 4.87185e-06 | 30 | 8691.65ms | 2251027 |
| simdjson (ondemand) | 2(Loss) | true | 5616.24 | 382239 | 0.0660815 | 0.0181466 | 8.16657e+07 | 0.916419 | 4.82836 | 0.690512 | 0.00195639 | 0.0725402 | 6.95381e-05 | 1280 | 9944.04ms | 2251027 |

----
### Canada Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 9764.62 | 524782 | 0.234139 | 0.296835 | 1.2078e+08 | 0.527159 | 2.29394 | 0.11619 | 0.000797228 | 0.0587372 | 2.16816e-05 | 80 | 6797.3ms | 5373214 |
| simdjson (ondemand) | 2(Loss) | true | 8953.57 | 572319 | 0.343114 | 0.0404681 | 3.08492e+08 | 0.575216 | 2.70892 | 0.322393 | 0.000969417 | 0.0588378 | 7.55577e-05 | 80 | 7257.21ms | 5373214 |

----
### Canada Sparse Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 9790.95 | 523370 | 0.165086 | 0.0294301 | 2.98606e+07 | 0.525512 | 2.2939 | 0.116182 | 0.000793882 | 0.0587131 | 2.02021e-05 | 40 | 6811.2ms | 5373214 |
| simdjson (ondemand) | 2(Loss) | true | 9131.84 | 561146 | 0.0763324 | 0.125831 | 5.87109e+07 | 0.563332 | 2.70889 | 0.322386 | 0.000977278 | 0.0588107 | 7.84854e-06 | 320 | 7234.49ms | 5373214 |

----
### CitmCatalog Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1317.57 | 362123 | 0.0228805 | 0.0665443 | 8.78726e+06 | 3.90661 | 16.6134 | 2.76997 | 0.0199197 | 0.0313115 | 0.000122645 | 1280 | 9456.43ms | 500299 |
| simdjson (ondemand) | 2(Loss) | true | 1119.6 | 426153 | 0.0299691 | 0.0437976 | 1.0439e+07 | 4.59751 | 18.4209 | 3.01687 | 0.0241072 | 0.0366342 | 9.831e-05 | 640 | 5519.65ms | 500299 |

----
### CitmCatalog Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1494.62 | 319227 | 0.0264652 | 0.012814 | 9.13606e+06 | 3.4426 | 15.4893 | 2.4994 | 0.0145223 | 0.0228824 | 9.05818e-05 | 1280 | 9266.89ms | 500299 |
| simdjson (ondemand) | 2(Loss) | true | 1256.64 | 379682 | 0.0441402 | 0.107201 | 8.98792e+06 | 4.09434 | 17.2808 | 2.74296 | 0.0182419 | 0.0272735 | 9.95592e-05 | 320 | 5398.29ms | 500299 |

----
### CitmCatalog Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2700.78 | 406755 | 0.115868 | 0.0269623 | 1.77699e+07 | 1.90439 | 8.19108 | 1.30022 | 0.00819602 | 0.04944 | 0.000128666 | 80 | 5278.63ms | 1151920 |
| simdjson (ondemand) | 2(Loss) | true | 2396.35 | 458429 | 0.0864832 | 0.00839895 | 1.25747e+07 | 2.14653 | 8.68061 | 1.34329 | 0.0102704 | 0.0480855 | 6.18533e-06 | 80 | 5915.25ms | 1151920 |

----
### CitmCatalog Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3033.23 | 362174 | 0.0513133 | 0.148269 | 1.10521e+07 | 1.69724 | 7.7037 | 1.18288 | 0.006144 | 0.0415419 | 8.50374e-05 | 320 | 5174.66ms | 1151920 |
| simdjson (ondemand) | 2(Loss) | true | 2655.82 | 413642 | 0.11289 | 0.0985397 | 6.54161e+06 | 1.93744 | 8.1893 | 1.22538 | 0.00808838 | 0.0401711 | 1.63785e-05 | 30 | 5787.46ms | 1151920 |

----
### CitmCatalog Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 676.974 | 704787 | 0.0406851 | 0.018691 | 1.31555e+07 | 7.59985 | 35.9243 | 6.03284 | 0.024046 | 0.0303694 | 4.31617e-05 | 160 | 9046.26ms | 500299 |
| simdjson (ondemand) | 2(Loss) | true | 423.909 | 1.12553e+06 | 0.051768 | 0.0476997 | 5.43197e+07 | 12.1384 | 65.0284 | 13.0911 | 0.0359804 | 0.0496283 | 0.000415339 | 160 | 7137.41ms | 500299 |

----
### CitmCatalog Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 723.387 | 659567 | 0.0421648 | 0.067441 | 1.23748e+07 | 7.11798 | 34.7847 | 5.76084 | 0.0187795 | 0.0206187 | 1.86888e-05 | 160 | 8924.8ms | 500299 |
| simdjson (ondemand) | 2(Loss) | true | 442.851 | 1.07739e+06 | 0.0372803 | 0.042753 | 2.5812e+07 | 11.6167 | 63.8961 | 12.8205 | 0.0300269 | 0.0355777 | 6.6073e-05 | 160 | 7072.6ms | 500299 |

----
### CitmCatalog Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1454.21 | 755431 | 0.0601685 | 0.0171222 | 3.30559e+07 | 3.53678 | 16.4853 | 2.66266 | 0.0100483 | 0.0498283 | 0.000299391 | 160 | 9733.99ms | 1151920 |
| simdjson (ondemand) | 2(Loss) | true | 940.088 | 1.16857e+06 | 0.0868316 | 0.141615 | 8.2367e+07 | 5.47432 | 28.883 | 5.71077 | 0.0148792 | 0.0859642 | 0.000388948 | 80 | 7410.21ms | 1151920 |

----
### CitmCatalog Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1552.26 | 707713 | 0.0467333 | 0.164184 | 8.75098e+06 | 3.3154 | 15.9891 | 2.54438 | 0.00773245 | 0.0418171 | 3.38348e-05 | 80 | 9612.9ms | 1151920 |
| simdjson (ondemand) | 2(Loss) | true | 981.405 | 1.11937e+06 | 0.0598505 | 0.145635 | 1.43626e+08 | 5.23868 | 28.3909 | 5.59316 | 0.0123745 | 0.0738927 | 0.000284148 | 320 | 7337.09ms | 1151920 |

----
### CitmCatalog Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 5773.21 | 82644.2 | 0.0428206 | 0.0106492 | 100189 | 0.892226 | 4.81729 | 0.524648 | 0.000706902 | 7.87029e-06 | 1.9988e-07 | 80 | 8984.05ms | 500299 |
| simdjson (ondemand) | 2(Loss) | true | 5005.58 | 95318.1 | 0.0104894 | 0.00872905 | 255915 | 1.02886 | 5.49009 | 0.724081 | 0.00114545 | 0.00128788 | 2.84205e-06 | 2560 | 5242.55ms | 500299 |

----
### CitmCatalog Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 5859.74 | 81423.8 | 0.0338303 | 0.0114358 | 242808 | 0.878993 | 4.7876 | 0.517601 | 0.000642453 | 6.24002e-06 | 4.91581e-06 | 320 | 8875.38ms | 500299 |
| simdjson (ondemand) | 2(Loss) | true | 5072.62 | 94058.3 | 0.0266289 | 0.00886164 | 200747 | 1.01507 | 5.46044 | 0.717055 | 0.00111649 | 0.00138969 | 8.55738e-07 | 320 | 5188.52ms | 500299 |

----
### CitmCatalog Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 9126.07 | 120376 | 0.0588901 | 0.0580864 | 804048 | 0.564328 | 2.76957 | 0.261599 | 0.0007353 | 0.00553128 | 1.83389e-05 | 160 | 6550.17ms | 1151920 |
| simdjson (ondemand) | 2(Loss) | true | 8373.15 | 131200 | 0.061041 | 0.0520064 | 2.05239e+06 | 0.61493 | 3.06503 | 0.347534 | 0.00128 | 0.00910979 | 3.68678e-05 | 320 | 7092.69ms | 1151920 |

----
### CitmCatalog Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 9222.25 | 119120 | 0.0255006 | 0.045215 | 590546 | 0.558439 | 2.75667 | 0.258538 | 0.00075926 | 0.00453342 | 2.05282e-05 | 640 | 6482.47ms | 1151920 |
| simdjson (ondemand) | 2(Loss) | true | 8509.63 | 129096 | 0.0259546 | 0.0712239 | 359256 | 0.605072 | 3.05216 | 0.344482 | 0.00124683 | 0.00784999 | 3.09266e-06 | 320 | 7006.98ms | 1151920 |

----
### CitmCatalog Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3184.1 | 149845 | 0.0101838 | 0.00801414 | 596140 | 1.61679 | 8.87578 | 1.0176 | 0.00139058 | 1.31593e-05 | 2.04019e-06 | 2560 | 8042.69ms | 500299 |
| simdjson (ondemand) | 2(Loss) | true | 2913.37 | 163770 | 0.0392804 | 0.0116213 | 1.32425e+06 | 1.76569 | 10.0782 | 1.72897 | 0.00242887 | 0.00134458 | 7.1832e-07 | 320 | 8730.28ms | 500299 |

----
### CitmCatalog Sparse Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3205.83 | 148830 | 0.0106497 | 0.0482577 | 643123 | 1.60566 | 8.84608 | 1.01055 | 0.00137703 | 6.09479e-06 | 3.80319e-06 | 2560 | 7979.33ms | 500299 |
| simdjson (ondemand) | 2(Loss) | true | 2924.69 | 163136 | 0.0813158 | 0.0260689 | 703898 | 1.76175 | 10.0485 | 1.72195 | 0.00240411 | 0.00144868 | 2.24866e-05 | 40 | 8696.51ms | 500299 |

----
### CitmCatalog Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 5698.44 | 192782 | 0.0807242 | 0.131553 | 3.87489e+06 | 0.902601 | 4.62203 | 0.477805 | 0.00108943 | 0.0058888 | 4.77301e-05 | 160 | 5109.67ms | 1151920 |
| simdjson (ondemand) | 2(Loss) | true | 5507.87 | 199452 | 0.0591288 | 0.0123337 | 4.45067e+06 | 0.934588 | 5.05772 | 0.783977 | 0.00188485 | 0.00927307 | 6.5521e-05 | 320 | 5292.49ms | 1151920 |

----
### CitmCatalog Sparse Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 5789.96 | 189735 | 0.0666363 | 0.0241507 | 479553 | 0.889276 | 4.60914 | 0.474744 | 0.00108431 | 0.00489473 | 3.7329e-06 | 30 | 5057.86ms | 1151920 |
| simdjson (ondemand) | 2(Loss) | true | 5575.02 | 197050 | 0.0521228 | 0.0191603 | 1.68782e+06 | 0.923544 | 5.04484 | 0.780925 | 0.00185988 | 0.00797495 | 2.721e-05 | 160 | 5218.71ms | 1151920 |

----
### Discord Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1613.69 | 33313.5 | 0.0214956 | 0.00199218 | 250754 | 3.19286 | 13.7455 | 2.48051 | 0.0047922 | 4.83014e-05 | 2.28011e-05 | 4890 | 4053.09ms | 56369 |
| simdjson (ondemand) | 2(Loss) | true | 1192.34 | 45085.9 | 0.0621995 | 0.0180036 | 251655 | 4.32021 | 16.7458 | 2.84499 | 0.0133886 | 1.74076e-05 | 3.60349e-06 | 320 | 5238.29ms | 56369 |

----
### Discord Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2176.94 | 24694.1 | 0.0329481 | 0.0144096 | 84733.7 | 2.37212 | 11.4073 | 1.96789 | 0.00235725 | 2.69291e-05 | 1.67978e-05 | 1280 | 3526.39ms | 56369 |
| simdjson (ondemand) | 2(Loss) | true | 1444.62 | 37212.3 | 0.103373 | 0.0372831 | 236760 | 3.56579 | 14.4827 | 2.35117 | 0.0115579 | 5.89863e-05 | 4.08026e-05 | 160 | 4754.85ms | 56369 |

----
### Discord Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2232.85 | 35859.4 | 0.0383656 | 0.406076 | 242270 | 2.3131 | 10.4404 | 1.86275 | 0.00288362 | 2.01831e-05 | 6.22521e-06 | 1280 | 4319.78ms | 83958 |
| simdjson (ondemand) | 2(Loss) | true | 1710.8 | 46801.8 | 0.0306778 | 0.000976515 | 263866 | 3.01125 | 11.6613 | 1.93092 | 0.00993886 | 2.91161e-05 | 1.49256e-05 | 1280 | 5406.48ms | 83958 |

----
### Discord Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2931.51 | 27313.1 | 0.0194551 | 0.0484434 | 72284.9 | 1.76 | 8.85867 | 1.51554 | 0.00162792 | 5.78786e-06 | 2.31701e-06 | 2560 | 3789.03ms | 83958 |
| simdjson (ondemand) | 2(Loss) | true | 2166.22 | 36962.4 | 0.0242193 | 0.0910518 | 391878 | 2.37796 | 10.1423 | 1.59935 | 0.00542162 | 1.16793e-05 | 5.16618e-06 | 4890 | 4774.36ms | 83958 |

----
### Discord Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 754.059 | 71291.1 | 0.0895384 | 0.0842663 | 162985 | 6.83224 | 32.5019 | 5.94863 | 0.0096844 | 2.30623e-05 | 9.31363e-06 | 40 | 7889.23ms | 56369 |
| simdjson (ondemand) | 2(Loss) | true | 200.77 | 267758 | 0.150056 | 0.0476199 | 1.03316e+08 | 25.6128 | 137.836 | 28.1124 | 0.0329049 | 0.000126344 | 6.04277e-05 | 640 | 7022.9ms | 56369 |

----
### Discord Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 844.588 | 63649.6 | 0.0660241 | 0.00559736 | 282563 | 6.09813 | 30.1681 | 5.4428 | 0.00860801 | 1.15312e-05 | 6.20909e-06 | 160 | 7424.54ms | 56369 |
| simdjson (ondemand) | 2(Loss) | true | 207.078 | 259601 | 0.0386693 | 0.019662 | 1.2899e+07 | 24.8528 | 135.563 | 27.6225 | 0.0297345 | 4.02898e-05 | 1.27369e-05 | 1280 | 6898.75ms | 56369 |

----
### Discord Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 978.684 | 81812.5 | 0.0343447 | 0.0516233 | 252644 | 5.26233 | 23.6024 | 4.33042 | 0.00719474 | 4.2283e-05 | 2.43053e-05 | 320 | 8899.01ms | 83958 |
| simdjson (ondemand) | 2(Loss) | true | 293.965 | 272374 | 0.0459745 | 0.1463 | 2.00713e+07 | 17.5301 | 92.61 | 18.8324 | 0.0211495 | 6.06051e-05 | 3.04561e-05 | 1280 | 7123.37ms | 83958 |

----
### Discord Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1090.59 | 73417.6 | 0.0114871 | 0.0575577 | 347802 | 4.72249 | 22.0376 | 3.9911 | 0.00613997 | 1.03226e-05 | 3.46604e-06 | 4890 | 8398.84ms | 83958 |
| simdjson (ondemand) | 2(Loss) | true | 303.942 | 263434 | 0.047594 | 0.00822706 | 2.01214e+07 | 16.9389 | 91.0953 | 18.5058 | 0.0197985 | 1.55025e-05 | 6.9231e-06 | 1280 | 6992.48ms | 83958 |

----
### Discord Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2416.38 | 22247.2 | 0.140532 | 0.0339628 | 39098.5 | 2.1358 | 9.72896 | 1.48309 | 0.00262423 | 1.24182e-05 | 7.0961e-06 | 40 | 2944.12ms | 56369 |
| simdjson (ondemand) | 2(Loss) | true | 2162.89 | 24854.5 | 0.0807725 | 0.0947152 | 64485 | 2.38337 | 10.327 | 1.69604 | 0.00388378 | 2.05122e-05 | 1.21964e-05 | 160 | 3199.36ms | 56369 |

----
### Discord Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3157.02 | 17028 | 0.0251842 | 0.147242 | 89926.9 | 1.63342 | 8.06819 | 1.12287 | 0.00127416 | 1.80595e-05 | 1.3053e-05 | 4890 | 2735.25ms | 56369 |
| simdjson (ondemand) | 2(Loss) | true | 2690.63 | 19979.6 | 0.048987 | 0.0203917 | 15326.9 | 1.91941 | 8.72267 | 1.35071 | 0.0032611 | 3.92503e-05 | 3.54805e-05 | 160 | 3006.13ms | 56369 |

----
### Discord Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3365.27 | 23792.6 | 0.034067 | 0.0178427 | 321264 | 1.53156 | 7.12345 | 1.0493 | 0.00172675 | 1.42052e-05 | 5.95536e-06 | 4890 | 3105.67ms | 83958 |
| simdjson (ondemand) | 2(Loss) | true | 3079.55 | 26000.1 | 0.0789891 | 0.0191382 | 67484.5 | 1.67367 | 7.34641 | 1.15839 | 0.0026814 | 3.7221e-06 | 2.38214e-06 | 160 | 3321.93ms | 83958 |

----
### Discord Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 4348.19 | 18414.2 | 0.051324 | 0.00424282 | 57164.7 | 1.18642 | 6.00449 | 0.806296 | 0.000797646 | 3.3685e-06 | 7.25809e-07 | 640 | 2867.54ms | 83958 |
| simdjson (ondemand) | 2(Loss) | true | 3803.19 | 21053 | 0.0274638 | 0.0023379 | 42791.6 | 1.35665 | 6.27311 | 0.927416 | 0.00197632 | 4.51305e-06 | 1.89827e-06 | 1280 | 3109.04ms | 83958 |

----
### Discord Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1938.59 | 27730.3 | 0.0221699 | 0.0831588 | 96756 | 2.65898 | 12.7517 | 2.03803 | 0.00323282 | 1.15658e-05 | 4.92015e-06 | 2560 | 3498.52ms | 56369 |
| simdjson (ondemand) | 2(Loss) | true | 1389.38 | 38691.7 | 0.0488248 | 0.0248904 | 228401 | 3.70783 | 16.8174 | 2.88344 | 0.00805632 | 2.53907e-05 | 1.36655e-05 | 640 | 4599.52ms | 56369 |

----
### Discord Sparse Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2393.04 | 22464.2 | 0.0652014 | 0.0385763 | 68650.7 | 2.1549 | 11.1376 | 1.69049 | 0.0018161 | 1.33606e-05 | 7.65048e-06 | 320 | 3272.4ms | 56369 |
| simdjson (ondemand) | 2(Loss) | true | 1590.67 | 33795.7 | 0.0332747 | 0.0399508 | 161868 | 3.24048 | 15.2979 | 2.55841 | 0.00736193 | 7.73364e-06 | 3.54805e-06 | 1280 | 4398.42ms | 56369 |

----
### Discord Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2647.3 | 30245.3 | 0.0127228 | 0.103078 | 72408.3 | 1.94815 | 9.18587 | 1.42307 | 0.00182794 | 1.59345e-05 | 8.98053e-06 | 4890 | 3755.13ms | 83958 |
| simdjson (ondemand) | 2(Loss) | true | 2030.12 | 39440.4 | 0.0733536 | 0.0437811 | 133920 | 2.53877 | 11.5757 | 1.9307 | 0.00546858 | 2.60547e-06 | 3.7221e-07 | 160 | 4672.97ms | 83958 |

----
### Discord Sparse Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3175.46 | 25214.8 | 0.0157551 | 0.0245436 | 40401 | 1.62443 | 8.10489 | 1.19046 | 0.00142483 | 9.47739e-06 | 5.65294e-06 | 2560 | 3551.36ms | 83958 |
| simdjson (ondemand) | 2(Loss) | true | 2313.39 | 34611 | 0.0205337 | 0.0552843 | 246985 | 2.22747 | 10.5528 | 1.71187 | 0.00501396 | 8.4739e-06 | 3.84115e-06 | 4890 | 4475.14ms | 83958 |

----
### Github Events Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1384.76 | 36728.8 | 0.0958943 | 0.00809926 | 396962 | 3.72923 | 12.7787 | 2.3577 | 0.0119338 | 4.88693e-05 | 2.91224e-05 | 320 | 4407.86ms | 53331 |
| simdjson (ondemand) | 2(Loss) | true | 1010.35 | 50339.2 | 0.0835697 | 0.0278902 | 8.65403e+06 | 5.09731 | 18.5037 | 3.48117 | 0.0209689 | 8.39531e-05 | 3.36786e-05 | 4890 | 5769.85ms | 53331 |

----
### Github Events Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1771.63 | 28708.3 | 0.102815 | 0.0760812 | 139395 | 2.911 | 10.5706 | 1.85503 | 0.00907411 | 1.50007e-05 | 7.38314e-06 | 160 | 4126.98ms | 53331 |
| simdjson (ondemand) | 2(Loss) | true | 1209.92 | 42036.3 | 0.0428451 | 0.0044974 | 415202 | 4.25987 | 16.335 | 2.98756 | 0.0172665 | 1.50593e-05 | 4.13104e-06 | 1280 | 5503.05ms | 53331 |

----
### Github Events Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1582.71 | 39228.2 | 0.0679966 | 0.00250942 | 455357 | 3.25462 | 11.2318 | 2.02922 | 0.0108939 | 5.04489e-05 | 1.72083e-05 | 640 | 4656.18ms | 65103 |
| simdjson (ondemand) | 2(Loss) | true | 1217.92 | 50977.8 | 0.0742565 | 0.0636096 | 7.00712e+06 | 4.25251 | 15.3314 | 2.84979 | 0.0180865 | 5.55043e-05 | 2.67878e-05 | 4890 | 5842.59ms | 65103 |

----
### Github Events Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2013.81 | 30830.7 | 0.0549785 | 0.0158375 | 367757 | 2.56001 | 9.40297 | 1.61243 | 0.00819214 | 1.59603e-05 | 3.39606e-06 | 1280 | 4359.47ms | 65103 |
| simdjson (ondemand) | 2(Loss) | true | 1457.03 | 42612.1 | 0.16915 | 0.100399 | 415621 | 3.53367 | 13.554 | 2.44526 | 0.0143405 | 2.66885e-05 | 1.15202e-05 | 80 | 5557.06ms | 65103 |

----
### Github Events Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 972.731 | 52286.2 | 0.0347525 | 0.098984 | 422625 | 5.30038 | 19.2173 | 3.41226 | 0.0139695 | 6.41044e-05 | 1.70808e-05 | 1280 | 5959.22ms | 53331 |
| simdjson (ondemand) | 2(Loss) | true | 450.764 | 112831 | 0.100219 | 0.200279 | 3.27338e+07 | 11.4118 | 39.4101 | 7.34933 | 0.0749209 | 0.000161565 | 7.19709e-05 | 2560 | 6141.1ms | 53331 |

----
### Github Events Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1163.7 | 43705.8 | 0.0166749 | 0.0461912 | 259727 | 4.42828 | 16.9133 | 2.88691 | 0.0107485 | 2.65349e-05 | 1.46632e-05 | 4890 | 5676.14ms | 53331 |
| simdjson (ondemand) | 2(Loss) | true | 497.803 | 102170 | 0.379963 | 0.337578 | 6.02819e+06 | 10.3431 | 37.1625 | 6.83729 | 0.0677012 | 1.96884e-05 | 1.07817e-05 | 40 | 5918.83ms | 53331 |

----
### Github Events Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1098.39 | 56525.6 | 0.0196219 | 0.113849 | 601565 | 4.69135 | 16.7337 | 2.95218 | 0.0127297 | 6.65518e-05 | 3.20995e-05 | 4890 | 6383.58ms | 65103 |
| simdjson (ondemand) | 2(Loss) | true | 568.84 | 109147 | 0.079592 | 0.0842692 | 4.82993e+06 | 9.054 | 32.155 | 5.95805 | 0.0540236 | 0.000116834 | 6.85692e-05 | 640 | 5963.06ms | 65103 |

----
### Github Events Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1295.71 | 47917.3 | 0.0380793 | 0.0245545 | 426159 | 3.97558 | 14.8559 | 2.52404 | 0.010273 | 3.25806e-05 | 1.93803e-05 | 1280 | 6095.67ms | 65103 |
| simdjson (ondemand) | 2(Loss) | true | 626.464 | 99107.2 | 0.0641872 | 0.172397 | 5.17985e+06 | 8.24015 | 30.3235 | 5.54116 | 0.048745 | 3.62646e-05 | 1.92123e-05 | 1280 | 5788.17ms | 65103 |

----
### Github Events Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 8324.35 | 6109.83 | 0.115626 | 0.00436474 | 1497.25 | 0.634851 | 2.87876 | 0.341284 | 0.000473146 | 1.50007e-05 | 3.75016e-06 | 30 | 1336.04ms | 53331 |
| simdjson (ondemand) | 2(Loss) | true | 6844.11 | 7431.27 | 0.182894 | 0.0538556 | 5541.72 | 0.771356 | 3.32531 | 0.418331 | 0.00107317 | 1.93758e-05 | 1.62507e-05 | 30 | 1464.82ms | 53331 |

----
### Github Events Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 9296.79 | 5470.75 | 0.0854679 | 0.047853 | 874.5 | 0.569575 | 2.71079 | 0.303595 | 0.000397986 | 1.87508e-06 | 0 | 40 | 1291.92ms | 53331 |
| simdjson (ondemand) | 2(Loss) | true | 7383.58 | 6888.31 | 0.0766907 | 0.0128858 | 4465.1 | 0.702473 | 3.15543 | 0.380379 | 0.000894531 | 2.34385e-06 | 0 | 160 | 1418.2ms | 53331 |

----
### Github Events Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 8973.62 | 6918.84 | 0.0325346 | 0.0778403 | 6485.86 | 0.577389 | 2.68253 | 0.294195 | 0.000317202 | 2.67605e-06 | 2.52005e-07 | 1280 | 1413.01ms | 65103 |
| simdjson (ondemand) | 2(Loss) | true | 7618.07 | 8149.98 | 0.0385458 | 0.0310104 | 25264.2 | 0.684525 | 2.96504 | 0.354285 | 0.000932759 | 4.62608e-06 | 9.30017e-07 | 2560 | 1531.89ms | 65103 |

----
### Github Events Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 9883.1 | 6282.15 | 0.0341535 | 0.17861 | 22511.1 | 0.530095 | 2.54494 | 0.263321 | 0.000279871 | 2.1674e-06 | 1.85328e-07 | 4890 | 1372.97ms | 65103 |
| simdjson (ondemand) | 2(Loss) | true | 8309.55 | 7471.77 | 0.0585978 | 0.0165596 | 24536.9 | 0.628724 | 2.82588 | 0.323196 | 0.00079277 | 2.52005e-06 | 1.80003e-07 | 1280 | 1478.28ms | 65103 |

----
### Github Events Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 5825.1 | 8731.25 | 0.13988 | 0.17835 | 11933.1 | 0.904469 | 4.12516 | 0.497234 | 0.000786831 | 4.68771e-06 | 4.68771e-07 | 80 | 1598.13ms | 53331 |
| simdjson (ondemand) | 2(Loss) | true | 4101.96 | 12399 | 0.0226209 | 0.293938 | 38468.6 | 1.26552 | 5.83387 | 0.949486 | 0.00239848 | 3.21333e-06 | 1.87892e-07 | 4890 | 1960.17ms | 53331 |

----
### Github Events Sparse Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 6275.75 | 8104.27 | 0.125786 | 0.150209 | 4156.72 | 0.840907 | 3.95519 | 0.45917 | 0.000737376 | 2.34385e-06 | 0 | 40 | 1556.6ms | 53331 |
| simdjson (ondemand) | 2(Loss) | true | 4335.62 | 11730.8 | 0.0188059 | 0.264419 | 23798.8 | 1.19413 | 5.66402 | 0.911571 | 0.00232914 | 2.59597e-06 | 1.72554e-07 | 4890 | 1911.05ms | 53331 |

----
### Github Events Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 6357.24 | 9766.36 | 0.0654284 | 0.0805868 | 26132.3 | 0.813 | 3.7496 | 0.426893 | 0.00068442 | 3.36006e-06 | 7.92014e-07 | 640 | 1695.9ms | 65103 |
| simdjson (ondemand) | 2(Loss) | true | 4769.79 | 13016.7 | 0.0309941 | 0.197485 | 41667.8 | 1.08323 | 5.01914 | 0.789027 | 0.00194618 | 3.50406e-06 | 3.24006e-07 | 2560 | 2014.59ms | 65103 |

----
### Github Events Sparse Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 6844.15 | 9071.55 | 0.0241062 | 0.154923 | 23384.6 | 0.758602 | 3.61039 | 0.395742 | 0.000571305 | 2.23022e-06 | 1.13082e-07 | 4890 | 1641.47ms | 65103 |
| simdjson (ondemand) | 2(Loss) | true | 5032.71 | 12336.7 | 0.0322902 | 0.10713 | 20311.9 | 1.02655 | 4.88001 | 0.757968 | 0.00193676 | 2.68805e-06 | 1.68003e-07 | 1280 | 1963.57ms | 65103 |

----
### Google Maps Response Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1398 | 8057.77 | 0.0867397 | 0.0519858 | 62528.2 | 3.70946 | 16.6242 | 2.86747 | 0.00516232 | 2.83742e-05 | 5.82035e-06 | 1280 | 1521.97ms | 11812 |
| simdjson (ondemand) | 2(Loss) | true | 1060.1 | 10626.2 | 0.036063 | 0.013379 | 4699.27 | 4.88105 | 19.8937 | 3.49238 | 0.00891704 | 1.508e-05 | 2.11649e-06 | 320 | 1787.66ms | 11812 |

----
### Google Maps Response Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1538.19 | 7323.4 | 0.0246423 | 0.0583714 | 15925.7 | 3.36749 | 15.5953 | 2.63698 | 0.00391747 | 2.45323e-05 | 6.57887e-06 | 4890 | 1508.16ms | 11812 |
| simdjson (ondemand) | 2(Loss) | true | 1126.13 | 10003.1 | 0.017976 | 0.121132 | 15811.2 | 4.59533 | 18.8391 | 3.25618 | 0.0077948 | 1.41099e-05 | 2.51036e-06 | 4890 | 1770.6ms | 11812 |

----
### Google Maps Response Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2718.34 | 8906.87 | 0.0210404 | 0.0356644 | 17173.8 | 1.9049 | 8.83815 | 1.46451 | 0.00221803 | 1.46197e-05 | 3.67306e-06 | 4890 | 1614.28ms | 25388 |
| simdjson (ondemand) | 2(Loss) | true | 2154.08 | 11240 | 0.0398762 | 0.0213221 | 25714.1 | 2.3987 | 9.90704 | 1.66116 | 0.00377036 | 1.38168e-05 | 4.462e-06 | 1280 | 1835.98ms | 25388 |

----
### Google Maps Response Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2982.67 | 8117.53 | 0.0201384 | 0.151681 | 13067.9 | 1.73677 | 8.33957 | 1.35312 | 0.00160568 | 1.25577e-05 | 3.64084e-06 | 4890 | 1588.77ms | 25388 |
| simdjson (ondemand) | 2(Loss) | true | 2315.7 | 10455.6 | 0.0344374 | 0.00467776 | 33188.9 | 2.23499 | 9.40602 | 1.54865 | 0.00353546 | 1.50016e-05 | 4.67741e-06 | 2560 | 1809.02ms | 25388 |

----
### Google Maps Response Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 818.914 | 13755.8 | 0.0583068 | 0.077391 | 41170.7 | 6.30548 | 29.698 | 5.15933 | 0.0112142 | 1.91807e-05 | 5.95263e-06 | 640 | 2093.25ms | 11812 |
| simdjson (ondemand) | 2(Loss) | true | 730.099 | 15429.1 | 0.0673276 | 0.0085329 | 4316.49 | 7.07711 | 32.399 | 6.06684 | 0.012881 | 4.44463e-05 | 4.02133e-05 | 40 | 2274.57ms | 11812 |

----
### Google Maps Response Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 865.494 | 13015.5 | 0.0366105 | 0.14446 | 29063 | 5.97371 | 28.6245 | 4.92067 | 0.00996431 | 8.34691e-05 | 3.73693e-05 | 1280 | 2074.52ms | 11812 |
| simdjson (ondemand) | 2(Loss) | true | 754.756 | 14925.1 | 0.0719869 | 0.109143 | 73878.9 | 6.84004 | 31.3528 | 5.83297 | 0.0125487 | 2.05035e-05 | 7.80456e-06 | 640 | 2258.73ms | 11812 |

----
### Google Maps Response Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1683.5 | 14381.9 | 0.110408 | 0.0807928 | 322734 | 3.09445 | 14.5555 | 2.45728 | 0.00553051 | 1.24936e-05 | 4.64663e-06 | 1280 | 2198.03ms | 25388 |
| simdjson (ondemand) | 2(Loss) | true | 1488.88 | 16261.8 | 0.0211773 | 0.0960209 | 30361 | 3.46881 | 15.5368 | 2.82311 | 0.00632564 | 1.20166e-05 | 3.1234e-06 | 2560 | 2340.65ms | 25388 |

----
### Google Maps Response Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1768.43 | 13691.2 | 0.0404084 | 0.0401102 | 39177.3 | 2.92028 | 14.0268 | 2.3402 | 0.00469704 | 8.00083e-06 | 1.20012e-06 | 1280 | 2143.93ms | 25388 |
| simdjson (ondemand) | 2(Loss) | true | 1545.45 | 15666.5 | 0.0291204 | 0.0510731 | 53281.7 | 3.34213 | 15.0387 | 2.71168 | 0.00615405 | 1.0678e-05 | 2.06175e-06 | 2560 | 2329.82ms | 25388 |

----
### Google Maps Response Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2469.01 | 4562.48 | 0.0780448 | 0.0273899 | 1014.33 | 2.14591 | 10.554 | 1.70598 | 0.00240116 | 1.16407e-05 | 1.05825e-06 | 80 | 1180.76ms | 11812 |
| simdjson (ondemand) | 2(Loss) | true | 2096.59 | 5372.91 | 0.0355979 | 0.126017 | 9365.02 | 2.48645 | 11.2873 | 1.83915 | 0.00374996 | 1.45509e-05 | 2.67868e-06 | 2560 | 1254.25ms | 11812 |

----
### Google Maps Response Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2509.25 | 4489.3 | 0.049717 | 0.0743203 | 12752.8 | 2.08348 | 10.3645 | 1.65992 | 0.00181787 | 1.51461e-05 | 2.08342e-06 | 2560 | 1172.97ms | 11812 |
| simdjson (ondemand) | 2(Loss) | true | 2139.19 | 5265.91 | 0.0355042 | 0.0185039 | 8948.43 | 2.431 | 11.1006 | 1.79318 | 0.00342753 | 1.80232e-05 | 7.34158e-06 | 2560 | 1248.14ms | 11812 |

----
### Google Maps Response Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 4746.72 | 5100.76 | 0.121943 | 0.025235 | 3095.09 | 1.11513 | 5.3235 | 0.803096 | 0.0012501 | 1.67402e-05 | 9.35481e-06 | 80 | 1233.59ms | 25388 |
| simdjson (ondemand) | 2(Loss) | true | 4045.69 | 5984.62 | 0.0788008 | 0.329083 | 7116.78 | 1.29092 | 5.892 | 0.888176 | 0.00201116 | 8.49319e-06 | 2.83106e-06 | 320 | 1317.49ms | 25388 |

----
### Google Maps Response Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 4844.39 | 4997.92 | 0.0399891 | 0.0647307 | 19533.1 | 1.07196 | 5.23535 | 0.781669 | 0.000872335 | 1.10594e-05 | 2.52925e-06 | 4890 | 1225.62ms | 25388 |
| simdjson (ondemand) | 2(Loss) | true | 4167.99 | 5809.01 | 0.0426778 | 0.126836 | 15734.3 | 1.26618 | 5.79514 | 0.864818 | 0.00196142 | 9.09325e-06 | 1.86173e-06 | 2560 | 1307.09ms | 25388 |

----
### Google Maps Response Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1850.95 | 6085.97 | 0.0228992 | 0.184434 | 4972.1 | 2.84807 | 13.9916 | 2.2351 | 0.00272951 | 1.2732e-05 | 1.25667e-06 | 2560 | 1329.56ms | 11812 |
| simdjson (ondemand) | 2(Loss) | true | 1618.25 | 6961.1 | 0.0420082 | 0.0494285 | 10945.4 | 3.20134 | 14.1068 | 2.37809 | 0.00624339 | 1.23021e-05 | 2.91018e-06 | 1280 | 1404.27ms | 11812 |

----
### Google Maps Response Sparse Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1917.55 | 5874.57 | 0.052533 | 0.141087 | 1523.83 | 2.76117 | 13.7807 | 2.18481 | 0.00202813 | 1.48154e-05 | 1.58737e-06 | 160 | 1320.64ms | 11812 |
| simdjson (ondemand) | 2(Loss) | true | 1654.38 | 6809.07 | 0.0849486 | 0.172895 | 42825.1 | 3.16419 | 13.92 | 2.33212 | 0.00619312 | 1.52784e-05 | 3.04246e-06 | 1280 | 1403.43ms | 11812 |

----
### Google Maps Response Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3626.88 | 6675.67 | 0.0485728 | 0.144917 | 13458.2 | 1.44407 | 6.96853 | 1.05814 | 0.00134171 | 7.63156e-06 | 1.26167e-06 | 1280 | 1387.32ms | 25388 |
| simdjson (ondemand) | 2(Loss) | true | 3188.3 | 7593.99 | 0.0333641 | 0.160494 | 16433.8 | 1.62548 | 7.19379 | 1.13695 | 0.00326892 | 7.50847e-06 | 4.76972e-07 | 2560 | 1472.86ms | 25388 |

----
### Google Maps Response Sparse Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3675.9 | 6586.66 | 0.0423842 | 0.176876 | 9975.8 | 1.4099 | 6.88038 | 1.03671 | 0.000984748 | 5.9083e-06 | 4.92359e-07 | 1280 | 1379.01ms | 25388 |
| simdjson (ondemand) | 2(Loss) | true | 3268.27 | 7408.16 | 0.0245413 | 0.140025 | 16163.1 | 1.60132 | 7.1069 | 1.11557 | 0.00309602 | 6.63728e-06 | 9.10209e-07 | 4890 | 1465.8ms | 25388 |

----
### Instruments Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1972.58 | 52365.5 | 0.0310694 | 0.0271035 | 338817 | 2.6158 | 12.1639 | 2.13736 | 0.00301935 | 1.36468e-05 | 3.6353e-06 | 1280 | 5969.32ms | 108313 |
| simdjson (ondemand) | 2(Loss) | true | 1441.64 | 71651.2 | 0.0128994 | 0.0108068 | 417729 | 3.57287 | 16.1672 | 2.44295 | 0.00581252 | 7.58047e-06 | 3.57972e-06 | 4890 | 7896.48ms | 108313 |

----
### Instruments Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2216.31 | 46607 | 0.0131672 | 0.0435361 | 184160 | 2.32543 | 11.4378 | 1.96854 | 0.00233536 | 1.11413e-05 | 6.63645e-06 | 4890 | 5554.58ms | 108313 |
| simdjson (ondemand) | 2(Loss) | true | 1566.91 | 65923 | 0.0120762 | 0.0616632 | 309915 | 3.28755 | 15.4472 | 2.27547 | 0.00518209 | 1.40715e-05 | 8.48484e-06 | 4890 | 7494.01ms | 108313 |

----
### Instruments Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3038.4 | 57651.4 | 0.0193179 | 0.0633476 | 317526 | 1.69492 | 8.34314 | 1.41466 | 0.00171428 | 1.16245e-05 | 4.91905e-06 | 2560 | 6499.31ms | 183677 |
| simdjson (ondemand) | 2(Loss) | true | 2327.56 | 75258.2 | 0.0161783 | 0.0177722 | 379502 | 2.21269 | 10.0439 | 1.46219 | 0.00339886 | 2.28067e-05 | 1.64096e-05 | 2560 | 8258.04ms | 183677 |

----
### Instruments Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3363.78 | 52074.7 | 0.0447506 | 0.0194814 | 173781 | 1.53153 | 7.92976 | 1.31833 | 0.00143018 | 2.92633e-06 | 2.72217e-07 | 320 | 6100.48ms | 183677 |
| simdjson (ondemand) | 2(Loss) | true | 2521.23 | 69477.3 | 0.0510828 | 0.0406503 | 403074 | 2.04229 | 9.6279 | 1.36534 | 0.00310426 | 1.48358e-05 | 9.59565e-06 | 320 | 7846.23ms | 183677 |

----
### Instruments Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 696.585 | 148288 | 0.0202881 | 0.00393117 | 1.15853e+06 | 7.39547 | 35.1028 | 5.84618 | 0.00711128 | 1.43609e-05 | 6.0444e-06 | 1280 | 7967.57ms | 108313 |
| simdjson (ondemand) | 2(Loss) | true | 235.293 | 439008 | 0.090439 | 0.367877 | 1.00887e+08 | 21.8767 | 96.8057 | 18.0717 | 0.0852111 | 0.000117556 | 8.25011e-05 | 640 | 5669.2ms | 108313 |

----
### Instruments Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 726.854 | 142113 | 0.0168619 | 0.0109356 | 1.47e+06 | 7.07866 | 34.3826 | 5.67979 | 0.00624695 | 2.62838e-05 | 1.99869e-05 | 2560 | 7760.84ms | 108313 |
| simdjson (ondemand) | 2(Loss) | true | 242.616 | 425756 | 0.123486 | 0.128825 | 4.42257e+07 | 21.2203 | 96.0874 | 17.9059 | 0.081158 | 1.51759e-05 | 4.15463e-06 | 160 | 5531.4ms | 108313 |

----
### Instruments Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1075.81 | 162825 | 0.0187236 | 0.00584108 | 2.37936e+06 | 4.77876 | 22.0778 | 3.68733 | 0.00402298 | 5.04792e-05 | 3.18388e-05 | 2560 | 8691.95ms | 183677 |
| simdjson (ondemand) | 2(Loss) | true | 406.564 | 430849 | 0.16841 | 0.0393501 | 8.42376e+07 | 12.6612 | 56.8023 | 10.5207 | 0.0448337 | 7.14229e-05 | 4.71616e-05 | 160 | 5574.35ms | 183677 |

----
### Instruments Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1118.13 | 156662 | 0.0216367 | 0.00892418 | 1.47069e+06 | 4.6063 | 21.6531 | 3.58931 | 0.00362297 | 1.27942e-05 | 8.55782e-06 | 1280 | 8474.93ms | 183677 |
| simdjson (ondemand) | 2(Loss) | true | 416.64 | 420431 | 0.0608706 | 0.0549002 | 4.19164e+07 | 12.353 | 56.3804 | 10.4233 | 0.0437957 | 2.53162e-05 | 1.17564e-05 | 640 | 5457.08ms | 183677 |

----
### Instruments Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 5187.75 | 19911.4 | 0.0274251 | 0.037235 | 145817 | 0.99394 | 5.23001 | 0.561567 | 0.000530752 | 4.82394e-06 | 1.4991e-06 | 4890 | 2712.87ms | 108313 |
| simdjson (ondemand) | 2(Loss) | true | 4337.84 | 23812.6 | 0.0747481 | 0.0203321 | 202766 | 1.18887 | 6.00815 | 0.76327 | 0.00106519 | 7.4437e-06 | 5.19328e-06 | 640 | 3104.79ms | 108313 |

----
### Instruments Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 5491.68 | 18809.4 | 0.023858 | 0.00478461 | 51553.8 | 0.9395 | 5.05013 | 0.513373 | 0.00038581 | 5.52147e-06 | 3.64612e-06 | 2560 | 2616.63ms | 108313 |
| simdjson (ondemand) | 2(Loss) | true | 4625.05 | 22333.9 | 0.0438872 | 0.0273657 | 245948 | 1.11449 | 5.82829 | 0.715076 | 0.000875548 | 3.73988e-06 | 1.46422e-06 | 2560 | 2965.96ms | 108313 |

----
### Instruments Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 7216.48 | 24273.3 | 0.015 | 0.0184843 | 64826.2 | 0.714546 | 3.66632 | 0.369992 | 0.000321047 | 1.99403e-06 | 7.19232e-07 | 4890 | 3151.09ms | 183677 |
| simdjson (ondemand) | 2(Loss) | true | 6433.08 | 27229.3 | 0.0232477 | 0.141562 | 195948 | 0.801237 | 4.05047 | 0.471714 | 0.000648487 | 3.01276e-06 | 1.12338e-06 | 4890 | 3441.94ms | 183677 |

----
### Instruments Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 7479.6 | 23419.4 | 0.0653438 | 0.0834939 | 299758 | 0.68894 | 3.56024 | 0.341573 | 0.000368216 | 2.29683e-06 | 9.52759e-07 | 1280 | 3071.7ms | 183677 |
| simdjson (ondemand) | 2(Loss) | true | 6736.4 | 26003.2 | 0.0591194 | 0.0173146 | 151249 | 0.765331 | 3.94441 | 0.443295 | 0.00052087 | 1.33556e-06 | 3.91312e-07 | 640 | 3328.31ms | 183677 |

----
### Instruments Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3746.89 | 27568.3 | 0.0149042 | 0.0490927 | 82555.5 | 1.37643 | 7.45069 | 1.00409 | 0.000807768 | 3.10771e-06 | 8.96818e-07 | 4890 | 3487.83ms | 108313 |
| simdjson (ondemand) | 2(Loss) | true | 2591.28 | 39862.7 | 0.0441258 | 0.145419 | 396031 | 1.988 | 10.1009 | 1.5883 | 0.00314823 | 3.48383e-06 | 7.21289e-07 | 1280 | 4733.23ms | 108313 |

----
### Instruments Sparse Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3884 | 26595.1 | 0.125178 | 0.00341922 | 1.41862e+06 | 1.32582 | 7.26968 | 0.956017 | 0.000711653 | 2.19993e-06 | 2.88516e-07 | 1280 | 3392.19ms | 108313 |
| simdjson (ondemand) | 2(Loss) | true | 2628.92 | 39291.8 | 0.113078 | 0.158139 | 1.26339e+06 | 1.96025 | 9.91993 | 1.54022 | 0.0030001 | 2.26485e-06 | 5.91457e-07 | 640 | 4667.46ms | 108313 |

----
### Instruments Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 5297.19 | 33068.1 | 0.0144744 | 0.0261548 | 112028 | 0.972867 | 5.02473 | 0.636427 | 0.000509588 | 4.64717e-06 | 2.98047e-06 | 4890 | 4033.51ms | 183677 |
| simdjson (ondemand) | 2(Loss) | true | 3995.33 | 43843.2 | 0.318495 | 0.0140292 | 1.55991e+06 | 1.28655 | 6.45006 | 0.955471 | 0.00234005 | 4.08325e-06 | 8.84705e-07 | 80 | 5143.9ms | 183677 |

----
### Instruments Sparse Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 5490.62 | 31903.2 | 0.018071 | 0.0543831 | 85088.7 | 0.938804 | 4.91799 | 0.608078 | 0.000397309 | 1.49081e-06 | 4.46606e-07 | 2560 | 3926.46ms | 183677 |
| simdjson (ondemand) | 2(Loss) | true | 3968.26 | 44142.3 | 0.0618623 | 0.0726712 | 954493 | 1.29823 | 6.34333 | 0.927122 | 0.00222201 | 1.42489e-06 | 1.74389e-07 | 1280 | 5098.89ms | 183677 |

----
### Marine IK Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 962.259 | 1.81783e+06 | 0.0311733 | 0.0302509 | 5.13798e+07 | 5.34529 | 23.4354 | 4.40046 | 0.0289664 | 0.128937 | 2.7478e-05 | 160 | 5664.42ms | 1834197 |
| simdjson (ondemand) | 2(Loss) | true | 931.023 | 1.87882e+06 | 0.0895312 | 0.124439 | 1.13183e+08 | 5.49865 | 24.0922 | 3.87108 | 0.0250243 | 0.136322 | 2.83775e-05 | 40 | 5856.32ms | 1834197 |

----
### Marine IK Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1015.81 | 1.722e+06 | 0.0394527 | 0.052017 | 7.38484e+07 | 5.06433 | 22.2227 | 4.11243 | 0.0283997 | 0.111685 | 0.000545205 | 160 | 5678.06ms | 1834197 |
| simdjson (ondemand) | 2(Loss) | true | 982.914 | 1.77963e+06 | 0.0570815 | 0.0230617 | 1.65109e+08 | 5.22378 | 22.8793 | 3.5824 | 0.023956 | 0.118176 | 0.000132108 | 160 | 5871.85ms | 1834197 |

----
### Marine IK Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3345.13 | 2.09595e+06 | 0.0354661 | 0.15669 | 8.84115e+07 | 1.53845 | 6.45391 | 1.09871 | 0.00818172 | 0.0568419 | 0.000173945 | 160 | 6527.09ms | 7351818 |
| simdjson (ondemand) | 2(Loss) | true | 3264.6 | 2.14766e+06 | 0.0446007 | 0.0209668 | 1.46802e+08 | 1.56821 | 6.9081 | 1.00524 | 0.00577835 | 0.0583233 | 0.000256279 | 160 | 6693.5ms | 7351818 |

----
### Marine IK Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3530.54 | 1.98588e+06 | 0.0794324 | 0.100978 | 1.99064e+08 | 1.46272 | 6.15153 | 1.027 | 0.00791844 | 0.052447 | 0.000119554 | 80 | 6506.58ms | 7351818 |
| simdjson (ondemand) | 2(Loss) | true | 3425.82 | 2.04659e+06 | 0.0972926 | 0.0280492 | 1.58592e+08 | 1.49891 | 6.60535 | 0.933161 | 0.0056141 | 0.0537904 | 0.000164531 | 40 | 6711.43ms | 7351818 |

----
### Marine IK Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 442.803 | 3.95035e+06 | 0.065676 | 0.0789326 | 2.69243e+08 | 11.6201 | 54.0987 | 9.47799 | 0.0467645 | 0.346865 | 0.000376663 | 40 | 5947.98ms | 1834197 |
| simdjson (ondemand) | 2(Loss) | true | 289.359 | 6.04519e+06 | 0.0710027 | 0.299925 | 1.47387e+09 | 17.8072 | 99.0657 | 20.1712 | 0.0377604 | 0.803423 | 0.00083955 | 80 | 9098.6ms | 1834197 |

----
### Marine IK Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 470.738 | 3.71592e+06 | 0.0481954 | 0.11085 | 2.56587e+08 | 10.9506 | 51.1175 | 8.78455 | 0.0454353 | 0.3235 | 9.80402e-05 | 80 | 5947.08ms | 1834197 |
| simdjson (ondemand) | 2(Loss) | true | 299.912 | 5.83246e+06 | 0.0598951 | 0.0338628 | 3.66106e+08 | 17.1533 | 96.0836 | 19.4768 | 0.0362614 | 0.775738 | 0.000253953 | 30 | 9113.89ms | 1834197 |

----
### Marine IK Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1484.24 | 4.7238e+06 | 0.231047 | 1.12602 | 9.52959e+09 | 3.46577 | 14.5284 | 2.44164 | 0.0126895 | 0.18785 | 0.00273821 | 80 | 7127.01ms | 7351818 |
| simdjson (ondemand) | 2(Loss) | true | 1013.93 | 6.91489e+06 | 0.114002 | 0.322336 | 1.86432e+09 | 5.07121 | 25.6139 | 5.07218 | 0.00905321 | 0.439838 | 0.000271751 | 30 | 10535.7ms | 7351818 |

----
### Marine IK Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1577.22 | 4.44532e+06 | 0.254674 | 0.28564 | 5.1267e+09 | 3.26099 | 13.7847 | 2.26864 | 0.0123444 | 0.181847 | 0.000834811 | 40 | 7014.12ms | 7351818 |
| simdjson (ondemand) | 2(Loss) | true | 1036.95 | 6.76141e+06 | 0.27118 | 0.190258 | 1.34477e+10 | 4.97207 | 24.8688 | 4.89857 | 0.00868106 | 0.433079 | 0.00116428 | 40 | 10535.5ms | 7351818 |

----
### Marine IK Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 5148.35 | 339765 | 0.0258492 | 0.106066 | 4.93663e+06 | 0.999455 | 5.46991 | 0.575287 | 0.00195886 | 0.0755326 | 4.38177e-05 | 640 | 8895.24ms | 1834197 |
| simdjson (ondemand) | 2(Loss) | true | 4370.87 | 400201 | 0.0459694 | 0.0708641 | 2.7076e+06 | 1.17716 | 6.36795 | 0.869925 | 0.00426988 | 0.0753856 | 7.77588e-05 | 80 | 5194.31ms | 1834197 |

----
### Marine IK Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 5136.26 | 340564 | 0.0317356 | 0.0829487 | 7.47605e+06 | 1.00142 | 5.46969 | 0.575237 | 0.00204715 | 0.0755137 | 5.09291e-05 | 640 | 8892.65ms | 1834197 |
| simdjson (ondemand) | 2(Loss) | true | 4374.67 | 399853 | 0.0535163 | 0.0424392 | 1.37371e+06 | 1.17666 | 6.36773 | 0.869876 | 0.00428678 | 0.075351 | 1.343e-05 | 30 | 5190.98ms | 1834197 |

----
### Marine IK Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 10809.7 | 648607 | 0.0415784 | 0.0223216 | 4.65456e+07 | 0.475291 | 2.13805 | 0.176358 | 0.00112116 | 0.0423759 | 4.95413e-06 | 640 | 8343.36ms | 7351818 |
| simdjson (ondemand) | 2(Loss) | true | 10063.7 | 696688 | 0.161975 | 0.0142283 | 1.01874e+08 | 0.510966 | 2.48668 | 0.25664 | 0.00100531 | 0.0424158 | 3.28082e-05 | 80 | 8962.33ms | 7351818 |

----
### Marine IK Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 10853.9 | 645967 | 0.269143 | 0.409992 | 2.41812e+08 | 0.473706 | 2.13799 | 0.176346 | 0.00107584 | 0.0423693 | 7.80776e-05 | 80 | 8298.84ms | 7351818 |
| simdjson (ondemand) | 2(Loss) | true | 10046.1 | 697907 | 0.154439 | 0.234266 | 3.4852e+07 | 0.512363 | 2.48663 | 0.256627 | 0.00100867 | 0.0424083 | 1.10766e-05 | 30 | 8967.62ms | 7351818 |

----
### Marine IK Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3555.4 | 491992 | 0.08897 | 0.0459078 | 5.7481e+06 | 1.44719 | 7.83683 | 1.01358 | 0.00214265 | 0.113175 | 2.04086e-05 | 30 | 6348.56ms | 1834197 |
| simdjson (ondemand) | 2(Loss) | true | 2370.2 | 738009 | 0.156535 | 0.0871595 | 2.13533e+08 | 2.17199 | 12.6785 | 2.2722 | 0.00423412 | 0.150611 | 7.06917e-05 | 160 | 9477.82ms | 1834197 |

----
### Marine IK Sparse Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3555.56 | 491970 | 0.0399645 | 0.0229157 | 3.09253e+06 | 1.44725 | 7.83661 | 1.01353 | 0.00201387 | 0.113154 | 1.09721e-06 | 80 | 6365.8ms | 1834197 |
| simdjson (ondemand) | 2(Loss) | true | 2373.75 | 736905 | 0.0832589 | 0.0586442 | 2.40915e+08 | 2.1629 | 12.6782 | 2.27215 | 0.00427735 | 0.15053 | 4.20739e-06 | 640 | 9485.08ms | 1834197 |

----
### Marine IK Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 8276.89 | 847086 | 0.0341017 | 0.0112874 | 6.67573e+06 | 0.621313 | 2.81602 | 0.285709 | 0.00109756 | 0.0635591 | 7.41823e-06 | 80 | 5408.69ms | 7351818 |
| simdjson (ondemand) | 2(Loss) | true | 6141.52 | 1.14161e+06 | 0.180057 | 0.0306026 | 1.3521e+09 | 0.837629 | 4.06109 | 0.606492 | 0.00101069 | 0.0847972 | 3.49922e-05 | 320 | 7176.92ms | 7351818 |

----
### Marine IK Sparse Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 8300.8 | 844646 | 0.0392503 | 0.0320111 | 3.29729e+06 | 0.619809 | 2.81597 | 0.285697 | 0.00107178 | 0.0635486 | 1.04917e-05 | 30 | 5393.09ms | 7351818 |
| simdjson (ondemand) | 2(Loss) | true | 6171.3 | 1.1361e+06 | 0.0750442 | 0.0168061 | 2.32606e+08 | 0.833829 | 4.06103 | 0.60648 | 0.00100815 | 0.0847828 | 7.48369e-06 | 320 | 7195.27ms | 7351818 |

----
### Mesh Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1482.05 | 418634 | 0.0298514 | 0.0403173 | 2.49873e+06 | 3.47275 | 17.9842 | 2.96735 | 0.00335901 | 0.0577813 | 5.99279e-05 | 160 | 5436.43ms | 650573 |
| simdjson (ondemand) | 2(Loss) | true | 1225.61 | 506225 | 0.049011 | 0.0117476 | 9.84903e+06 | 4.19643 | 21.3627 | 3.22851 | 0.00414459 | 0.0692336 | 4.75062e-05 | 160 | 6528.49ms | 650573 |

----
### Mesh Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1598.91 | 388035 | 0.0647022 | 0.0217988 | 4.03423e+07 | 3.20673 | 16.8115 | 2.70447 | 0.00292003 | 0.044249 | 3.4107e-05 | 640 | 5363.63ms | 650573 |
| simdjson (ondemand) | 2(Loss) | true | 1359.24 | 456459 | 0.0152376 | 0.00317653 | 3.0961e+06 | 3.78669 | 20.1522 | 2.95716 | 0.00349983 | 0.0286674 | 4.21984e-05 | 640 | 6228.32ms | 650573 |

----
### Mesh Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2305.63 | 440996 | 0.117893 | 0.171204 | 2.1624e+07 | 2.2288 | 11.5431 | 1.83503 | 0.00171529 | 0.0569245 | 0.000162592 | 80 | 5696ms | 1066167 |
| simdjson (ondemand) | 2(Loss) | true | 1948.03 | 521951 | 0.0436523 | 0.012165 | 4.15301e+06 | 2.6417 | 13.5112 | 1.98625 | 0.00179673 | 0.0634042 | 0.000119165 | 80 | 6728.03ms | 1066167 |

----
### Mesh Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2487.42 | 408768 | 0.14594 | 0.0512482 | 5.69404e+07 | 2.05859 | 10.8277 | 1.6747 | 0.00153461 | 0.047375 | 6.01629e-05 | 160 | 5631.2ms | 1066167 |
| simdjson (ondemand) | 2(Loss) | true | 2155.69 | 471672 | 0.0525528 | 0.0650456 | 3.93234e+07 | 2.38621 | 12.7717 | 1.82043 | 0.00147641 | 0.036934 | 9.99785e-05 | 640 | 6427.09ms | 1066167 |

----
### Mesh Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1356.18 | 457485 | 0.0786394 | 0.0430513 | 4.14176e+07 | 3.78129 | 19.6675 | 3.25924 | 0.00323866 | 0.0481681 | 3.46618e-05 | 320 | 5925.07ms | 650573 |
| simdjson (ondemand) | 2(Loss) | true | 842.536 | 736389 | 0.0642159 | 0.0873449 | 1.43113e+08 | 6.10184 | 34.0886 | 6.05634 | 0.00423321 | 0.0777056 | 0.000179121 | 640 | 9455.75ms | 650573 |

----
### Mesh Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1463.9 | 423824 | 0.0928535 | 0.0680063 | 4.95584e+07 | 3.5037 | 18.4947 | 2.99629 | 0.00283522 | 0.0384331 | 3.71307e-05 | 320 | 5818.05ms | 650573 |
| simdjson (ondemand) | 2(Loss) | true | 909.261 | 682350 | 0.0419659 | 0.150959 | 2.62396e+07 | 5.67509 | 32.8774 | 5.78478 | 0.00360104 | 0.0375741 | 4.65071e-05 | 320 | 9137.67ms | 650573 |

----
### Mesh Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2125.94 | 478271 | 0.0739577 | 0.0939695 | 8.00746e+07 | 2.41693 | 12.6141 | 2.01273 | 0.00180735 | 0.0449381 | 0.000100107 | 640 | 6176.44ms | 1066167 |
| simdjson (ondemand) | 2(Loss) | true | 1343.05 | 757065 | 0.113008 | 0.0160965 | 2.92781e+07 | 3.83169 | 21.2735 | 3.71096 | 0.00186601 | 0.105254 | 8.09911e-05 | 40 | 9722.62ms | 1066167 |

----
### Mesh Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2275.72 | 446793 | 0.0654283 | 0.100268 | 5.46922e+07 | 2.2517 | 11.8987 | 1.85241 | 0.00158917 | 0.0376104 | 2.60586e-05 | 640 | 6108.12ms | 1066167 |
| simdjson (ondemand) | 2(Loss) | true | 1444.43 | 703928 | 0.0570703 | 0.157427 | 5.16448e+07 | 3.56709 | 20.5354 | 3.54556 | 0.00156297 | 0.0663938 | 0.000137663 | 320 | 9407.42ms | 1066167 |

----
### Mesh Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2923.63 | 212214 | 0.0955904 | 0.000212787 | 2.63363e+07 | 1.75248 | 9.72601 | 1.39319 | 0.000409706 | 0.0140062 | 2.70507e-05 | 640 | 5609.02ms | 650573 |
| simdjson (ondemand) | 2(Loss) | true | 2340.23 | 265117 | 0.0464189 | 0.169199 | 1.93853e+07 | 2.19743 | 11.8241 | 1.56735 | 0.00120471 | 0.0274416 | 4.42182e-05 | 1280 | 6972.26ms | 650573 |

----
### Mesh Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2925.76 | 212059 | 0.0682084 | 0.0869424 | 2.67794e+07 | 1.7509 | 9.72474 | 1.3929 | 0.000392163 | 0.0137989 | 4.61144e-05 | 1280 | 5605.03ms | 650573 |
| simdjson (ondemand) | 2(Loss) | true | 2452.36 | 252995 | 0.0117938 | 0.0316609 | 1.13957e+06 | 2.09896 | 11.8051 | 1.563 | 0.0011179 | 0.00843353 | 2.59507e-06 | 1280 | 6650.82ms | 650573 |

----
### Mesh Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 4280.31 | 237547 | 0.0617895 | 0.0879561 | 2.75765e+07 | 1.19685 | 6.46555 | 0.867495 | 0.0002228 | 0.0244289 | 4.69329e-05 | 1280 | 6260.76ms | 1066167 |
| simdjson (ondemand) | 2(Loss) | true | 3592.55 | 283023 | 0.0397815 | 0.0230251 | 2.02828e+06 | 1.43223 | 7.68932 | 0.972233 | 0.0002727 | 0.0351238 | 4.05717e-05 | 160 | 7427.29ms | 1066167 |

----
### Mesh Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 4286.05 | 237229 | 0.0600472 | 0.0156687 | 2.59735e+07 | 1.19642 | 6.46479 | 0.867318 | 0.000226194 | 0.0240059 | 3.35218e-05 | 1280 | 6264.45ms | 1066167 |
| simdjson (ondemand) | 2(Loss) | true | 3764.13 | 270123 | 0.0353327 | 0.0964092 | 1.16597e+07 | 1.36617 | 7.67779 | 0.969583 | 0.000239273 | 0.0172104 | 5.5866e-06 | 1280 | 7097.32ms | 1066167 |

----
### Mesh Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2856.58 | 217195 | 0.0470533 | 0.0804257 | 1.33687e+07 | 1.79222 | 9.88501 | 1.43498 | 0.000423144 | 0.0135805 | 6.6732e-06 | 1280 | 5745.31ms | 650573 |
| simdjson (ondemand) | 2(Loss) | true | 2288.6 | 271099 | 0.053949 | 0.00540826 | 1.71124e+06 | 2.24954 | 12.1233 | 1.63383 | 0.00134835 | 0.019996 | 1.84837e-05 | 80 | 7103.23ms | 650573 |

----
### Mesh Sparse Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2860.69 | 216883 | 0.0491775 | 0.00947678 | 1.4561e+07 | 1.78991 | 9.8832 | 1.43456 | 0.000409203 | 0.0130975 | 7.09831e-06 | 1280 | 5739.54ms | 650573 |
| simdjson (ondemand) | 2(Loss) | true | 2388.03 | 259810 | 0.0324356 | 0.0761097 | 4.54504e+06 | 2.15182 | 12.1046 | 1.62953 | 0.00108067 | 0.00770187 | 5.39188e-06 | 640 | 6820.52ms | 650573 |

----
### Mesh Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 4204.89 | 241808 | 0.0607112 | 0.00854315 | 1.3793e+07 | 1.219 | 6.56273 | 0.893027 | 0.000222092 | 0.0208099 | 1.11673e-05 | 640 | 6392.97ms | 1066167 |
| simdjson (ondemand) | 2(Loss) | true | 3531.7 | 287900 | 0.0350079 | 0.0220373 | 1.6253e+06 | 1.45662 | 7.87194 | 1.0128 | 0.00026811 | 0.0282026 | 6.20212e-06 | 160 | 7550.93ms | 1066167 |

----
### Mesh Sparse Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 4188.55 | 242751 | 0.0491174 | 0.103243 | 1.81971e+07 | 1.21691 | 6.56154 | 0.892741 | 0.000226016 | 0.0205537 | 4.00163e-06 | 1280 | 6394.57ms | 1066167 |
| simdjson (ondemand) | 2(Loss) | true | 3674.68 | 276698 | 0.0332911 | 0.0309769 | 5.43059e+06 | 1.39671 | 7.86054 | 1.01018 | 0.000238272 | 0.0156434 | 5.21143e-06 | 640 | 7257.5ms | 1066167 |

----
### Semantic Scholar Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1313.78 | 6.23429e+06 | 0.21311 | 0.165287 | 5.29547e+09 | 3.90654 | 12.0125 | 2.20047 | 0.030178 | 0.119062 | 0.0437061 | 30 | 9188.09ms | 8588350 |
| simdjson (ondemand) | 2(Loss) | true | 1281 | 6.39384e+06 | 0.106211 | 0.135055 | 3.6894e+09 | 4.01012 | 12.5616 | 2.30274 | 0.0316784 | 0.130819 | 0.0296467 | 80 | 9621.16ms | 8588350 |

----
### Semantic Scholar Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1942.04 | 4.21746e+06 | 0.104965 | 0.191952 | 7.83876e+08 | 2.63701 | 9.08802 | 1.52084 | 0.0213302 | 0.0736556 | 0.0188769 | 40 | 8425.52ms | 8588350 |
| simdjson (ondemand) | 2(Loss) | true | 1759.87 | 4.65404e+06 | 0.0767118 | 0.0564689 | 3.82389e+08 | 2.9097 | 9.63747 | 1.62325 | 0.0226717 | 0.0856519 | 0.0126145 | 30 | 8975.8ms | 8588350 |

----
### Semantic Scholar Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1608.4 | 6.15342e+06 | 0.120321 | 0.0691975 | 2.19269e+09 | 3.19598 | 10.3687 | 1.83953 | 0.0244295 | 0.103851 | 0.0194966 | 40 | 9223.09ms | 10377903 |
| simdjson (ondemand) | 2(Loss) | true | 1515.47 | 6.53074e+06 | 0.0758584 | 0.156 | 1.96346e+09 | 3.38135 | 10.6108 | 1.91605 | 0.0257379 | 0.113824 | 0.027727 | 80 | 9842.91ms | 10377903 |

----
### Semantic Scholar Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2258.91 | 4.38138e+06 | 0.0735337 | 0.0338766 | 3.11399e+08 | 2.27887 | 7.94783 | 1.27681 | 0.0170975 | 0.0662104 | 0.00680139 | 30 | 8492.35ms | 10377903 |
| simdjson (ondemand) | 2(Loss) | true | 2067.6 | 4.78678e+06 | 0.160642 | 0.3661 | 2.36517e+09 | 2.48341 | 8.19072 | 1.35366 | 0.0183152 | 0.0763979 | 0.0155392 | 40 | 9229.42ms | 10377903 |

----
### Semantic Scholar Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 712.403 | 1.1497e+07 | 0.143597 | 0.435951 | 8.17668e+09 | 7.21442 | 20.3894 | 3.5645 | 0.0618727 | 0.1525 | 0.0359422 | 30 | 8037.26ms | 8588350 |
| simdjson (ondemand) | 2(Loss) | true | 515.45 | 1.589e+07 | 0.142014 | 0.995042 | 2.0369e+10 | 9.96515 | 30.8645 | 5.72476 | 0.0835737 | 0.130321 | 0.0509952 | 40 | 11111.2ms | 8588350 |

----
### Semantic Scholar Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 851.792 | 9.61559e+06 | 0.0485784 | 0.133545 | 6.54576e+08 | 6.03656 | 17.4608 | 2.88441 | 0.0531872 | 0.104911 | 0.0140326 | 30 | 7689.28ms | 8588350 |
| simdjson (ondemand) | 2(Loss) | true | 587.109 | 1.39505e+07 | 0.0838227 | 0.709493 | 5.46973e+09 | 8.75143 | 27.9377 | 5.04523 | 0.0747246 | 0.0853166 | 0.0262639 | 40 | 10810.3ms | 8588350 |

----
### Semantic Scholar Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 816.489 | 1.21216e+07 | 0.123439 | 2.12565 | 8.95538e+09 | 6.29608 | 17.602 | 3.05278 | 0.0496272 | 0.132513 | 0.0481747 | 40 | 8404.76ms | 10377903 |
| simdjson (ondemand) | 2(Loss) | true | 631.448 | 1.56737e+07 | 0.0740193 | 0.243569 | 5.38386e+09 | 8.13983 | 25.2872 | 4.65028 | 0.0667235 | 0.113256 | 0.0433512 | 40 | 11024.7ms | 10377903 |

----
### Semantic Scholar Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 981.144 | 1.00874e+07 | 0.14606 | 0.342723 | 8.68319e+09 | 5.23911 | 15.1786 | 2.49 | 0.0425836 | 0.0932399 | 0.0238976 | 40 | 8037.79ms | 10377903 |
| simdjson (ondemand) | 2(Loss) | true | 719.853 | 1.37488e+07 | 0.136617 | 0.07729 | 1.41125e+10 | 7.13309 | 22.8646 | 4.08783 | 0.0593865 | 0.0760694 | 0.0252348 | 40 | 10694ms | 10377903 |

----
### Semantic Scholar Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 5248.39 | 1.56057e+06 | 0.0965578 | 0.0669192 | 9.08245e+07 | 0.978908 | 3.15474 | 0.416241 | 0.010046 | 0.0489274 | 0.000275187 | 40 | 9915.04ms | 8588350 |
| simdjson (ondemand) | 2(Loss) | true | 4846.22 | 1.69008e+06 | 0.128346 | 0.00374968 | 3.76415e+08 | 1.05538 | 3.42666 | 0.416564 | 0.0107196 | 0.0505613 | 0.000522925 | 80 | 5317.85ms | 8588350 |

----
### Semantic Scholar Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 5704.72 | 1.43574e+06 | 0.0512606 | 0.0515227 | 4.3332e+07 | 0.90131 | 2.89794 | 0.360358 | 0.00988216 | 0.0443501 | 0.000154549 | 80 | 9650.01ms | 8588350 |
| simdjson (ondemand) | 2(Loss) | true | 5255.97 | 1.55832e+06 | 0.0925096 | 0.05025 | 3.32513e+08 | 0.973421 | 3.17033 | 0.360826 | 0.0105134 | 0.0459202 | 0.00011765 | 160 | 5133.55ms | 8588350 |

----
### Semantic Scholar Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 5682.52 | 1.74168e+06 | 0.0725623 | 0.0314709 | 1.27776e+08 | 0.905471 | 2.98793 | 0.370316 | 0.00785566 | 0.0460621 | 0.000245956 | 80 | 5428.12ms | 10377903 |
| simdjson (ondemand) | 2(Loss) | true | 5560.61 | 1.77987e+06 | 0.179508 | 0.259939 | 1.63328e+09 | 0.920836 | 3.05102 | 0.355074 | 0.00844314 | 0.0473861 | 0.000631298 | 160 | 5535.55ms | 10377903 |

----
### Semantic Scholar Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 6062.66 | 1.63248e+06 | 0.08855 | 0.138101 | 3.34342e+08 | 0.848559 | 2.77479 | 0.323937 | 0.00768878 | 0.042212 | 0.000413631 | 160 | 5326.67ms | 10377903 |
| simdjson (ondemand) | 2(Loss) | true | 5976.89 | 1.6559e+06 | 0.236958 | 0.105323 | 6.15845e+08 | 0.856044 | 2.83882 | 0.30894 | 0.00828613 | 0.0435193 | 0.000381055 | 40 | 5451.09ms | 10377903 |

----
### Semantic Scholar Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 4301.84 | 1.90395e+06 | 0.109709 | 0.161022 | 6.98099e+08 | 1.19596 | 4.0654 | 0.53805 | 0.0113182 | 0.0491055 | 0.00040647 | 160 | 5933.44ms | 8588350 |
| simdjson (ondemand) | 2(Loss) | true | 3559.64 | 2.30093e+06 | 0.124617 | 0.0338849 | 2.46649e+08 | 1.43887 | 5.0679 | 0.730455 | 0.0131308 | 0.0506192 | 6.45448e-05 | 30 | 7178.48ms | 8588350 |

----
### Semantic Scholar Sparse Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 4595.33 | 1.78235e+06 | 0.0799755 | 0.0524995 | 8.12755e+07 | 1.11979 | 3.80271 | 0.482175 | 0.0110292 | 0.044519 | 0.000174181 | 40 | 5822.98ms | 8588350 |
| simdjson (ondemand) | 2(Loss) | true | 3747.71 | 2.18546e+06 | 0.0778598 | 0.011916 | 4.63269e+08 | 1.36589 | 4.80629 | 0.674836 | 0.0128556 | 0.0460064 | 8.57928e-05 | 160 | 7075.16ms | 8588350 |

----
### Semantic Scholar Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 4633.96 | 2.13579e+06 | 0.0579789 | 0.254459 | 1.22672e+08 | 1.10948 | 3.7821 | 0.48488 | 0.0088931 | 0.0461571 | 0.000241587 | 80 | 6641.42ms | 10377903 |
| simdjson (ondemand) | 2(Loss) | true | 4078.4 | 2.42672e+06 | 0.129769 | 0.0577921 | 1.58673e+09 | 1.25521 | 4.42999 | 0.618701 | 0.0104108 | 0.0474093 | 0.000844531 | 160 | 7517.25ms | 10377903 |

----
### Semantic Scholar Sparse Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 4915.28 | 2.01354e+06 | 0.0519691 | 0.122861 | 1.752e+08 | 1.04658 | 3.5649 | 0.438695 | 0.008701 | 0.0422954 | 0.000209801 | 160 | 6544.48ms | 10377903 |
| simdjson (ondemand) | 2(Loss) | true | 4337.58 | 2.28172e+06 | 0.0931223 | 0.0118768 | 3.61179e+08 | 1.18069 | 4.21335 | 0.572652 | 0.0102231 | 0.0435642 | 0.000147288 | 80 | 7388.88ms | 10377903 |

----
### Twitter Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2882.04 | 154500 | 0.079521 | 0.0949787 | 3.86422e+07 | 1.78261 | 6.58726 | 1.04978 | 0.00603757 | 0.00328875 | 9.2908e-05 | 2560 | 8426.1ms | 466906 |
| simdjson (ondemand) | 2(Loss) | true | 2466.74 | 180512 | 0.0754136 | 0.0270329 | 2.37204e+07 | 2.07727 | 7.64728 | 1.18899 | 0.00682845 | 0.00852354 | 1.2034e-05 | 1280 | 9634.91ms | 466906 |

----
### Twitter Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3610.4 | 123332 | 0.0827621 | 0.0436235 | 6.66794e+06 | 1.42393 | 5.726 | 0.85439 | 0.00344388 | 0.000141992 | 1.10434e-05 | 640 | 7420.55ms | 466906 |
| simdjson (ondemand) | 2(Loss) | true | 2926.97 | 152129 | 0.0340864 | 0.140937 | 6.88377e+06 | 1.75621 | 6.78996 | 0.994786 | 0.00499974 | 0.00312594 | 1.93904e-05 | 2560 | 8945.33ms | 466906 |

----
### Twitter Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3379.25 | 178223 | 0.0684874 | 0.00370995 | 1.90702e+07 | 1.51759 | 5.5069 | 0.837323 | 0.00641033 | 0.00855501 | 4.31651e-05 | 1280 | 9527.93ms | 631514 |
| simdjson (ondemand) | 2(Loss) | true | 3143.72 | 191575 | 0.0595746 | 0.110824 | 1.66728e+07 | 1.63377 | 5.98308 | 0.894181 | 0.00556408 | 0.0123147 | 3.78146e-05 | 1280 | 5094.75ms | 631514 |

----
### Twitter Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 4213.62 | 142931 | 0.0461295 | 0.0582376 | 1.11289e+07 | 1.21716 | 4.87398 | 0.694217 | 0.00326836 | 0.00290853 | 3.92249e-05 | 2560 | 8427.28ms | 631514 |
| simdjson (ondemand) | 2(Loss) | true | 3597.31 | 167419 | 0.0958949 | 0.083554 | 8.24806e+06 | 1.42933 | 5.35102 | 0.751406 | 0.00543812 | 0.0060845 | 5.53234e-06 | 320 | 9555.57ms | 631514 |

----
### Twitter Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 982.648 | 453139 | 0.0610789 | 0.115524 | 4.90259e+07 | 5.23853 | 19.7797 | 3.1376 | 0.0191279 | 0.00906255 | 3.46898e-05 | 640 | 5860.38ms | 466906 |
| simdjson (ondemand) | 2(Loss) | true | 417.714 | 1.06598e+06 | 0.101677 | 0.0641961 | 3.75921e+08 | 12.2691 | 50.3265 | 9.45271 | 0.0674955 | 0.00885299 | 6.48752e-05 | 320 | 6766.18ms | 466906 |

----
### Twitter Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1061.16 | 419611 | 0.0588531 | 0.0362975 | 3.90313e+07 | 4.85272 | 18.8998 | 2.93763 | 0.0162751 | 0.00195265 | 1.43063e-05 | 640 | 5657.99ms | 466906 |
| simdjson (ondemand) | 2(Loss) | true | 431.962 | 1.03082e+06 | 0.15525 | 0.069348 | 4.09781e+08 | 11.8777 | 49.4517 | 9.25382 | 0.0635567 | 0.0037805 | 0.000208112 | 160 | 6661.87ms | 466906 |

----
### Twitter Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1261.7 | 477341 | 0.0701018 | 0.0986064 | 3.58315e+07 | 4.08005 | 15.4741 | 2.44828 | 0.0138282 | 0.0129845 | 9.96959e-05 | 320 | 6170.23ms | 631514 |
| simdjson (ondemand) | 2(Loss) | true | 585.101 | 1.02932e+06 | 0.0880301 | 0.0258668 | 2.62734e+08 | 8.77228 | 37.1577 | 6.92838 | 0.0407175 | 0.00856933 | 3.09178e-05 | 320 | 6543.53ms | 631514 |

----
### Twitter Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1352.81 | 445191 | 0.0686244 | 0.0458097 | 2.98675e+07 | 3.80569 | 14.825 | 2.30086 | 0.0119723 | 0.00449628 | 1.59141e-05 | 320 | 5995.71ms | 631514 |
| simdjson (ondemand) | 2(Loss) | true | 604.788 | 995818 | 0.140364 | 0.0259048 | 3.126e+08 | 8.48179 | 36.5082 | 6.78079 | 0.0381514 | 0.00285759 | 2.48807e-05 | 160 | 6464.33ms | 631514 |

----
### Twitter Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 8677.22 | 51315.5 | 0.0270447 | 0.0221404 | 941824 | 0.592447 | 2.92367 | 0.27088 | 0.000527362 | 5.39557e-06 | 1.28199e-06 | 4890 | 5861.21ms | 466906 |
| simdjson (ondemand) | 2(Loss) | true | 7161.79 | 62173.9 | 0.0221065 | 0.0377955 | 120903 | 0.719253 | 3.47393 | 0.376163 | 0.000811205 | 3.66107e-06 | 2.12168e-06 | 640 | 6976.92ms | 466906 |

----
### Twitter Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 8903.48 | 50011.5 | 0.0474839 | 0.0522107 | 360921 | 0.578264 | 2.87717 | 0.260413 | 0.00052698 | 1.25494e-06 | 6.99418e-07 | 640 | 5793.94ms | 466906 |
| simdjson (ondemand) | 2(Loss) | true | 7259.7 | 61335.4 | 0.0636975 | 0.025838 | 976893 | 0.708409 | 3.42747 | 0.365717 | 0.000812406 | 2.02128e-06 | 9.57098e-07 | 640 | 6917.43ms | 466906 |

----
### Twitter Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 9602.23 | 62720.7 | 0.0477702 | 0.0278177 | 1.14907e+06 | 0.535523 | 2.60738 | 0.224382 | 0.000427866 | 2.03071e-05 | 3.40204e-07 | 1280 | 7010.98ms | 631514 |
| simdjson (ondemand) | 2(Loss) | true | 8497.84 | 70872 | 0.0344906 | 0.128212 | 2.92187e+06 | 0.604706 | 2.90326 | 0.294297 | 0.000637814 | 0.000762281 | 1.14439e-06 | 4890 | 7831.77ms | 631514 |

----
### Twitter Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 9781.33 | 61572.3 | 0.0514542 | 0.031039 | 1.28476e+06 | 0.525625 | 2.573 | 0.216644 | 0.000422941 | 3.0705e-05 | 4.22224e-06 | 1280 | 6955.88ms | 631514 |
| simdjson (ondemand) | 2(Loss) | true | 8669.44 | 69469.2 | 0.0424524 | 0.0222441 | 139158 | 0.594076 | 2.86891 | 0.286574 | 0.000639782 | 0.000807435 | 9.30304e-07 | 160 | 7753.48ms | 631514 |

----
### Twitter Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 6165.54 | 72220.1 | 0.0273745 | 0.120515 | 1.91125e+06 | 0.833611 | 4.15175 | 0.416355 | 0.000968074 | 9.68171e-06 | 4.85159e-06 | 4890 | 7967.95ms | 466906 |
| simdjson (ondemand) | 2(Loss) | true | 4585.59 | 97103.4 | 0.0422506 | 0.054579 | 4.30897e+06 | 1.11996 | 5.66753 | 0.842867 | 0.00225168 | 2.89163e-05 | 1.78034e-05 | 2560 | 5336.87ms | 466906 |

----
### Twitter Sparse Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 6257.79 | 71155.5 | 0.0334649 | 0.0188666 | 2.77271e+06 | 0.819249 | 4.10762 | 0.406646 | 0.00093768 | 4.69347e-06 | 8.16409e-07 | 4890 | 7911.9ms | 466906 |
| simdjson (ondemand) | 2(Loss) | true | 4659.78 | 95557.4 | 0.033821 | 0.0146142 | 2.67387e+06 | 1.10322 | 5.62344 | 0.83318 | 0.00221367 | 4.12372e-06 | 2.7868e-06 | 2560 | 5288.91ms | 466906 |

----
### Twitter Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 7119.22 | 84596.2 | 0.0456365 | 0.0555746 | 3.81563e+06 | 0.720722 | 3.52374 | 0.332382 | 0.000566198 | 9.19739e-05 | 2.66906e-06 | 2560 | 9194.8ms | 631514 |
| simdjson (ondemand) | 2(Loss) | true | 5684.93 | 105940 | 0.0839015 | 0.0812981 | 1.01127e+07 | 0.901008 | 4.53051 | 0.640283 | 0.00170207 | 0.000866399 | 1.6477e-05 | 1280 | 5784.71ms | 631514 |

----
### Twitter Sparse Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 7260.32 | 82952.1 | 0.0490964 | 0.0257142 | 132692 | 0.709475 | 3.49111 | 0.325204 | 0.000562062 | 1.55381e-05 | 2.77112e-07 | 80 | 9168.93ms | 631514 |
| simdjson (ondemand) | 2(Loss) | true | 5785.34 | 104101 | 0.173636 | 0.0360398 | 5.22764e+06 | 0.886772 | 4.49801 | 0.633154 | 0.00163877 | 0.000678013 | 1.72205e-06 | 160 | 5804.42ms | 631514 |

----
### Update Center Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 921.398 | 551628 | 0.188427 | 0.00299274 | 4.32154e+07 | 5.58462 | 15.9062 | 3.03537 | 0.0575585 | 0.0420357 | 0.00146601 | 40 | 7172.75ms | 532959 |
| simdjson (ondemand) | 2(Loss) | true | 796.347 | 638251 | 0.207337 | 0.0904953 | 1.12077e+09 | 6.4409 | 17.8186 | 3.33278 | 0.0609747 | 0.0614027 | 0.000903403 | 640 | 8235.72ms | 532959 |

----
### Update Center Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1186.19 | 428490 | 0.0746664 | 0.331694 | 3.27553e+07 | 4.28075 | 12.8953 | 2.3354 | 0.0438868 | 0.0294673 | 0.000460337 | 320 | 6945.24ms | 532959 |
| simdjson (ondemand) | 2(Loss) | true | 994.498 | 511081 | 0.417966 | 0.228566 | 2.92039e+09 | 5.1543 | 14.8143 | 2.63485 | 0.0471711 | 0.0441432 | 0.000512311 | 640 | 8101.79ms | 532959 |

----
### Update Center Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1136.69 | 591310 | 0.0754587 | 0.0464367 | 6.37088e+07 | 4.48573 | 12.7049 | 2.36016 | 0.042528 | 0.0448963 | 0.000805223 | 320 | 7652.59ms | 704785 |
| simdjson (ondemand) | 2(Loss) | true | 1052.62 | 638534 | 0.0560149 | 0.422907 | 8.18757e+07 | 4.86492 | 13.7199 | 2.52178 | 0.0443748 | 0.0603103 | 0.0010005 | 640 | 8253.29ms | 704785 |

----
### Update Center Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1455.16 | 461899 | 0.0625683 | 0.233662 | 5.34543e+07 | 3.51516 | 10.4269 | 1.83051 | 0.0324881 | 0.0321343 | 0.000617141 | 640 | 7430.22ms | 704785 |
| simdjson (ondemand) | 2(Loss) | true | 1328.63 | 505888 | 0.162528 | 0.0282065 | 2.7041e+07 | 3.85801 | 11.4489 | 1.99425 | 0.0339345 | 0.0453925 | 0.000851217 | 40 | 8052.38ms | 704785 |

----
### Update Center Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 653.808 | 777398 | 0.110101 | 0.168278 | 1.17217e+08 | 7.83723 | 25.2525 | 4.67416 | 0.0628947 | 0.0429142 | 0.00123343 | 160 | 9988.64ms | 532959 |
| simdjson (ondemand) | 2(Loss) | true | 374.931 | 1.35563e+06 | 0.0965959 | 0.0762028 | 5.48722e+08 | 13.6098 | 41.726 | 7.8007 | 0.128121 | 0.0674194 | 0.00138435 | 320 | 8564.99ms | 532959 |

----
### Update Center Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 784.606 | 647802 | 0.0985164 | 0.0575299 | 1.30332e+08 | 6.54795 | 22.2496 | 3.97616 | 0.0492681 | 0.0280288 | 0.000619742 | 320 | 9771.47ms | 532959 |
| simdjson (ondemand) | 2(Loss) | true | 418.226 | 1.2153e+06 | 0.107629 | 0.340102 | 5.47491e+08 | 12.24 | 38.726 | 7.10366 | 0.113945 | 0.0409859 | 0.000714378 | 320 | 8485.11ms | 532959 |

----
### Update Center Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 799.239 | 840969 | 0.0926401 | 0.153217 | 1.94226e+08 | 6.42026 | 20.7549 | 3.81354 | 0.046722 | 0.0442412 | 0.000742447 | 320 | 5360.12ms | 704785 |
| simdjson (ondemand) | 2(Loss) | true | 502.375 | 1.33792e+06 | 0.143336 | 0.0364473 | 5.88422e+08 | 10.1757 | 31.8279 | 5.90595 | 0.0904059 | 0.0680368 | 0.00123728 | 160 | 8459.78ms | 704785 |

----
### Update Center Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 942.726 | 712970 | 0.177493 | 0.545337 | 1.28114e+08 | 5.42631 | 18.4843 | 3.2858 | 0.0362187 | 0.0307193 | 0.000573757 | 80 | 5272.84ms | 704785 |
| simdjson (ondemand) | 2(Loss) | true | 562.542 | 1.19482e+06 | 0.0964854 | 0.189161 | 4.25282e+08 | 9.14928 | 29.5592 | 5.37886 | 0.0800078 | 0.0443742 | 0.000695469 | 320 | 8340.59ms | 704785 |

----
### Update Center Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3787.88 | 134183 | 0.106557 | 0.0740068 | 6.542e+06 | 1.35946 | 4.2059 | 0.605936 | 0.0117044 | 0.00023451 | 3.05722e-05 | 320 | 7275.65ms | 532959 |
| simdjson (ondemand) | 2(Loss) | true | 3201.97 | 158736 | 0.111798 | 0.119553 | 4.03116e+07 | 1.60517 | 4.86828 | 0.685672 | 0.01471 | 0.000582199 | 5.33314e-05 | 1280 | 8529.07ms | 532959 |

----
### Update Center Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 4493.2 | 113120 | 0.0493877 | 0.00832394 | 7.99013e+06 | 1.13928 | 3.75767 | 0.503829 | 0.00968875 | 0.000222423 | 2.72792e-05 | 2560 | 6872.04ms | 532959 |
| simdjson (ondemand) | 2(Loss) | true | 3832.51 | 132620 | 0.0563064 | 0.34992 | 1.4275e+07 | 1.33341 | 4.41721 | 0.582806 | 0.011211 | 0.000466974 | 2.33044e-05 | 2560 | 7884.97ms | 532959 |

----
### Update Center Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 4359.2 | 154188 | 0.0871693 | 0.177561 | 2.31227e+07 | 1.17546 | 3.6885 | 0.516094 | 0.00931868 | 0.00218894 | 8.11606e-05 | 1280 | 8261.31ms | 704785 |
| simdjson (ondemand) | 2(Loss) | true | 3999.44 | 168057 | 0.165772 | 0.0012477 | 2.48363e+07 | 1.27959 | 3.99914 | 0.533827 | 0.0105455 | 0.00317953 | 4.91994e-05 | 320 | 8974.04ms | 704785 |

----
### Update Center Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 5313.05 | 126506 | 0.0613276 | 0.304718 | 3.85227e+06 | 0.968645 | 3.35044 | 0.439137 | 0.00675865 | 0.00175477 | 3.56359e-05 | 640 | 7611.22ms | 704785 |
| simdjson (ondemand) | 2(Loss) | true | 4844.57 | 138740 | 0.0601371 | 0.0600313 | 1.78208e+07 | 1.05599 | 3.65836 | 0.456095 | 0.00739635 | 0.00279267 | 4.00693e-05 | 2560 | 8195.09ms | 704785 |

----
### Update Center Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2944.03 | 172644 | 0.0819327 | 0.136843 | 1.28055e+07 | 1.74379 | 5.52309 | 0.841598 | 0.0157932 | 0.000295757 | 3.09006e-05 | 640 | 9237.3ms | 532959 |
| simdjson (ondemand) | 2(Loss) | true | 2592.76 | 196034 | 0.165028 | 0.36472 | 3.34913e+07 | 1.97721 | 6.09957 | 0.928114 | 0.0176806 | 0.000776361 | 9.20275e-05 | 320 | 5195.19ms | 532959 |

----
### Update Center Sparse Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3453.36 | 147181 | 0.0692356 | 0.29836 | 2.6583e+07 | 1.48577 | 5.07535 | 0.739663 | 0.0124731 | 0.000253125 | 3.78415e-05 | 2560 | 8626.71ms | 532959 |
| simdjson (ondemand) | 2(Loss) | true | 2965.89 | 171372 | 0.141983 | 0.2145 | 7.5781e+07 | 1.72382 | 5.6486 | 0.825259 | 0.0146679 | 0.00060344 | 4.65385e-05 | 1280 | 9802.09ms | 532959 |

----
### Update Center Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3509.58 | 191515 | 0.297036 | 0.0468326 | 9.7083e+06 | 1.46695 | 4.6683 | 0.680687 | 0.0117886 | 0.0017769 | 2.52559e-05 | 30 | 5072.08ms | 704785 |
| simdjson (ondemand) | 2(Loss) | true | 3274.26 | 205279 | 0.127248 | 0.176144 | 4.36684e+07 | 1.57169 | 4.97037 | 0.724729 | 0.0129862 | 0.00333992 | 4.62043e-05 | 640 | 5451.27ms | 704785 |

----
### Update Center Sparse Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 4051.58 | 165895 | 0.0712318 | 0.127384 | 1.7874e+07 | 1.26882 | 4.32953 | 0.603544 | 0.00927345 | 0.00173392 | 3.57068e-05 | 1280 | 9610.94ms | 704785 |
| simdjson (ondemand) | 2(Loss) | true | 3777.59 | 177927 | 0.213723 | 0.0548278 | 2.31369e+07 | 1.35217 | 4.63048 | 0.647248 | 0.0100421 | 0.00286569 | 3.53743e-05 | 160 | 5054.5ms | 704785 |

----
### Apache Builds Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1968.69 | 1274.99 | 0.0722187 | 0.0826334 | 4145.94 | 2.70234 | 10.1835 | 1.76216 | 0.00213341 | 8.18928e-05 | 3.17004e-05 | 4890 | 851.803ms | 2632 |
| simdjson (ondemand) | 2(Loss) | true | 1617.5 | 1551.83 | 0.122607 | 0.139961 | 579.214 | 3.27571 | 12.0399 | 2.1345 | 0.00324611 | 5.22416e-05 | 3.56193e-05 | 160 | 885.2ms | 2632 |

----
### Apache Builds Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2571.34 | 976.172 | 0.0645113 | 0.15743 | 253.808 | 2.08754 | 8.32447 | 1.32599 | 0.00130723 | 2.61208e-05 | 4.15559e-06 | 640 | 823.885ms | 2632 |
| simdjson (ondemand) | 2(Loss) | true | 1949.95 | 1287.25 | 0.0762974 | 0.118367 | 308.669 | 2.74682 | 10.3169 | 1.73556 | 0.00319149 | 3.4432e-05 | 1.18731e-06 | 320 | 856.974ms | 2632 |

----
### Apache Builds Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2371.28 | 1355.34 | 0.183988 | 0.0322694 | 497.467 | 2.24484 | 8.92582 | 1.50801 | 0.00183605 | 2.96736e-05 | 0 | 80 | 873.66ms | 3370 |
| simdjson (ondemand) | 2(Loss) | true | 2003.38 | 1604.23 | 0.0912309 | 0.177388 | 5483.52 | 2.64035 | 9.79911 | 1.70534 | 0.00260316 | 6.74611e-05 | 2.70076e-05 | 2560 | 891.135ms | 3370 |

----
### Apache Builds Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3077.66 | 1044.26 | 0.119462 | 0.0634822 | 249 | 1.74671 | 7.36291 | 1.14362 | 0.00104414 | 2.41098e-05 | 1.8546e-06 | 160 | 829.253ms | 3370 |
| simdjson (ondemand) | 2(Loss) | true | 2451.65 | 1310.9 | 0.150342 | 0.131237 | 4971.8 | 2.16311 | 8.34214 | 1.37003 | 0.00152819 | 4.68286e-05 | 1.7155e-05 | 1280 | 855.123ms | 3370 |

----
### Apache Builds Small Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1274.17 | 1969.96 | 0.0863364 | 0.0103101 | 3702.65 | 4.12486 | 16.5046 | 2.97644 | 0.00469106 | 4.45241e-05 | 1.8997e-05 | 1280 | 914.387ms | 2632 |
| simdjson (ondemand) | 2(Loss) | true | 742.503 | 3380.55 | 0.106217 | 0.101881 | 4125.85 | 7.02872 | 30.5494 | 5.96087 | 0.012614 | 5.58036e-05 | 2.37462e-05 | 320 | 1052.83ms | 2632 |

----
### Apache Builds Small Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1506.03 | 1666.68 | 0.0674528 | 0.352632 | 6180.37 | 3.50564 | 14.5019 | 2.50874 | 0.00418174 | 4.98039e-05 | 1.64718e-05 | 4890 | 893.405ms | 2632 |
| simdjson (ondemand) | 2(Loss) | true | 811.75 | 3092.17 | 0.0422381 | 0.151194 | 8341.52 | 6.4477 | 28.6824 | 5.5304 | 0.0125911 | 4.35881e-05 | 1.41409e-05 | 4890 | 1034.61ms | 2632 |

----
### Apache Builds Small Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1520.8 | 2113.29 | 0.094674 | 0.0495502 | 5123.75 | 3.45155 | 13.6588 | 2.42285 | 0.00494367 | 2.92099e-05 | 5.79562e-06 | 1280 | 927.62ms | 3370 |
| simdjson (ondemand) | 2(Loss) | true | 950.536 | 3381.13 | 0.0342646 | 0.0663887 | 6563.3 | 5.47243 | 23.7205 | 4.57804 | 0.00981346 | 5.07303e-05 | 1.49885e-05 | 4890 | 1058.82ms | 3370 |

----
### Apache Builds Small Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1848.27 | 1738.86 | 0.111435 | 0.0611405 | 300.373 | 2.9093 | 12.0947 | 2.05757 | 0.00292285 | 7.4184e-06 | 0 | 80 | 902.541ms | 3370 |
| simdjson (ondemand) | 2(Loss) | true | 1041.64 | 3085.4 | 0.0789379 | 0.107448 | 3796.41 | 5.01401 | 22.3733 | 4.26558 | 0.00942461 | 8.80935e-06 | 9.273e-07 | 640 | 1038.46ms | 3370 |

----
### Apache Builds Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3023.51 | 830.184 | 0.078296 | 0.040261 | 270.401 | 1.79234 | 6.77546 | 1.06155 | 0.000542007 | 2.79018e-05 | 1.24668e-05 | 640 | 796.935ms | 2632 |
| simdjson (ondemand) | 2(Loss) | true | 2468.53 | 1016.83 | 0.125684 | 0.0630172 | 7986.58 | 2.19524 | 8.22416 | 1.38526 | 0.00269485 | 3.77608e-05 | 1.20431e-05 | 4890 | 809.637ms | 2632 |

----
### Apache Builds Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3760.91 | 667.411 | 0.152198 | 0.517953 | 1320.72 | 1.47455 | 5.71998 | 0.808511 | 0.00077472 | 1.98874e-05 | 7.42069e-06 | 1280 | 784.424ms | 2632 |
| simdjson (ondemand) | 2(Loss) | true | 2955.15 | 849.388 | 0.0865158 | 0.0312655 | 2640.66 | 1.8442 | 7.16945 | 1.13222 | 0.000805254 | 1.88804e-05 | 4.81723e-06 | 4890 | 802.765ms | 2632 |

----
### Apache Builds Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3843.76 | 836.129 | 0.191 | 0.280409 | 12471.6 | 1.41479 | 5.67188 | 0.867968 | 0.000353959 | 7.3122e-05 | 3.41034e-05 | 4890 | 793.108ms | 3370 |
| simdjson (ondemand) | 2(Loss) | true | 3115.43 | 1031.6 | 0.120545 | 0.0811187 | 247.424 | 1.72544 | 6.46736 | 1.04362 | 0.00212352 | 3.15282e-05 | 0 | 160 | 818.923ms | 3370 |

----
### Apache Builds Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 4774.17 | 673.182 | 0.375092 | 0.239713 | 16322.3 | 1.15767 | 4.84748 | 0.670326 | 0.000770934 | 1.49527e-05 | 6.83884e-06 | 2560 | 784.963ms | 3370 |
| simdjson (ondemand) | 2(Loss) | true | 3813.77 | 842.705 | 0.0681518 | 0.057816 | 844.393 | 1.42492 | 5.64362 | 0.845994 | 0.000298591 | 2.86304e-05 | 1.4605e-05 | 2560 | 802.472ms | 3370 |

----
### Apache Builds Small Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2345.04 | 1070.37 | 0.0740686 | 0.0718303 | 3073.6 | 2.29064 | 9.34499 | 1.55775 | 0.00119296 | 2.84372e-05 | 7.22584e-06 | 4890 | 821.149ms | 2632 |
| simdjson (ondemand) | 2(Loss) | true | 2124.72 | 1181.37 | 0.284431 | 0.129625 | 338.723 | 2.558 | 10.0365 | 1.75114 | 0.00319149 | 0 | 0 | 30 | 829.998ms | 2632 |

----
### Apache Builds Small Sparse Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2758.13 | 910.062 | 0.0925209 | 0.109077 | 226.868 | 1.96008 | 8.29255 | 1.30737 | 0.00113507 | 2.61208e-05 | 8.31117e-06 | 320 | 806.529ms | 2632 |
| simdjson (ondemand) | 2(Loss) | true | 2517.72 | 996.962 | 0.0612901 | 0.0301005 | 119.478 | 2.13763 | 8.9848 | 1.50076 | 0.00122412 | 1.78097e-05 | 5.93655e-06 | 320 | 815.611ms | 2632 |

----
### Apache Builds Small Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2895.37 | 1110.01 | 0.221644 | 0.170947 | 7747.7 | 1.84609 | 7.73148 | 1.24837 | 0.000497264 | 3.43101e-05 | 1.20549e-05 | 1280 | 823.027ms | 3370 |
| simdjson (ondemand) | 2(Loss) | true | 2665.75 | 1205.62 | 0.0856245 | 0.0994349 | 2728.08 | 1.9977 | 7.88279 | 1.32938 | 0.00278422 | 1.37936e-05 | 2.7819e-06 | 2560 | 835.983ms | 3370 |

----
### Apache Builds Small Sparse Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3359.77 | 956.578 | 0.0734846 | 0.000980065 | 316.238 | 1.60542 | 6.9095 | 1.05282 | 0.000686202 | 1.57641e-05 | 5.10015e-06 | 640 | 815.948ms | 3370 |
| simdjson (ondemand) | 2(Loss) | true | 3246.95 | 989.816 | 0.0630234 | 0.0163356 | 996.212 | 1.66449 | 7.06142 | 1.13383 | 0.00104136 | 6.60701e-06 | 9.273e-07 | 2560 | 816.865ms | 3370 |

----
### Canada Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 866.859 | 5449.04 | 0.107073 | 0.0231639 | 2723.28 | 5.99196 | 27.7593 | 4.7442 | 0.00660206 | 0.000224611 | 0.000105996 | 80 | 1267.27ms | 4953 |
| simdjson (ondemand) | 2(Loss) | true | 824.589 | 5728.37 | 0.044589 | 0.210047 | 31902.5 | 6.29118 | 28.7353 | 5.09166 | 0.00773876 | 0.000113913 | 4.58296e-05 | 4890 | 1294.97ms | 4953 |

----
### Canada Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1028.95 | 4590.63 | 0.0341388 | 0.0120716 | 12010.2 | 5.05349 | 23.7291 | 3.81002 | 0.00530554 | 4.18659e-05 | 1.24277e-05 | 4890 | 1270.29ms | 4953 |
| simdjson (ondemand) | 2(Loss) | true | 966.228 | 4888.65 | 0.0924296 | 0.0582643 | 816.695 | 5.38494 | 24.5593 | 4.12962 | 0.00697557 | 8.07591e-05 | 0 | 40 | 1308.02ms | 4953 |

----
### Canada Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2022.39 | 5612.47 | 0.0560763 | 0.000222718 | 12678.8 | 2.55369 | 12.067 | 1.97446 | 0.00263375 | 2.27772e-05 | 6.89222e-06 | 1280 | 1281.45ms | 11902 |
| simdjson (ondemand) | 2(Loss) | true | 1868.33 | 6075.28 | 0.0359562 | 0.169617 | 23334 | 2.77268 | 12.7036 | 2.15729 | 0.00316389 | 5.53944e-05 | 2.72849e-05 | 4890 | 1328.5ms | 11902 |

----
### Canada Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2385.79 | 4757.61 | 0.113375 | 0.0745289 | 18620.5 | 2.19087 | 10.3864 | 1.58511 | 0.00220197 | 8.79579e-05 | 5.59255e-05 | 640 | 1288.71ms | 11902 |
| simdjson (ondemand) | 2(Loss) | true | 2171.39 | 5227.35 | 0.0453037 | 0.17654 | 14357.2 | 2.3926 | 11.0072 | 1.76533 | 0.00276119 | 4.15174e-05 | 1.91998e-05 | 2560 | 1335.4ms | 11902 |

----
### Canada Small Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 810.458 | 5828.24 | 0.0310018 | 0.0188276 | 15964.6 | 6.39565 | 29.9992 | 4.85363 | 0.00620524 | 0.000117382 | 5.97023e-05 | 4890 | 1306.55ms | 4953 |
| simdjson (ondemand) | 2(Loss) | true | 716.852 | 6589.29 | 0.0491829 | 0.075214 | 26887.3 | 7.213 | 33.3465 | 6.10156 | 0.00885149 | 0.000102211 | 4.48749e-05 | 2560 | 1382.51ms | 4953 |

----
### Canada Small Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 918.258 | 5144.03 | 0.0466334 | 0.0119844 | 14731.3 | 5.63771 | 26.4791 | 4.02059 | 0.00529714 | 7.22416e-05 | 3.25718e-05 | 2560 | 1326.11ms | 4953 |
| simdjson (ondemand) | 2(Loss) | true | 819.438 | 5764.38 | 0.0360049 | 0.201435 | 21063.8 | 6.3384 | 29.3533 | 5.17686 | 0.00849618 | 6.10648e-05 | 1.9364e-05 | 4890 | 1388.65ms | 4953 |

----
### Canada Small Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1789.38 | 6343.34 | 0.0379391 | 0.119543 | 28321.7 | 2.89781 | 13.4621 | 2.11082 | 0.00291811 | 5.2233e-05 | 2.20272e-05 | 4890 | 1354.71ms | 11902 |
| simdjson (ondemand) | 2(Loss) | true | 1631.48 | 6957.24 | 0.0395226 | 0.112234 | 19355.5 | 3.17238 | 14.6154 | 2.57595 | 0.00359502 | 3.70867e-05 | 1.97249e-05 | 2560 | 1422.98ms | 11902 |

----
### Canada Small Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2065.33 | 5495.79 | 0.058154 | 0.104091 | 6537.33 | 2.51364 | 11.7835 | 1.7219 | 0.00251021 | 2.33679e-05 | 9.32091e-06 | 640 | 1364.65ms | 11902 |
| simdjson (ondemand) | 2(Loss) | true | 1839.67 | 6169.92 | 0.218188 | 0.243836 | 28996.1 | 2.78571 | 12.9547 | 2.19114 | 0.00351622 | 5.04117e-05 | 3.20324e-05 | 160 | 1430.19ms | 11902 |

----
### Canada Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 7836.66 | 602.75 | 0.104162 | 0.0228173 | 63.0692 | 0.703593 | 3.14032 | 0.213204 | 0.000209469 | 1.51423e-05 | 0 | 160 | 776.516ms | 4953 |
| simdjson (ondemand) | 2(Loss) | true | 6435.24 | 734.013 | 0.325159 | 0.0153291 | 455.709 | 0.848938 | 3.86533 | 0.462548 | 0.000403796 | 5.04745e-06 | 0 | 80 | 786.411ms | 4953 |

----
### Canada Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 8056.8 | 586.281 | 0.125681 | 0.0713738 | 86.8701 | 0.687692 | 3.10418 | 0.20533 | 0.000208207 | 1.13568e-05 | 1.26186e-06 | 160 | 773.084ms | 4953 |
| simdjson (ondemand) | 2(Loss) | true | 6512.1 | 725.35 | 0.4509 | 0.163406 | 427.874 | 0.837805 | 3.83162 | 0.455078 | 0.000408843 | 2.52372e-05 | 0 | 40 | 783.836ms | 4953 |

----
### Canada Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 12481.5 | 909.397 | 0.0731062 | 0.0760009 | 141.438 | 0.43221 | 1.96118 | 0.113006 | 0.000164626 | 9.18963e-06 | 1.57537e-06 | 320 | 802.748ms | 11902 |
| simdjson (ondemand) | 2(Loss) | true | 10815.8 | 1049.44 | 0.0523313 | 0.0110786 | 1474.86 | 0.49601 | 2.34087 | 0.227861 | 0.000170668 | 4.58757e-06 | 1.09964e-06 | 4890 | 815.262ms | 11902 |

----
### Canada Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 12729.7 | 891.666 | 0.0583567 | 0.0943648 | 86.6433 | 0.424833 | 1.94614 | 0.109729 | 0.00016095 | 3.67585e-06 | 0 | 320 | 798.479ms | 11902 |
| simdjson (ondemand) | 2(Loss) | true | 11003.3 | 1031.57 | 0.158485 | 0.0905592 | 80.1851 | 0.491147 | 2.32684 | 0.224752 | 0.000168039 | 8.40195e-06 | 8.40195e-06 | 30 | 814.877ms | 11902 |

----
### Canada Small Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 5632.83 | 838.575 | 0.189942 | 0.0506555 | 101.481 | 0.96222 | 4.44195 | 0.302645 | 0.000211993 | 0 | 0 | 40 | 796.519ms | 4953 |
| simdjson (ondemand) | 2(Loss) | true | 4963.52 | 951.654 | 0.0721965 | 0.161169 | 2308.34 | 1.08778 | 5.25035 | 0.768221 | 0.000607015 | 1.23864e-05 | 5.86288e-06 | 4890 | 806.547ms | 4953 |

----
### Canada Small Sparse Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 5761.78 | 819.807 | 0.0844612 | 0.115865 | 2344.48 | 0.944728 | 4.40582 | 0.294771 | 0.000210527 | 1.32121e-05 | 4.70682e-06 | 4890 | 792.378ms | 4953 |
| simdjson (ondemand) | 2(Loss) | true | 5022.61 | 940.456 | 0.135418 | 0.126772 | 259.508 | 1.07217 | 5.21664 | 0.760751 | 0.000606955 | 1.76661e-05 | 1.00949e-05 | 160 | 804.788ms | 4953 |

----
### Canada Small Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 9643.83 | 1176.98 | 0.0525911 | 0.141983 | 245.214 | 0.55303 | 2.50823 | 0.150899 | 0.000251927 | 1.15527e-05 | 2.49433e-06 | 640 | 832.187ms | 11902 |
| simdjson (ondemand) | 2(Loss) | true | 8907.26 | 1274.31 | 0.0668949 | 0.0845335 | 3553.42 | 0.600536 | 2.91724 | 0.355067 | 0.00025266 | 7.18203e-06 | 2.52574e-06 | 4890 | 841.304ms | 11902 |

----
### Canada Small Sparse Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 9774.9 | 1161.2 | 0.100049 | 0.106591 | 3455.26 | 0.54618 | 2.49319 | 0.147622 | 0.000251927 | 8.63169e-06 | 2.46151e-06 | 2560 | 831.617ms | 11902 |
| simdjson (ondemand) | 2(Loss) | true | 8902.43 | 1275 | 0.224364 | 0.000183823 | 10474.6 | 0.598153 | 2.90321 | 0.351958 | 0.000252715 | 6.76094e-06 | 7.87683e-07 | 1280 | 839.281ms | 11902 |

----
### CitmCatalog Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1187.59 | 2588.17 | 0.0699495 | 0.132425 | 16027.4 | 4.41164 | 17.0664 | 2.99597 | 0.00138314 | 0.000122902 | 5.628e-05 | 4890 | 979.049ms | 3223 |
| simdjson (ondemand) | 2(Loss) | true | 1066.71 | 2881.47 | 0.0577981 | 0.00275717 | 13563.2 | 4.89377 | 18.6655 | 3.21626 | 0.00261388 | 0.000117446 | 5.65338e-05 | 4890 | 1008.46ms | 3223 |

----
### CitmCatalog Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1400.21 | 2195.16 | 0.0476308 | 0.00567702 | 5345.87 | 3.7491 | 15.0517 | 2.51133 | 0.00127192 | 5.92622e-05 | 2.0304e-05 | 4890 | 959.065ms | 3223 |
| simdjson (ondemand) | 2(Loss) | true | 1253.26 | 2452.56 | 0.0672142 | 0.0752792 | 3478.33 | 4.20085 | 16.7335 | 2.74899 | 0.00262324 | 4.31469e-05 | 1.18775e-05 | 1280 | 987.665ms | 3223 |

----
### CitmCatalog Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2014.85 | 2763.72 | 0.103952 | 0.0822487 | 660.303 | 2.59861 | 10.3054 | 1.74876 | 0.00110036 | 1.07039e-05 | 2.14078e-06 | 80 | 1000.57ms | 5839 |
| simdjson (ondemand) | 2(Loss) | true | 1878 | 2965.12 | 0.140919 | 0.13142 | 698.369 | 2.78411 | 10.7402 | 1.78164 | 0.00159274 | 3.8534e-05 | 2.99709e-05 | 40 | 1015.6ms | 5839 |

----
### CitmCatalog Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2383.99 | 2335.79 | 0.0446435 | 0.0326217 | 5317.32 | 2.21049 | 9.28104 | 1.49923 | 0.000615178 | 3.09953e-05 | 8.93085e-06 | 4890 | 972.548ms | 5839 |
| simdjson (ondemand) | 2(Loss) | true | 2141.03 | 2600.86 | 0.0499523 | 0.268262 | 8253.78 | 2.43758 | 9.7604 | 1.54085 | 0.00175847 | 3.9611e-05 | 1.87723e-05 | 4890 | 1001.11ms | 5839 |

----
### CitmCatalog Small Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 693.548 | 4431.84 | 0.100605 | 0.0266819 | 12723 | 7.492 | 30.1406 | 5.23829 | 0.00400636 | 6.88411e-05 | 2.6179e-05 | 640 | 1166.03ms | 3223 |
| simdjson (ondemand) | 2(Loss) | true | 445.702 | 6896.29 | 0.0277086 | 0.0365309 | 17855.4 | 11.6351 | 53.4334 | 10.4769 | 0.0112573 | 9.28272e-05 | 4.06079e-05 | 4890 | 1414.92ms | 3223 |

----
### CitmCatalog Small Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 758.679 | 4051.38 | 0.101538 | 0.0648348 | 1353.78 | 6.86698 | 28.3653 | 4.80298 | 0.00435541 | 3.1027e-05 | 0 | 80 | 1153.05ms | 3223 |
| simdjson (ondemand) | 2(Loss) | true | 470.851 | 6527.95 | 0.112977 | 0.079849 | 2175.69 | 11.0203 | 51.659 | 10.0419 | 0.012372 | 8.53242e-05 | 3.1027e-05 | 40 | 1398.62ms | 3223 |

----
### CitmCatalog Small Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1188.79 | 4684.19 | 0.236011 | 0.00813841 | 19554.8 | 4.36558 | 17.6107 | 2.98664 | 0.00228421 | 2.56893e-05 | 7.49272e-06 | 160 | 1191.52ms | 5839 |
| simdjson (ondemand) | 2(Loss) | true | 792.309 | 7028.19 | 0.0416041 | 0.234894 | 21887.6 | 6.52043 | 29.8493 | 5.76863 | 0.00598602 | 7.28533e-05 | 4.15445e-05 | 2560 | 1428.97ms | 5839 |

----
### CitmCatalog Small Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1295.16 | 4299.48 | 0.0655334 | 0.117039 | 20323.4 | 4.03142 | 16.6752 | 2.75595 | 0.0024728 | 4.20128e-05 | 2.17423e-05 | 2560 | 1174.51ms | 5839 |
| simdjson (ondemand) | 2(Loss) | true | 827.659 | 6728.02 | 0.0464678 | 0.068069 | 25021.8 | 6.23594 | 28.9132 | 5.53708 | 0.00664631 | 3.42524e-05 | 1.0637e-05 | 2560 | 1419.43ms | 5839 |

----
### CitmCatalog Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 4944.81 | 621.6 | 0.0954653 | 0.030155 | 56.3421 | 1.11499 | 4.64939 | 0.543283 | 0.000599209 | 7.75675e-06 | 0 | 160 | 777.888ms | 3223 |
| simdjson (ondemand) | 2(Loss) | true | 4231.19 | 726.437 | 0.224033 | 0.458528 | 12951.8 | 1.29267 | 5.39435 | 0.677009 | 0.00148511 | 1.94157e-05 | 8.81953e-06 | 4890 | 786.685ms | 3223 |

----
### CitmCatalog Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 5313.76 | 578.441 | 0.093818 | 0.273156 | 94.241 | 1.04463 | 4.45796 | 0.502017 | 0.000586604 | 2.42398e-05 | 1.93919e-06 | 320 | 772.563ms | 3223 |
| simdjson (ondemand) | 2(Loss) | true | 4491.98 | 684.263 | 0.205804 | 0.228871 | 158.652 | 1.22199 | 5.20757 | 0.637294 | 0.00107819 | 1.16351e-05 | 3.87837e-06 | 80 | 779.824ms | 3223 |

----
### CitmCatalog Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 7561.66 | 736.413 | 0.155837 | 0.110211 | 105.359 | 0.739536 | 3.12999 | 0.33242 | 0.000449563 | 2.14078e-06 | 0 | 80 | 791.011ms | 5839 |
| simdjson (ondemand) | 2(Loss) | true | 6674.87 | 834.249 | 0.606671 | 0.049892 | 65574.9 | 0.808494 | 3.49837 | 0.398185 | 0.000691003 | 1.21757e-05 | 3.61256e-06 | 2560 | 797.794ms | 5839 |

----
### CitmCatalog Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 7858.83 | 708.567 | 0.319805 | 0.169643 | 154.047 | 0.697717 | 3.02432 | 0.309642 | 0.000325398 | 0 | 0 | 30 | 782.42ms | 5839 |
| simdjson (ondemand) | 2(Loss) | true | 7008.13 | 794.578 | 0.0868987 | 0.374894 | 2331.36 | 0.773005 | 3.39527 | 0.376263 | 0.000514767 | 1.15225e-05 | 3.53732e-06 | 4890 | 793.338ms | 5839 |

----
### CitmCatalog Small Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3273.68 | 938.911 | 0.0840516 | 0.631909 | 3045.44 | 1.64777 | 7.10456 | 0.889234 | 0.00136221 | 2.75372e-05 | 1.11672e-05 | 4890 | 806.082ms | 3223 |
| simdjson (ondemand) | 2(Loss) | true | 2969.45 | 1035.11 | 0.136481 | 0.202684 | 319.328 | 1.80916 | 8.0121 | 1.23022 | 0.00203227 | 6.59324e-05 | 4.07229e-05 | 160 | 814.843ms | 3223 |

----
### CitmCatalog Small Sparse Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3394.79 | 905.416 | 0.112084 | 0.0313984 | 1318.23 | 1.59517 | 6.91312 | 0.847968 | 0.0010285 | 1.16351e-05 | 2.18159e-06 | 1280 | 801.478ms | 3223 |
| simdjson (ondemand) | 2(Loss) | true | 3133.54 | 980.901 | 0.0652556 | 0.109252 | 2003.52 | 1.72541 | 7.82532 | 1.19051 | 0.00147699 | 1.69411e-05 | 6.47189e-06 | 4890 | 810.716ms | 3223 |

----
### CitmCatalog Small Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 5109.53 | 1089.83 | 0.070263 | 0.0536567 | 2867.34 | 1.05885 | 4.56585 | 0.528516 | 0.000851618 | 1.20479e-05 | 4.76312e-06 | 4890 | 823.723ms | 5839 |
| simdjson (ondemand) | 2(Loss) | true | 4737.62 | 1175.38 | 0.0718654 | 0.0655179 | 3489.03 | 1.12658 | 4.98664 | 0.712109 | 0.000891509 | 2.03834e-05 | 1.08571e-05 | 4890 | 831.833ms | 5839 |

----
### CitmCatalog Small Sparse Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 5239.47 | 1062.8 | 0.167657 | 0.0160275 | 4064.03 | 1.0275 | 4.46018 | 0.505738 | 0.000732949 | 1.44502e-05 | 6.68993e-06 | 1280 | 821.461ms | 5839 |
| simdjson (ondemand) | 2(Loss) | true | 5051.18 | 1102.42 | 0.124744 | 0.104887 | 4841.36 | 1.06047 | 4.84021 | 0.681624 | 0.000729537 | 1.0637e-05 | 3.47876e-06 | 2560 | 826.917ms | 5839 |

----
### Discord Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1600.79 | 2893.57 | 0.168849 | 0.103571 | 716.116 | 3.26927 | 13.0467 | 2.31913 | 0.000603939 | 0.0001853 | 2.74518e-05 | 30 | 1014.22ms | 4857 |
| simdjson (ondemand) | 2(Loss) | true | 1354.56 | 3419.55 | 0.224067 | 0.0595279 | 18786.3 | 3.85691 | 15.0084 | 2.55693 | 0.000767578 | 3.98909e-05 | 7.07741e-06 | 320 | 1064.26ms | 4857 |

----
### Discord Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2206.84 | 2098.93 | 0.0735873 | 0.087323 | 381.7 | 2.38679 | 10.0494 | 1.6607 | 0.000775942 | 3.47437e-05 | 1.02944e-05 | 160 | 953.906ms | 4857 |
| simdjson (ondemand) | 2(Loss) | true | 1641.01 | 2822.64 | 0.0473753 | 0.0134399 | 8744.3 | 3.18103 | 12.738 | 2.06218 | 0.00241664 | 3.99146e-05 | 1.32628e-05 | 4890 | 1026.77ms | 4857 |

----
### Discord Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2032.51 | 3144.17 | 0.11595 | 0.0708408 | 34024.6 | 2.54791 | 10.5933 | 1.85898 | 0.00038567 | 5.07154e-05 | 1.32909e-05 | 2560 | 1040.51ms | 6701 |
| simdjson (ondemand) | 2(Loss) | true | 1816.69 | 3517.7 | 0.0779146 | 0.0254674 | 9615.36 | 2.86654 | 11.2882 | 1.87882 | 0.000279809 | 2.92634e-05 | 6.99522e-06 | 1280 | 1078.48ms | 6701 |

----
### Discord Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2713.74 | 2354.89 | 0.0559765 | 0.342078 | 4448.29 | 1.93504 | 8.45919 | 1.3892 | 0.000697482 | 2.76311e-05 | 4.95495e-06 | 2560 | 987.711ms | 6701 |
| simdjson (ondemand) | 2(Loss) | true | 2198.67 | 2906.56 | 0.100961 | 0.102029 | 688.907 | 2.38111 | 9.62103 | 1.51604 | 0.00119385 | 7.46157e-06 | 0 | 80 | 1039.43ms | 6701 |

----
### Discord Small Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 766.724 | 6041.28 | 0.215126 | 0.0823856 | 27024.9 | 6.77268 | 28.7177 | 5.09903 | 0.00398394 | 9.1363e-05 | 6.30533e-05 | 160 | 1330.3ms | 4857 |
| simdjson (ondemand) | 2(Loss) | true | 225.967 | 20498.6 | 0.0883675 | 0.0283637 | 104998 | 22.7207 | 112.911 | 22.272 | 0.0457336 | 8.42856e-05 | 3.47437e-05 | 320 | 2788.66ms | 4857 |

----
### Discord Small Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 894.081 | 5180.73 | 0.104345 | 0.0167259 | 876.685 | 5.82265 | 25.7239 | 4.4441 | 0.0035001 | 5.49036e-05 | 2.74518e-05 | 30 | 1270.34ms | 4857 |
| simdjson (ondemand) | 2(Loss) | true | 231.765 | 19985.8 | 0.0342234 | 0.156894 | 119764 | 22.0536 | 110.625 | 21.7769 | 0.0466246 | 0.000114123 | 5.70214e-05 | 2560 | 2748.98ms | 4857 |

----
### Discord Small Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 966.646 | 6611.07 | 0.04415 | 0.194482 | 21809.4 | 5.33272 | 22.341 | 3.96687 | 0.00358255 | 6.54636e-05 | 2.40752e-05 | 2560 | 1388.31ms | 6701 |
| simdjson (ondemand) | 2(Loss) | true | 314.044 | 20349.3 | 0.173999 | 0.1017 | 6.13061e+06 | 16.3563 | 81.9417 | 16.1103 | 0.0320909 | 0.000117981 | 5.42604e-05 | 4890 | 2761.41ms | 6701 |

----
### Discord Small Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1118.62 | 5712.9 | 0.0412265 | 0.115797 | 14200.6 | 4.66074 | 20.1716 | 3.49217 | 0.00294919 | 3.90567e-05 | 1.64388e-05 | 2560 | 1320.14ms | 6701 |
| simdjson (ondemand) | 2(Loss) | true | 324.02 | 19722.8 | 0.0592688 | 0.0841513 | 87451.7 | 15.9448 | 80.2841 | 15.7515 | 0.0332049 | 2.42501e-05 | 4.89666e-06 | 640 | 2728.9ms | 6701 |

----
### Discord Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 4059.06 | 1141.15 | 0.0761022 | 0.154594 | 3687.99 | 1.31633 | 5.21062 | 0.672844 | 0.000381083 | 2.29888e-05 | 1.14944e-05 | 4890 | 829.353ms | 4857 |
| simdjson (ondemand) | 2(Loss) | true | 3734.01 | 1240.49 | 0.117493 | 0.225549 | 10387.7 | 1.436 | 5.92938 | 0.828289 | 0.000209846 | 2.04625e-05 | 5.17879e-06 | 4890 | 840.058ms | 4857 |

----
### Discord Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 4704.45 | 984.599 | 0.105241 | 0.351655 | 2748.73 | 1.1494 | 4.64423 | 0.542722 | 0.000651122 | 1.70501e-05 | 9.65102e-06 | 2560 | 817.319ms | 4857 |
| simdjson (ondemand) | 2(Loss) | true | 4261.93 | 1086.83 | 0.110124 | 0.0235833 | 229.198 | 1.27943 | 5.36566 | 0.699403 | 0.000878886 | 9.00762e-06 | 0 | 160 | 829.891ms | 4857 |

----
### Discord Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 5222.6 | 1223.64 | 0.142822 | 0.426203 | 244.335 | 1.04051 | 4.36457 | 0.547083 | 0.000152962 | 1.67885e-05 | 0 | 80 | 837.335ms | 6701 |
| simdjson (ondemand) | 2(Loss) | true | 4760.17 | 1342.51 | 0.224885 | 0.0357435 | 5833.57 | 1.11454 | 4.67229 | 0.617669 | 0.000199131 | 9.32697e-06 | 3.03126e-06 | 640 | 843.5ms | 6701 |

----
### Discord Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 5835.96 | 1095.03 | 0.111716 | 0.0953684 | 1915.57 | 0.929054 | 3.95404 | 0.452769 | 0.000366783 | 2.39004e-05 | 5.71277e-06 | 1280 | 827.804ms | 6701 |
| simdjson (ondemand) | 2(Loss) | true | 5439.65 | 1174.81 | 0.152877 | 0.0712372 | 258.053 | 0.999526 | 4.26369 | 0.52425 | 0.000384271 | 5.59618e-06 | 0 | 80 | 838.437ms | 6701 |

----
### Discord Small Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3144.02 | 1473.27 | 0.0729933 | 0.0909931 | 2960.54 | 1.69838 | 7.02162 | 1.03541 | 0.000464134 | 2.11518e-05 | 6.59486e-06 | 2560 | 864.015ms | 4857 |
| simdjson (ondemand) | 2(Loss) | true | 2214.39 | 2091.77 | 0.0626241 | 0.0718073 | 4392.91 | 2.39697 | 10.2897 | 1.64855 | 0.00219456 | 2.19561e-05 | 4.82551e-06 | 2560 | 922.284ms | 4857 |

----
### Discord Small Sparse Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3557.63 | 1301.99 | 0.079515 | 0.0394083 | 2743.81 | 1.51234 | 6.47251 | 0.913115 | 0.000541824 | 1.57633e-05 | 5.54934e-06 | 2560 | 849.848ms | 4857 |
| simdjson (ondemand) | 2(Loss) | true | 2331.34 | 1986.84 | 0.16 | 0.108329 | 1616.9 | 2.25787 | 9.74326 | 1.52749 | 0.00217984 | 2.70229e-05 | 7.72082e-06 | 160 | 915.223ms | 4857 |

----
### Discord Small Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3958.76 | 1614.29 | 0.141712 | 0.275676 | 418.663 | 1.3609 | 5.6699 | 0.805104 | 0.000203328 | 1.49231e-05 | 0 | 80 | 877.952ms | 6701 |
| simdjson (ondemand) | 2(Loss) | true | 2939.21 | 2174.25 | 0.0919194 | 0.099576 | 5112.61 | 1.78929 | 7.75093 | 1.19624 | 0.00142166 | 1.67885e-05 | 9.56014e-06 | 1280 | 931.675ms | 6701 |

----
### Discord Small Sparse Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 4309.11 | 1483.04 | 0.0798077 | 0.051283 | 1793.1 | 1.23092 | 5.2719 | 0.71646 | 0.000331224 | 1.48066e-05 | 8.1611e-07 | 1280 | 869.598ms | 6701 |
| simdjson (ondemand) | 2(Loss) | true | 3121.84 | 2047.05 | 0.260609 | 0.203537 | 2276.81 | 1.68618 | 7.35487 | 1.10849 | 0.00174787 | 3.73079e-06 | 0 | 80 | 921.945ms | 6701 |

----
### Github Events Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1371.08 | 1176.2 | 0.202917 | 0.147585 | 227.856 | 3.90789 | 13.0438 | 2.35127 | 0.00156712 | 0.000147842 | 1.47842e-05 | 40 | 835.055ms | 1691 |
| simdjson (ondemand) | 2(Loss) | true | 1171.29 | 1376.83 | 0.0634232 | 0.116887 | 3728.76 | 4.54332 | 16.4453 | 2.88468 | 0.00163515 | 0.000113436 | 4.66804e-05 | 4890 | 853.56ms | 1691 |

----
### Github Events Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1629.06 | 989.938 | 0.207718 | 0.583731 | 338.262 | 3.31153 | 11.4944 | 1.96688 | 0.00153016 | 0.000155234 | 6.65287e-05 | 80 | 824.806ms | 1691 |
| simdjson (ondemand) | 2(Loss) | true | 1354.45 | 1190.64 | 0.10446 | 0.00314947 | 247.503 | 3.94817 | 14.8953 | 2.5003 | 0.00153386 | 1.47842e-05 | 0 | 160 | 846.214ms | 1691 |

----
### Github Events Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1651.18 | 1246.4 | 0.186458 | 0.147307 | 216.041 | 3.28816 | 11.3026 | 1.99676 | 0.00126274 | 5.7924e-05 | 1.15848e-05 | 40 | 843.299ms | 2158 |
| simdjson (ondemand) | 2(Loss) | true | 1463.5 | 1406.24 | 0.136626 | 0.0574395 | 9449.93 | 3.65334 | 13.0278 | 2.25255 | 0.00149245 | 9.01442e-05 | 2.38937e-05 | 2560 | 857.177ms | 2158 |

----
### Github Events Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1909.99 | 1077.51 | 0.0767151 | 0.0327831 | 218.652 | 2.80834 | 10.0885 | 1.69555 | 0.00122509 | 6.37164e-05 | 1.4481e-06 | 320 | 834.609ms | 2158 |
| simdjson (ondemand) | 2(Loss) | true | 1687.03 | 1219.92 | 0.0479068 | 0.324677 | 1670.18 | 3.15842 | 11.8707 | 1.96293 | 0.00146059 | 8.27283e-05 | 3.11771e-05 | 4890 | 850.264ms | 2158 |

----
### Github Events Small Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 914 | 1764.4 | 0.0530772 | 0.19655 | 4288.64 | 5.76519 | 20.4833 | 3.62628 | 0.00131636 | 0.000146935 | 4.82526e-05 | 4890 | 897.993ms | 1691 |
| simdjson (ondemand) | 2(Loss) | true | 701.158 | 2300 | 0.0976716 | 0.197436 | 403.722 | 7.4889 | 29.1869 | 5.38498 | 0.00181845 | 2.95683e-05 | 0 | 80 | 951.899ms | 1691 |

----
### Github Events Small Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1032.17 | 1562.41 | 0.073795 | 0.170564 | 6500.55 | 5.13911 | 19.0857 | 3.27144 | 0.00118817 | 0.000160842 | 5.8411e-05 | 4890 | 885.551ms | 1691 |
| simdjson (ondemand) | 2(Loss) | true | 757.834 | 2127.99 | 0.0504992 | 0.0218794 | 5646.98 | 6.91103 | 27.6369 | 4.99941 | 0.00150236 | 0.000123352 | 4.86154e-05 | 4890 | 945.958ms | 1691 |

----
### Github Events Small Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1075.3 | 1913.91 | 0.0477709 | 0.00401393 | 4087.69 | 4.87379 | 17.4944 | 3.09268 | 0.00147679 | 0.000121107 | 4.83292e-05 | 4890 | 917.56ms | 2158 |
| simdjson (ondemand) | 2(Loss) | true | 883.548 | 2329.28 | 0.0580646 | 0.281764 | 8944.89 | 5.92928 | 23.0014 | 4.20807 | 0.00262939 | 0.000139586 | 7.05038e-05 | 4890 | 953.694ms | 2158 |

----
### Github Events Small Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1207.07 | 1704.97 | 0.0459837 | 0.0506129 | 196.695 | 4.4006 | 16.2804 | 2.79055 | 0.00143941 | 8.39898e-05 | 3.33063e-05 | 320 | 902.759ms | 2158 |
| simdjson (ondemand) | 2(Loss) | true | 959.823 | 2144.18 | 0.0915697 | 0.0606662 | 616.799 | 5.47675 | 21.7868 | 3.90593 | 0.00252259 | 4.92354e-05 | 2.31696e-05 | 160 | 944.367ms | 2158 |

----
### Github Events Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 4496.09 | 358.681 | 0.141539 | 0.158316 | 41.2374 | 1.28681 | 4.39799 | 0.605559 | 0.000591366 | 1.47842e-05 | 0 | 160 | 751.092ms | 1691 |
| simdjson (ondemand) | 2(Loss) | true | 4085.86 | 394.693 | 0.13151 | 0.206206 | 1317.48 | 1.40068 | 5.04021 | 0.714962 | 0.00117777 | 2.76938e-05 | 1.18515e-05 | 4890 | 754.536ms | 1691 |

----
### Github Events Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 5151.18 | 313.067 | 0.148432 | 0.0319319 | 6.47816 | 1.13875 | 4.05441 | 0.526907 | 0.000591366 | 0 | 0 | 30 | 749.355ms | 1691 |
| simdjson (ondemand) | 2(Loss) | true | 4539.2 | 355.275 | 0.265662 | 0.282267 | 71.2652 | 1.27147 | 4.69722 | 0.637493 | 0.00118273 | 4.43525e-05 | 0 | 80 | 747.647ms | 1691 |

----
### Github Events Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 5732.35 | 359.02 | 0.0752772 | 0.0230609 | 46.7461 | 1.01577 | 3.79286 | 0.495366 | 0.00046484 | 1.01367e-05 | 2.8962e-06 | 640 | 750.366ms | 2158 |
| simdjson (ondemand) | 2(Loss) | true | 4946.67 | 416.044 | 0.144229 | 0.0345397 | 115.221 | 1.15164 | 4.20204 | 0.574606 | 0.000920992 | 1.15848e-05 | 0 | 320 | 758.117ms | 2158 |

----
### Github Events Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 6448.13 | 319.167 | 0.136102 | 0.0939065 | 5.66092 | 0.926491 | 3.52363 | 0.433735 | 0.000463392 | 9.26784e-05 | 0 | 30 | 751.496ms | 2158 |
| simdjson (ondemand) | 2(Loss) | true | 5427.38 | 379.194 | 0.134928 | 0.244985 | 83.768 | 1.05891 | 3.93327 | 0.513902 | 0.00092244 | 2.17215e-05 | 1.4481e-06 | 320 | 757.658ms | 2158 |

----
### Github Events Small Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3146.47 | 512.531 | 0.115415 | 0.135175 | 55.9864 | 1.77582 | 6.45831 | 0.89592 | 0.0011236 | 3.69604e-05 | 0 | 160 | 769.399ms | 1691 |
| simdjson (ondemand) | 2(Loss) | true | 2579.72 | 625.131 | 0.107286 | 0.225443 | 143.939 | 2.13487 | 8.51981 | 1.43525 | 0.000824216 | 3.14163e-05 | 0 | 320 | 781.619ms | 1691 |

----
### Github Events Small Sparse Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3560.45 | 452.938 | 0.192782 | 0.647186 | 60.996 | 1.61446 | 6.11473 | 0.817268 | 0.000768776 | 1.47842e-05 | 0 | 80 | 766.503ms | 1691 |
| simdjson (ondemand) | 2(Loss) | true | 2713.89 | 594.225 | 0.139224 | 0.0252493 | 109.509 | 2.03914 | 8.17682 | 1.35778 | 0.0011162 | 3.69604e-05 | 0 | 160 | 784.977ms | 1691 |

----
### Github Events Small Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3899.85 | 527.72 | 0.352597 | 0.0866637 | 16930.6 | 1.43047 | 5.48749 | 0.73355 | 0.000467846 | 4.56759e-05 | 1.81945e-05 | 4890 | 771.743ms | 2158 |
| simdjson (ondemand) | 2(Loss) | true | 3096.53 | 664.625 | 0.153846 | 0.0508063 | 167.28 | 1.744 | 6.92539 | 1.13763 | 0.00066323 | 1.4481e-05 | 0 | 160 | 785.282ms | 2158 |

----
### Github Events Small Sparse Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 4217.71 | 487.95 | 0.082731 | 0.176448 | 52.148 | 1.33142 | 5.21826 | 0.671918 | 0.000472081 | 2.31696e-05 | 0 | 320 | 769.821ms | 2158 |
| simdjson (ondemand) | 2(Loss) | true | 3345.5 | 615.164 | 0.222547 | 0.127356 | 9165.01 | 1.64943 | 6.65663 | 1.07692 | 0.000901482 | 2.39751e-05 | 6.25437e-06 | 4890 | 779.878ms | 2158 |

----
### Google Maps Response Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1389.37 | 3013.34 | 0.0842692 | 0.0614055 | 8253.59 | 3.77328 | 16.6759 | 2.87836 | 0.00156517 | 2.43807e-05 | 5.87272e-06 | 1280 | 1020.1ms | 4390 |
| simdjson (ondemand) | 2(Loss) | true | 1055.26 | 3967.4 | 0.0396794 | 0.0437532 | 12118.6 | 4.95406 | 20.0579 | 3.5221 | 0.00537376 | 4.59773e-05 | 1.46736e-05 | 4890 | 1115.41ms | 4390 |

----
### Google Maps Response Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1552.59 | 2696.55 | 0.0402364 | 0.124344 | 5756.56 | 3.40059 | 15.1768 | 2.54693 | 0.00196268 | 4.06669e-05 | 1.03414e-05 | 4890 | 1010.69ms | 4390 |
| simdjson (ondemand) | 2(Loss) | true | 1155.56 | 3623.03 | 0.0443606 | 0.122976 | 1653.18 | 4.51375 | 18.5194 | 3.17927 | 0.00481101 | 9.21839e-05 | 5.44562e-05 | 640 | 1102.65ms | 4390 |

----
### Google Maps Response Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2668.41 | 3351.64 | 0.0871452 | 0.0476206 | 5459.87 | 1.94194 | 8.93613 | 1.48326 | 0.000694778 | 1.56617e-05 | 4.49856e-06 | 640 | 1056.69ms | 9378 |
| simdjson (ondemand) | 2(Loss) | true | 2139.02 | 4181.16 | 0.0805092 | 0.127642 | 1813.03 | 2.43458 | 10.012 | 1.67882 | 0.00181342 | 1.66613e-05 | 2.66581e-06 | 160 | 1139.9ms | 9378 |

----
### Google Maps Response Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3062.32 | 2920.51 | 0.0676142 | 0.0261016 | 311.949 | 1.73999 | 8.20825 | 1.32278 | 0.000721103 | 4.93176e-05 | 3.06569e-05 | 80 | 1040.02ms | 9378 |
| simdjson (ondemand) | 2(Loss) | true | 2372.3 | 3770 | 0.168323 | 0.0274169 | 1208.07 | 2.23824 | 9.29185 | 1.51834 | 0.00179854 | 0.000142177 | 0.000103078 | 30 | 1126.09ms | 9378 |

----
### Google Maps Response Small Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 799.238 | 5238.28 | 0.0712679 | 0.111583 | 17839.2 | 6.49212 | 29.5788 | 5.14328 | 0.00858717 | 4.07531e-05 | 1.15675e-05 | 1280 | 1254.68ms | 4390 |
| simdjson (ondemand) | 2(Loss) | true | 705.429 | 5934.87 | 0.0346211 | 0.0620125 | 20645 | 7.33149 | 32.4159 | 6.06583 | 0.0108032 | 5.47349e-05 | 1.99841e-05 | 4890 | 1320.53ms | 4390 |

----
### Google Maps Response Small Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 859.519 | 4870.9 | 0.1059 | 0.00205297 | 798.231 | 6.05058 | 28.0219 | 4.80023 | 0.00831435 | 7.59301e-06 | 0 | 30 | 1251.31ms | 4390 |
| simdjson (ondemand) | 2(Loss) | true | 752.867 | 5560.92 | 0.102343 | 0.0547609 | 10364.8 | 6.89176 | 30.8772 | 5.72278 | 0.0104321 | 2.42027e-05 | 4.27107e-06 | 320 | 1298.87ms | 4390 |

----
### Google Maps Response Small Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1637.24 | 5462.57 | 0.16365 | 0.10635 | 25572.8 | 3.17052 | 14.5753 | 2.46343 | 0.00414701 | 3.19898e-05 | 1.16629e-05 | 320 | 1270.49ms | 9378 |
| simdjson (ondemand) | 2(Loss) | true | 1464.83 | 6105.54 | 0.0304008 | 0.296992 | 16847.2 | 3.5365 | 15.632 | 2.8392 | 0.00486521 | 3.29492e-05 | 1.34763e-05 | 4890 | 1337.61ms | 9378 |

----
### Google Maps Response Small Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1758.94 | 5084.64 | 0.0583693 | 0.0208765 | 11274.6 | 2.95228 | 13.8473 | 2.30284 | 0.00397964 | 2.33259e-05 | 6.58123e-06 | 1280 | 1258.31ms | 9378 |
| simdjson (ondemand) | 2(Loss) | true | 1554.08 | 5754.89 | 0.0510176 | 0.0167005 | 5516.88 | 3.33373 | 14.9117 | 2.67861 | 0.00445691 | 1.86607e-05 | 7.16437e-06 | 640 | 1323.51ms | 9378 |

----
### Google Maps Response Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2199.18 | 1903.72 | 0.103693 | 0.082801 | 311.746 | 2.39601 | 10.7353 | 1.74146 | 0.00190774 | 1.13895e-05 | 0 | 80 | 908.131ms | 4390 |
| simdjson (ondemand) | 2(Loss) | true | 1969.56 | 2125.67 | 0.0603783 | 0.0202918 | 263.556 | 2.66846 | 11.5007 | 1.87267 | 0.00249146 | 1.13895e-05 | 0 | 160 | 929.019ms | 4390 |

----
### Google Maps Response Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2276.1 | 1839.39 | 0.0813017 | 0.10908 | 5725.15 | 2.30867 | 10.3877 | 1.66014 | 0.00137377 | 3.06983e-05 | 1.32581e-05 | 2560 | 904.594ms | 4390 |
| simdjson (ondemand) | 2(Loss) | true | 2046.49 | 2045.76 | 0.249903 | 0.0662631 | 16727.6 | 2.5797 | 11.1595 | 1.79157 | 0.00304421 | 9.25399e-06 | 3.55923e-07 | 640 | 954.493ms | 4390 |

----
### Google Maps Response Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 4343.46 | 2059.09 | 0.106675 | 0.205977 | 771.967 | 1.21191 | 5.43997 | 0.825123 | 0.0007291 | 1.4662e-05 | 2.66581e-06 | 160 | 927.757ms | 9378 |
| simdjson (ondemand) | 2(Loss) | true | 3833.51 | 2332.99 | 0.0725578 | 0.0262439 | 7335.6 | 1.36587 | 6.00928 | 0.908296 | 0.00108157 | 1.44954e-05 | 4.54021e-06 | 2560 | 953.69ms | 9378 |

----
### Google Maps Response Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 4575.38 | 1954.71 | 0.0829399 | 0.0308644 | 6728.72 | 1.14483 | 5.27724 | 0.787055 | 0.000641253 | 1.41205e-05 | 5.24832e-06 | 2560 | 918.081ms | 9378 |
| simdjson (ondemand) | 2(Loss) | true | 3947.86 | 2265.42 | 0.119696 | 0.110097 | 18823.3 | 1.33436 | 5.84954 | 0.870335 | 0.00152564 | 1.22877e-05 | 4.24864e-06 | 2560 | 975.275ms | 9378 |

----
### Google Maps Response Small Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1703.82 | 2457.2 | 0.0683419 | 0.39591 | 13790 | 3.07831 | 14.031 | 2.24533 | 0.00230255 | 3.149e-05 | 9.36317e-06 | 4890 | 962.946ms | 4390 |
| simdjson (ondemand) | 2(Loss) | true | 1636.22 | 2558.72 | 0.077956 | 0.148487 | 5092.8 | 3.23649 | 14.2358 | 2.39522 | 0.00256549 | 1.3881e-05 | 8.89806e-07 | 1280 | 975.022ms | 4390 |

----
### Google Maps Response Small Sparse Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1771.44 | 2363.4 | 0.223602 | 0.138698 | 17873.3 | 2.97215 | 13.6834 | 2.16401 | 0.00257118 | 1.70843e-05 | 3.2033e-06 | 640 | 1004.63ms | 4390 |
| simdjson (ondemand) | 2(Loss) | true | 1668.15 | 2509.74 | 0.0554032 | 0.0370916 | 309.349 | 3.15408 | 13.8945 | 2.31412 | 0.00333713 | 1.56606e-05 | 2.84738e-06 | 160 | 971.247ms | 4390 |

----
### Google Maps Response Small Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3476.05 | 2572.91 | 0.0505632 | 0.15167 | 8276.11 | 1.50343 | 7.00949 | 1.06579 | 0.000962789 | 1.72487e-05 | 4.99363e-06 | 4890 | 973.541ms | 9378 |
| simdjson (ondemand) | 2(Loss) | true | 3166.37 | 2824.54 | 0.0739372 | 0.578558 | 11165.1 | 1.64689 | 7.28961 | 1.15291 | 0.0015585 | 1.033e-05 | 2.91573e-06 | 2560 | 1003.51ms | 9378 |

----
### Google Maps Response Small Sparse Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3530.58 | 2533.17 | 0.0850893 | 0.182097 | 22718.9 | 1.48314 | 6.87375 | 1.03306 | 0.00118244 | 1.81428e-05 | 7.28329e-06 | 4890 | 1014.04ms | 9378 |
| simdjson (ondemand) | 2(Loss) | true | 3260.56 | 2742.95 | 0.0755189 | 0.0973709 | 2746.17 | 1.60381 | 7.12988 | 1.11495 | 0.00177626 | 6.33131e-06 | 1.66613e-07 | 640 | 996.945ms | 9378 |

----
### Instruments Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1893.19 | 2351.96 | 0.392834 | 0.083471 | 218534 | 2.76514 | 11.9255 | 2.09595 | 0.00112293 | 4.12461e-05 | 1.54778e-05 | 2560 | 949.534ms | 4669 |
| simdjson (ondemand) | 2(Loss) | true | 1382.57 | 3220.6 | 0.235234 | 0.0050459 | 9183.17 | 3.713 | 15.9182 | 2.40009 | 0.00297976 | 2.14179e-05 | 8.0317e-06 | 160 | 1036.28ms | 4669 |

----
### Instruments Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2141.21 | 2079.53 | 0.200235 | 0.00280521 | 693.538 | 2.50196 | 11.2065 | 1.93061 | 0.00115121 | 2.14179e-05 | 0 | 40 | 935.827ms | 4669 |
| simdjson (ondemand) | 2(Loss) | true | 1537.78 | 2895.54 | 0.0984482 | 0.0127065 | 10401.2 | 3.39564 | 15.1996 | 2.23538 | 0.00191472 | 2.14179e-05 | 4.85248e-06 | 1280 | 1012.81ms | 4669 |

----
### Instruments Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2871.96 | 2633.93 | 0.19077 | 0.0582485 | 757.444 | 1.82483 | 8.1944 | 1.39107 | 0.00101698 | 1.68095e-05 | 0 | 30 | 982.556ms | 7932 |
| simdjson (ondemand) | 2(Loss) | true | 2285.11 | 3310.36 | 0.0436705 | 0.0559636 | 1337.54 | 2.28533 | 9.87948 | 1.43923 | 0.00137595 | 1.89107e-05 | 1.18192e-06 | 640 | 1048.68ms | 7932 |

----
### Instruments Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3135.08 | 2412.87 | 0.107338 | 0.122151 | 1073.23 | 1.66221 | 7.77118 | 1.29375 | 0.000691818 | 2.20625e-05 | 6.30358e-06 | 160 | 961.289ms | 7932 |
| simdjson (ondemand) | 2(Loss) | true | 2480.68 | 3049.39 | 0.0745119 | 0.102579 | 6608.25 | 2.1023 | 9.4566 | 1.3423 | 0.00100936 | 2.71842e-05 | 1.35921e-05 | 1280 | 1028.06ms | 7932 |

----
### Instruments Small Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 657.186 | 6775.41 | 0.0312881 | 0.11322 | 21975.4 | 7.88585 | 35.453 | 5.85222 | 0.00373617 | 3.67038e-05 | 1.01176e-05 | 4890 | 1406.13ms | 4669 |
| simdjson (ondemand) | 2(Loss) | true | 225.628 | 19734.7 | 0.104755 | 0.0241821 | 273521 | 22.7412 | 101.127 | 18.8769 | 0.0604389 | 6.22457e-05 | 1.77367e-05 | 640 | 2702.02ms | 4669 |

----
### Instruments Small Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 676.409 | 6582.86 | 0.1088 | 0.0417926 | 16414.8 | 7.65919 | 34.7361 | 5.68816 | 0.00538124 | 5.4214e-05 | 1.47248e-05 | 320 | 1389.38ms | 4669 |
| simdjson (ondemand) | 2(Loss) | true | 227.38 | 19582.7 | 0.0369161 | 0.0129685 | 255554 | 22.5492 | 100.411 | 18.7134 | 0.0623563 | 4.18721e-05 | 1.13002e-05 | 4890 | 2680.14ms | 4669 |

----
### Instruments Small Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1028.27 | 7356.59 | 0.0292727 | 0.10924 | 22677.2 | 5.03384 | 22.2943 | 3.70323 | 0.00271325 | 3.68418e-05 | 1.369e-05 | 4890 | 1458.33ms | 7932 |
| simdjson (ondemand) | 2(Loss) | true | 383.184 | 19741.3 | 0.0657319 | 0.0931421 | 215532 | 13.4374 | 59.2105 | 10.972 | 0.0406358 | 7.27867e-05 | 2.60023e-05 | 1280 | 2706.83ms | 7932 |

----
### Instruments Small Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1066.93 | 7090.03 | 0.0754355 | 0.0223295 | 18307.4 | 4.85325 | 21.8723 | 3.60666 | 0.00253542 | 1.61529e-05 | 9.84934e-07 | 640 | 1441.94ms | 7932 |
| simdjson (ondemand) | 2(Loss) | true | 388.964 | 19447.9 | 0.0686545 | 0.101672 | 228190 | 13.1862 | 58.7888 | 10.8758 | 0.0396736 | 3.58516e-05 | 1.19177e-05 | 1280 | 2682.29ms | 7932 |

----
### Instruments Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 4735.35 | 940.312 | 0.10361 | 0.0504896 | 303.739 | 1.14216 | 4.76997 | 0.472692 | 0.000598362 | 2.34258e-05 | 7.36239e-06 | 320 | 807.615ms | 4669 |
| simdjson (ondemand) | 2(Loss) | true | 4306.06 | 1034.05 | 0.0582114 | 0.031451 | 1771.79 | 1.24809 | 5.57336 | 0.699079 | 0.000927144 | 1.65123e-05 | 2.93455e-06 | 4890 | 821.096ms | 4669 |

----
### Instruments Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 5146.62 | 865.171 | 0.0902848 | 0.187607 | 1561.97 | 1.04222 | 4.50096 | 0.411009 | 0.00044166 | 9.8723e-06 | 1.25495e-06 | 2560 | 803.566ms | 4669 |
| simdjson (ondemand) | 2(Loss) | true | 4625.59 | 962.625 | 0.155839 | 0.0545681 | 180.035 | 1.16366 | 5.30478 | 0.637396 | 0.00110302 | 1.07089e-05 | 5.35447e-06 | 80 | 812.804ms | 4669 |

----
### Instruments Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 6644.96 | 1138.39 | 0.131835 | 0.0142766 | 180.19 | 0.809495 | 3.4149 | 0.323374 | 0.000379791 | 6.14599e-05 | 2.83661e-05 | 80 | 830.761ms | 7932 |
| simdjson (ondemand) | 2(Loss) | true | 6425.52 | 1177.27 | 0.15857 | 0.0821786 | 104.547 | 0.830556 | 3.7703 | 0.431165 | 0.000684989 | 4.20239e-06 | 0 | 30 | 833.341ms | 7932 |

----
### Instruments Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 7293.57 | 1037.15 | 0.0880547 | 0.00210918 | 266.895 | 0.737049 | 3.25656 | 0.287065 | 0.000169803 | 9.84934e-06 | 1.18192e-06 | 320 | 820.744ms | 7932 |
| simdjson (ondemand) | 2(Loss) | true | 6892.59 | 1097.49 | 0.0666132 | 0.0359712 | 1368.23 | 0.780693 | 3.6122 | 0.394856 | 0.000677093 | 6.0081e-06 | 1.23117e-06 | 2560 | 824.569ms | 7932 |

----
### Instruments Small Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3439.48 | 1294.59 | 0.121076 | 0.0781491 | 196.549 | 1.54941 | 6.85093 | 0.87235 | 0.00111641 | 3.21268e-05 | 1.07089e-05 | 80 | 846.491ms | 4669 |
| simdjson (ondemand) | 2(Loss) | true | 2386.01 | 1866.18 | 0.0560186 | 0.397209 | 5344.14 | 2.20968 | 9.59799 | 1.52731 | 0.00290372 | 1.62933e-05 | 7.53348e-06 | 4890 | 901.741ms | 4669 |

----
### Instruments Small Sparse Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3676 | 1211.29 | 0.0545387 | 0.151601 | 2134.1 | 1.45314 | 6.58192 | 0.810666 | 0.0010129 | 1.76511e-05 | 4.90552e-06 | 4890 | 839.94ms | 4669 |
| simdjson (ondemand) | 2(Loss) | true | 2609.96 | 1706.04 | 0.132685 | 0.0701584 | 6558.89 | 2.02004 | 9.32941 | 1.46562 | 0.00253484 | 1.62307e-05 | 4.3505e-06 | 1280 | 888.113ms | 4669 |

----
### Instruments Small Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 5078.07 | 1489.65 | 0.0496323 | 0.0989186 | 87.4616 | 1.04361 | 4.65519 | 0.559254 | 0.000631146 | 1.18192e-05 | 7.87948e-07 | 160 | 864.966ms | 7932 |
| simdjson (ondemand) | 2(Loss) | true | 3869.51 | 1954.91 | 0.0906256 | 0.0728203 | 8035.17 | 1.36173 | 6.11788 | 0.914272 | 0.00187433 | 6.35283e-06 | 1.92062e-06 | 2560 | 910.019ms | 7932 |

----
### Instruments Small Sparse Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 5323.55 | 1420.96 | 0.103249 | 0.143759 | 5510.29 | 0.995608 | 4.49685 | 0.522945 | 0.000531569 | 1.1573e-05 | 3.59501e-06 | 2560 | 856.864ms | 7932 |
| simdjson (ondemand) | 2(Loss) | true | 4024.41 | 1879.67 | 0.245738 | 0.110436 | 6827.41 | 1.30815 | 5.95978 | 0.877963 | 0.00185522 | 1.22132e-05 | 1.5759e-06 | 320 | 905.322ms | 7932 |

----
### Marine IK Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 883.768 | 4968.18 | 0.0883034 | 0.0363696 | 12317.7 | 5.87934 | 24.4631 | 4.67593 | 0.00271265 | 5.05674e-05 | 1.42539e-05 | 640 | 1223.74ms | 4604 |
| simdjson (ondemand) | 2(Loss) | true | 697.592 | 6294.1 | 0.21662 | 0.000198598 | 29743 | 7.29292 | 29.1249 | 5.24978 | 0.00533503 | 6.51607e-05 | 2.85078e-05 | 160 | 1343.88ms | 4604 |

----
### Marine IK Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1018.52 | 4310.89 | 0.105529 | 0.215471 | 13245.2 | 5.14314 | 21.816 | 4.05409 | 0.00205697 | 5.22643e-05 | 1.66296e-05 | 640 | 1213.23ms | 4604 |
| simdjson (ondemand) | 2(Loss) | true | 794.578 | 5525.85 | 0.0982608 | 0.0970063 | 9434.26 | 6.52222 | 26.3032 | 4.59296 | 0.00419336 | 4.54768e-05 | 1.69689e-05 | 320 | 1339.4ms | 4604 |

----
### Marine IK Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3142.59 | 5536.77 | 0.0444429 | 0.114091 | 15501 | 1.64691 | 6.99178 | 1.22094 | 0.000761596 | 2.5799e-05 | 8.24284e-06 | 2560 | 1281.19ms | 18245 |
| simdjson (ondemand) | 2(Loss) | true | 2562.92 | 6789.06 | 0.0515133 | 0.0897928 | 15655.5 | 2.02494 | 8.25448 | 1.36372 | 0.00128404 | 2.37223e-05 | 9.93423e-06 | 1280 | 1406.05ms | 18245 |

----
### Marine IK Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3550.93 | 4900.06 | 0.0736268 | 0.00178572 | 1041.27 | 1.46478 | 6.31784 | 1.06281 | 0.00057276 | 9.59167e-06 | 0 | 80 | 1275.02ms | 18245 |
| simdjson (ondemand) | 2(Loss) | true | 2819.68 | 6170.83 | 0.0341519 | 0.0707531 | 11369.9 | 1.84161 | 7.54245 | 1.19797 | 0.0010642 | 1.74705e-05 | 6.50863e-06 | 2560 | 1404.4ms | 18245 |

----
### Marine IK Small Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 391.128 | 11225.8 | 0.0623775 | 0.0335054 | 31381.1 | 13.2065 | 57.8206 | 10.144 | 0.00972151 | 0.00018564 | 0.000101135 | 640 | 1856.77ms | 4604 |
| simdjson (ondemand) | 2(Loss) | true | 250.284 | 17542.9 | 0.150224 | 0.0600175 | 888980 | 20.5377 | 105.393 | 21.5046 | 0.0207515 | 0.000133206 | 7.09302e-05 | 1280 | 2490.78ms | 4604 |

----
### Marine IK Small Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 425.297 | 10323.9 | 0.0602333 | 0.188552 | 189090 | 12.1443 | 53.9199 | 9.24849 | 0.00981564 | 0.000104515 | 5.19687e-05 | 4890 | 1850.22ms | 4604 |
| simdjson (ondemand) | 2(Loss) | true | 263.713 | 16649.6 | 0.0241305 | 0.408264 | 78931.7 | 19.4675 | 101.032 | 20.4994 | 0.0197188 | 9.66529e-05 | 4.28186e-05 | 4890 | 2483.05ms | 4604 |

----
### Marine IK Small Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1445.54 | 12036.9 | 0.0451309 | 0.0483437 | 37773.2 | 3.56866 | 15.6499 | 2.63585 | 0.00290139 | 2.09818e-05 | 8.17861e-06 | 1280 | 1935.34ms | 18245 |
| simdjson (ondemand) | 2(Loss) | true | 955.548 | 18209.2 | 0.0330341 | 0.19387 | 92629 | 5.39016 | 27.459 | 5.45788 | 0.0053745 | 5.22832e-05 | 2.90105e-05 | 2560 | 2554.6ms | 18245 |

----
### Marine IK Small Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1565.01 | 11118 | 0.0283683 | 0.0199847 | 48644.1 | 3.2925 | 14.6723 | 2.41168 | 0.00243264 | 3.11932e-05 | 1.57255e-05 | 4890 | 1925.85ms | 18245 |
| simdjson (ondemand) | 2(Loss) | true | 1009.93 | 17228.7 | 0.103201 | 0.105568 | 50581.8 | 5.10906 | 26.3585 | 5.20422 | 0.0049654 | 2.36366e-05 | 9.93423e-06 | 160 | 2545.75ms | 18245 |

----
### Marine IK Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 4261.82 | 1030.24 | 0.0609819 | 0.109925 | 63.154 | 1.25879 | 6.00065 | 0.670938 | 0.000815867 | 1.62902e-05 | 1.35752e-06 | 160 | 815.024ms | 4604 |
| simdjson (ondemand) | 2(Loss) | true | 3881.92 | 1131.07 | 0.130083 | 0.0556979 | 10585.9 | 1.37889 | 6.88141 | 0.962207 | 0.000682211 | 2.00768e-05 | 6.5294e-06 | 4890 | 828.671ms | 4604 |

----
### Marine IK Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 4434.91 | 990.034 | 0.0403851 | 0.0242988 | 51.1556 | 1.21419 | 5.91334 | 0.650956 | 0.000435762 | 2.91866e-05 | 2.03627e-06 | 320 | 817.667ms | 4604 |
| simdjson (ondemand) | 2(Loss) | true | 4007.56 | 1095.61 | 0.171905 | 0.144047 | 4540.47 | 1.34255 | 6.79605 | 0.942659 | 0.00066637 | 1.17086e-05 | 3.39379e-06 | 1280 | 828.591ms | 4604 |

----
### Marine IK Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 10909.2 | 1594.96 | 0.0961053 | 0.190081 | 3007.5 | 0.485415 | 2.31707 | 0.206303 | 0.000213201 | 9.93423e-06 | 1.11332e-06 | 1280 | 876.884ms | 18245 |
| simdjson (ondemand) | 2(Loss) | true | 9110.3 | 1909.9 | 0.0683449 | 0.213304 | 4361.88 | 0.581116 | 2.64867 | 0.283365 | 0.000186888 | 6.59427e-06 | 1.22037e-06 | 2560 | 907.373ms | 18245 |

----
### Marine IK Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 11180.9 | 1556.21 | 0.0775899 | 0.218628 | 3732.38 | 0.472558 | 2.29504 | 0.201261 | 0.000111396 | 9.46321e-06 | 2.52638e-06 | 2560 | 875.502ms | 18245 |
| simdjson (ondemand) | 2(Loss) | true | 9179.7 | 1895.46 | 0.0753366 | 0.00193715 | 5220.14 | 0.573233 | 2.62713 | 0.278433 | 0.000187487 | 1.01483e-05 | 1.96972e-06 | 2560 | 933.184ms | 18245 |

----
### Marine IK Small Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3026.56 | 1450.73 | 0.0639169 | 0.119528 | 4204.48 | 1.75369 | 8.56364 | 1.14639 | 0.000749237 | 3.77106e-05 | 1.95438e-05 | 4890 | 857.79ms | 4604 |
| simdjson (ondemand) | 2(Loss) | true | 1929.56 | 2275.5 | 0.109452 | 0.138692 | 15879.8 | 2.74442 | 13.2433 | 2.35339 | 0.00133045 | 2.83381e-05 | 7.89056e-06 | 2560 | 939.021ms | 4604 |

----
### Marine IK Small Sparse Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3110.25 | 1411.69 | 0.0314464 | 0.165912 | 252.249 | 1.71061 | 8.47632 | 1.12641 | 0.000651607 | 1.23873e-05 | 3.56348e-06 | 1280 | 858.03ms | 4604 |
| simdjson (ondemand) | 2(Loss) | true | 1952.34 | 2248.95 | 0.0622953 | 0.134228 | 9597.93 | 2.70464 | 13.1579 | 2.33384 | 0.00131912 | 2.11872e-05 | 9.32771e-06 | 4890 | 935.828ms | 4604 |

----
### Marine IK Small Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 8506.48 | 2045.47 | 0.0809964 | 0.0614801 | 109.794 | 0.63019 | 3.05026 | 0.327487 | 0.000249383 | 4.11072e-06 | 1.37024e-06 | 40 | 925.551ms | 18245 |
| simdjson (ondemand) | 2(Loss) | true | 6057.01 | 2872.67 | 0.0571666 | 0.261985 | 13187.6 | 0.864685 | 4.25519 | 0.634749 | 0.000379396 | 7.84595e-06 | 1.75973e-06 | 4890 | 1003.43ms | 18245 |

----
### Marine IK Small Sparse Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 8450.57 | 2059.01 | 0.0558002 | 0.150191 | 6455 | 0.620937 | 3.02823 | 0.322445 | 0.000180266 | 1.03342e-05 | 2.79092e-06 | 4890 | 925.505ms | 18245 |
| simdjson (ondemand) | 2(Loss) | true | 6026 | 2887.45 | 0.0862249 | 0.0355264 | 15868.5 | 0.866863 | 4.23365 | 0.629817 | 0.000388612 | 8.09297e-06 | 1.15614e-06 | 2560 | 1007.63ms | 18245 |

----
### Mesh Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 884.561 | 1314.24 | 0.10586 | 0.0423426 | 309.695 | 6.0184 | 23.2674 | 4.25431 | 0.00479389 | 0.00014356 | 6.15258e-05 | 160 | 851.047ms | 1219 |
| simdjson (ondemand) | 2(Loss) | true | 756.172 | 1537.39 | 0.0678222 | 0.064033 | 5316.42 | 7.00779 | 29.274 | 5.11485 | 0.00417419 | 0.000252814 | 0.000122129 | 4890 | 870.11ms | 1219 |

----
### Mesh Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1068.72 | 1087.78 | 0.309337 | 0.0746056 | 7246.41 | 5.00455 | 19.6062 | 3.4233 | 0.00265458 | 0.00014356 | 4.2299e-05 | 640 | 845.6ms | 1219 |
| simdjson (ondemand) | 2(Loss) | true | 973.547 | 1194.12 | 0.10231 | 0.0166207 | 3820.94 | 5.51922 | 23.1805 | 3.69647 | 0.0024668 | 8.23549e-05 | 1.53815e-05 | 2560 | 852.862ms | 1219 |

----
### Mesh Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1498.37 | 1372.88 | 0.156616 | 0.0223974 | 22607 | 3.53097 | 13.8758 | 2.45387 | 0.0030746 | 9.49967e-05 | 2.88214e-05 | 4890 | 852.013ms | 2157 |
| simdjson (ondemand) | 2(Loss) | true | 1297.39 | 1585.55 | 0.0597035 | 0.0468432 | 4381.95 | 4.07589 | 17.0311 | 2.90774 | 0.00260739 | 0.000118604 | 5.07218e-05 | 4890 | 876.027ms | 2157 |

----
### Mesh Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1805.91 | 1139.08 | 0.0707913 | 0.161104 | 3179.62 | 2.96525 | 11.8067 | 1.98424 | 0.00158755 | 8.52316e-05 | 4.03878e-05 | 4890 | 849.025ms | 2157 |
| simdjson (ondemand) | 2(Loss) | true | 1664.97 | 1235.5 | 0.062242 | 0.0566882 | 1513.89 | 3.23004 | 13.5874 | 2.10617 | 0.00139426 | 5.28802e-05 | 1.322e-05 | 2560 | 857.363ms | 2157 |

----
### Mesh Small Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 753.56 | 1542.72 | 0.104648 | 0.211031 | 3336.11 | 7.03268 | 27.8015 | 5.05907 | 0.00351723 | 0.000117284 | 3.71719e-05 | 1280 | 869.785ms | 1219 |
| simdjson (ondemand) | 2(Loss) | true | 523.35 | 2221.32 | 0.0424557 | 0.103257 | 4349.15 | 10.0601 | 44.5644 | 8.38638 | 0.00475213 | 0.000210371 | 7.34787e-05 | 4890 | 938.805ms | 1219 |

----
### Mesh Small Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 898.834 | 1293.38 | 0.157305 | 0.0444771 | 165.574 | 6.03739 | 24.1411 | 4.22806 | 0.00184578 | 2.05086e-05 | 0 | 40 | 862.979ms | 1219 |
| simdjson (ondemand) | 2(Loss) | true | 616.571 | 1885.47 | 0.137676 | 0.149605 | 269.538 | 8.55913 | 38.4717 | 6.96801 | 0.00305578 | 4.10172e-05 | 0 | 40 | 920.872ms | 1219 |

----
### Mesh Small Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1284.46 | 1601.51 | 0.0575575 | 0.0737826 | 4155 | 4.14123 | 16.522 | 2.91655 | 0.00291333 | 8.03016e-05 | 2.52187e-05 | 4890 | 877.978ms | 2157 |
| simdjson (ondemand) | 2(Loss) | true | 902.117 | 2280.28 | 0.0440405 | 0.120247 | 4931.6 | 5.81665 | 25.6722 | 4.75661 | 0.00272409 | 9.18681e-05 | 2.26589e-05 | 4890 | 945.443ms | 2157 |

----
### Mesh Small Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1483.97 | 1386.19 | 0.0697112 | 0.0351559 | 298.815 | 3.58607 | 14.4534 | 2.44692 | 0.00132563 | 5.50533e-05 | 1.44877e-06 | 320 | 875.079ms | 2157 |
| simdjson (ondemand) | 2(Loss) | true | 1068.89 | 1924.5 | 0.0957633 | 0.00779362 | 271.722 | 4.9317 | 22.229 | 3.95503 | 0.00165739 | 7.53361e-05 | 0 | 80 | 927.26ms | 2157 |

----
### Mesh Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2817.78 | 412.569 | 0.133585 | 0.262766 | 48.599 | 2.05434 | 7.74405 | 1.06973 | 0.0010203 | 4.10172e-05 | 0 | 160 | 758.836ms | 1219 |
| simdjson (ondemand) | 2(Loss) | true | 2250.24 | 516.625 | 0.261508 | 0.0532018 | 73.0096 | 2.47826 | 10.0886 | 1.49303 | 0.000984413 | 0 | 0 | 40 | 771.612ms | 1219 |

----
### Mesh Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2861.39 | 406.281 | 0.0948179 | 0.158701 | 47.488 | 1.99179 | 7.58491 | 1.02543 | 0.00128179 | 4.10172e-05 | 0 | 320 | 759.308ms | 1219 |
| simdjson (ondemand) | 2(Loss) | true | 2809.48 | 413.788 | 0.0849762 | 0.0332407 | 9.89098 | 2.05601 | 8.93273 | 1.20673 | 0.000820345 | 6.15258e-05 | 0 | 80 | 758.849ms | 1219 |

----
### Mesh Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 4633.81 | 443.927 | 0.228499 | 0.112582 | 1317.05 | 1.23352 | 4.88363 | 0.616134 | 0.000547998 | 2.8251e-05 | 7.96824e-06 | 1280 | 762.122ms | 2157 |
| simdjson (ondemand) | 2(Loss) | true | 3627.17 | 567.13 | 0.190331 | 1.23171 | 2982.79 | 1.52304 | 6.18869 | 0.860918 | 0.00110704 | 1.97395e-05 | 7.78715e-06 | 2560 | 772.003ms | 2157 |

----
### Mesh Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 4757.07 | 432.425 | 0.3142 | 0.232639 | 73.8404 | 1.19926 | 4.79369 | 0.591099 | 0.000602689 | 1.15902e-05 | 0 | 40 | 760.379ms | 2157 |
| simdjson (ondemand) | 2(Loss) | true | 4464.14 | 460.8 | 0.0988319 | 0.302899 | 16.5924 | 1.26657 | 5.53547 | 0.699119 | 0.000463607 | 1.15902e-05 | 0 | 80 | 760.144ms | 2157 |

----
### Mesh Small Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2640.18 | 440.322 | 0.146918 | 0.241426 | 133.918 | 2.1411 | 8.20919 | 1.18458 | 0.000820345 | 6.6653e-05 | 2.56358e-05 | 320 | 757.829ms | 1219 |
| simdjson (ondemand) | 2(Loss) | true | 2107.37 | 551.65 | 0.103931 | 0.00906454 | 52.5937 | 2.63368 | 10.6891 | 1.61772 | 0.000948523 | 5.12715e-05 | 0 | 160 | 769.96ms | 1219 |

----
### Mesh Small Sparse Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2769.02 | 419.833 | 0.244961 | 0.366563 | 31.7299 | 2.08466 | 8.05004 | 1.14028 | 0.000820345 | 5.46896e-05 | 5.46896e-05 | 30 | 760.056ms | 1219 |
| simdjson (ondemand) | 2(Loss) | true | 2502.39 | 464.567 | 0.33358 | 0.00717463 | 72.0471 | 2.2816 | 9.53322 | 1.33142 | 0.00164069 | 2.73448e-05 | 0 | 30 | 761.855ms | 1219 |

----
### Mesh Small Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 4322.1 | 475.944 | 0.12376 | 0.0144471 | 55.5125 | 1.30008 | 5.17524 | 0.683357 | 0.000486787 | 2.02828e-05 | 2.89754e-06 | 160 | 763.662ms | 2157 |
| simdjson (ondemand) | 2(Loss) | true | 3521.64 | 584.124 | 0.259958 | 0.241711 | 11275.2 | 1.56944 | 6.52805 | 0.931387 | 0.000573204 | 3.1476e-05 | 1.21353e-05 | 4890 | 771.68ms | 2157 |

----
### Mesh Small Sparse Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 4400.28 | 467.488 | 0.177548 | 0.194812 | 55.1138 | 1.28073 | 5.0853 | 0.658322 | 0.000486787 | 1.15902e-05 | 0 | 80 | 759.193ms | 2157 |
| simdjson (ondemand) | 2(Loss) | true | 4105.35 | 501.072 | 0.0932438 | 0.336267 | 69.8538 | 1.35038 | 5.87483 | 0.769587 | 0.000467953 | 2.31803e-05 | 2.89754e-06 | 320 | 765.083ms | 2157 |

----
### Semantic Scholar Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2009.65 | 1637.19 | 0.0895998 | 0.165767 | 10522.5 | 2.62775 | 9.79166 | 1.62494 | 0.000490086 | 5.18064e-05 | 1.15586e-05 | 4890 | 884.58ms | 3450 |
| simdjson (ondemand) | 2(Loss) | true | 1796.88 | 1831.05 | 0.110606 | 0.0168505 | 5250.13 | 2.93625 | 10.6667 | 1.79826 | 0.00101223 | 3.69112e-05 | 5.88768e-06 | 1280 | 904.65ms | 3450 |

----
### Semantic Scholar Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2506.29 | 1312.77 | 0.0903415 | 0.409143 | 1800.37 | 2.1223 | 8.46348 | 1.29391 | 0.000474411 | 2.62681e-05 | 2.03804e-06 | 1280 | 865.434ms | 3450 |
| simdjson (ondemand) | 2(Loss) | true | 2179.98 | 1509.27 | 0.104601 | 0.0783086 | 1595.08 | 2.45292 | 9.33826 | 1.46725 | 0.00116984 | 2.30978e-05 | 2.71739e-06 | 640 | 883.473ms | 3450 |

----
### Semantic Scholar Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2416.6 | 1705.21 | 0.0489285 | 0.124279 | 3404 | 2.19146 | 8.32146 | 1.32307 | 0.000375443 | 5.40472e-05 | 1.9546e-05 | 4890 | 889.308ms | 4321 |
| simdjson (ondemand) | 2(Loss) | true | 2205.11 | 1868.76 | 0.059697 | 0.0424566 | 398.257 | 2.39184 | 8.76811 | 1.44527 | 0.000819399 | 2.53124e-05 | 0 | 320 | 906.229ms | 4321 |

----
### Semantic Scholar Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2979.09 | 1383.25 | 0.0669631 | 0.0417483 | 4195.46 | 1.78261 | 7.26105 | 1.05878 | 0.000307719 | 3.18982e-05 | 4.11743e-06 | 4890 | 872.255ms | 4321 |
| simdjson (ondemand) | 2(Loss) | true | 2642.97 | 1559.16 | 0.0707488 | 0.0297629 | 5950.18 | 2.00193 | 7.70748 | 1.18098 | 0.00091194 | 4.13636e-05 | 7.90357e-06 | 4890 | 887.191ms | 4321 |

----
### Semantic Scholar Small Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1062.98 | 3095.23 | 0.118466 | 0.0378162 | 65747.9 | 4.90236 | 19.0994 | 3.13971 | 0.000724756 | 8.00213e-05 | 2.91633e-05 | 4890 | 1030.26ms | 3450 |
| simdjson (ondemand) | 2(Loss) | true | 617.798 | 5325.65 | 0.2771 | 0.0941096 | 8711.21 | 8.40966 | 35.0481 | 6.25478 | 0.00677536 | 1.44928e-05 | 0 | 40 | 1264.13ms | 3450 |

----
### Semantic Scholar Small Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1217.01 | 2703.48 | 0.0634538 | 0.195834 | 7533.61 | 4.28907 | 17.7704 | 2.80696 | 0.000498075 | 4.39312e-05 | 1.42663e-05 | 2560 | 1008.58ms | 3450 |
| simdjson (ondemand) | 2(Loss) | true | 657.931 | 5000.79 | 0.0663852 | 0.194761 | 28213.7 | 7.85976 | 33.7188 | 5.92203 | 0.0063202 | 6.06884e-05 | 2.1173e-05 | 2560 | 1238.93ms | 3450 |

----
### Semantic Scholar Small Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1240.95 | 3320.7 | 0.0459578 | 0.190379 | 5962.36 | 4.20576 | 16.2178 | 2.66813 | 0.000909439 | 4.8636e-05 | 2.23292e-05 | 2560 | 1052.24ms | 4321 |
| simdjson (ondemand) | 2(Loss) | true | 786.839 | 5237.19 | 0.0484633 | 0.0337537 | 31501.6 | 6.56486 | 27.5938 | 4.86855 | 0.00740025 | 5.2864e-05 | 1.76529e-05 | 4890 | 1241.11ms | 4321 |

----
### Semantic Scholar Small Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1399.04 | 2945.47 | 0.13941 | 0.0946884 | 674.461 | 3.7407 | 15.1567 | 2.40245 | 0.000850498 | 2.31428e-05 | 5.7857e-06 | 40 | 1034.63ms | 4321 |
| simdjson (ondemand) | 2(Loss) | true | 849.968 | 4848.21 | 0.0568529 | 0.0532132 | 19449.5 | 6.11306 | 26.5325 | 4.60287 | 0.00692828 | 6.62643e-05 | 3.29062e-05 | 2560 | 1220.05ms | 4321 |

----
### Semantic Scholar Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 5456.29 | 603.006 | 0.126766 | 0.0445485 | 93.4905 | 1.01368 | 3.84435 | 0.522029 | 0.000289855 | 1.44928e-05 | 0 | 160 | 779.558ms | 3450 |
| simdjson (ondemand) | 2(Loss) | true | 5014.62 | 656.117 | 0.0790251 | 0.485586 | 344.114 | 1.09594 | 4.20087 | 0.507246 | 0.000627264 | 1.26812e-05 | 2.49094e-06 | 1280 | 784.637ms | 3450 |

----
### Semantic Scholar Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 6027.59 | 545.853 | 0.061233 | 0.145626 | 71.4995 | 0.935519 | 3.58377 | 0.463478 | 0.000291214 | 1.81159e-05 | 1.81159e-06 | 640 | 775.742ms | 3450 |
| simdjson (ondemand) | 2(Loss) | true | 5449.97 | 603.705 | 0.275849 | 0.069482 | 13561.3 | 1.01921 | 3.94464 | 0.450145 | 0.000572182 | 2.13983e-05 | 8.35778e-06 | 4890 | 781.17ms | 3450 |

----
### Semantic Scholar Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 6093.87 | 676.225 | 0.116908 | 0.0406835 | 49.9994 | 0.89967 | 3.50845 | 0.453599 | 0.000231428 | 5.7857e-06 | 0 | 80 | 786.09ms | 4321 |
| simdjson (ondemand) | 2(Loss) | true | 5927.98 | 695.148 | 0.250619 | 0.5514 | 7770.04 | 0.919729 | 3.61004 | 0.416802 | 0.000510045 | 1.89843e-05 | 5.9665e-06 | 2560 | 791.123ms | 4321 |

----
### Semantic Scholar Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 6633.62 | 621.203 | 0.102412 | 0.00754641 | 259.029 | 0.834541 | 3.30039 | 0.40685 | 0.000257102 | 6.43659e-05 | 2.02499e-05 | 640 | 784.12ms | 4321 |
| simdjson (ondemand) | 2(Loss) | true | 6339.94 | 649.979 | 0.573144 | 0.429374 | 17763.8 | 0.858346 | 3.40546 | 0.371211 | 0.000419644 | 1.2837e-05 | 7.23212e-07 | 1280 | 788.531ms | 4321 |

----
### Semantic Scholar Small Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 4224.29 | 778.87 | 0.0869398 | 0.398592 | 293.459 | 1.28396 | 5.02464 | 0.689855 | 0.000289855 | 4.07609e-06 | 1.3587e-06 | 640 | 800.742ms | 3450 |
| simdjson (ondemand) | 2(Loss) | true | 3462.06 | 950.352 | 0.0727042 | 0.171117 | 305.54 | 1.5554 | 6.36551 | 0.913043 | 0.000452899 | 1.22283e-05 | 4.07609e-06 | 640 | 812.725ms | 3450 |

----
### Semantic Scholar Small Sparse Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 4616.5 | 712.7 | 0.386938 | 0.358841 | 228.148 | 1.18549 | 4.75942 | 0.631304 | 0.000289855 | 3.86473e-05 | 0 | 30 | 795.707ms | 3450 |
| simdjson (ondemand) | 2(Loss) | true | 3635.29 | 905.067 | 0.0654164 | 0.255929 | 1714.13 | 1.47682 | 6.10471 | 0.855957 | 0.000474734 | 1.71305e-05 | 8.35778e-06 | 4890 | 811.936ms | 3450 |

----
### Semantic Scholar Small Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 4788.01 | 860.656 | 0.0998376 | 0.184064 | 236.264 | 1.1322 | 4.51169 | 0.60773 | 0.000248062 | 7.23212e-06 | 0 | 320 | 804.444ms | 4321 |
| simdjson (ondemand) | 2(Loss) | true | 4146.62 | 993.78 | 0.104998 | 0.0528792 | 2787.31 | 1.29042 | 5.3682 | 0.746355 | 0.000338644 | 2.45892e-05 | 8.49774e-06 | 2560 | 814.645ms | 4321 |

----
### Semantic Scholar Small Sparse Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 5007 | 823.013 | 0.201525 | 0.36119 | 13451.8 | 1.08472 | 4.29993 | 0.560981 | 0.000259635 | 2.09184e-05 | 8.99209e-06 | 4890 | 804.475ms | 4321 |
| simdjson (ondemand) | 2(Loss) | true | 4405.85 | 935.308 | 0.0622436 | 0.0682059 | 433.819 | 1.22671 | 5.15992 | 0.700764 | 0.000419644 | 1.2837e-05 | 2.89285e-06 | 1280 | 810.58ms | 4321 |

----
### Twitter Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2497.62 | 1103.12 | 0.0743872 | 0.0580055 | 3292.68 | 2.14561 | 8.04188 | 1.30772 | 0.000349043 | 5.00453e-05 | 1.60683e-05 | 4890 | 825.642ms | 2889 |
| simdjson (ondemand) | 2(Loss) | true | 2067.11 | 1332.86 | 0.0971972 | 0.0807187 | 4296.52 | 2.58149 | 9.69574 | 1.53929 | 0.000689306 | 4.55662e-05 | 1.39267e-05 | 2560 | 851.076ms | 2889 |

----
### Twitter Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2771.17 | 994.225 | 0.167085 | 0.0729743 | 110.384 | 1.95071 | 7.4929 | 1.16753 | 0.00046729 | 4.32676e-05 | 0 | 40 | 821.518ms | 2889 |
| simdjson (ondemand) | 2(Loss) | true | 2209.19 | 1247.14 | 0.0949637 | 0.00601413 | 224.421 | 2.41466 | 9.27137 | 1.43198 | 0.000346141 | 5.62478e-05 | 1.08169e-05 | 160 | 850.139ms | 2889 |

----
### Twitter Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2994.57 | 1212.73 | 0.0452513 | 0.109974 | 385.478 | 1.78179 | 6.96166 | 1.10242 | 0.000423451 | 2.99534e-05 | 7.38577e-06 | 1280 | 839.527ms | 3808 |
| simdjson (ondemand) | 2(Loss) | true | 2650.87 | 1369.96 | 0.0795459 | 0.156352 | 3040.14 | 2.01252 | 7.66387 | 1.18172 | 0.000265682 | 4.04166e-05 | 9.33479e-06 | 2560 | 856.384ms | 3808 |

----
### Twitter Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3274.43 | 1109.08 | 0.0761105 | 0.0596988 | 114.007 | 1.63569 | 6.54517 | 0.996061 | 0.000262605 | 1.31303e-05 | 0 | 160 | 835.82ms | 3808 |
| simdjson (ondemand) | 2(Loss) | true | 2803.85 | 1295.22 | 0.0689581 | 0.103613 | 255.273 | 1.90044 | 7.34191 | 1.10032 | 0.000262605 | 3.52876e-05 | 5.74449e-06 | 320 | 855.506ms | 3808 |

----
### Twitter Small Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 822.077 | 3351.47 | 0.0551467 | 0.100019 | 8744.79 | 6.35803 | 25.4967 | 4.08446 | 0.00173287 | 8.32901e-05 | 3.32619e-05 | 2560 | 1060.49ms | 2889 |
| simdjson (ondemand) | 2(Loss) | true | 372.687 | 7392.71 | 0.0450689 | 0.0242282 | 54283.8 | 13.7927 | 61.36 | 11 | 0.0101016 | 0.000110071 | 3.8578e-05 | 4890 | 1466.79ms | 2889 |

----
### Twitter Small Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 839.328 | 3282.59 | 0.068419 | 0.00643827 | 12913 | 6.15827 | 24.9491 | 3.94358 | 0.00158292 | 8.31549e-05 | 3.42084e-05 | 2560 | 1062.76ms | 2889 |
| simdjson (ondemand) | 2(Loss) | true | 377.876 | 7291.19 | 0.217694 | 0.0513726 | 40309.7 | 13.6982 | 60.937 | 10.892 | 0.0104989 | 2.16338e-05 | 2.16338e-06 | 160 | 1468ms | 2889 |

----
### Twitter Small Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1036.47 | 3503.79 | 0.042742 | 0.50843 | 10967.2 | 5.00582 | 20.5205 | 3.31749 | 0.00226769 | 8.91461e-05 | 3.70547e-05 | 4890 | 1071.03ms | 3808 |
| simdjson (ondemand) | 2(Loss) | true | 495.302 | 7332.07 | 0.119425 | 0.0369874 | 49071 | 10.4442 | 46.1442 | 8.21613 | 0.00911937 | 4.59559e-05 | 1.68231e-05 | 640 | 1458.27ms | 3808 |

----
### Twitter Small Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1054.86 | 3442.72 | 0.0418046 | 0.403688 | 10128.9 | 4.92856 | 20.105 | 3.21061 | 0.00266327 | 6.26171e-05 | 2.26087e-05 | 4890 | 1072.61ms | 3808 |
| simdjson (ondemand) | 2(Loss) | true | 498.868 | 7279.66 | 0.1132 | 0.0696019 | 43460.4 | 10.3842 | 45.8233 | 8.13419 | 0.00919938 | 3.93908e-05 | 9.84769e-06 | 640 | 1462ms | 3808 |

----
### Twitter Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 6069.36 | 453.947 | 0.0488031 | 0.153279 | 15.7056 | 0.927718 | 3.38872 | 0.331603 | 0.000363448 | 1.29803e-05 | 2.16338e-06 | 320 | 763.456ms | 2889 |
| simdjson (ondemand) | 2(Loss) | true | 5613.05 | 490.85 | 0.240673 | 0.0509061 | 55.8231 | 1.0023 | 3.81516 | 0.435791 | 0.00103842 | 8.65351e-05 | 0 | 40 | 761.316ms | 2889 |

----
### Twitter Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 6418.56 | 429.25 | 0.0822088 | 0.272986 | 9.96203 | 0.9009 | 3.3091 | 0.313257 | 0.000372101 | 8.65351e-06 | 0 | 80 | 762.438ms | 2889 |
| simdjson (ondemand) | 2(Loss) | true | 5902.16 | 466.806 | 0.11444 | 0.218716 | 91.3228 | 0.948955 | 3.74005 | 0.418484 | 0.000733385 | 3.67774e-05 | 5.40845e-06 | 320 | 766.015ms | 2889 |

----
### Twitter Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 6970.17 | 521.019 | 0.0497957 | 0.0886897 | 43.0795 | 0.800709 | 3.02495 | 0.283351 | 0.000291327 | 5.74449e-06 | 1.23096e-06 | 640 | 770.227ms | 3808 |
| simdjson (ondemand) | 2(Loss) | true | 6886.17 | 527.375 | 0.179463 | 0.326025 | 35.8301 | 0.811817 | 3.20536 | 0.3448 | 0.00052521 | 5.90861e-05 | 3.93908e-05 | 40 | 770.071ms | 3808 |

----
### Twitter Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 7388.79 | 491.5 | 0.2082 | 0.137524 | 83.7722 | 0.760232 | 2.96455 | 0.269433 | 0.000265888 | 1.31303e-05 | 0 | 80 | 767.872ms | 3808 |
| simdjson (ondemand) | 2(Loss) | true | 7081.63 | 512.819 | 0.13649 | 0.290436 | 78.3883 | 0.789719 | 3.14837 | 0.33167 | 0.00052521 | 2.79018e-05 | 4.92384e-06 | 160 | 767.804ms | 3808 |

----
### Twitter Small Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 4741.02 | 581.133 | 0.185541 | 0.0803674 | 34.8782 | 1.17111 | 4.77155 | 0.522672 | 0.000346141 | 9.23041e-05 | 4.61521e-05 | 30 | 774.26ms | 2889 |
| simdjson (ondemand) | 2(Loss) | true | 3880.7 | 709.967 | 0.187942 | 0.0140832 | 53.4126 | 1.43039 | 5.87781 | 0.861544 | 0.00131533 | 3.46141e-05 | 0 | 30 | 790.008ms | 2889 |

----
### Twitter Small Sparse Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 4829.07 | 570.538 | 0.151661 | 0.221773 | 59.8973 | 1.15131 | 4.69228 | 0.504673 | 0.000346141 | 1.7307e-05 | 0 | 80 | 775.362ms | 2889 |
| simdjson (ondemand) | 2(Loss) | true | 3941.43 | 699.027 | 0.237492 | 0.246103 | 13477.1 | 1.39029 | 5.80305 | 0.844583 | 0.00071918 | 2.49165e-05 | 1.00515e-05 | 4890 | 790.458ms | 2889 |

----
### Twitter Small Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 5249.54 | 691.793 | 0.271604 | 0.0638219 | 9037.81 | 1.04868 | 4.0906 | 0.429097 | 0.000519568 | 2.37986e-05 | 1.10787e-05 | 2560 | 788.862ms | 3808 |
| simdjson (ondemand) | 2(Loss) | true | 4749.67 | 764.599 | 0.0657796 | 0.0978925 | 647.574 | 1.14441 | 4.78151 | 0.669905 | 0.00054388 | 3.05689e-05 | 6.15481e-06 | 2560 | 794.07ms | 3808 |

----
### Twitter Small Sparse Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 5486.51 | 661.913 | 0.155836 | 0.118832 | 85.1188 | 1.01551 | 4.03046 | 0.415441 | 0.000508797 | 1.96954e-05 | 0 | 80 | 786.934ms | 3808 |
| simdjson (ondemand) | 2(Loss) | true | 4862.48 | 746.86 | 0.252232 | 0.0271375 | 9084.89 | 1.11934 | 4.72479 | 0.657038 | 0.000546444 | 1.71309e-05 | 5.23158e-06 | 2560 | 793.615ms | 3808 |

----
### Update Center Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2409.65 | 1803.54 | 0.0892506 | 0.0147301 | 829.133 | 2.19126 | 8.3533 | 1.45337 | 0.000671357 | 4.86888e-05 | 2.67446e-05 | 320 | 906.399ms | 4557 |
| simdjson (ondemand) | 2(Loss) | true | 2245.75 | 1935.17 | 0.0461297 | 0.0542894 | 3896.78 | 2.34106 | 8.97981 | 1.5102 | 0.00061426 | 4.86005e-05 | 1.69182e-05 | 4890 | 913.873ms | 4557 |

----
### Update Center Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2851.5 | 1524.08 | 0.0926975 | 0.0639323 | 638.703 | 1.86737 | 7.19925 | 1.18345 | 0.000615811 | 3.90882e-05 | 1.37152e-05 | 320 | 901.712ms | 4557 |
| simdjson (ondemand) | 2(Loss) | true | 2448.72 | 1774.76 | 0.0736931 | 0.137637 | 2189.49 | 2.1562 | 8.4007 | 1.36098 | 0.000736161 | 1.76583e-05 | 3.25735e-06 | 1280 | 914.296ms | 4557 |

----
### Update Center Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2611.04 | 1940.19 | 0.1009 | 0.490425 | 613.189 | 2.01982 | 7.73814 | 1.29914 | 0.000641237 | 4.35335e-05 | 2.58848e-05 | 160 | 915.722ms | 5312 |
| simdjson (ondemand) | 2(Loss) | true | 2579.11 | 1964.21 | 0.0599703 | 0.0338593 | 3552.14 | 2.04068 | 7.84752 | 1.29518 | 0.000516299 | 3.98567e-05 | 1.37513e-05 | 2560 | 916.046ms | 5312 |

----
### Update Center Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3052.64 | 1659.52 | 0.117702 | 0.00616745 | 4883.62 | 1.73282 | 6.69936 | 1.05629 | 0.000569612 | 9.64797e-05 | 3.70623e-05 | 1280 | 916.492ms | 5312 |
| simdjson (ondemand) | 2(Loss) | true | 2814.15 | 1800.16 | 0.161391 | 0.00953111 | 41275 | 1.87382 | 7.35072 | 1.16717 | 0.000650416 | 4.61201e-05 | 2.12121e-05 | 4890 | 914.338ms | 5312 |

----
### Update Center Small Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1625.79 | 2673.09 | 0.0663153 | 0.0441709 | 502.777 | 3.2211 | 12.9868 | 2.25587 | 0.00122614 | 4.526e-05 | 1.09721e-05 | 160 | 987.966ms | 4557 |
| simdjson (ondemand) | 2(Loss) | true | 1096.13 | 3964.78 | 0.121821 | 0.00342875 | 14930.1 | 4.74753 | 20.8117 | 3.69805 | 0.0020751 | 4.11455e-05 | 9.94349e-06 | 640 | 1114.85ms | 4557 |

----
### Update Center Small Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1818.39 | 2389.97 | 0.119511 | 0.0123252 | 10442.7 | 2.8826 | 11.7762 | 1.97301 | 0.00118876 | 4.90317e-05 | 8.2291e-06 | 1280 | 982.807ms | 4557 |
| simdjson (ondemand) | 2(Loss) | true | 1141.92 | 3805.76 | 0.237861 | 0.00624015 | 26222.9 | 4.56909 | 20.2622 | 3.55497 | 0.00209911 | 3.36022e-05 | 3.42879e-06 | 320 | 1114.81ms | 4557 |

----
### Update Center Small Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1716.86 | 2950.68 | 0.106605 | 0.00452735 | 12665.1 | 3.04009 | 12.3163 | 2.11785 | 0.00102701 | 4.30923e-05 | 1.4119e-05 | 1280 | 1017.37ms | 5312 |
| simdjson (ondemand) | 2(Loss) | true | 1262.16 | 4013.7 | 0.0852411 | 0.0807517 | 3745.74 | 4.12606 | 18.0241 | 3.17583 | 0.00139072 | 4.23569e-05 | 1.11775e-05 | 320 | 1120.6ms | 5312 |

----
### Update Center Small Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1922.69 | 2634.81 | 0.0402342 | 0.0604709 | 5495.39 | 2.74237 | 11.2302 | 1.86578 | 0.00101245 | 3.9075e-05 | 1.10488e-05 | 4890 | 1011.15ms | 5312 |
| simdjson (ondemand) | 2(Loss) | true | 1320.29 | 3836.97 | 0.192817 | 0.00456109 | 17515.4 | 3.95002 | 17.5275 | 3.04801 | 0.00155309 | 2.11785e-05 | 3.52974e-06 | 320 | 1122.72ms | 5312 |

----
### Update Center Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 8071.77 | 538.406 | 0.131646 | 0.147209 | 80.3811 | 0.698744 | 2.56726 | 0.302831 | 0.000219443 | 2.05727e-05 | 2.74303e-06 | 160 | 773.702ms | 4557 |
| simdjson (ondemand) | 2(Loss) | true | 7386.44 | 588.361 | 0.19173 | 0.0275292 | 6222.67 | 0.749951 | 3.01339 | 0.352425 | 0.000223122 | 1.02766e-05 | 3.76957e-06 | 4890 | 774.516ms | 4557 |

----
### Update Center Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 8668.17 | 501.363 | 0.208022 | 0.317643 | 87.0188 | 0.655867 | 2.46719 | 0.278912 | 0.000219443 | 1.09721e-05 | 0 | 80 | 770.636ms | 4557 |
| simdjson (ondemand) | 2(Loss) | true | 7778.76 | 558.688 | 0.183803 | 0.03805 | 168.719 | 0.711918 | 2.9131 | 0.328506 | 0.000240015 | 6.85758e-06 | 1.37152e-06 | 160 | 772.685ms | 4557 |

----
### Update Center Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 8671.92 | 584.175 | 0.250694 | 0.0528089 | 85.7891 | 0.648593 | 2.57267 | 0.292922 | 0.000188253 | 9.41265e-06 | 0 | 40 | 775.043ms | 5312 |
| simdjson (ondemand) | 2(Loss) | true | 8120.11 | 623.873 | 0.0826448 | 0.202206 | 170.139 | 0.679168 | 2.77127 | 0.308923 | 0.000191783 | 1.02951e-05 | 1.76487e-06 | 640 | 777.577ms | 5312 |

----
### Update Center Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 8983.97 | 563.884 | 0.0674328 | 0.137629 | 92.5343 | 0.618841 | 2.48682 | 0.272402 | 0.000188253 | 5.00047e-06 | 1.47073e-06 | 640 | 775.883ms | 5312 |
| simdjson (ondemand) | 2(Loss) | true | 8599.44 | 589.098 | 0.0951216 | 0.125082 | 200.962 | 0.644966 | 2.68524 | 0.288404 | 0.000188841 | 1.70604e-05 | 5.58876e-06 | 640 | 774.604ms | 5312 |

----
### Update Center Small Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 6768.38 | 642.087 | 0.139029 | 0.20874 | 63.7517 | 0.826232 | 3.20759 | 0.421769 | 0.000219443 | 1.09721e-05 | 0 | 80 | 779.735ms | 4557 |
| simdjson (ondemand) | 2(Loss) | true | 6006.65 | 723.514 | 0.263946 | 0.0134351 | 17833.3 | 0.915029 | 3.60237 | 0.466316 | 0.000247086 | 1.07702e-05 | 4.53245e-06 | 4890 | 786.755ms | 4557 |

----
### Update Center Small Sparse Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 6897.82 | 630.038 | 0.10423 | 0.00839685 | 2108.77 | 0.798167 | 3.10753 | 0.39785 | 0.000230841 | 2.13609e-05 | 8.21227e-06 | 4890 | 778.345ms | 4557 |
| simdjson (ondemand) | 2(Loss) | true | 6479.28 | 670.737 | 0.24988 | 0.391684 | 224.728 | 0.862774 | 3.50208 | 0.442396 | 0.000219443 | 1.09721e-05 | 0 | 80 | 787.653ms | 4557 |

----
### Update Center Small Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 6888 | 735.47 | 0.288844 | 0.63879 | 22068 | 0.79647 | 3.12368 | 0.388554 | 0.000192834 | 1.72854e-05 | 7.04505e-06 | 4890 | 785.783ms | 5312 |
| simdjson (ondemand) | 2(Loss) | true | 6684.15 | 757.9 | 0.255018 | 0.328774 | 149.426 | 0.821037 | 3.29932 | 0.41058 | 0.000701242 | 1.88253e-05 | 4.70633e-06 | 40 | 791.272ms | 5312 |

----
### Update Center Small Sparse Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 7180.07 | 705.553 | 0.0710343 | 0.00398639 | 80.3796 | 0.762364 | 3.03784 | 0.368035 | 0.000188253 | 2.94145e-06 | 0 | 320 | 788.59ms | 5312 |
| simdjson (ondemand) | 2(Loss) | true | 7067.04 | 716.837 | 0.217357 | 0.309603 | 194.214 | 0.7734 | 3.2148 | 0.390625 | 0.00023061 | 1.64721e-05 | 7.05949e-06 | 80 | 793.591ms | 5312 |

----
### Amazon Cellphones Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Amazon%20Cellphones%20Test%20%28NDJSON%29.ndjson):

<p align="left"><a href="./graphs/Linux-Clang/Amazon%20Cellphones%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Amazon%20Cellphones%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 4779.74 | 55402.5 | 0.035449 | 0.0920974 | 493717 | 1.06763 | 4.4945 | 0.665577 | 0.00345631 | 2.22271e-06 | 1.00163e-06 | 1280 | 6283.69ms | 277673 |
| simdjson (ondemand) | 2(Loss) | true | 4276.56 | 61921.1 | 0.091177 | 0.167291 | 1.02e+06 | 1.20272 | 4.60635 | 0.752748 | 0.00303142 | 6.17858e-06 | 5.00814e-06 | 320 | 6953.24ms | 277673 |

----
### Large Amazon Cellphones Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Amazon%20Cellphones%20Test%20%28NDJSON%29.ndjson):

<p align="left"><a href="./graphs/Linux-Clang/Large%20Amazon%20Cellphones%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Large%20Amazon%20Cellphones%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3798.59 | 2.6483e+06 | 0.0760446 | 0.00431319 | 6.4892e+08 | 1.3366 | 4.49249 | 0.665575 | 0.0102972 | 0.0170178 | 0.000520871 | 160 | 8234.32ms | 10548466 |
| simdjson (ondemand) | 2(Loss) | true | 3733.96 | 2.69413e+06 | 0.101466 | 0.218062 | 1.19563e+09 | 1.37233 | 4.60278 | 0.752749 | 0.00872221 | 0.0170377 | 0.000725367 | 160 | 8404.94ms | 10548466 |

----
### Stream Formats Small Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Stream%20Formats%20Small%20Test%20%28NDJSON%29.ndjson):

<p align="left"><a href="./graphs/Linux-Clang/Stream%20Formats%20Small%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Stream%20Formats%20Small%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3643.6 | 4.18851e+06 | 0.116222 | 0.345852 | 9.4788e+08 | 1.39444 | 7.71833 | 0.915831 | 0.000929181 | 0.03084 | 0.00166619 | 40 | 6296.64ms | 16002592 |
| simdjson (ondemand) | 2(Loss) | true | 3345.27 | 4.56205e+06 | 0.142946 | 0.0429349 | 3.40213e+09 | 1.52613 | 8.31668 | 1.2255 | 0.00113479 | 0.036096 | 0.00140441 | 80 | 6872.82ms | 16002592 |

----
### Stream Formats Small Test (Comma-Separated) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Stream%20Formats%20Small%20Test%20%28Comma-Separated%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Stream%20Formats%20Small%20Test%20%28Comma-Separated%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Stream%20Formats%20Small%20Test%20%28Comma-Separated%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3717.19 | 4.10559e+06 | 0.201573 | 0.165102 | 2.73953e+09 | 1.37529 | 7.44961 | 1.22327 | 0.000822142 | 0.0362592 | 0.00126842 | 40 | 6189.32ms | 16002591 |
| simdjson (ondemand) | 2(Loss) | true | 1972.51 | 7.73696e+06 | 0.231625 | 0.086511 | 9.63459e+09 | 2.58406 | 12.4875 | 2.08518 | 0.00107204 | 0.0515975 | 0.0015259 | 30 | 5404.32ms | 16002591 |

----
### Stream Formats Large Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Stream%20Formats%20Large%20Test%20%28NDJSON%29.ndjson):

<p align="left"><a href="./graphs/Linux-Clang/Stream%20Formats%20Large%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Stream%20Formats%20Large%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 18910.9 | 816818 | 0.191931 | 0.213555 | 3.93241e+08 | 0.27014 | 1.31037 | 0.065436 | 8.03161e-05 | 0.0157079 | 0.000258284 | 160 | 5219.28ms | 16197086 |
| simdjson (ondemand) | 2(Loss) | true | 18773.9 | 822777 | 0.287205 | 0.0161348 | 8.93446e+08 | 0.271517 | 1.24973 | 0.0744628 | 9.81295e-05 | 0.0157191 | 0.000253967 | 160 | 5234.35ms | 16197086 |

----
### Stream Formats Large Test (Comma-Separated) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Stream%20Formats%20Large%20Test%20%28Comma-Separated%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Stream%20Formats%20Large%20Test%20%28Comma-Separated%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Stream%20Formats%20Large%20Test%20%28Comma-Separated%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 18972.4 | 814168 | 0.355443 | 0.100001 | 2.5124e+08 | 0.270378 | 1.30538 | 0.0704821 | 9.22265e-05 | 0.0157073 | 0.000136582 | 30 | 5210.51ms | 16197085 |
| simdjson (ondemand) | 2(Loss) | true | 17788.6 | 868352 | 0.467988 | 0.0547342 | 1.32115e+09 | 0.286511 | 1.31861 | 0.0887094 | 0.000109047 | 0.0157378 | 0.000164643 | 80 | 5511.66ms | 16197085 |

----
### Apache Builds Stream Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Stream%20Test%20%28NDJSON%29.ndjson):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Stream%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Stream%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1994.58 | 2.0139e+06 | 0.170547 | 0.148073 | 9.43748e+08 | 2.54457 | 11.6638 | 2.00102 | 0.0116493 | 0.0702332 | 0.000677166 | 80 | 8142.13ms | 4212000 |
| simdjson (ondemand) | 2(Loss) | true | 1524.48 | 2.63492e+06 | 0.143265 | 0.0907768 | 2.28e+09 | 3.33928 | 13.3994 | 2.39057 | 0.0120215 | 0.0692915 | 0.00184286 | 160 | 10002.3ms | 4212000 |

----
### Apache Builds Stream Test (Comma-Separated) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Stream%20Test%20%28Comma-Separated%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Stream%20Test%20%28Comma-Separated%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Stream%20Test%20%28Comma-Separated%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1880.3 | 2.1363e+06 | 0.1955 | 0.0076622 | 6.97716e+08 | 2.7114 | 12.5665 | 2.21679 | 0.0119118 | 0.0717631 | 0.000521362 | 40 | 8539.18ms | 4211999 |
| simdjson (ondemand) | 2(Loss) | true | 1345.53 | 2.98535e+06 | 0.145227 | 0.52103 | 1.50375e+09 | 3.79718 | 15.4712 | 2.82129 | 0.0122847 | 0.0699659 | 0.00110485 | 80 | 5411.85ms | 4211999 |

----
### Apache Builds Stream Reverse Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Stream%20Test%20%28NDJSON%29.ndjson):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Stream%20Reverse%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Stream%20Reverse%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1542.85 | 2.60353e+06 | 0.338591 | 0.0914815 | 2.3313e+09 | 3.30213 | 15.7451 | 2.77775 | 0.0120227 | 0.070381 | 0.000974897 | 30 | 9974.02ms | 4212000 |
| simdjson (ondemand) | 2(Loss) | true | 1346.11 | 2.98407e+06 | 0.245642 | 0.0900341 | 1.61193e+09 | 3.77445 | 16.4101 | 2.9516 | 0.0120059 | 0.0692817 | 0.00147972 | 30 | 5412.56ms | 4212000 |

----
### Apache Builds Stream Reverse Test (Comma-Separated) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Stream%20Test%20%28Comma-Separated%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Stream%20Reverse%20Test%20%28Comma-Separated%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Stream%20Reverse%20Test%20%28Comma-Separated%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1525.56 | 2.63304e+06 | 0.206975 | 0.0855506 | 1.18799e+09 | 3.33313 | 15.5527 | 2.91843 | 0.0121483 | 0.0718869 | 0.000854707 | 40 | 10057.2ms | 4211999 |
| simdjson (ondemand) | 2(Loss) | true | 1187.59 | 3.38236e+06 | 0.187375 | 0.124505 | 1.60666e+09 | 4.29287 | 18.4817 | 3.38228 | 0.0121198 | 0.0700685 | 0.00177191 | 40 | 6004.62ms | 4211999 |

----
### CitmCatalog Stream Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Stream%20Test%20%28NDJSON%29.ndjson):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Stream%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Stream%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1543.78 | 2.7954e+06 | 0.152113 | 0.0568045 | 1.44648e+09 | 3.28552 | 15.9749 | 2.54142 | 0.0102527 | 0.0820348 | 0.000643104 | 80 | 9371.98ms | 4525120 |
| simdjson (ondemand) | 2(Loss) | true | 1333.28 | 3.23674e+06 | 0.120315 | 0.217343 | 6.0662e+08 | 3.79263 | 16.9053 | 2.62211 | 0.0136232 | 0.0824172 | 0.000721108 | 40 | 5182.53ms | 4525120 |

----
### CitmCatalog Stream Test (Comma-Separated) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Stream%20Test%20%28Comma-Separated%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Stream%20Test%20%28Comma-Separated%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Stream%20Test%20%28Comma-Separated%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1374.22 | 3.14031e+06 | 0.118889 | 0.0261312 | 1.11512e+09 | 3.69858 | 18.1956 | 3.09575 | 0.0107865 | 0.0822401 | 0.00202217 | 80 | 5059.54ms | 4525119 |
| simdjson (ondemand) | 2(Loss) | true | 1012.74 | 4.26122e+06 | 0.134462 | 0.0363817 | 9.84894e+08 | 5.02969 | 21.4818 | 3.56097 | 0.0168099 | 0.0970581 | 0.00152196 | 30 | 6795.36ms | 4525119 |

----
### CitmCatalog Stream Reverse Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Stream%20Test%20%28NDJSON%29.ndjson):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Stream%20Reverse%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Stream%20Reverse%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 790.763 | 5.45737e+06 | 0.132281 | 0.160714 | 2.08461e+09 | 6.43582 | 31.7264 | 5.11649 | 0.0156643 | 0.0823776 | 0.00156976 | 40 | 8567.47ms | 4525120 |
| simdjson (ondemand) | 2(Loss) | true | 609.482 | 7.08059e+06 | 0.140184 | 0.0340162 | 2.9557e+09 | 8.33583 | 42.3437 | 8.08663 | 0.0246309 | 0.0825164 | 0.00255382 | 30 | 5131.4ms | 4525120 |

----
### CitmCatalog Stream Reverse Test (Comma-Separated) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Stream%20Test%20%28Comma-Separated%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Stream%20Reverse%20Test%20%28Comma-Separated%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Stream%20Reverse%20Test%20%28Comma-Separated%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 804.194 | 5.36623e+06 | 0.108474 | 0.0484002 | 1.35533e+09 | 6.31925 | 31.638 | 5.52934 | 0.015049 | 0.0825035 | 0.00156977 | 40 | 8419.11ms | 4525119 |
| simdjson (ondemand) | 2(Loss) | true | 531.357 | 8.12164e+06 | 0.0930604 | 0.261743 | 2.28495e+09 | 9.58684 | 46.9209 | 9.02563 | 0.0276856 | 0.09693 | 0.00266838 | 40 | 5852.96ms | 4525119 |

----
### Google Maps Response Stream Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Stream%20Test%20%28NDJSON%29.ndjson):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Stream%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Stream%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1308.62 | 3.06303e+06 | 0.0791119 | 0.204316 | 9.39519e+08 | 3.89551 | 17.2295 | 2.97364 | 0.0165137 | 0.0942166 | 0.00083314 | 160 | 10045.6ms | 4203059 |
| simdjson (ondemand) | 2(Loss) | true | 971.764 | 4.12482e+06 | 0.142483 | 0.0397758 | 1.38163e+09 | 5.23209 | 19.6192 | 3.43276 | 0.0259153 | 0.0943063 | 0.000897852 | 40 | 6444.61ms | 4203059 |

----
### Google Maps Response Stream Test (Comma-Separated) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Stream%20Test%20%28Comma-Separated%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Stream%20Test%20%28Comma-Separated%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Stream%20Test%20%28Comma-Separated%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1181.17 | 3.39355e+06 | 0.22836 | 0.106214 | 1.80164e+09 | 4.30941 | 19.3726 | 3.50934 | 0.0175897 | 0.0931719 | 0.00121236 | 30 | 5353.01ms | 4203058 |
| simdjson (ondemand) | 2(Loss) | true | 806.469 | 4.97025e+06 | 0.129468 | 0.0745144 | 3.31262e+09 | 6.31214 | 23.904 | 4.31547 | 0.0278962 | 0.107779 | 0.0017014 | 80 | 7707.81ms | 4203058 |

----
### Google Maps Response Stream Reverse Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Stream%20Test%20%28NDJSON%29.ndjson):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Stream%20Reverse%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Stream%20Reverse%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 818.022 | 4.90005e+06 | 0.424019 | 0.566429 | 1.72676e+10 | 6.23893 | 27.9432 | 4.85082 | 0.0219724 | 0.0931146 | 0.0122451 | 40 | 7551.44ms | 4203059 |
| simdjson (ondemand) | 2(Loss) | true | 746.161 | 5.37196e+06 | 0.120451 | 0.165105 | 1.67474e+09 | 6.81377 | 27.7277 | 5.02441 | 0.0294236 | 0.0943041 | 0.00153582 | 40 | 8323.71ms | 4203059 |

----
### Google Maps Response Stream Reverse Test (Comma-Separated) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Stream%20Test%20%28Comma-Separated%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Stream%20Reverse%20Test%20%28Comma-Separated%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Stream%20Reverse%20Test%20%28Comma-Separated%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 780.127 | 5.13807e+06 | 0.19083 | 0.176559 | 2.88412e+09 | 6.54811 | 30.0844 | 5.38582 | 0.0227603 | 0.0934195 | 0.00135004 | 30 | 7999.96ms | 4203058 |
| simdjson (ondemand) | 2(Loss) | true | 649.23 | 6.174e+06 | 0.129893 | 0.0403753 | 2.57255e+09 | 7.90347 | 32.0118 | 5.90704 | 0.0309745 | 0.107876 | 0.00561056 | 40 | 9580.78ms | 4203058 |

----
### Instruments Stream Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Stream%20Test%20%28NDJSON%29.ndjson):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Stream%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Stream%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2123.08 | 1.88549e+06 | 0.124189 | 0.0340353 | 4.38631e+08 | 2.39429 | 14.0282 | 2.46665 | 0.000350599 | 0.0830753 | 0.000277639 | 80 | 6098.93ms | 4197496 |
| simdjson (ondemand) | 2(Loss) | true | 1493.62 | 2.6801e+06 | 0.11159 | 0.222152 | 3.57774e+08 | 3.40471 | 17.9582 | 2.67832 | 0.00329951 | 0.0824308 | 0.00272123 | 40 | 8607ms | 4197496 |

----
### Instruments Stream Test (Comma-Separated) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Stream%20Test%20%28Comma-Separated%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Stream%20Test%20%28Comma-Separated%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Stream%20Test%20%28Comma-Separated%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1843.27 | 2.17171e+06 | 0.199602 | 0.0147724 | 5.63709e+08 | 2.76896 | 16.2496 | 3.00138 | 0.000602447 | 0.0852425 | 0.000776503 | 30 | 6997.8ms | 4197495 |
| simdjson (ondemand) | 2(Loss) | true | 1125.33 | 3.55721e+06 | 0.1758 | 0.127555 | 1.56428e+09 | 4.51285 | 22.6927 | 3.66325 | 0.00351197 | 0.102529 | 0.00216735 | 40 | 5463.23ms | 4197495 |

----
### Instruments Stream Reverse Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Stream%20Test%20%28NDJSON%29.ndjson):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Stream%20Reverse%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Stream%20Reverse%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1074.72 | 3.72472e+06 | 0.158821 | 0.0124723 | 1.04985e+09 | 4.72997 | 26.1736 | 4.76586 | 0.000620624 | 0.0833464 | 0.000802701 | 30 | 5717.9ms | 4197496 |
| simdjson (ondemand) | 2(Loss) | true | 816.66 | 4.90173e+06 | 0.107129 | 0.406028 | 2.206e+09 | 6.22837 | 33.0016 | 5.28924 | 0.00492001 | 0.0827181 | 0.00122036 | 80 | 7510.12ms | 4197496 |

----
### Instruments Stream Reverse Test (Comma-Separated) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Stream%20Test%20%28Comma-Separated%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Stream%20Reverse%20Test%20%28Comma-Separated%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Stream%20Reverse%20Test%20%28Comma-Separated%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1035.89 | 3.86436e+06 | 0.137845 | 0.329148 | 8.51251e+08 | 4.91043 | 25.9257 | 5.13868 | 0.000695153 | 0.0857122 | 0.00217204 | 30 | 5908.16ms | 4197495 |
| simdjson (ondemand) | 2(Loss) | true | 694.09 | 5.76733e+06 | 0.0954237 | 0.34272 | 2.42299e+09 | 7.34387 | 37.7361 | 6.27418 | 0.00511986 | 0.102788 | 0.00424283 | 80 | 8839.52ms | 4197495 |

----
### Semantic Scholar Stream Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Stream%20Test%20%28NDJSON%29.ndjson):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Stream%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Stream%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1884.82 | 4.3455e+06 | 0.177721 | 0.173473 | 1.78928e+09 | 2.71594 | 9.38163 | 1.53514 | 0.0216192 | 0.0632649 | 0.00716087 | 30 | 8529.43ms | 8588349 |
| simdjson (ondemand) | 2(Loss) | true | 1729.68 | 4.73525e+06 | 0.168233 | 0.144026 | 5.07687e+09 | 2.94736 | 9.6742 | 1.63086 | 0.0230413 | 0.0637077 | 0.00794468 | 80 | 9066.64ms | 8588349 |

----
### Semantic Scholar Stream Test (Comma-Separated) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Stream%20Test%20%28Comma-Separated%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Stream%20Test%20%28Comma-Separated%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Stream%20Test%20%28Comma-Separated%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1787.54 | 4.58199e+06 | 0.167484 | 0.351176 | 2.35567e+09 | 2.87129 | 10.0367 | 1.69694 | 0.0224258 | 0.0632457 | 0.00617623 | 40 | 8913.69ms | 8588348 |
| simdjson (ondemand) | 2(Loss) | true | 1537.12 | 5.32846e+06 | 0.230403 | 0.1333 | 4.52169e+09 | 3.32139 | 11.0014 | 1.90669 | 0.0252831 | 0.0618964 | 0.00748974 | 30 | 9984.76ms | 8588348 |

----
### Semantic Scholar Stream Reverse Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Stream%20Test%20%28NDJSON%29.ndjson):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Stream%20Reverse%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Stream%20Reverse%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1075.9 | 7.61272e+06 | 0.164415 | 0.287615 | 4.69983e+09 | 4.78018 | 16.5178 | 2.74214 | 0.028317 | 0.063569 | 0.0158101 | 30 | 6273.85ms | 8588349 |
| simdjson (ondemand) | 2(Loss) | true | 582.249 | 1.4067e+07 | 0.135489 | 0.0650193 | 1.08976e+10 | 8.75335 | 27.8923 | 5.05063 | 0.0759105 | 0.0637719 | 0.0171588 | 30 | 10783.7ms | 8588349 |

----
### Semantic Scholar Stream Reverse Test (Comma-Separated) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Stream%20Test%20%28Comma-Separated%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Stream%20Reverse%20Test%20%28Comma-Separated%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Stream%20Reverse%20Test%20%28Comma-Separated%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1080.78 | 7.5783e+06 | 0.187906 | 0.224522 | 6.08339e+09 | 4.72517 | 16.492 | 2.86067 | 0.0281561 | 0.0634245 | 0.00902244 | 30 | 6228.9ms | 8588348 |
| simdjson (ondemand) | 2(Loss) | true | 559.6 | 1.46363e+07 | 0.171861 | 0.200768 | 2.53092e+10 | 9.13934 | 29.219 | 5.32632 | 0.078538 | 0.0619135 | 0.0111373 | 40 | 11230.6ms | 8588348 |

----
### Twitter Stream Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Stream%20Test%20%28NDJSON%29.ndjson):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Stream%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Stream%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2887.15 | 1.38703e+06 | 0.114691 | 0.0865468 | 8.09798e+08 | 1.76115 | 6.2353 | 0.926334 | 0.0110123 | 0.0434583 | 0.000482395 | 320 | 9735.24ms | 4199076 |
| simdjson (ondemand) | 2(Loss) | true | 2590.3 | 1.54598e+06 | 0.178122 | 0.0916218 | 6.0664e+08 | 1.97635 | 6.84444 | 1.00419 | 0.0115135 | 0.0425597 | 0.000523574 | 80 | 5301.39ms | 4199076 |

----
### Twitter Stream Test (Comma-Separated) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Stream%20Test%20%28Comma-Separated%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Stream%20Test%20%28Comma-Separated%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Stream%20Test%20%28Comma-Separated%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2624.96 | 1.52557e+06 | 0.255668 | 0.0532927 | 6.08521e+08 | 1.92838 | 7.17754 | 1.161 | 0.0112987 | 0.0435072 | 0.000326941 | 40 | 5207.95ms | 4199075 |
| simdjson (ondemand) | 2(Loss) | true | 2065.06 | 1.93919e+06 | 0.188854 | 0.0990646 | 1.07296e+09 | 2.46162 | 8.71055 | 1.39083 | 0.013037 | 0.0428786 | 0.000568932 | 80 | 6516.23ms | 4199075 |

----
### Twitter Stream Reverse Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Stream%20Test%20%28NDJSON%29.ndjson):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Stream%20Reverse%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Stream%20Reverse%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1063 | 3.76722e+06 | 0.142806 | 0.0151013 | 2.31539e+09 | 4.80268 | 18.84 | 2.9473 | 0.0164635 | 0.0449519 | 0.00117149 | 80 | 5897.48ms | 4199076 |
| simdjson (ondemand) | 2(Loss) | true | 433.653 | 9.23446e+06 | 0.142145 | 0.0797936 | 5.16901e+09 | 11.7139 | 48.342 | 9.02867 | 0.0624282 | 0.0432693 | 0.00288528 | 30 | 6585.43ms | 4199076 |

----
### Twitter Stream Reverse Test (Comma-Separated) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Stream%20Test%20%28Comma-Separated%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Stream%20Reverse%20Test%20%28Comma-Separated%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Stream%20Reverse%20Test%20%28Comma-Separated%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1077.64 | 3.71604e+06 | 0.145876 | 0.321163 | 1.17541e+09 | 4.74456 | 18.8099 | 3.12253 | 0.0166674 | 0.0450783 | 0.000918405 | 40 | 5834.13ms | 4199075 |
| simdjson (ondemand) | 2(Loss) | true | 416.746 | 9.60909e+06 | 0.14117 | 0.117165 | 7.3605e+09 | 12.1789 | 50.2083 | 9.41532 | 0.0642186 | 0.0434685 | 0.00175667 | 40 | 6843.34ms | 4199075 |

----
### Update Center Stream Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Stream%20Test%20%28NDJSON%29.ndjson):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Stream%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Stream%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1325.48 | 3.3681e+06 | 0.152168 | 0.235416 | 2.10138e+09 | 3.8596 | 12.806 | 2.2647 | 0.0302164 | 0.0696494 | 0.00603473 | 80 | 6075.06ms | 4681224 |
| simdjson (ondemand) | 2(Loss) | true | 1163.76 | 3.83615e+06 | 0.163464 | 0.0517431 | 1.17965e+09 | 4.40841 | 14.3462 | 2.52881 | 0.0322167 | 0.0676912 | 0.00134046 | 30 | 6827.56ms | 4681224 |

----
### Update Center Stream Test (Comma-Separated) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Stream%20Test%20%28Comma-Separated%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Stream%20Test%20%28Comma-Separated%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Stream%20Test%20%28Comma-Separated%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1272.78 | 3.50756e+06 | 0.200114 | 0.384209 | 1.97072e+09 | 4.02348 | 13.7406 | 2.49584 | 0.0315486 | 0.0697122 | 0.000884229 | 40 | 6324.33ms | 4681223 |
| simdjson (ondemand) | 2(Loss) | true | 1021.48 | 4.37047e+06 | 0.242156 | 0.0355481 | 3.36021e+09 | 4.97606 | 16.2569 | 2.92102 | 0.0365628 | 0.0691223 | 0.00125936 | 30 | 7606.58ms | 4681223 |

----
### Update Center Stream Reverse Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Stream%20Test%20%28NDJSON%29.ndjson):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Stream%20Reverse%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Stream%20Reverse%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 860.7 | 5.1869e+06 | 0.117756 | 0.450488 | 1.49224e+09 | 5.95272 | 21.921 | 3.94267 | 0.0333981 | 0.0697346 | 0.00218551 | 40 | 8893.18ms | 4681224 |
| simdjson (ondemand) | 2(Loss) | true | 470.712 | 9.48428e+06 | 0.138994 | 0.287097 | 6.95124e+09 | 10.7948 | 34.3414 | 6.13126 | 0.0943786 | 0.0679017 | 0.00546451 | 40 | 7135.52ms | 4681224 |

----
### Update Center Stream Reverse Test (Comma-Separated) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Stream%20Test%20%28Comma-Separated%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Stream%20Reverse%20Test%20%28Comma-Separated%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Stream%20Reverse%20Test%20%28Comma-Separated%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 854.598 | 5.22393e+06 | 0.212516 | 0.732002 | 3.69743e+09 | 5.98298 | 21.8647 | 4.11016 | 0.0325264 | 0.0699392 | 0.00202676 | 30 | 8908.14ms | 4681223 |
| simdjson (ondemand) | 2(Loss) | true | 452.629 | 9.86318e+06 | 0.171894 | 0.110562 | 8.62335e+09 | 11.2967 | 36.252 | 6.5234 | 0.098927 | 0.069499 | 0.00545105 | 30 | 7422.89ms | 4681223 |
