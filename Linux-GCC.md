# Json-Performance: Generic Parsing & Streaming vs simdjson On Demand
Just a bit of performance profiling of some JSON libraries (compiled and run on Linux 7.0.0-56-generic using the GCC 16.2.1 compiler).  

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

<p align="left"><a href="./graphs/Linux-GCC/Bool%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Bool%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 716.022 | 636282 | 0.0870393 | 0.122651 | 1.22685e+07 | 7.18303 | 29.9103 | 4.93067 | 0.054491 | 0.371349 | 0.00282889 | 40 | 8265.73ms | 477723 |
| simdjson (ondemand) | 2(Loss) | true | 562.733 | 809607 | 0.108964 | 0.251604 | 2.49037e+08 | 9.08253 | 44.0285 | 8.53585 | 0.0546411 | 0.371324 | 0.00717811 | 320 | 5159.09ms | 477723 |

----
### Double Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Double%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Double%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 708.922 | 1.91979e+06 | 0.132415 | 0.065691 | 1.93867e+08 | 7.23996 | 28.0717 | 5.73977 | 0.0682515 | 0.14917 | 0.00856665 | 30 | 5998.65ms | 1427089 |
| simdjson (ondemand) | 2(Loss) | true | 500.049 | 2.72169e+06 | 0.108264 | 0.118067 | 1.38921e+09 | 10.2043 | 38.5735 | 7.62852 | 0.098769 | 0.149221 | 0.00975045 | 160 | 8449.13ms | 1427089 |

----
### Int64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Int64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Int64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 495.159 | 966172 | 0.062374 | 0.136872 | 1.16216e+08 | 10.3128 | 41.9162 | 7.46548 | 0.107986 | 0.385647 | 0.00785406 | 320 | 6136.95ms | 501648 |
| simdjson (ondemand) | 2(Loss) | true | 311.03 | 1.53814e+06 | 0.0433249 | 0.00232124 | 1.42108e+08 | 16.5054 | 65.5051 | 12.9362 | 0.106446 | 0.383637 | 0.0103485 | 320 | 9748ms | 501648 |

----
### String Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/String%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/String%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1739.59 | 3.35899e+06 | 0.281684 | 0.582207 | 2.68572e+09 | 2.94034 | 9.52707 | 1.78773 | 0.0278629 | 0.113063 | 0.0152419 | 30 | 5130.6ms | 6127099 |
| simdjson (ondemand) | 2(Loss) | true | 1486.39 | 3.93117e+06 | 0.292593 | 0.273536 | 1.05843e+10 | 3.39029 | 12.0999 | 2.0622 | 0.0261326 | 0.113193 | 0.0206724 | 80 | 5887.32ms | 6127099 |

----
### String Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/String%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/String%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3280.63 | 1.78114e+06 | 0.230714 | 0.374919 | 2.70186e+09 | 1.54528 | 4.60815 | 0.645132 | 0.0177777 | 0.0759488 | 0.0128177 | 160 | 5594.83ms | 6127099 |
| simdjson (ondemand) | 2(Loss) | true | 2001.41 | 2.91956e+06 | 0.456176 | 0.254483 | 1.41903e+10 | 2.52423 | 8.59701 | 1.29302 | 0.0173792 | 0.105378 | 0.0200939 | 80 | 9079.49ms | 6127099 |

----
### Uint64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Uint64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Uint64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 487.86 | 981262 | 0.620268 | 0.118324 | 2.96359e+09 | 10.3946 | 41.2758 | 7.266 | 0.106351 | 0.425292 | 0.00927199 | 80 | 6236.77ms | 501973 |
| simdjson (ondemand) | 2(Loss) | true | 301.765 | 1.5864e+06 | 0.28771 | 0.444453 | 6.66628e+09 | 16.877 | 65.275 | 13.1492 | 0.105928 | 0.419186 | 0.0143122 | 320 | 10080.4ms | 501973 |

----
### Apache Builds Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1483.86 | 60833.2 | 0.0811428 | 0.271607 | 1.19149e+07 | 3.41009 | 14.6423 | 2.68237 | 0.0110202 | 7.62531e-05 | 4.64748e-05 | 4890 | 7003.06ms | 94653 |
| simdjson (ondemand) | 2(Loss) | true | 1208.44 | 74698.2 | 0.0317693 | 0.256151 | 2.75387e+06 | 4.1956 | 15.9055 | 3.15888 | 0.0163051 | 6.5254e-05 | 3.86127e-05 | 4890 | 8212.61ms | 94653 |

----
### Apache Builds Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2169.76 | 41602.8 | 0.0539334 | 0.216261 | 322212 | 2.3495 | 10.8391 | 1.83243 | 0.00642348 | 1.05979e-05 | 6.75163e-06 | 640 | 6167.44ms | 94653 |
| simdjson (ondemand) | 2(Loss) | true | 1608.36 | 56124.2 | 0.0178456 | 0.0210264 | 490539 | 3.16638 | 12.1324 | 2.3173 | 0.0130071 | 2.36641e-05 | 1.23992e-05 | 4890 | 7660.94ms | 94653 |

----
### Apache Builds Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1877.09 | 63302.9 | 0.0300511 | 0.0922288 | 463209 | 2.70674 | 11.9607 | 2.11878 | 0.00840401 | 3.06175e-05 | 2.10491e-05 | 1280 | 7081.86ms | 124597 |
| simdjson (ondemand) | 2(Loss) | true | 1593.51 | 74568 | 0.0493203 | 0.0189305 | 432818 | 3.23118 | 12.3943 | 2.41097 | 0.0124474 | 4.70015e-05 | 2.87427e-05 | 320 | 8243.72ms | 124597 |

----
### Apache Builds Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2661.94 | 44638.5 | 0.0442707 | 0.0419902 | 249939 | 1.90893 | 9.05343 | 1.46946 | 0.00569349 | 5.93162e-06 | 2.947e-06 | 640 | 6465.91ms | 124597 |
| simdjson (ondemand) | 2(Loss) | true | 2081.54 | 57085.1 | 0.0389825 | 0.304122 | 633863 | 2.45575 | 9.53428 | 1.77287 | 0.00975554 | 1.05716e-05 | 5.0099e-06 | 1280 | 7753.24ms | 124597 |

----
### Apache Builds Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1056.86 | 85412 | 0.0479929 | 0.00415009 | 2.15081e+06 | 4.82916 | 20.5338 | 3.73214 | 0.0187839 | 5.89571e-05 | 2.803e-05 | 1280 | 9290.87ms | 94653 |
| simdjson (ondemand) | 2(Loss) | true | 707.908 | 127514 | 0.0799682 | 0.228725 | 3.32736e+06 | 7.17681 | 34.1168 | 7.10125 | 0.0168431 | 3.21239e-05 | 2.05025e-05 | 320 | 6918.15ms | 94653 |

----
### Apache Builds Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1442.17 | 62591.9 | 0.0291256 | 0.245713 | 850794 | 3.53633 | 16.7347 | 2.88289 | 0.00896176 | 4.17479e-05 | 2.65773e-05 | 2560 | 8286.38ms | 94653 |
| simdjson (ondemand) | 2(Loss) | true | 808.671 | 111625 | 0.0799736 | 0.248161 | 2.55017e+06 | 6.30078 | 30.3647 | 6.26374 | 0.0207063 | 4.28209e-05 | 1.71019e-05 | 320 | 6731.47ms | 94653 |

----
### Apache Builds Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1442.79 | 82357.5 | 0.128158 | 0.00292939 | 891223 | 3.56042 | 16.2906 | 2.88321 | 0.00978976 | 4.31391e-05 | 2.75889e-05 | 80 | 9059.89ms | 124597 |
| simdjson (ondemand) | 2(Loss) | true | 938.247 | 126646 | 0.0614703 | 0.00504458 | 3.87875e+06 | 5.43418 | 25.9542 | 5.35011 | 0.0128871 | 8.10112e-05 | 3.93142e-05 | 640 | 6888.49ms | 124597 |

----
### Apache Builds Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1862.5 | 63798.6 | 0.102195 | 0.176201 | 1.08824e+07 | 2.73467 | 13.4051 | 2.23819 | 0.00690356 | 4.71896e-05 | 2.95296e-05 | 2560 | 8438.65ms | 124597 |
| simdjson (ondemand) | 2(Loss) | true | 1074.86 | 110549 | 0.0927966 | 0.131256 | 841912 | 4.78144 | 23.111 | 4.71502 | 0.0152716 | 1.89611e-05 | 9.73137e-06 | 80 | 6612.32ms | 124597 |

----
### Apache Builds Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2502.02 | 36078.1 | 0.0359544 | 0.0733887 | 430754 | 2.03926 | 9.31507 | 1.54996 | 0.00503862 | 1.26738e-05 | 7.44908e-06 | 2560 | 4357.08ms | 94653 |
| simdjson (ondemand) | 2(Loss) | true | 1770.16 | 50994.4 | 0.0384543 | 0.123186 | 984410 | 2.87992 | 10.5927 | 2.00802 | 0.0140668 | 2.59707e-05 | 1.87403e-05 | 2560 | 5836.29ms | 94653 |

----
### Apache Builds Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3314.08 | 27237.8 | 0.106709 | 0.0131269 | 135166 | 1.55444 | 7.47136 | 1.12413 | 0.0041905 | 1.33382e-05 | 2.44313e-06 | 160 | 3991.17ms | 94653 |
| simdjson (ondemand) | 2(Loss) | true | 2181.83 | 41372.6 | 0.0247935 | 0.148946 | 514531 | 2.33474 | 8.77821 | 1.58905 | 0.00987389 | 1.69557e-05 | 1.1777e-05 | 4890 | 5381.95ms | 94653 |

----
### Apache Builds Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3279.86 | 36228.7 | 0.134302 | 0.0425504 | 1.15766e+07 | 1.55609 | 7.3866 | 1.19425 | 0.00306357 | 2.18225e-05 | 1.29103e-05 | 4890 | 4365.27ms | 124597 |
| simdjson (ondemand) | 2(Loss) | true | 2486.85 | 47781.3 | 0.0844744 | 0.110773 | 130334 | 2.07285 | 8.11045 | 1.48314 | 0.00775641 | 5.91908e-06 | 3.31067e-06 | 80 | 5582.66ms | 124597 |

----
### Apache Builds Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 4166.23 | 28521 | 0.0424383 | 0.110658 | 375047 | 1.22097 | 5.9856 | 0.870962 | 0.00259752 | 1.38697e-05 | 8.0635e-06 | 2560 | 4109.63ms | 124597 |
| simdjson (ondemand) | 2(Loss) | true | 2943.32 | 40371 | 0.0692005 | 0.167798 | 3.81652e+06 | 1.73204 | 6.7344 | 1.1654 | 0.00729549 | 7.76655e-06 | 3.36627e-06 | 4890 | 5310.23ms | 124597 |

----
### Apache Builds Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1942.86 | 46461.4 | 0.0497638 | 0.243639 | 2.61408e+06 | 2.61883 | 12.3199 | 2.14624 | 0.006703 | 2.40811e-05 | 1.25893e-05 | 4890 | 5399.24ms | 94653 |
| simdjson (ondemand) | 2(Loss) | true | 1581.63 | 57072.8 | 0.050166 | 0.179468 | 1.04927e+06 | 3.22188 | 13.1598 | 2.52504 | 0.0116453 | 2.01146e-05 | 1.29585e-05 | 1280 | 6451.91ms | 94653 |

----
### Apache Builds Sparse Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2369.78 | 38091.3 | 0.0547937 | 0.0350702 | 2.13021e+06 | 2.14433 | 10.4805 | 1.72149 | 0.00586493 | 1.27276e-05 | 7.71519e-06 | 4890 | 5048.49ms | 94653 |
| simdjson (ondemand) | 2(Loss) | true | 1858.57 | 48568.5 | 0.0880148 | 0.040863 | 1.1695e+06 | 2.74775 | 11.3545 | 2.10787 | 0.010542 | 1.67223e-05 | 1.13078e-05 | 640 | 6110.81ms | 94653 |

----
### Apache Builds Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2485.57 | 47805.9 | 0.0506657 | 0.0933597 | 750935 | 2.04239 | 9.8029 | 1.64885 | 0.0050385 | 1.42898e-05 | 7.86912e-06 | 1280 | 5526.28ms | 124597 |
| simdjson (ondemand) | 2(Loss) | true | 2093.34 | 56763.4 | 0.0694962 | 0.117842 | 995954 | 2.42802 | 10.0471 | 1.87597 | 0.00817608 | 1.89611e-05 | 1.23272e-05 | 640 | 6438.96ms | 124597 |

----
### Apache Builds Sparse Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3016.72 | 39388.8 | 0.0523232 | 0.111891 | 543680 | 1.69226 | 8.4046 | 1.32593 | 0.00473453 | 1.64719e-05 | 1.10669e-05 | 1280 | 5201.57ms | 124597 |
| simdjson (ondemand) | 2(Loss) | true | 2494.89 | 47627.2 | 0.0501968 | 0.19192 | 731598 | 2.04914 | 8.67562 | 1.55929 | 0.00738466 | 1.68355e-05 | 1.1788e-05 | 1280 | 6072.26ms | 124597 |

----
### Canada Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 947.551 | 2.26557e+06 | 1.0288 | 0.0205128 | 8.69242e+10 | 5.35134 | 24.9019 | 4.50143 | 0.0136876 | 0.116286 | 0.00104702 | 160 | 7050.45ms | 2251027 |
| simdjson (ondemand) | 2(Loss) | true | 849.77 | 2.52627e+06 | 0.747067 | 0.338374 | 5.69899e+10 | 5.95838 | 28.6607 | 5.12862 | 0.0143134 | 0.116678 | 0.00118073 | 160 | 7871.17ms | 2251027 |

----
### Canada Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1167.85 | 1.8382e+06 | 0.952682 | 0.577476 | 4.90685e+10 | 4.35189 | 20.0233 | 3.34974 | 0.012435 | 0.0877182 | 0.000915821 | 160 | 6974.25ms | 2251027 |
| simdjson (ondemand) | 2(Loss) | true | 991.807 | 2.16448e+06 | 1.47329 | 0.498044 | 8.13531e+10 | 5.11167 | 23.7811 | 3.97651 | 0.0130595 | 0.0881763 | 0.00123746 | 80 | 7932.23ms | 2251027 |

----
### Canada Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2141 | 2.39341e+06 | 0.944439 | 0.207493 | 8.17529e+10 | 2.3666 | 11.1245 | 1.92884 | 0.00593981 | 0.0680996 | 0.000937284 | 160 | 7437.19ms | 5373214 |
| simdjson (ondemand) | 2(Loss) | true | 1893.03 | 2.70692e+06 | 0.814218 | 0.369036 | 7.77236e+10 | 2.68576 | 12.7531 | 2.18148 | 0.00618381 | 0.0679943 | 0.00105957 | 160 | 8455.62ms | 5373214 |

----
### Canada Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2566.35 | 1.99672e+06 | 1.04237 | 0.3659 | 6.93103e+10 | 1.98245 | 9.07994 | 1.44606 | 0.00544468 | 0.0560894 | 0.000967168 | 160 | 7446.16ms | 5373214 |
| simdjson (ondemand) | 2(Loss) | true | 2338.34 | 2.19143e+06 | 0.0868235 | 1.00391 | 5.79226e+08 | 2.17626 | 10.7083 | 1.6987 | 0.00570358 | 0.0558404 | 0.001236 | 160 | 8139.43ms | 5373214 |

----
### Canada Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 925.102 | 2.32055e+06 | 0.23189 | 0.220434 | 1.15826e+09 | 5.49799 | 27.5762 | 5.09595 | 0.0135908 | 0.166834 | 0.00147681 | 40 | 7222.28ms | 2251027 |
| simdjson (ondemand) | 2(Loss) | true | 796.815 | 2.69416e+06 | 0.188744 | 0.191209 | 1.03432e+09 | 6.3566 | 32.6712 | 6.01973 | 0.0142998 | 0.191727 | 0.00193406 | 40 | 8410.65ms | 2251027 |

----
### Canada Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1101.42 | 1.94907e+06 | 0.116524 | 0.631491 | 8.25289e+08 | 4.59773 | 22.6969 | 3.94388 | 0.012473 | 0.137746 | 0.00137249 | 160 | 7353.94ms | 2251027 |
| simdjson (ondemand) | 2(Loss) | true | 933.118 | 2.30062e+06 | 0.0983312 | 0.011337 | 8.18824e+08 | 5.43911 | 27.7905 | 4.86738 | 0.01313 | 0.162641 | 0.00189316 | 160 | 8429.28ms | 2251027 |

----
### Canada Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2011.7 | 2.54724e+06 | 0.275201 | 0.100115 | 1.96562e+09 | 2.52053 | 12.245 | 2.17787 | 0.00601715 | 0.107446 | 0.00150109 | 40 | 7944.72ms | 5373214 |
| simdjson (ondemand) | 2(Loss) | true | 1725.46 | 2.96982e+06 | 0.226567 | 0.160969 | 3.62195e+09 | 2.93939 | 14.4334 | 2.55505 | 0.00622664 | 0.127065 | 0.00121894 | 80 | 9254.39ms | 5373214 |

----
### Canada Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2370.16 | 2.16201e+06 | 0.456355 | 0.270783 | 2.92039e+09 | 2.1387 | 10.2 | 1.69493 | 0.0054955 | 0.0952554 | 0.00114223 | 30 | 7929.52ms | 5373214 |
| simdjson (ondemand) | 2(Loss) | true | 1974.03 | 2.59585e+06 | 0.2641 | 0.297769 | 1.88e+09 | 2.57269 | 12.389 | 2.0722 | 0.00571635 | 0.114684 | 0.00124432 | 40 | 9259.47ms | 5373214 |

----
### Canada Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 9565.97 | 224415 | 0.0881556 | 0.506074 | 5.00971e+07 | 0.53382 | 2.98988 | 0.373888 | 0.00150734 | 0.0499302 | 0.000162167 | 1280 | 5970.52ms | 2251027 |
| simdjson (ondemand) | 2(Loss) | true | 7796.86 | 275335 | 0.103332 | 0.272277 | 1.0361e+08 | 0.653189 | 3.48612 | 0.393454 | 0.00156424 | 0.0497402 | 0.000182356 | 1280 | 7224.99ms | 2251027 |

----
### Canada Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 9590.7 | 223836 | 0.189068 | 0.235772 | 1.14624e+08 | 0.533211 | 2.98982 | 0.373872 | 0.00152808 | 0.0498861 | 0.000146422 | 640 | 5927.7ms | 2251027 |
| simdjson (ondemand) | 2(Loss) | true | 7744.16 | 277208 | 0.195462 | 0.43881 | 1.87895e+08 | 0.653028 | 3.48605 | 0.393438 | 0.00155574 | 0.0496835 | 0.000181674 | 640 | 7233.66ms | 2251027 |

----
### Canada Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 13349.5 | 383857 | 0.156537 | 0.0937865 | 2.31073e+08 | 0.382657 | 1.87093 | 0.178392 | 0.000794012 | 0.0391717 | 0.000144091 | 640 | 5000.67ms | 5373214 |
| simdjson (ondemand) | 2(Loss) | true | 10832.6 | 473044 | 0.173043 | 0.0721003 | 4.28835e+08 | 0.47082 | 2.20693 | 0.197937 | 0.0009199 | 0.0392459 | 0.000207266 | 640 | 6150.29ms | 5373214 |

----
### Canada Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 13330.6 | 384402 | 0.178518 | 0.194927 | 3.0138e+08 | 0.38341 | 1.8709 | 0.178385 | 0.000793039 | 0.0391435 | 0.000157411 | 640 | 10056.3ms | 5373214 |
| simdjson (ondemand) | 2(Loss) | true | 10783.5 | 475198 | 0.367758 | 0.102776 | 2.44322e+08 | 0.470279 | 2.2069 | 0.19793 | 0.000921999 | 0.0392276 | 0.000168875 | 80 | 6160.03ms | 5373214 |

----
### Canada Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 6925.44 | 309980 | 0.127901 | 0.155685 | 2.01199e+08 | 0.739283 | 4.32679 | 0.67098 | 0.00150127 | 0.074834 | 0.000211842 | 1280 | 8166.18ms | 2251027 |
| simdjson (ondemand) | 2(Loss) | true | 5949.84 | 360808 | 0.192738 | 0.322075 | 3.09503e+08 | 0.854973 | 4.82299 | 0.690532 | 0.00155696 | 0.0735564 | 0.000270091 | 640 | 9384.21ms | 2251027 |

----
### Canada Sparse Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 6808.18 | 315319 | 0.607131 | 0.018042 | 2.93194e+08 | 0.744936 | 4.32672 | 0.670964 | 0.00152742 | 0.0748152 | 0.000287963 | 80 | 8146.46ms | 2251027 |
| simdjson (ondemand) | 2(Loss) | true | 5893.78 | 364239 | 0.268551 | 1.37288 | 1.22472e+09 | 0.863616 | 4.82292 | 0.690516 | 0.00155956 | 0.0735218 | 0.000306069 | 1280 | 9467.77ms | 2251027 |

----
### Canada Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 9996.51 | 512609 | 0.399385 | 1.02725 | 2.68247e+09 | 0.509091 | 2.43102 | 0.302856 | 0.000781655 | 0.0587374 | 0.000212963 | 640 | 6620.44ms | 5373214 |
| simdjson (ondemand) | 2(Loss) | true | 8560.33 | 598609 | 0.213044 | 0.111219 | 1.04089e+09 | 0.594864 | 2.76699 | 0.322393 | 0.000925343 | 0.0587179 | 0.000294378 | 640 | 7720.72ms | 5373214 |

----
### Canada Sparse Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 9980.96 | 513407 | 0.600902 | 0.358574 | 1.52283e+09 | 0.510812 | 2.43099 | 0.302849 | 0.000806066 | 0.0587034 | 0.000167971 | 160 | 6681.83ms | 5373214 |
| simdjson (ondemand) | 2(Loss) | true | 8636.27 | 593346 | 0.290923 | 0.370711 | 9.53505e+08 | 0.594169 | 2.76696 | 0.322387 | 0.000926403 | 0.0587872 | 0.000263464 | 320 | 7658.23ms | 5373214 |

----
### CitmCatalog Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1329.73 | 358811 | 0.0478364 | 0.0444853 | 1.8855e+07 | 3.84839 | 16.5735 | 2.77996 | 0.0190214 | 0.0347982 | 0.000816284 | 640 | 9391.64ms | 500299 |
| simdjson (ondemand) | 2(Loss) | true | 1157.41 | 412233 | 0.19258 | 0.29985 | 1.89073e+07 | 4.41673 | 17.4331 | 3.03849 | 0.0258797 | 0.0488481 | 0.00050663 | 30 | 5374.39ms | 500299 |

----
### CitmCatalog Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1520.13 | 313870 | 0.123991 | 0.00894956 | 1.21164e+07 | 3.37784 | 15.4707 | 2.51336 | 0.0139752 | 0.0260926 | 0.000482561 | 80 | 9254.59ms | 500299 |
| simdjson (ondemand) | 2(Loss) | true | 1304.87 | 365648 | 0.0578147 | 0.0882917 | 2.8601e+07 | 3.91357 | 16.3173 | 2.76903 | 0.0201695 | 0.0404976 | 0.000367115 | 640 | 5238.81ms | 500299 |

----
### CitmCatalog Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2732.94 | 401969 | 0.0510045 | 0.138062 | 2.69019e+07 | 1.86598 | 8.25099 | 1.2665 | 0.00797576 | 0.0469475 | 0.000509899 | 640 | 5212.88ms | 1151920 |
| simdjson (ondemand) | 2(Loss) | true | 2440.92 | 450059 | 0.0898752 | 0.0479041 | 2.61781e+07 | 2.09064 | 8.31683 | 1.35267 | 0.0111812 | 0.0472277 | 0.000413267 | 160 | 5849.4ms | 1151920 |

----
### CitmCatalog Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3059.96 | 359010 | 0.046693 | 0.0210493 | 1.79845e+07 | 1.66118 | 7.77323 | 1.15091 | 0.00600163 | 0.0396036 | 0.000356275 | 640 | 5131.11ms | 1151920 |
| simdjson (ondemand) | 2(Loss) | true | 2714.68 | 404673 | 0.0452545 | 0.000936705 | 2.14641e+07 | 1.87695 | 7.83255 | 1.23562 | 0.008896 | 0.0400628 | 0.000480754 | 640 | 5739.34ms | 1151920 |

----
### CitmCatalog Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 679.601 | 702062 | 0.0471386 | 0.296282 | 7.00946e+07 | 7.48326 | 34.7925 | 5.61971 | 0.0241591 | 0.0330298 | 0.00131399 | 640 | 8991.59ms | 500299 |
| simdjson (ondemand) | 2(Loss) | true | 421.118 | 1.13299e+06 | 0.358555 | 0.243609 | 5.28098e+09 | 12.1151 | 63.338 | 13.0953 | 0.0400988 | 0.086676 | 0.00103347 | 320 | 7208.71ms | 500299 |

----
### CitmCatalog Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 729.556 | 653990 | 0.185745 | 0.287388 | 4.4269e+07 | 6.97977 | 33.6679 | 5.35017 | 0.018476 | 0.0215535 | 0.000661404 | 30 | 8903.96ms | 500299 |
| simdjson (ondemand) | 2(Loss) | true | 446.294 | 1.06908e+06 | 0.0994675 | 0.178434 | 9.04626e+07 | 11.4491 | 62.2294 | 12.8295 | 0.0335559 | 0.0704904 | 0.000373502 | 80 | 7053.08ms | 500299 |

----
### CitmCatalog Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1492.66 | 735971 | 0.0771526 | 0.113903 | 1.03175e+08 | 3.42324 | 15.8012 | 2.49335 | 0.00986873 | 0.0587718 | 0.000878929 | 320 | 9482.01ms | 1151920 |
| simdjson (ondemand) | 2(Loss) | true | 939.844 | 1.16887e+06 | 0.123555 | 0.224293 | 6.67422e+08 | 5.45445 | 28.2185 | 5.71176 | 0.0167033 | 0.119245 | 0.00111447 | 320 | 7486.19ms | 1151920 |

----
### CitmCatalog Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1586.21 | 692566 | 0.160419 | 0.13794 | 9.87476e+07 | 3.20594 | 15.3126 | 2.37616 | 0.00743624 | 0.0516157 | 0.000620486 | 80 | 9341.5ms | 1151920 |
| simdjson (ondemand) | 2(Loss) | true | 977.313 | 1.12406e+06 | 0.143012 | 0.184935 | 4.1347e+08 | 5.23455 | 27.7383 | 5.59658 | 0.0141409 | 0.107019 | 0.0010484 | 160 | 7379.13ms | 1151920 |

----
### CitmCatalog Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 5287.33 | 90238.7 | 0.0890998 | 0.0050904 | 1.03433e+06 | 0.967654 | 4.83405 | 0.383971 | 0.000606487 | 0.000163964 | 6.09635e-06 | 160 | 5025.33ms | 500299 |
| simdjson (ondemand) | 2(Loss) | true | 5066.92 | 94164.2 | 0.0395238 | 0.0864886 | 1.77296e+06 | 1.01259 | 5.58757 | 0.725472 | 0.00113441 | 0.00713343 | 2.37967e-05 | 1280 | 5217.85ms | 500299 |

----
### CitmCatalog Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 5348.04 | 89214.4 | 0.0598581 | 0.0337451 | 912570 | 0.956705 | 4.80823 | 0.37749 | 0.000586805 | 0.000120178 | 6.78344e-06 | 320 | 9686.55ms | 500299 |
| simdjson (ondemand) | 2(Loss) | true | 5134.69 | 92921.4 | 0.0983605 | 0.0176524 | 668288 | 1.00143 | 5.56152 | 0.718974 | 0.00113335 | 0.00666217 | 1.75395e-05 | 80 | 5194.03ms | 500299 |

----
### CitmCatalog Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 9316.19 | 117919 | 0.141384 | 0.0811286 | 8.89447e+06 | 0.547789 | 2.78016 | 0.191974 | 0.000595085 | 0.0150523 | 8.20641e-05 | 320 | 6411.23ms | 1151920 |
| simdjson (ondemand) | 2(Loss) | true | 8330.48 | 131872 | 0.142414 | 0.131293 | 1.12865e+07 | 0.613731 | 3.17264 | 0.348144 | 0.000982116 | 0.0151498 | 6.69589e-05 | 320 | 7138.39ms | 1151920 |

----
### CitmCatalog Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 9450.77 | 116240 | 0.14475 | 0.155779 | 9.05942e+06 | 0.539671 | 2.76891 | 0.18916 | 0.00056411 | 0.0141944 | 4.17835e-05 | 320 | 6367.4ms | 1151920 |
| simdjson (ondemand) | 2(Loss) | true | 8418.95 | 130486 | 0.0422283 | 0.19342 | 7.77278e+06 | 0.605583 | 3.16133 | 0.345322 | 0.000926856 | 0.014493 | 6.42134e-05 | 2560 | 7055.4ms | 1151920 |

----
### CitmCatalog Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3047.17 | 156579 | 0.0588201 | 0.0414076 | 1.35718e+06 | 1.69511 | 9.11707 | 1.13485 | 0.00135183 | 8.81598e-05 | 1.18679e-06 | 160 | 8449.21ms | 500299 |
| simdjson (ondemand) | 2(Loss) | true | 2984.37 | 159873 | 0.0612472 | 0.270012 | 3.06814e+06 | 1.70251 | 10.1354 | 1.7328 | 0.00229465 | 0.00714594 | 1.30297e-05 | 320 | 8543.11ms | 500299 |

----
### CitmCatalog Sparse Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3008.46 | 158593 | 0.0366609 | 0.169228 | 4.32699e+06 | 1.69645 | 9.09115 | 1.12837 | 0.00136731 | 3.0538e-05 | 2.25178e-05 | 1280 | 8532.64ms | 500299 |
| simdjson (ondemand) | 2(Loss) | true | 2993.33 | 159395 | 0.0201149 | 0.0810957 | 2.63163e+06 | 1.69827 | 10.1092 | 1.72626 | 0.00223541 | 2.48297e-05 | 1.19507e-05 | 2560 | 8537.07ms | 500299 |

----
### CitmCatalog Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 5879.85 | 186834 | 0.0625138 | 0.153979 | 8.7306e+06 | 0.868432 | 4.65998 | 0.520206 | 0.000956141 | 0.0151529 | 0.000113232 | 640 | 9975.18ms | 1151920 |
| simdjson (ondemand) | 2(Loss) | true | 5581.16 | 196833 | 0.121393 | 0.0327629 | 7.30797e+07 | 0.916638 | 5.14783 | 0.785644 | 0.00144282 | 0.0152496 | 0.00010286 | 1280 | 5218.7ms | 1151920 |

----
### CitmCatalog Sparse Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 5935.08 | 185095 | 0.0881521 | 0.32086 | 8.51935e+06 | 0.861444 | 4.64872 | 0.517384 | 0.000948639 | 0.0142701 | 8.8518e-05 | 320 | 9891.9ms | 1151920 |
| simdjson (ondemand) | 2(Loss) | true | 5583.68 | 196744 | 0.0833223 | 0.0902246 | 1.71991e+07 | 0.9125 | 5.13652 | 0.782822 | 0.00143747 | 0.0145892 | 0.000114883 | 640 | 5201.39ms | 1151920 |

----
### Discord Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1653.02 | 32520.8 | 0.0282044 | 0.0878321 | 215376 | 3.09877 | 13.599 | 2.37956 | 0.00422385 | 4.04284e-05 | 2.53422e-05 | 2560 | 3982.73ms | 56369 |
| simdjson (ondemand) | 2(Loss) | true | 1284.06 | 41865.4 | 0.0362203 | 0.0361259 | 294323 | 3.96741 | 15.5058 | 2.80248 | 0.00971033 | 7.11273e-05 | 5.02964e-05 | 1280 | 4890.85ms | 56369 |

----
### Discord Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2207.75 | 24349.5 | 0.0246948 | 0.0701212 | 176808 | 2.31359 | 11.3915 | 1.89516 | 0.00204823 | 1.44534e-05 | 6.80587e-06 | 4890 | 3511.23ms | 56369 |
| simdjson (ondemand) | 2(Loss) | true | 1560.72 | 34444 | 0.0307724 | 0.141154 | 549364 | 3.28182 | 13.3555 | 2.33316 | 0.0101138 | 2.31893e-05 | 8.12641e-06 | 4890 | 4557.05ms | 56369 |

----
### Discord Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2238.73 | 35765.2 | 0.0226747 | 0.191123 | 321598 | 2.27083 | 10.4307 | 1.74957 | 0.00235008 | 3.02225e-05 | 1.77857e-05 | 4890 | 4290.51ms | 83958 |
| simdjson (ondemand) | 2(Loss) | true | 1860.73 | 43030.7 | 0.0215744 | 0.152296 | 421447 | 2.76263 | 10.8722 | 1.90251 | 0.00712134 | 3.37422e-05 | 2.19362e-05 | 4890 | 5058.57ms | 83958 |

----
### Discord Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2881.78 | 27784.4 | 0.102197 | 0.244641 | 516016 | 1.76714 | 8.95349 | 1.42592 | 0.00194305 | 8.07696e-06 | 4.09431e-06 | 640 | 3832.71ms | 83958 |
| simdjson (ondemand) | 2(Loss) | true | 2191.59 | 36534.4 | 0.0438198 | 0.128087 | 656122 | 2.33563 | 9.44052 | 1.58996 | 0.00836142 | 3.56065e-05 | 2.21698e-05 | 2560 | 4750.43ms | 83958 |

----
### Discord Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 747.328 | 71933.2 | 0.0656891 | 0.0564615 | 714489 | 6.81029 | 32.945 | 5.62385 | 0.00906144 | 5.73786e-05 | 3.74208e-05 | 320 | 7896.61ms | 56369 |
| simdjson (ondemand) | 2(Loss) | true | 215.502 | 249453 | 0.244495 | 0.140604 | 1.11593e+07 | 23.6886 | 131.744 | 28.3236 | 0.0422159 | 0.000408026 | 0.000312228 | 30 | 6530.59ms | 56369 |

----
### Discord Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 846.004 | 63543 | 0.0209293 | 0.00815818 | 452778 | 6.0662 | 30.7423 | 5.13765 | 0.00830922 | 3.18909e-05 | 2.04775e-05 | 2560 | 7441.11ms | 56369 |
| simdjson (ondemand) | 2(Loss) | true | 222.678 | 241414 | 0.0360081 | 0.0416325 | 9.6724e+06 | 22.858 | 129.613 | 27.8559 | 0.0369219 | 8.4682e-05 | 4.05531e-05 | 1280 | 6434.43ms | 56369 |

----
### Discord Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1031.48 | 77625.1 | 0.0253694 | 0.191213 | 992809 | 4.9635 | 23.4635 | 4.10365 | 0.0062311 | 6.05911e-05 | 3.76769e-05 | 2560 | 8510.2ms | 83958 |
| simdjson (ondemand) | 2(Loss) | true | 314.964 | 254215 | 0.0550019 | 0.0700534 | 1.25123e+07 | 16.2225 | 88.5638 | 18.9624 | 0.029635 | 0.000119424 | 8.47336e-05 | 640 | 6689.46ms | 83958 |

----
### Discord Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1141.95 | 70115.7 | 0.0162161 | 0.0591441 | 632163 | 4.4654 | 21.9844 | 3.77704 | 0.00580076 | 2.36875e-05 | 1.55765e-05 | 4890 | 8088.05ms | 83958 |
| simdjson (ondemand) | 2(Loss) | true | 324.375 | 246839 | 0.0581107 | 0.119124 | 1.3168e+07 | 15.7044 | 87.1551 | 18.6527 | 0.0275088 | 6.17868e-05 | 3.29592e-05 | 640 | 6560.5ms | 83958 |

----
### Discord Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2487.35 | 21612.5 | 0.0224849 | 0.0253145 | 115478 | 2.06483 | 9.64937 | 1.60482 | 0.00331128 | 2.04321e-05 | 1.02596e-05 | 4890 | 2891.12ms | 56369 |
| simdjson (ondemand) | 2(Loss) | true | 2196.91 | 24469.6 | 0.0242852 | 0.0422784 | 172682 | 2.33453 | 10.057 | 1.7116 | 0.00456914 | 4.43506e-05 | 2.91934e-05 | 4890 | 3165.96ms | 56369 |

----
### Discord Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3173.31 | 16940.6 | 0.0227545 | 0.125944 | 72660.7 | 1.61724 | 8.04263 | 1.25464 | 0.00223062 | 9.11682e-06 | 4.60739e-06 | 4890 | 2715.3ms | 56369 |
| simdjson (ondemand) | 2(Loss) | true | 2763.46 | 19453 | 0.0288793 | 0.429271 | 154332 | 1.85372 | 8.50652 | 1.37579 | 0.0028033 | 1.19937e-05 | 4.57836e-06 | 4890 | 2946.92ms | 56369 |

----
### Discord Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3480.16 | 23007.1 | 0.0201022 | 0.0624848 | 104598 | 1.47278 | 7.0817 | 1.12596 | 0.00214664 | 1.89281e-05 | 1.19058e-05 | 4890 | 3031.58ms | 83958 |
| simdjson (ondemand) | 2(Loss) | true | 3130.86 | 25574 | 0.111975 | 0.0164256 | 32801.8 | 1.64719 | 7.21178 | 1.1698 | 0.00326651 | 3.93054e-05 | 2.9479e-05 | 40 | 3295.9ms | 83958 |

----
### Discord Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 4384.02 | 18263.7 | 0.0806936 | 0.00153991 | 139007 | 1.17523 | 5.99961 | 0.890517 | 0.0017575 | 5.3226e-06 | 8.18862e-07 | 640 | 2859.46ms | 83958 |
| simdjson (ondemand) | 2(Loss) | true | 3816.3 | 20980.7 | 0.0545235 | 0.300206 | 83750.5 | 1.3446 | 6.16931 | 0.943722 | 0.00236102 | 7.33254e-06 | 3.7221e-06 | 640 | 3100.79ms | 83958 |

----
### Discord Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1956.57 | 27475.4 | 0.0346715 | 0.00552594 | 232313 | 2.60358 | 12.6291 | 2.13275 | 0.00354059 | 3.23067e-05 | 1.87797e-05 | 2560 | 3479.44ms | 56369 |
| simdjson (ondemand) | 2(Loss) | true | 1393.03 | 38590.4 | 0.0244516 | 0.0606731 | 435392 | 3.65359 | 16.1878 | 2.99885 | 0.0117699 | 3.96054e-05 | 2.3182e-05 | 4890 | 4581.71ms | 56369 |

----
### Discord Sparse Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2364.58 | 22734.5 | 0.106423 | 0.0618936 | 93661.4 | 2.14918 | 11.037 | 1.78596 | 0.00278023 | 6.76347e-06 | 1.66315e-06 | 160 | 3306.18ms | 56369 |
| simdjson (ondemand) | 2(Loss) | true | 1560.84 | 34441.4 | 0.0966056 | 0.0931784 | 354255 | 3.25318 | 14.674 | 2.6701 | 0.0119347 | 1.64097e-05 | 7.37329e-06 | 320 | 4436.29ms | 56369 |

----
### Discord Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2770.51 | 28900.3 | 0.0490302 | 0.0951775 | 128503 | 1.85015 | 9.16034 | 1.48135 | 0.00241533 | 9.82634e-06 | 5.75064e-06 | 640 | 3628.69ms | 83958 |
| simdjson (ondemand) | 2(Loss) | true | 2018.65 | 39664.5 | 0.0680486 | 0.202329 | 466252 | 2.5217 | 11.1996 | 2.0027 | 0.00820946 | 3.29592e-05 | 2.19232e-05 | 640 | 4673.35ms | 83958 |

----
### Discord Sparse Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3311.82 | 24176.6 | 0.0586766 | 0.0538549 | 257591 | 1.54458 | 8.08773 | 1.24743 | 0.00211614 | 1.90758e-05 | 1.05149e-05 | 1280 | 3452ms | 83958 |
| simdjson (ondemand) | 2(Loss) | true | 2292.25 | 34930.2 | 0.0279025 | 0.173947 | 464511 | 2.22538 | 10.1808 | 1.78155 | 0.00787103 | 9.20462e-06 | 3.63898e-06 | 4890 | 4501.86ms | 83958 |

----
### Github Events Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1393.11 | 36508.5 | 0.0578769 | 0.0501985 | 571490 | 3.67497 | 12.8189 | 2.2509 | 0.0118214 | 0.000105591 | 7.00958e-05 | 1280 | 4379.67ms | 53331 |
| simdjson (ondemand) | 2(Loss) | true | 1062.43 | 47871.7 | 0.0492833 | 0.0986171 | 712469 | 4.84333 | 17.5406 | 3.46863 | 0.0206165 | 0.000110688 | 7.46517e-05 | 1280 | 5531.79ms | 53331 |

----
### Github Events Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1775.17 | 28651.1 | 0.0415927 | 0.162607 | 363543 | 2.88625 | 10.636 | 1.757 | 0.00914658 | 3.41031e-05 | 2.17026e-05 | 2560 | 4146.5ms | 53331 |
| simdjson (ondemand) | 2(Loss) | true | 1264.54 | 40220.4 | 0.0398965 | 0.0685727 | 659178 | 4.05416 | 15.4375 | 2.99372 | 0.0177386 | 6.22879e-05 | 3.96551e-05 | 2560 | 5342.31ms | 53331 |

----
### Github Events Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1586.31 | 39139.4 | 0.029041 | 0.159859 | 631773 | 3.22993 | 11.2287 | 1.93171 | 0.00987187 | 0.000155632 | 0.000102656 | 4890 | 4650.42ms | 65103 |
| simdjson (ondemand) | 2(Loss) | true | 1279.22 | 48535.1 | 0.206312 | 0.105421 | 802140 | 4.02694 | 14.5922 | 2.84414 | 0.0169643 | 0.000308742 | 0.000254021 | 80 | 5613.45ms | 65103 |

----
### Github Events Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2011.12 | 30872 | 0.0330441 | 0.204124 | 508891 | 2.54749 | 9.4407 | 1.52761 | 0.00723872 | 2.97468e-05 | 1.39153e-05 | 4890 | 4354.84ms | 65103 |
| simdjson (ondemand) | 2(Loss) | true | 1534.11 | 40471 | 0.0352974 | 0.0135032 | 522411 | 3.34217 | 12.8549 | 2.45215 | 0.0141717 | 3.08226e-05 | 1.83603e-05 | 2560 | 5351.51ms | 65103 |

----
### Github Events Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 980.964 | 51847.4 | 0.0623471 | 0.147911 | 668753 | 5.23501 | 19.4736 | 3.43079 | 0.0136906 | 0.000141334 | 9.92329e-05 | 640 | 5762ms | 53331 |
| simdjson (ondemand) | 2(Loss) | true | 492.682 | 103232 | 0.0963849 | 0.392929 | 6.33612e+06 | 10.3802 | 36.1349 | 7.47818 | 0.0746951 | 0.000214228 | 0.00014901 | 640 | 5631.19ms | 53331 |

----
### Github Events Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1160.02 | 43844.3 | 0.0286593 | 0.0593539 | 772089 | 4.42505 | 17.2373 | 2.92567 | 0.011157 | 7.50761e-05 | 4.77628e-05 | 4890 | 5687.67ms | 53331 |
| simdjson (ondemand) | 2(Loss) | true | 542.672 | 93722.1 | 0.052446 | 0.0746261 | 6.18514e+06 | 9.4037 | 33.9392 | 6.98296 | 0.068256 | 0.000105554 | 5.92628e-05 | 2560 | 5485.98ms | 53331 |

----
### Github Events Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1129.17 | 54984.9 | 0.032502 | 0.096308 | 817612 | 4.54141 | 16.856 | 2.9752 | 0.0119808 | 0.000151341 | 0.000105824 | 2560 | 6245.05ms | 65103 |
| simdjson (ondemand) | 2(Loss) | true | 622.56 | 99728.6 | 0.224836 | 0.110796 | 6.43548e+07 | 8.21903 | 29.5246 | 6.06124 | 0.0543385 | 0.000398455 | 0.000258233 | 1280 | 5465.34ms | 65103 |

----
### Github Events Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1335.73 | 46481.7 | 0.0393575 | 0.0057521 | 856761 | 3.8396 | 15.0118 | 2.55837 | 0.00952009 | 0.000103634 | 6.75972e-05 | 2560 | 5952.35ms | 65103 |
| simdjson (ondemand) | 2(Loss) | true | 683.56 | 90828.9 | 0.0940957 | 0.0526748 | 4.67486e+06 | 7.49238 | 27.7268 | 5.65546 | 0.0509965 | 8.18175e-05 | 4.50008e-05 | 640 | 5338.78ms | 65103 |

----
### Github Events Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 8438.79 | 6026.98 | 0.0465641 | 0.00130275 | 20162.3 | 0.612329 | 2.90801 | 0.300238 | 0.00033074 | 4.76095e-06 | 1.69929e-06 | 2560 | 1328.24ms | 53331 |
| simdjson (ondemand) | 2(Loss) | true | 7107.46 | 7155.92 | 0.126942 | 0.022801 | 13202.6 | 0.728689 | 3.30851 | 0.417487 | 0.000813668 | 7.50033e-06 | 5.39086e-06 | 160 | 1443.18ms | 53331 |

----
### Github Events Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 9081.19 | 5600.63 | 0.0317571 | 0.102987 | 15469.1 | 0.571456 | 2.74647 | 0.263355 | 0.00036005 | 4.79699e-06 | 1.86358e-06 | 4890 | 1306.15ms | 53331 |
| simdjson (ondemand) | 2(Loss) | true | 7397.38 | 6875.46 | 0.120153 | 0.0868081 | 87353.4 | 0.696558 | 3.17721 | 0.386211 | 0.000939123 | 4.70235e-06 | 9.5219e-07 | 1280 | 1425.54ms | 53331 |

----
### Github Events Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 9055.5 | 6856.28 | 0.0721852 | 0.0846998 | 31353.4 | 0.569131 | 2.69903 | 0.26005 | 0.000272933 | 4.66808e-06 | 2.14804e-06 | 1280 | 1409.65ms | 65103 |
| simdjson (ondemand) | 2(Loss) | true | 7927.55 | 7831.81 | 0.0359005 | 0.0711948 | 20237.8 | 0.64755 | 2.97174 | 0.353317 | 0.000712141 | 3.67807e-06 | 1.05602e-06 | 2560 | 1509.21ms | 65103 |

----
### Github Events Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 9592.25 | 6472.63 | 0.0376934 | 0.23274 | 29107.3 | 0.536516 | 2.5667 | 0.229836 | 0.000293007 | 6.99536e-06 | 1.84386e-06 | 4890 | 1391.4ms | 65103 |
| simdjson (ondemand) | 2(Loss) | true | 8336.44 | 7447.68 | 0.0546493 | 0.025182 | 1325.26 | 0.621717 | 2.86455 | 0.327773 | 0.000811599 | 4.41608e-06 | 1.92003e-07 | 80 | 1488.18ms | 65103 |

----
### Github Events Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 5912.75 | 8601.82 | 0.0339203 | 0.0415555 | 21794.2 | 0.871329 | 4.18948 | 0.564925 | 0.00123256 | 6.67266e-06 | 3.14955e-06 | 2560 | 1587.15ms | 53331 |
| simdjson (ondemand) | 2(Loss) | true | 4443.03 | 11447.2 | 0.0833827 | 0.191871 | 29154.4 | 1.16149 | 5.76331 | 0.954998 | 0.00218371 | 7.14875e-06 | 3.45718e-06 | 320 | 1876.85ms | 53331 |

----
### Github Events Sparse Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 6295.27 | 8079.15 | 0.131874 | 0.223327 | 4540.54 | 0.826247 | 4.02794 | 0.528042 | 0.00113583 | 9.37541e-06 | 4.21893e-06 | 40 | 1564.05ms | 53331 |
| simdjson (ondemand) | 2(Loss) | true | 4522.6 | 11245.8 | 0.0325833 | 0.0371143 | 34372.7 | 1.13578 | 5.62346 | 0.922091 | 0.00241223 | 4.40205e-06 | 1.23052e-06 | 2560 | 1862.93ms | 53331 |

----
### Github Events Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 6523.89 | 9516.88 | 0.0654585 | 0.0184725 | 1552.32 | 0.79348 | 3.78784 | 0.480393 | 0.0010468 | 1.15202e-05 | 6.14411e-06 | 40 | 1683.99ms | 65103 |
| simdjson (ondemand) | 2(Loss) | true | 5111.96 | 12145.4 | 0.0583855 | 0.0447434 | 64364.4 | 1.00783 | 4.98487 | 0.794065 | 0.00181378 | 8.62815e-06 | 3.88807e-06 | 1280 | 1941.25ms | 65103 |

----
### Github Events Sparse Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 6832.96 | 9086.41 | 0.0417877 | 0.0371821 | 70500.2 | 0.754578 | 3.65552 | 0.450179 | 0.000958915 | 4.98502e-06 | 1.78104e-06 | 4890 | 1654.98ms | 65103 |
| simdjson (ondemand) | 2(Loss) | true | 5243.46 | 11840.9 | 0.030608 | 0.0655801 | 33626 | 0.981604 | 4.8681 | 0.766678 | 0.001926 | 4.59008e-06 | 2.00404e-06 | 2560 | 1927.68ms | 65103 |

----
### Google Maps Response Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1471.77 | 7653.9 | 0.112827 | 0.309538 | 364672 | 3.50998 | 16.4925 | 2.77599 | 0.0033317 | 5.37044e-05 | 2.57788e-05 | 4890 | 1491.47ms | 11812 |
| simdjson (ondemand) | 2(Loss) | true | 1159.96 | 9711.36 | 0.0760818 | 0.0152551 | 8734.56 | 4.46174 | 18.8206 | 3.57991 | 0.00570024 | 2.06358e-05 | 1.00533e-05 | 160 | 1695.8ms | 11812 |

----
### Google Maps Response Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1592.87 | 7072.01 | 0.0309743 | 0.119181 | 23463.8 | 3.24497 | 15.4837 | 2.54521 | 0.00322976 | 2.93279e-05 | 1.2898e-05 | 4890 | 1490.24ms | 11812 |
| simdjson (ondemand) | 2(Loss) | true | 1260.8 | 8934.66 | 0.0793251 | 0.0594241 | 4018.53 | 4.10746 | 17.7762 | 3.34389 | 0.00489756 | 2.85726e-05 | 9.52421e-06 | 80 | 1673.31ms | 11812 |

----
### Google Maps Response Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2772.53 | 8732.77 | 0.104411 | 0.0580407 | 26604 | 1.86424 | 8.88522 | 1.4061 | 0.0026532 | 1.24321e-05 | 3.93887e-06 | 320 | 1607.84ms | 25388 |
| simdjson (ondemand) | 2(Loss) | true | 2352.09 | 10293.8 | 0.0631651 | 0.0470331 | 27057.2 | 2.1944 | 9.43879 | 1.69285 | 0.0029856 | 1.24321e-05 | 5.84676e-06 | 640 | 1756.84ms | 25388 |

----
### Google Maps Response Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2979.15 | 8127.1 | 0.027602 | 0.264086 | 24607.2 | 1.72783 | 8.41697 | 1.29872 | 0.00265602 | 1.43861e-05 | 6.60506e-06 | 4890 | 1590.96ms | 25388 |
| simdjson (ondemand) | 2(Loss) | true | 2497.69 | 9693.71 | 0.0284001 | 0.049391 | 37061.9 | 2.06016 | 8.96301 | 1.58543 | 0.00289581 | 1.13736e-05 | 4.46244e-06 | 4890 | 1746.72ms | 25388 |

----
### Google Maps Response Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 850.344 | 13247.3 | 0.0394104 | 0.0462364 | 69777.9 | 6.06783 | 28.2136 | 4.89371 | 0.0133608 | 5.12257e-05 | 2.48688e-05 | 2560 | 2054.87ms | 11812 |
| simdjson (ondemand) | 2(Loss) | true | 750.327 | 15013.2 | 0.0514316 | 0.0370593 | 152632 | 6.81575 | 31.1027 | 6.09406 | 0.0138833 | 4.91423e-05 | 2.50672e-05 | 2560 | 2223.61ms | 11812 |

----
### Google Maps Response Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 892.528 | 12621.2 | 0.0901149 | 0.142895 | 41394.8 | 5.78422 | 27.2284 | 4.66839 | 0.0125907 | 2.27523e-05 | 7.14316e-06 | 320 | 2040.38ms | 11812 |
| simdjson (ondemand) | 2(Loss) | true | 790.451 | 14251.1 | 0.0912835 | 0.0776967 | 27077.1 | 6.53396 | 30.0856 | 5.86463 | 0.0139826 | 1.95775e-05 | 5.29123e-06 | 160 | 2212.67ms | 11812 |

----
### Google Maps Response Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1776.35 | 13630.1 | 0.0389686 | 0.0972396 | 72222.2 | 2.90779 | 13.8723 | 2.33047 | 0.00640349 | 2.25716e-05 | 1.0001e-05 | 2560 | 2096.39ms | 25388 |
| simdjson (ondemand) | 2(Loss) | true | 1554.43 | 15576 | 0.0920274 | 0.118511 | 65750.4 | 3.27762 | 15.0149 | 2.83311 | 0.00612802 | 1.52631e-05 | 6.03139e-06 | 320 | 2262.63ms | 25388 |

----
### Google Maps Response Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1832.9 | 13209.6 | 0.100111 | 0.0842189 | 55962.2 | 2.77493 | 13.4022 | 2.22302 | 0.0061679 | 9.97026e-06 | 3.07724e-06 | 320 | 2082.9ms | 25388 |
| simdjson (ondemand) | 2(Loss) | true | 1640.09 | 14762.5 | 0.0305989 | 0.0321164 | 99779.4 | 3.14084 | 14.5418 | 2.72641 | 0.00619464 | 1.19697e-05 | 4.86519e-06 | 4890 | 2259.33ms | 25388 |

----
### Google Maps Response Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2457.54 | 4583.78 | 0.0793057 | 0.441657 | 8457.38 | 2.11511 | 10.6578 | 1.59668 | 0.00156316 | 1.13761e-05 | 1.85193e-06 | 640 | 1175.49ms | 11812 |
| simdjson (ondemand) | 2(Loss) | true | 2286.06 | 4927.61 | 0.0599297 | 0.299371 | 11162.7 | 2.27137 | 10.8103 | 1.85439 | 0.00336423 | 1.33604e-05 | 1.91807e-06 | 1280 | 1212.32ms | 11812 |

----
### Google Maps Response Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2548.57 | 4420.05 | 0.0642 | 0.0359628 | 39376.1 | 2.03834 | 10.4719 | 1.55147 | 0.000865243 | 2.04291e-05 | 7.32332e-06 | 4890 | 1169.76ms | 11812 |
| simdjson (ondemand) | 2(Loss) | true | 2359.64 | 4773.94 | 0.0365683 | 0.0942363 | 14903 | 2.19664 | 10.6239 | 1.80875 | 0.0028298 | 1.62048e-05 | 3.61838e-06 | 4890 | 1207.02ms | 11812 |

----
### Google Maps Response Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 4901.62 | 4939.57 | 0.0670665 | 0.17441 | 53665.9 | 1.05604 | 5.35336 | 0.760753 | 0.000681287 | 1.05198e-05 | 3.38308e-06 | 4890 | 1214.24ms | 25388 |
| simdjson (ondemand) | 2(Loss) | true | 4489.81 | 5392.62 | 0.0883605 | 0.0691236 | 908.189 | 1.17791 | 5.71928 | 0.891996 | 0.00110091 | 5.9083e-06 | 0 | 40 | 1272.46ms | 25388 |

----
### Google Maps Response Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 5094.79 | 4752.28 | 0.0335922 | 0.0912706 | 12462.1 | 1.01764 | 5.2671 | 0.73972 | 0.000420186 | 1.11883e-05 | 4.18052e-06 | 4890 | 1206.34ms | 25388 |
| simdjson (ondemand) | 2(Loss) | true | 4496.61 | 5384.48 | 0.0359681 | 0.173331 | 18341.3 | 1.15158 | 5.63258 | 0.870766 | 0.00101444 | 8.24021e-06 | 1.92513e-06 | 4890 | 1268.76ms | 25388 |

----
### Google Maps Response Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1850.61 | 6087.07 | 0.0658087 | 0.157476 | 20539.7 | 2.79203 | 13.5185 | 2.22291 | 0.0053034 | 1.6006e-05 | 3.77e-06 | 1280 | 1335.94ms | 11812 |
| simdjson (ondemand) | 2(Loss) | true | 1834.37 | 6140.95 | 0.0607378 | 0.00732732 | 1112.96 | 2.82823 | 13.5333 | 2.37944 | 0.00657382 | 2.53979e-05 | 4.23298e-06 | 80 | 1339.5ms | 11812 |

----
### Google Maps Response Sparse Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1919.76 | 5867.81 | 0.0604603 | 0.152919 | 16110.3 | 2.69655 | 13.3142 | 2.17347 | 0.00453928 | 1.9313e-05 | 5.68807e-06 | 1280 | 1318.17ms | 11812 |
| simdjson (ondemand) | 2(Loss) | true | 1880.02 | 5991.84 | 0.047912 | 0.0613123 | 21098.3 | 2.74704 | 13.3041 | 2.32535 | 0.00621167 | 1.80563e-05 | 4.59676e-06 | 2560 | 1324.99ms | 11812 |

----
### Google Maps Response Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3807.02 | 6359.8 | 0.186622 | 0.131466 | 11269.5 | 1.36029 | 6.79573 | 1.06149 | 0.00142932 | 1.2309e-05 | 4.43123e-06 | 80 | 1362.01ms | 25388 |
| simdjson (ondemand) | 2(Loss) | true | 3620.54 | 6687.37 | 0.0830571 | 0.127643 | 19744.4 | 1.42502 | 6.96624 | 1.13235 | 0.00244647 | 5.9083e-06 | 1.2309e-06 | 640 | 1394.65ms | 25388 |

----
### Google Maps Response Sparse Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3967.27 | 6102.91 | 0.0539984 | 0.0165932 | 1737.63 | 1.3094 | 6.69966 | 1.03848 | 0.000996534 | 1.96943e-05 | 8.61628e-06 | 160 | 1344.22ms | 25388 |
| simdjson (ondemand) | 2(Loss) | true | 3693.65 | 6555.01 | 0.0374605 | 0.174567 | 15436 | 1.39783 | 6.87955 | 1.11112 | 0.00245627 | 1.17089e-05 | 4.07734e-06 | 2560 | 1387.64ms | 25388 |

----
### Instruments Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1927.1 | 53601.3 | 0.0639766 | 0.242752 | 376309 | 2.63195 | 12.0817 | 2.03208 | 0.00285094 | 1.79168e-05 | 9.29021e-06 | 320 | 6063.23ms | 108313 |
| simdjson (ondemand) | 2(Loss) | true | 1561.12 | 66167.4 | 0.0550435 | 0.100896 | 1.69789e+06 | 3.27052 | 14.7706 | 2.41027 | 0.00655129 | 5.0483e-05 | 3.3576e-05 | 1280 | 7335.45ms | 108313 |

----
### Instruments Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2145.98 | 48134.3 | 0.0247204 | 0.127368 | 362460 | 2.38782 | 11.3885 | 1.86891 | 0.00250987 | 1.12846e-05 | 6.91356e-06 | 2560 | 5737.86ms | 108313 |
| simdjson (ondemand) | 2(Loss) | true | 1680.83 | 61455 | 0.0376047 | 0.0463139 | 1.36722e+06 | 3.01949 | 14.0813 | 2.24794 | 0.00630786 | 1.90817e-05 | 1.03253e-05 | 2560 | 7072.63ms | 108313 |

----
### Instruments Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2968.41 | 59010.8 | 0.0668838 | 0.0864228 | 996975 | 1.70953 | 8.43876 | 1.33491 | 0.00174944 | 3.44269e-05 | 2.36489e-05 | 640 | 6610.05ms | 183677 |
| simdjson (ondemand) | 2(Loss) | true | 2496.95 | 70152.7 | 0.0358581 | 0.0323657 | 1.61996e+06 | 2.04509 | 9.28339 | 1.44516 | 0.00411341 | 3.03905e-05 | 2.30364e-05 | 2560 | 7764.02ms | 183677 |

----
### Instruments Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3249.32 | 53909.2 | 0.0400279 | 0.0706072 | 1.19204e+06 | 1.55983 | 8.02612 | 1.23804 | 0.00155143 | 1.01443e-05 | 5.93348e-06 | 2560 | 6305.3ms | 183677 |
| simdjson (ondemand) | 2(Loss) | true | 2707.86 | 64688.7 | 0.0378116 | 0.067013 | 1.53161e+06 | 1.88892 | 8.87854 | 1.34984 | 0.00397654 | 1.51591e-05 | 1.15862e-05 | 2560 | 7419.31ms | 183677 |

----
### Instruments Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 695.126 | 148599 | 0.0411818 | 0.0195055 | 4.79352e+06 | 7.33843 | 35.6273 | 5.79222 | 0.00710627 | 9.65662e-05 | 7.55767e-05 | 1280 | 7990.12ms | 108313 |
| simdjson (ondemand) | 2(Loss) | true | 276.368 | 373760 | 0.108039 | 0.0359638 | 4.89179e+06 | 18.2712 | 88.4174 | 18.4054 | 0.0831852 | 0.00010402 | 5.13943e-05 | 30 | 9638.44ms | 108313 |

----
### Instruments Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 719.814 | 143503 | 0.0369902 | 0.175478 | 3.60665e+06 | 7.07527 | 34.944 | 5.63318 | 0.0070897 | 4.31836e-05 | 3.36842e-05 | 1280 | 7800.15ms | 108313 |
| simdjson (ondemand) | 2(Loss) | true | 282.663 | 365436 | 0.185129 | 0.036577 | 1.83077e+07 | 17.9562 | 87.7397 | 18.248 | 0.0818293 | 0.000120023 | 9.04785e-05 | 40 | 9484.03ms | 108313 |

----
### Instruments Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1086.61 | 161206 | 0.18059 | 0.237345 | 3.39007e+06 | 4.72321 | 22.454 | 3.68908 | 0.00430116 | 2.39551e-05 | 1.64691e-05 | 40 | 8657.45ms | 183677 |
| simdjson (ondemand) | 2(Loss) | true | 486.568 | 360007 | 0.0634522 | 0.220145 | 6.67922e+07 | 10.4379 | 52.0313 | 10.719 | 0.0429663 | 7.37666e-05 | 4.59494e-05 | 1280 | 9350.67ms | 183677 |

----
### Instruments Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1116.75 | 156856 | 0.0426225 | 0.0358883 | 5.72124e+06 | 4.54938 | 22.0525 | 3.59572 | 0.00399062 | 2.5431e-05 | 1.68137e-05 | 1280 | 8474.29ms | 183677 |
| simdjson (ondemand) | 2(Loss) | true | 500.842 | 349747 | 0.158079 | 0.0845587 | 1.22269e+07 | 10.2005 | 51.6271 | 10.6253 | 0.0417143 | 1.36108e-05 | 6.26099e-06 | 40 | 9212.22ms | 183677 |

----
### Instruments Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 5223.44 | 19775.4 | 0.0202956 | 0.0259197 | 78770 | 0.981413 | 5.30092 | 0.717883 | 0.000833891 | 4.52185e-06 | 2.30341e-06 | 4890 | 2712.64ms | 108313 |
| simdjson (ondemand) | 2(Loss) | true | 4572.3 | 22591.6 | 0.0393301 | 0.0448689 | 101054 | 1.11579 | 5.81615 | 0.776269 | 0.00162043 | 5.24377e-06 | 3.33957e-06 | 1280 | 2987.83ms | 108313 |

----
### Instruments Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 5464.87 | 18901.7 | 0.0281354 | 0.028546 | 72401.6 | 0.937714 | 5.14255 | 0.675293 | 0.000669291 | 3.15564e-06 | 1.47504e-06 | 2560 | 2637.67ms | 108313 |
| simdjson (ondemand) | 2(Loss) | true | 4774.75 | 21633.7 | 0.0969056 | 0.100653 | 140640 | 1.07519 | 5.65708 | 0.733606 | 0.00144561 | 4.12577e-06 | 1.44258e-06 | 320 | 2916.93ms | 108313 |

----
### Instruments Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 7616.78 | 22997.6 | 0.10023 | 0.0128019 | 85011.7 | 0.669778 | 3.68438 | 0.459404 | 0.000536472 | 2.82425e-06 | 1.70136e-06 | 160 | 3028.82ms | 183677 |
| simdjson (ondemand) | 2(Loss) | true | 6702.68 | 26134 | 0.0582176 | 0.090464 | 296299 | 0.762999 | 3.9959 | 0.479581 | 0.00110261 | 3.98968e-06 | 2.24154e-06 | 1280 | 3344.84ms | 183677 |

----
### Instruments Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 7863.84 | 22275.1 | 0.0738054 | 0.00216053 | 86490.3 | 0.645174 | 3.59115 | 0.434333 | 0.000411711 | 4.6447e-06 | 2.99439e-06 | 320 | 2948.42ms | 183677 |
| simdjson (ondemand) | 2(Loss) | true | 6955.84 | 25182.9 | 0.0586671 | 0.0439976 | 139695 | 0.73781 | 3.90209 | 0.454423 | 0.0010435 | 1.17309e-05 | 1.02166e-05 | 640 | 3270.55ms | 183677 |

----
### Instruments Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3590.39 | 28769.9 | 0.043261 | 0.147105 | 198281 | 1.41863 | 7.52163 | 1.13017 | 0.00115706 | 4.3061e-06 | 2.42353e-06 | 1280 | 3595.99ms | 108313 |
| simdjson (ondemand) | 2(Loss) | true | 2830.99 | 36487.3 | 0.0676727 | 0.13552 | 2.9814e+06 | 1.80432 | 9.72985 | 1.62458 | 0.00334749 | 3.3507e-05 | 2.67837e-05 | 4890 | 4373.88ms | 108313 |

----
### Instruments Sparse Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3717.67 | 27784.9 | 0.0463831 | 0.17185 | 212593 | 1.37782 | 7.3636 | 1.08767 | 0.000989941 | 4.3638e-06 | 2.5173e-06 | 1280 | 3524.61ms | 108313 |
| simdjson (ondemand) | 2(Loss) | true | 2897.95 | 35644.2 | 0.0305933 | 0.0303472 | 304418 | 1.75862 | 9.57086 | 1.58193 | 0.00326467 | 6.35095e-06 | 4.28446e-06 | 2560 | 4308.79ms | 108313 |

----
### Instruments Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 5444.58 | 32172.9 | 0.104024 | 0.176858 | 89605.9 | 0.929081 | 5.09793 | 0.703534 | 0.000568049 | 2.44995e-05 | 2.15732e-05 | 80 | 3909.53ms | 183677 |
| simdjson (ondemand) | 2(Loss) | true | 4445.65 | 39402.2 | 0.051389 | 0.120648 | 262398 | 1.15545 | 6.29119 | 0.976649 | 0.00207851 | 4.31294e-06 | 2.10968e-06 | 640 | 4702.28ms | 183677 |

----
### Instruments Sparse Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 5671.74 | 30884.4 | 0.0840443 | 0.0146536 | 215598 | 0.897803 | 5.00466 | 0.678387 | 0.000444939 | 5.90371e-06 | 3.57285e-06 | 320 | 3820.52ms | 183677 |
| simdjson (ondemand) | 2(Loss) | true | 4547.62 | 38518.6 | 0.182896 | 0.0554402 | 148891 | 1.13307 | 6.19743 | 0.951502 | 0.00204435 | 6.53321e-06 | 5.26286e-06 | 30 | 4631.04ms | 183677 |

----
### Marine IK Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 973.675 | 1.79652e+06 | 0.089449 | 0.362368 | 4.13176e+08 | 5.20407 | 22.5346 | 4.04186 | 0.029705 | 0.129029 | 0.0013256 | 160 | 5609.65ms | 1834197 |
| simdjson (ondemand) | 2(Loss) | true | 954.781 | 1.83207e+06 | 0.173373 | 0.476997 | 4.03558e+08 | 5.381 | 22.2204 | 3.62169 | 0.0256312 | 0.136054 | 0.000961715 | 40 | 5735.71ms | 1834197 |

----
### Marine IK Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1026.38 | 1.70427e+06 | 0.0982747 | 0.0403544 | 4.48827e+08 | 4.91844 | 21.3271 | 3.75874 | 0.0288207 | 0.112065 | 0.00104497 | 160 | 5605.45ms | 1834197 |
| simdjson (ondemand) | 2(Loss) | true | 1004.4 | 1.74156e+06 | 0.0870589 | 0.132288 | 3.67809e+08 | 5.07739 | 21.0077 | 3.33616 | 0.0245458 | 0.117763 | 0.000911138 | 160 | 5741.87ms | 1834197 |

----
### Marine IK Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3465.69 | 2.02305e+06 | 0.115821 | 0.0759539 | 8.78428e+08 | 1.46063 | 6.23399 | 1.01481 | 0.00823314 | 0.056928 | 0.000768338 | 160 | 6311.56ms | 7351818 |
| simdjson (ondemand) | 2(Loss) | true | 3291.82 | 2.1299e+06 | 0.21111 | 0.0757551 | 8.08714e+08 | 1.53756 | 6.53548 | 0.941104 | 0.00610472 | 0.0585937 | 0.00072207 | 40 | 6675.44ms | 7351818 |

----
### Marine IK Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3647.4 | 1.92226e+06 | 0.223511 | 0.0295615 | 7.3838e+08 | 1.38771 | 5.93305 | 0.9443 | 0.0080404 | 0.0525646 | 0.000691336 | 40 | 6296.12ms | 7351818 |
| simdjson (ondemand) | 2(Loss) | true | 3453.13 | 2.0304e+06 | 0.0915531 | 0.161133 | 5.52878e+08 | 1.4709 | 6.23369 | 0.87017 | 0.00590161 | 0.0540821 | 0.000855105 | 160 | 6643.93ms | 7351818 |

----
### Marine IK Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 439.707 | 3.97817e+06 | 0.156563 | 0.14662 | 1.16377e+09 | 11.5142 | 52.9549 | 9.30298 | 0.0479302 | 0.346853 | 0.00331255 | 30 | 5970.47ms | 1834197 |
| simdjson (ondemand) | 2(Loss) | true | 293.861 | 5.95257e+06 | 0.12548 | 0.0162556 | 1.67372e+09 | 17.4025 | 96.4366 | 19.9311 | 0.0362099 | 0.802265 | 0.00644883 | 30 | 8972.39ms | 1834197 |

----
### Marine IK Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 467.725 | 3.73986e+06 | 0.12037 | 0.0874075 | 1.62119e+09 | 10.8744 | 49.9787 | 8.61448 | 0.0465688 | 0.322835 | 0.00263093 | 80 | 5965.97ms | 1834197 |
| simdjson (ondemand) | 2(Loss) | true | 304.379 | 5.74686e+06 | 0.0965826 | 0.0466468 | 2.46462e+09 | 16.7214 | 93.4595 | 19.2418 | 0.0345897 | 0.775305 | 0.00413644 | 80 | 8975.47ms | 1834197 |

----
### Marine IK Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1508.68 | 4.64728e+06 | 0.230815 | 0.126078 | 9.20482e+09 | 3.36843 | 14.2574 | 2.41279 | 0.012916 | 0.188534 | 0.0016902 | 80 | 7063.48ms | 7351818 |
| simdjson (ondemand) | 2(Loss) | true | 977.857 | 7.17001e+06 | 0.336045 | 0.00936824 | 1.74163e+10 | 5.22713 | 25.0513 | 5.01012 | 0.00881822 | 0.440168 | 0.00344013 | 30 | 5018.65ms | 7351818 |

----
### Marine IK Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1573.39 | 4.45613e+06 | 0.227055 | 0.484516 | 8.18972e+09 | 3.22485 | 13.5155 | 2.24127 | 0.0125961 | 0.182462 | 0.00212623 | 80 | 7047.88ms | 7351818 |
| simdjson (ondemand) | 2(Loss) | true | 1022.59 | 6.85633e+06 | 0.315051 | 0.33839 | 1.8664e+10 | 5.02539 | 24.3085 | 4.83805 | 0.00839125 | 0.433398 | 0.00366373 | 40 | 10708ms | 7351818 |

----
### Marine IK Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 4746.66 | 368518 | 0.0512445 | 0.235328 | 4.56479e+07 | 1.07353 | 5.47561 | 0.391912 | 0.000870971 | 0.0754658 | 0.000102765 | 1280 | 9579.78ms | 1834197 |
| simdjson (ondemand) | 2(Loss) | true | 4315.21 | 405363 | 0.0792485 | 0.0349037 | 6.60466e+07 | 1.18481 | 6.50493 | 0.877312 | 0.00398833 | 0.0746251 | 0.000194707 | 640 | 5255.61ms | 1834197 |

----
### Marine IK Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 4753.23 | 368008 | 0.100788 | 0.0175655 | 4.40234e+07 | 1.07508 | 5.47542 | 0.391866 | 0.000865263 | 0.07544 | 0.000167127 | 320 | 9592.77ms | 1834197 |
| simdjson (ondemand) | 2(Loss) | true | 4323.39 | 404596 | 0.0867606 | 0.00898586 | 3.9431e+07 | 1.18237 | 6.50473 | 0.877265 | 0.00388267 | 0.0745817 | 0.000287282 | 320 | 5249.86ms | 1834197 |

----
### Marine IK Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 10934.5 | 641206 | 0.189852 | 0.13762 | 4.74215e+08 | 0.467039 | 2.17952 | 0.127799 | 0.00107924 | 0.0423618 | 0.000161043 | 320 | 8267.94ms | 7351818 |
| simdjson (ondemand) | 2(Loss) | true | 9604.79 | 729973 | 0.253101 | 0.146896 | 5.46162e+08 | 0.529227 | 2.61518 | 0.256642 | 0.00104217 | 0.0424119 | 0.000171214 | 160 | 9347.81ms | 7351818 |

----
### Marine IK Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 10905.3 | 642919 | 0.120133 | 0.160887 | 3.81785e+08 | 0.467491 | 2.17947 | 0.127787 | 0.00107578 | 0.0423571 | 0.000156255 | 640 | 8278.27ms | 7351818 |
| simdjson (ondemand) | 2(Loss) | true | 9696.49 | 723070 | 0.123414 | 0.0774262 | 5.09646e+08 | 0.524345 | 2.61513 | 0.256631 | 0.00101263 | 0.0424042 | 0.000192309 | 640 | 9292.31ms | 7351818 |

----
### Marine IK Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3225.05 | 542387 | 0.046569 | 0.168932 | 4.08312e+07 | 1.59129 | 8.19296 | 0.655043 | 0.00094673 | 0.113096 | 0.00021431 | 640 | 7032.92ms | 1834197 |
| simdjson (ondemand) | 2(Loss) | true | 2424.34 | 721526 | 0.0970882 | 0.091229 | 1.57032e+08 | 2.10277 | 12.8153 | 2.2796 | 0.00400714 | 0.145645 | 0.000301516 | 320 | 9308.21ms | 1834197 |

----
### Marine IK Sparse Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3234.48 | 540806 | 0.0700048 | 0.14017 | 2.29329e+07 | 1.58951 | 8.19277 | 0.654996 | 0.000886134 | 0.113035 | 0.000211165 | 160 | 7011.93ms | 1834197 |
| simdjson (ondemand) | 2(Loss) | true | 2417.23 | 723648 | 0.279435 | 0.153043 | 6.54242e+08 | 2.10576 | 12.8151 | 2.27955 | 0.00404985 | 0.14556 | 0.000292809 | 160 | 9289.17ms | 1834197 |

----
### Marine IK Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 8217.26 | 853233 | 0.17841 | 0.237107 | 7.41519e+08 | 0.617589 | 2.83564 | 0.193449 | 0.0010572 | 0.0635313 | 0.000174549 | 320 | 5421.57ms | 7351818 |
| simdjson (ondemand) | 2(Loss) | true | 6067.24 | 1.15559e+06 | 0.323919 | 0.00435295 | 1.12091e+09 | 0.840785 | 4.18955 | 0.606498 | 0.00101778 | 0.0847895 | 0.000208834 | 80 | 7362.14ms | 7351818 |

----
### Marine IK Sparse Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 8211.49 | 853833 | 0.297029 | 0.103259 | 5.14556e+08 | 0.617442 | 2.83559 | 0.193437 | 0.00109319 | 0.0634413 | 0.000146984 | 80 | 5436.66ms | 7351818 |
| simdjson (ondemand) | 2(Loss) | true | 6039.83 | 1.16083e+06 | 0.220757 | 0.0734564 | 1.05073e+09 | 0.845145 | 4.1895 | 0.606486 | 0.00103688 | 0.0847886 | 0.000263895 | 160 | 7356.57ms | 7351818 |

----
### Mesh Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1551.87 | 399799 | 0.128856 | 0.00095674 | 2.12317e+07 | 3.29193 | 16.4163 | 2.65053 | 0.00265126 | 0.0554263 | 0.000388811 | 80 | 5200.09ms | 650573 |
| simdjson (ondemand) | 2(Loss) | true | 1280.84 | 484397 | 0.0884257 | 0.0697771 | 2.93549e+07 | 3.98871 | 19.8047 | 2.90631 | 0.00336056 | 0.067563 | 0.000340373 | 160 | 6281.88ms | 650573 |

----
### Mesh Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1667.23 | 372135 | 0.0460864 | 0.363094 | 1.88246e+07 | 3.04259 | 15.2951 | 2.39769 | 0.00225652 | 0.0439472 | 0.000265542 | 640 | 5151.14ms | 650573 |
| simdjson (ondemand) | 2(Loss) | true | 1414.07 | 438759 | 0.100308 | 0.0476686 | 1.54957e+07 | 3.62676 | 18.6438 | 2.64478 | 0.00292773 | 0.0270946 | 0.000373824 | 80 | 6038.24ms | 650573 |

----
### Mesh Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2382.47 | 426774 | 0.094939 | 0.0462121 | 1.31334e+07 | 2.12692 | 10.6286 | 1.66209 | 0.0014314 | 0.054414 | 0.00017985 | 80 | 5525.16ms | 1066167 |
| simdjson (ondemand) | 2(Loss) | true | 2008.53 | 506228 | 0.129358 | 0.0887727 | 1.71531e+07 | 2.52041 | 12.6088 | 1.78376 | 0.00193274 | 0.0604471 | 0.000255635 | 40 | 6519.94ms | 1066167 |

----
### Mesh Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2584.11 | 393472 | 0.0543718 | 0.130867 | 2.92925e+07 | 1.97125 | 9.944 | 1.50772 | 0.00119237 | 0.0461187 | 0.000290215 | 640 | 5431.46ms | 1066167 |
| simdjson (ondemand) | 2(Loss) | true | 2224.9 | 456998 | 0.124147 | 0.04407 | 2.57508e+07 | 2.29726 | 11.9 | 1.62408 | 0.00168931 | 0.0349579 | 0.000143317 | 80 | 6247.73ms | 1066167 |

----
### Mesh Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1397.46 | 443973 | 0.0553044 | 0.0342259 | 3.85844e+07 | 3.64751 | 18.1992 | 2.82604 | 0.00267228 | 0.0447629 | 0.000428147 | 640 | 5732.98ms | 650573 |
| simdjson (ondemand) | 2(Loss) | true | 869.34 | 713685 | 0.0912987 | 0.00699577 | 6.793e+07 | 5.87372 | 32.5306 | 5.73379 | 0.00352813 | 0.0767943 | 0.000501712 | 160 | 9180.89ms | 650573 |

----
### Mesh Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1496.16 | 414684 | 0.225845 | 0.235935 | 2.80677e+08 | 3.38622 | 17.0775 | 2.57328 | 0.00232825 | 0.0360808 | 0.000358967 | 320 | 5680.24ms | 650573 |
| simdjson (ondemand) | 2(Loss) | true | 928.615 | 668129 | 0.0607528 | 0.0345561 | 5.27233e+07 | 5.47025 | 31.369 | 5.47279 | 0.0029418 | 0.0266838 | 0.000160253 | 320 | 8888.18ms | 650573 |

----
### Mesh Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2161.37 | 470432 | 0.116983 | 0.264501 | 9.6914e+07 | 2.34956 | 11.7152 | 1.76877 | 0.00144504 | 0.047496 | 0.000380422 | 320 | 6049.68ms | 1066167 |
| simdjson (ondemand) | 2(Loss) | true | 1359.39 | 747964 | 0.0988756 | 0.029749 | 3.50042e+08 | 3.73728 | 20.3737 | 3.50895 | 0.002019 | 0.114482 | 0.000564522 | 640 | 9582.23ms | 1066167 |

----
### Mesh Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2341.13 | 434310 | 0.0952814 | 0.124066 | 5.47983e+07 | 2.1875 | 11.0303 | 1.61471 | 0.00123425 | 0.0408008 | 0.000176239 | 320 | 5961.21ms | 1066167 |
| simdjson (ondemand) | 2(Loss) | true | 1449.01 | 701705 | 0.111248 | 0.102968 | 1.95003e+08 | 3.50951 | 19.6653 | 3.34979 | 0.00172697 | 0.0845052 | 0.000525047 | 320 | 9295.96ms | 1066167 |

----
### Mesh Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3004.24 | 206520 | 0.10366 | 0.0113092 | 1.46655e+07 | 1.70144 | 9.12911 | 1.28174 | 0.00040998 | 0.0203471 | 0.000133454 | 320 | 5475.62ms | 650573 |
| simdjson (ondemand) | 2(Loss) | true | 2453.25 | 252903 | 0.0427609 | 0.0126052 | 1.49697e+07 | 2.07816 | 10.7272 | 1.31405 | 0.000518767 | 0.0299006 | 0.000161994 | 1280 | 6646.59ms | 650573 |

----
### Mesh Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3014.93 | 205787 | 0.0632071 | 0.027703 | 1.0828e+07 | 1.69634 | 9.1273 | 1.28133 | 0.000421355 | 0.0198809 | 0.000111313 | 640 | 5458.94ms | 650573 |
| simdjson (ondemand) | 2(Loss) | true | 2562.56 | 242116 | 0.0816324 | 0.0308316 | 6.25015e+06 | 1.99301 | 10.7069 | 1.30953 | 0.000454157 | 0.00742656 | 7.78064e-05 | 160 | 6395.46ms | 650573 |

----
### Mesh Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 4418.53 | 230116 | 0.0822112 | 0.0193065 | 2.29053e+07 | 1.15049 | 6.09913 | 0.799492 | 0.000226616 | 0.0285707 | 0.000138468 | 640 | 6067.02ms | 1066167 |
| simdjson (ondemand) | 2(Loss) | true | 3696.32 | 275078 | 0.158497 | 0.177857 | 1.52069e+07 | 1.36616 | 7.06884 | 0.81193 | 0.0002966 | 0.0351931 | 0.000141969 | 80 | 7196.91ms | 1066167 |

----
### Mesh Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 4423.87 | 229838 | 0.138525 | 0.00613029 | 3.2438e+07 | 1.1488 | 6.09803 | 0.799242 | 0.000226641 | 0.0279625 | 0.000114901 | 320 | 6078.79ms | 1066167 |
| simdjson (ondemand) | 2(Loss) | true | 3893.88 | 261122 | 0.0363114 | 0.0512374 | 1.15075e+07 | 1.314 | 7.05652 | 0.809185 | 0.000263417 | 0.0215065 | 0.000101179 | 1280 | 6876.23ms | 1066167 |

----
### Mesh Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2917.94 | 212628 | 0.0346697 | 0.207074 | 6.95587e+06 | 1.74352 | 9.41204 | 1.30681 | 0.000433321 | 0.0173287 | 0.000103321 | 1280 | 5625.98ms | 650573 |
| simdjson (ondemand) | 2(Loss) | true | 2423.09 | 256051 | 0.0811245 | 0.0832221 | 6.90365e+06 | 2.11371 | 11.0268 | 1.38065 | 0.000602008 | 0.0198648 | 8.54919e-05 | 160 | 6765.62ms | 650573 |

----
### Mesh Sparse Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2929.62 | 211780 | 0.0976657 | 0.302948 | 1.369e+07 | 1.74154 | 9.41016 | 1.30638 | 0.000417286 | 0.0170456 | 7.66103e-05 | 320 | 5597.22ms | 650573 |
| simdjson (ondemand) | 2(Loss) | true | 2516.79 | 246518 | 0.190822 | 0.0442435 | 8.85151e+06 | 2.04283 | 11.0064 | 1.37607 | 0.000506438 | 0.00535582 | 7.19366e-05 | 40 | 6543.1ms | 650573 |

----
### Mesh Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 4345.48 | 233985 | 0.0521513 | 0.210465 | 9.52984e+06 | 1.18034 | 6.27194 | 0.814813 | 0.000226426 | 0.024724 | 0.000110088 | 640 | 6191.62ms | 1066167 |
| simdjson (ondemand) | 2(Loss) | true | 3657.32 | 278011 | 0.0470129 | 0.102137 | 2.1866e+07 | 1.39181 | 7.25165 | 0.852557 | 0.000287139 | 0.0300591 | 0.000148662 | 1280 | 7296.85ms | 1066167 |

----
### Mesh Sparse Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 4317.09 | 235523 | 0.0698476 | 0.125859 | 1.73201e+07 | 1.17885 | 6.27073 | 0.81453 | 0.00022745 | 0.0245853 | 9.68774e-05 | 640 | 6224.49ms | 1066167 |
| simdjson (ondemand) | 2(Loss) | true | 3794.41 | 267967 | 0.0730884 | 0.460168 | 1.22746e+07 | 1.34473 | 7.23926 | 0.849789 | 0.000262893 | 0.0202309 | 0.000107429 | 320 | 7033.71ms | 1066167 |

----
### Semantic Scholar Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1432.25 | 5.71863e+06 | 0.276827 | 0.0382918 | 1.00245e+10 | 3.53586 | 11.7024 | 2.11728 | 0.0302482 | 0.118412 | 0.022712 | 40 | 8624.23ms | 8588350 |
| simdjson (ondemand) | 2(Loss) | true | 1272.8 | 6.43502e+06 | 0.152323 | 0.0105235 | 7.68639e+09 | 3.99576 | 12.3235 | 2.31478 | 0.0324746 | 0.130208 | 0.0354233 | 80 | 9727.43ms | 8588350 |

----
### Semantic Scholar Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2016.69 | 4.06134e+06 | 0.191833 | 0.0386564 | 2.428e+09 | 2.5047 | 8.83616 | 1.46155 | 0.0212613 | 0.0732818 | 0.00933838 | 40 | 8086.8ms | 8588350 |
| simdjson (ondemand) | 2(Loss) | true | 1734.78 | 4.72135e+06 | 0.146104 | 0.146757 | 3.80667e+09 | 2.92373 | 9.45862 | 1.65926 | 0.0234742 | 0.085385 | 0.0215179 | 80 | 9120.68ms | 8588350 |

----
### Semantic Scholar Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1640.55 | 6.0328e+06 | 0.248635 | 0.153405 | 8.9996e+09 | 3.08622 | 10.1726 | 1.76521 | 0.0244458 | 0.103433 | 0.0252317 | 40 | 9056.47ms | 10377903 |
| simdjson (ondemand) | 2(Loss) | true | 1494.22 | 6.6236e+06 | 0.219126 | 0.328635 | 8.42628e+09 | 3.38531 | 10.4337 | 1.92585 | 0.0262474 | 0.113162 | 0.0331543 | 40 | 9952.22ms | 10377903 |

----
### Semantic Scholar Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2308.3 | 4.28762e+06 | 0.215657 | 0.0284057 | 3.41995e+09 | 2.19747 | 7.80083 | 1.22268 | 0.0170123 | 0.0661468 | 0.0118648 | 40 | 8450.39ms | 10377903 |
| simdjson (ondemand) | 2(Loss) | true | 2047.93 | 4.83274e+06 | 0.16484 | 0.250538 | 1.90384e+09 | 2.47609 | 8.06325 | 1.3835 | 0.0187994 | 0.0761377 | 0.0206383 | 30 | 9331.91ms | 10377903 |

----
### Semantic Scholar Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 706.953 | 1.15856e+07 | 0.179892 | 0.0565957 | 1.7375e+10 | 7.21238 | 20.9882 | 3.60856 | 0.0637688 | 0.154598 | 0.0399627 | 40 | 8141.24ms | 8588350 |
| simdjson (ondemand) | 2(Loss) | true | 529.584 | 1.54659e+07 | 0.172658 | 0.00349297 | 2.85223e+10 | 9.64901 | 28.4928 | 5.83697 | 0.0864976 | 0.130372 | 0.05129 | 40 | 10808.2ms | 8588350 |

----
### Semantic Scholar Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 827.83 | 9.89392e+06 | 0.226907 | 0.903807 | 1.512e+10 | 6.14356 | 18.1221 | 2.95366 | 0.0551153 | 0.107102 | 0.0242175 | 30 | 7834.86ms | 8588350 |
| simdjson (ondemand) | 2(Loss) | true | 603.463 | 1.35725e+07 | 0.117617 | 0.307638 | 7.64505e+09 | 8.47017 | 25.6282 | 5.18232 | 0.0776098 | 0.0854466 | 0.0268762 | 30 | 10488.6ms | 8588350 |

----
### Semantic Scholar Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 830.194 | 1.19215e+07 | 0.151203 | 0.0404858 | 1.2997e+10 | 6.16026 | 18.1991 | 3.13277 | 0.0517156 | 0.13453 | 0.0401444 | 40 | 8352.15ms | 10377903 |
| simdjson (ondemand) | 2(Loss) | true | 654.481 | 1.51221e+07 | 0.111692 | 0.298144 | 1.14112e+10 | 7.77432 | 23.3997 | 4.74603 | 0.0675373 | 0.113517 | 0.0412361 | 40 | 10604.3ms | 10377903 |

----
### Semantic Scholar Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 974.747 | 1.01535e+07 | 0.187884 | 0.106057 | 1.45571e+10 | 5.21007 | 15.8268 | 2.59072 | 0.0445046 | 0.0955065 | 0.0227872 | 40 | 8050.46ms | 10377903 |
| simdjson (ondemand) | 2(Loss) | true | 743.395 | 1.33134e+07 | 0.119444 | 0.0523435 | 7.58629e+09 | 6.85931 | 21.0292 | 4.2043 | 0.0602924 | 0.076203 | 0.0268271 | 30 | 10268.5ms | 10377903 |

----
### Semantic Scholar Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 5258.23 | 1.55765e+06 | 0.110556 | 0.0197422 | 4.74485e+08 | 0.971647 | 3.18456 | 0.403863 | 0.0107314 | 0.048919 | 0.000389411 | 160 | 9925.49ms | 8588350 |
| simdjson (ondemand) | 2(Loss) | true | 4890.54 | 1.67476e+06 | 0.0949146 | 0.0746974 | 4.04288e+08 | 1.03539 | 3.42962 | 0.42346 | 0.0110381 | 0.0517763 | 0.000524193 | 160 | 5227ms | 8588350 |

----
### Semantic Scholar Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 5663.78 | 1.44612e+06 | 0.110255 | 0.0544975 | 4.06748e+08 | 0.90059 | 2.92935 | 0.348434 | 0.0105581 | 0.0443792 | 0.00041486 | 160 | 9679.11ms | 8588350 |
| simdjson (ondemand) | 2(Loss) | true | 5255.79 | 1.55837e+06 | 0.132795 | 0.142125 | 3.42605e+08 | 0.962715 | 3.17526 | 0.368253 | 0.0108495 | 0.0460277 | 0.000470463 | 80 | 5121.51ms | 8588350 |

----
### Semantic Scholar Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 5942.41 | 1.66551e+06 | 0.189795 | 0.16101 | 7.99378e+08 | 0.85683 | 3.01406 | 0.357212 | 0.00823321 | 0.0460924 | 0.000496243 | 80 | 5204.95ms | 10377903 |
| simdjson (ondemand) | 2(Loss) | true | 5555.46 | 1.78152e+06 | 0.189788 | 0.0745974 | 9.14548e+08 | 0.912233 | 3.07364 | 0.36074 | 0.00864216 | 0.0484914 | 0.000788537 | 80 | 5566.38ms | 10377903 |

----
### Semantic Scholar Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 6389.22 | 1.54904e+06 | 0.273499 | 0.0687251 | 7.1795e+08 | 0.797418 | 2.80323 | 0.311448 | 0.00805273 | 0.0422041 | 0.000386516 | 40 | 5098.57ms | 10377903 |
| simdjson (ondemand) | 2(Loss) | true | 5932.79 | 1.66821e+06 | 0.287093 | 0.643712 | 9.17499e+08 | 0.849715 | 2.86342 | 0.315122 | 0.00846083 | 0.0436263 | 0.000682445 | 40 | 5452.5ms | 10377903 |

----
### Semantic Scholar Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 4234.27 | 1.93433e+06 | 0.25997 | 0.514524 | 1.01151e+09 | 1.20292 | 4.15844 | 0.621082 | 0.0115843 | 0.0491824 | 0.000692389 | 40 | 6010.88ms | 8588350 |
| simdjson (ondemand) | 2(Loss) | true | 3606.84 | 2.27082e+06 | 0.255117 | 0.178049 | 1.34247e+09 | 1.40601 | 4.90269 | 0.745417 | 0.0136399 | 0.0505987 | 0.00101288 | 40 | 7079.32ms | 8588350 |

----
### Semantic Scholar Sparse Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 4524.07 | 1.81043e+06 | 0.103192 | 0.074506 | 5.58439e+08 | 1.12789 | 3.90341 | 0.565714 | 0.0113461 | 0.0445495 | 0.000474747 | 160 | 5900.05ms | 8588350 |
| simdjson (ondemand) | 2(Loss) | true | 3800.71 | 2.15499e+06 | 0.149191 | 0.0810939 | 8.26924e+08 | 1.32986 | 4.64864 | 0.690293 | 0.0134038 | 0.0459864 | 0.000671695 | 80 | 6985.11ms | 8588350 |

----
### Semantic Scholar Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 4966.97 | 1.99259e+06 | 0.178829 | 0.039586 | 1.01579e+09 | 1.02416 | 3.84916 | 0.550874 | 0.00886907 | 0.046239 | 0.00098259 | 80 | 6196.01ms | 10377903 |
| simdjson (ondemand) | 2(Loss) | true | 4129.38 | 2.39676e+06 | 0.169417 | 0.0237624 | 1.31903e+09 | 1.22711 | 4.31233 | 0.631273 | 0.010849 | 0.0474534 | 0.00108306 | 80 | 7481.69ms | 10377903 |

----
### Semantic Scholar Sparse Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 5332.58 | 1.85598e+06 | 0.205623 | 0.0553766 | 5.82568e+08 | 0.958354 | 3.6386 | 0.50517 | 0.00867017 | 0.0423433 | 0.000536527 | 40 | 6063.8ms | 10377903 |
| simdjson (ondemand) | 2(Loss) | true | 4345.36 | 2.27763e+06 | 0.141335 | 0.0125618 | 1.65801e+09 | 1.16559 | 4.10182 | 0.585601 | 0.0106829 | 0.0436101 | 0.000933483 | 160 | 7346.97ms | 10377903 |

----
### Twitter Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2784.79 | 159896 | 0.113932 | 0.0273336 | 2.12396e+07 | 1.82825 | 6.57821 | 0.981988 | 0.00850108 | 0.00453652 | 0.000161944 | 640 | 8612.05ms | 466906 |
| simdjson (ondemand) | 2(Loss) | true | 2433.98 | 182941 | 0.107169 | 0.152999 | 2.46002e+07 | 2.07893 | 7.35093 | 1.18609 | 0.0100055 | 0.0074444 | 0.000164444 | 640 | 9550.29ms | 466906 |

----
### Twitter Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3620.51 | 122987 | 0.0467554 | 0.134962 | 8.46491e+06 | 1.39598 | 5.74988 | 0.795722 | 0.00381348 | 0.00080444 | 4.3302e-05 | 2560 | 7475.48ms | 466906 |
| simdjson (ondemand) | 2(Loss) | true | 3032.95 | 146813 | 0.120061 | 0.00669067 | 3.97688e+07 | 1.67399 | 6.52728 | 1.00108 | 0.00574512 | 0.00106767 | 7.09374e-05 | 1280 | 8686.69ms | 466906 |

----
### Twitter Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3443.45 | 174900 | 0.0807871 | 0.214102 | 5.11094e+07 | 1.46915 | 5.5081 | 0.770368 | 0.00568041 | 0.0111367 | 0.00018383 | 2560 | 9343.26ms | 631514 |
| simdjson (ondemand) | 2(Loss) | true | 3161.42 | 190503 | 0.0859922 | 0.0606773 | 1.71752e+07 | 1.61013 | 5.8 | 0.89286 | 0.00705383 | 0.0141763 | 0.000172519 | 640 | 5068.32ms | 631514 |

----
### Twitter Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 4383.4 | 137395 | 0.12466 | 0.142154 | 9.38751e+06 | 1.15228 | 4.89998 | 0.633913 | 0.00244121 | 0.00370813 | 5.18793e-05 | 320 | 8175.22ms | 631514 |
| simdjson (ondemand) | 2(Loss) | true | 3738.49 | 161097 | 0.103983 | 0.0513577 | 1.7959e+07 | 1.36248 | 5.19198 | 0.756523 | 0.00576234 | 0.00589745 | 7.23534e-05 | 640 | 9329.51ms | 631514 |

----
### Twitter Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 942.684 | 472350 | 0.0896268 | 0.0254467 | 5.73526e+07 | 5.42007 | 20.8573 | 3.0105 | 0.0231061 | 0.0101828 | 0.000310147 | 320 | 6115.87ms | 466906 |
| simdjson (ondemand) | 2(Loss) | true | 449.004 | 991697 | 0.13031 | 0.274198 | 2.67198e+08 | 11.3151 | 46.2856 | 9.66234 | 0.0704454 | 0.00782293 | 0.000597136 | 160 | 6289.71ms | 466906 |

----
### Twitter Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1016.33 | 438120 | 0.0703158 | 0.355203 | 6.07397e+07 | 5.04122 | 20.0099 | 2.82059 | 0.0203918 | 0.00302838 | 0.000180356 | 640 | 5917.32ms | 466906 |
| simdjson (ondemand) | 2(Loss) | true | 464.35 | 958925 | 0.0988154 | 0.108871 | 2.87322e+08 | 10.9343 | 45.4405 | 9.47267 | 0.0674586 | 0.00116967 | 0.000129168 | 320 | 6230.47ms | 466906 |

----
### Twitter Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1196.09 | 503522 | 0.0884194 | 0.0630348 | 6.3428e+07 | 4.25923 | 16.3986 | 2.38258 | 0.016274 | 0.0150462 | 0.000289399 | 320 | 6493.79ms | 631514 |
| simdjson (ondemand) | 2(Loss) | true | 632.293 | 952499 | 0.101782 | 0.028385 | 3.00759e+08 | 8.02037 | 34.2457 | 7.0823 | 0.0411726 | 0.0146095 | 0.000515735 | 320 | 6060.15ms | 631514 |

----
### Twitter Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1282.9 | 469449 | 0.134603 | 0.0167961 | 6.38863e+07 | 3.98103 | 15.7692 | 2.2414 | 0.0143033 | 0.00684561 | 0.00021683 | 160 | 6279.04ms | 631514 |
| simdjson (ondemand) | 2(Loss) | true | 653.777 | 921199 | 0.142574 | 0.0306138 | 2.76e+08 | 7.74568 | 33.6158 | 6.94086 | 0.0391608 | 0.00664757 | 0.000238969 | 160 | 5974.9ms | 631514 |

----
### Twitter Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 8552.96 | 52061 | 0.0506943 | 0.0898002 | 1.78314e+06 | 0.591311 | 2.98616 | 0.298148 | 0.000729078 | 1.85112e-05 | 1.07858e-05 | 2560 | 5927.11ms | 466906 |
| simdjson (ondemand) | 2(Loss) | true | 7249.69 | 61420 | 0.0509761 | 0.060425 | 627383 | 0.701253 | 3.56235 | 0.378995 | 0.000962874 | 2.99846e-06 | 2.0581e-06 | 640 | 6886.28ms | 466906 |

----
### Twitter Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 8760.05 | 50830.3 | 0.122284 | 0.0391308 | 1.88926e+07 | 0.579447 | 2.9427 | 0.288253 | 0.000759123 | 1.76702e-05 | 1.22912e-05 | 4890 | 5890.77ms | 466906 |
| simdjson (ondemand) | 2(Loss) | true | 7468.37 | 59621.6 | 0.0909331 | 0.00816325 | 88180.7 | 0.689738 | 3.51881 | 0.369085 | 0.000985566 | 2.14176e-06 | 1.28506e-06 | 30 | 6840.39ms | 466906 |

----
### Twitter Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 9626.39 | 62563.3 | 0.0258904 | 0.119831 | 1.28299e+06 | 0.526286 | 2.63401 | 0.241277 | 0.000615189 | 6.24979e-05 | 7.33071e-06 | 4890 | 6977.15ms | 631514 |
| simdjson (ondemand) | 2(Loss) | true | 8577.66 | 70212.5 | 0.0265356 | 0.015751 | 888644 | 0.593637 | 2.99949 | 0.29635 | 0.000749279 | 1.77092e-05 | 8.6715e-06 | 2560 | 7773.49ms | 631514 |

----
### Twitter Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 9742.14 | 61820 | 0.100683 | 0.0972187 | 2.47944e+06 | 0.518419 | 2.60181 | 0.233962 | 0.000631496 | 2.51182e-05 | 7.52903e-06 | 640 | 6942.04ms | 631514 |
| simdjson (ondemand) | 2(Loss) | true | 8696.9 | 69249.8 | 0.0234555 | 0.0705004 | 1.29013e+06 | 0.584826 | 2.96729 | 0.289023 | 0.000763193 | 1.46902e-05 | 3.93316e-06 | 4890 | 7737.96ms | 631514 |

----
### Twitter Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 6206.38 | 71744.9 | 0.0285196 | 0.00595168 | 2.04729e+06 | 0.821879 | 4.33287 | 0.576073 | 0.00126953 | 7.18956e-06 | 5.38768e-06 | 4890 | 7921.7ms | 466906 |
| simdjson (ondemand) | 2(Loss) | true | 4759.98 | 93545.9 | 0.0546069 | 0.128816 | 1.67003e+06 | 1.06608 | 5.7026 | 0.852394 | 0.00195616 | 3.73469e-06 | 2.54334e-06 | 640 | 5147.1ms | 466906 |

----
### Twitter Sparse Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 6274.45 | 70966.6 | 0.0413102 | 0.0878726 | 2.2002e+06 | 0.81126 | 4.28931 | 0.566178 | 0.00128304 | 6.91303e-06 | 5.11261e-06 | 2560 | 7889.61ms | 466906 |
| simdjson (ondemand) | 2(Loss) | true | 4823.16 | 92320.4 | 0.0554621 | 0.120611 | 1.67791e+06 | 1.05524 | 5.65906 | 0.842485 | 0.00198372 | 1.26665e-05 | 4.36383e-06 | 640 | 5133.88ms | 466906 |

----
### Twitter Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 7317.76 | 82301 | 0.0269032 | 0.0886909 | 2.39733e+06 | 0.693709 | 3.65178 | 0.4464 | 0.000750352 | 7.9246e-05 | 7.85239e-06 | 4890 | 8992.41ms | 631514 |
| simdjson (ondemand) | 2(Loss) | true | 5849.85 | 102953 | 0.0540505 | 0.0236314 | 3.96356e+06 | 0.870739 | 4.58793 | 0.647753 | 0.00158049 | 3.87276e-05 | 1.61541e-05 | 1280 | 5641.8ms | 631514 |

----
### Twitter Sparse Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 7392.28 | 81471.3 | 0.062827 | 0.0124687 | 1.28118e+07 | 0.687361 | 3.61956 | 0.439072 | 0.000753151 | 5.63355e-05 | 1.76157e-05 | 4890 | 8945.03ms | 631514 |
| simdjson (ondemand) | 2(Loss) | true | 5885.5 | 102329 | 0.0524897 | 0.200841 | 1.84641e+06 | 0.862636 | 4.55574 | 0.640426 | 0.00158998 | 4.23214e-05 | 1.75892e-05 | 640 | 5635.11ms | 631514 |

----
### Update Center Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 920.477 | 552181 | 0.0844171 | 0.0288472 | 6.95302e+07 | 5.54207 | 15.6812 | 2.91933 | 0.0578332 | 0.0493978 | 0.000887175 | 320 | 7138.06ms | 532959 |
| simdjson (ondemand) | 2(Loss) | true | 809.379 | 627975 | 0.0721265 | 0.196347 | 1.31297e+08 | 6.30912 | 17.2621 | 3.38651 | 0.0627745 | 0.0739564 | 0.000964785 | 640 | 8080.04ms | 532959 |

----
### Update Center Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1197.65 | 424389 | 0.0887306 | 0.1947 | 4.53758e+07 | 4.25276 | 12.7079 | 2.23127 | 0.044488 | 0.0347122 | 0.000511502 | 320 | 6889.45ms | 532959 |
| simdjson (ondemand) | 2(Loss) | true | 1030.71 | 493125 | 0.0531976 | 0.242221 | 4.40432e+07 | 4.9823 | 14.2946 | 2.70038 | 0.0490747 | 0.0539493 | 0.000645855 | 640 | 7855.76ms | 532959 |

----
### Update Center Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1167.44 | 575735 | 0.0872461 | 0.23866 | 1.6148e+08 | 4.38406 | 12.6919 | 2.26988 | 0.0433132 | 0.0516666 | 0.00112733 | 640 | 7435.19ms | 704785 |
| simdjson (ondemand) | 2(Loss) | true | 1072 | 626994 | 0.132233 | 0.0725912 | 5.49919e+07 | 4.78331 | 13.3347 | 2.56297 | 0.0457776 | 0.0678336 | 0.000571132 | 80 | 8092.43ms | 704785 |

----
### Update Center Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1518.03 | 442768 | 0.192181 | 0.0286265 | 5.79247e+07 | 3.38727 | 10.4408 | 1.74904 | 0.0330524 | 0.0369082 | 0.000613574 | 80 | 7170.14ms | 704785 |
| simdjson (ondemand) | 2(Loss) | true | 1349.17 | 498185 | 0.0774361 | 0.065081 | 4.76231e+07 | 3.77595 | 11.0927 | 2.0447 | 0.0353486 | 0.0504357 | 0.000648074 | 320 | 7887.23ms | 704785 |

----
### Update Center Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 650.846 | 780937 | 0.0875084 | 0.0268236 | 1.49445e+08 | 7.83872 | 24.9407 | 4.56727 | 0.0644497 | 0.0498894 | 0.00161329 | 320 | 10046ms | 532959 |
| simdjson (ondemand) | 2(Loss) | true | 391.983 | 1.29666e+06 | 0.0615331 | 0.102381 | 2.03714e+08 | 12.997 | 38.5448 | 7.99698 | 0.132887 | 0.0779704 | 0.00194543 | 320 | 8196.74ms | 532959 |

----
### Update Center Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 788.111 | 644921 | 0.0566325 | 0.0390668 | 8.53736e+07 | 6.50565 | 21.9716 | 3.87949 | 0.0505108 | 0.0334 | 0.00082874 | 640 | 9737.5ms | 532959 |
| simdjson (ondemand) | 2(Loss) | true | 439.138 | 1.15743e+06 | 0.0814695 | 0.00754797 | 1.42264e+08 | 11.6745 | 35.5849 | 7.31209 | 0.119496 | 0.0507773 | 0.00131313 | 160 | 8110.71ms | 532959 |

----
### Update Center Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 829.7 | 810094 | 0.188913 | 0.0654694 | 9.36813e+07 | 6.16652 | 20.1578 | 3.72188 | 0.0479111 | 0.0514061 | 0.00119409 | 40 | 5163.03ms | 704785 |
| simdjson (ondemand) | 2(Loss) | true | 521.716 | 1.28832e+06 | 0.157811 | 0.0189378 | 1.65341e+08 | 9.81868 | 29.4541 | 6.05562 | 0.0964949 | 0.0729219 | 0.00179792 | 40 | 8177.63ms | 704785 |

----
### Update Center Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 990.889 | 678316 | 0.0833654 | 0.085209 | 1.02326e+08 | 5.14851 | 17.9143 | 3.2021 | 0.0373537 | 0.035529 | 0.000815639 | 320 | 5040.38ms | 704785 |
| simdjson (ondemand) | 2(Loss) | true | 584.502 | 1.14993e+06 | 0.226294 | 0.0744339 | 2.03146e+08 | 8.76462 | 27.2133 | 5.53692 | 0.0853558 | 0.0482278 | 0.00144318 | 30 | 8055.21ms | 704785 |

----
### Update Center Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 4001.77 | 127011 | 0.0559018 | 0.055709 | 1.29055e+07 | 1.27425 | 4.21905 | 0.560311 | 0.0116417 | 0.000659923 | 5.85983e-05 | 2560 | 6877.03ms | 532959 |
| simdjson (ondemand) | 2(Loss) | true | 3487.8 | 145728 | 0.197513 | 0.00116654 | 1.32555e+07 | 1.47618 | 4.76443 | 0.685381 | 0.0127126 | 0.00185248 | 4.95465e-05 | 160 | 7928.08ms | 532959 |

----
### Update Center Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 4871.71 | 104331 | 0.217689 | 0.00508624 | 8.25316e+06 | 1.05248 | 3.77869 | 0.464008 | 0.00990359 | 0.000389512 | 2.48964e-05 | 160 | 6514.36ms | 532959 |
| simdjson (ondemand) | 2(Loss) | true | 4171.01 | 121858 | 0.0327204 | 0.0169204 | 4.06988e+06 | 1.22431 | 4.32172 | 0.588206 | 0.00975957 | 0.000898608 | 2.99031e-05 | 2560 | 7355.83ms | 532959 |

----
### Update Center Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 4691.14 | 143278 | 0.0876679 | 0.452765 | 1.00976e+07 | 1.0887 | 3.62681 | 0.479696 | 0.00914887 | 0.00111861 | 3.99634e-05 | 640 | 7707.65ms | 704785 |
| simdjson (ondemand) | 2(Loss) | true | 4181.08 | 160756 | 0.0737979 | 0.0362214 | 3.60299e+07 | 1.22509 | 3.94887 | 0.533664 | 0.0105345 | 0.0020956 | 0.000105264 | 2560 | 8623.76ms | 704785 |

----
### Update Center Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 5618.33 | 119633 | 0.0433465 | 0.00763855 | 6.88409e+06 | 0.908784 | 3.29425 | 0.406903 | 0.00727695 | 0.000506359 | 3.20704e-05 | 2560 | 7281.81ms | 704785 |
| simdjson (ondemand) | 2(Loss) | true | 5079.81 | 132315 | 0.0320436 | 0.0034965 | 4.60194e+06 | 1.00611 | 3.61377 | 0.460139 | 0.00756242 | 0.00143537 | 4.81203e-05 | 2560 | 7886.95ms | 704785 |

----
### Update Center Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3116.69 | 163080 | 0.0497506 | 0.0148237 | 8.42574e+06 | 1.64327 | 5.47805 | 0.867137 | 0.0140076 | 0.000512751 | 5.76161e-05 | 1280 | 8760.23ms | 532959 |
| simdjson (ondemand) | 2(Loss) | true | 2714.68 | 187230 | 0.0506757 | 0.0980369 | 1.15228e+07 | 1.88285 | 5.94805 | 0.945747 | 0.0181073 | 0.00212807 | 0.000105817 | 1280 | 9986.37ms | 532959 |

----
### Update Center Sparse Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3652.09 | 139172 | 0.0765374 | 0.100582 | 7.26161e+06 | 1.39708 | 5.03705 | 0.770752 | 0.0113398 | 0.000238987 | 2.55736e-05 | 640 | 8251.19ms | 532959 |
| simdjson (ondemand) | 2(Loss) | true | 3139.26 | 161907 | 0.049283 | 0.0825535 | 8.14963e+06 | 1.62241 | 5.50526 | 0.848596 | 0.0150788 | 0.00115255 | 3.89087e-05 | 1280 | 9430.91ms | 532959 |

----
### Update Center Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3775.15 | 178042 | 0.155153 | 0.202319 | 1.22092e+07 | 1.35348 | 4.62968 | 0.695246 | 0.0115548 | 0.00121375 | 6.12243e-05 | 160 | 9546.76ms | 704785 |
| simdjson (ondemand) | 2(Loss) | true | 3411.08 | 197045 | 0.171689 | 0.012321 | 9.15602e+06 | 1.50705 | 4.88118 | 0.738366 | 0.0135997 | 0.00221486 | 0.000112321 | 80 | 5260.17ms | 704785 |

----
### Update Center Sparse Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 4329.67 | 155239 | 0.124675 | 0.0711989 | 5.99355e+06 | 1.17801 | 4.29717 | 0.622334 | 0.0098399 | 0.000566103 | 2.65418e-05 | 160 | 9055.74ms | 704785 |
| simdjson (ondemand) | 2(Loss) | true | 3875.29 | 173441 | 0.0335692 | 0.195359 | 8.67816e+06 | 1.31281 | 4.54607 | 0.664866 | 0.0115103 | 0.00148301 | 6.11911e-05 | 2560 | 9992ms | 704785 |

----
### Apache Builds Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2019.07 | 1243.18 | 0.0812953 | 0.0594747 | 4994.72 | 2.64072 | 10.1284 | 1.69301 | 0.00133927 | 7.98727e-05 | 2.84372e-05 | 4890 | 844.901ms | 2632 |
| simdjson (ondemand) | 2(Loss) | true | 1638.29 | 1532.13 | 0.0804858 | 0.241699 | 3892.85 | 3.23475 | 11.5828 | 2.19567 | 0.00231867 | 5.61004e-05 | 1.38025e-05 | 2560 | 904.341ms | 2632 |

----
### Apache Builds Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2625.73 | 955.952 | 0.152645 | 0.022796 | 2725.5 | 2.03868 | 8.31839 | 1.26254 | 0.00125261 | 2.87923e-05 | 8.01434e-06 | 1280 | 821.466ms | 2632 |
| simdjson (ondemand) | 2(Loss) | true | 1954.02 | 1284.57 | 0.0840918 | 0.15204 | 5706 | 2.73549 | 9.74658 | 1.76558 | 0.00299624 | 4.83276e-05 | 2.2066e-05 | 4890 | 853.144ms | 2632 |

----
### Apache Builds Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2375.51 | 1352.92 | 0.0929412 | 0.118331 | 7731.62 | 2.23095 | 8.85341 | 1.42819 | 0.00117208 | 8.7261e-05 | 4.35091e-05 | 4890 | 880.66ms | 3370 |
| simdjson (ondemand) | 2(Loss) | true | 2068.69 | 1553.59 | 0.0616866 | 0.270842 | 4491.19 | 2.55547 | 9.36113 | 1.73205 | 0.00166627 | 0.000118148 | 6.08642e-05 | 4890 | 901.808ms | 3370 |

----
### Apache Builds Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3082.47 | 1042.63 | 0.214832 | 0.035155 | 150.516 | 1.74023 | 7.31009 | 1.06736 | 0.0011276 | 1.97824e-05 | 0 | 30 | 830.385ms | 3370 |
| simdjson (ondemand) | 2(Loss) | true | 2511.16 | 1279.84 | 0.074102 | 0.0758726 | 4398.26 | 2.1137 | 7.927 | 1.39614 | 0.000892392 | 3.24043e-05 | 8.25278e-06 | 4890 | 855.818ms | 3370 |

----
### Apache Builds Small Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1315.53 | 1908.03 | 0.109832 | 0.0554983 | 175.666 | 4.00874 | 15.9103 | 2.76482 | 0.00415084 | 1.8997e-05 | 0 | 40 | 912.378ms | 2632 |
| simdjson (ondemand) | 2(Loss) | true | 759.724 | 3303.93 | 0.0930459 | 0.0365593 | 378.02 | 6.87048 | 29.1755 | 5.99088 | 0.009394 | 4.74924e-05 | 0 | 40 | 1051.87ms | 2632 |

----
### Apache Builds Small Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1554.4 | 1614.82 | 0.100586 | 0.0693283 | 422.124 | 3.40459 | 13.9354 | 2.30205 | 0.0040701 | 5.69909e-05 | 3.79939e-05 | 160 | 891.6ms | 2632 |
| simdjson (ondemand) | 2(Loss) | true | 828.399 | 3030.03 | 0.0629235 | 0.112085 | 290.809 | 6.3085 | 27.3397 | 5.56079 | 0.00952698 | 0.000156725 | 8.54863e-05 | 80 | 1034.38ms | 2632 |

----
### Apache Builds Small Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1626.05 | 1976.5 | 0.0513483 | 0.110976 | 5036.78 | 3.21569 | 13.0546 | 2.227 | 0.0034459 | 4.90312e-05 | 2.13601e-05 | 4890 | 917.805ms | 3370 |
| simdjson (ondemand) | 2(Loss) | true | 994.182 | 3232.69 | 0.0460701 | 0.125867 | 10846.2 | 5.26342 | 22.7288 | 4.61988 | 0.00698992 | 7.83407e-05 | 2.7307e-05 | 4890 | 1040.16ms | 3370 |

----
### Apache Builds Small Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1885.12 | 1704.87 | 0.0930266 | 0.0150282 | 402.454 | 2.80323 | 11.6261 | 1.88872 | 0.00327337 | 1.8546e-05 | 1.8546e-06 | 160 | 900.372ms | 3370 |
| simdjson (ondemand) | 2(Loss) | true | 1070.53 | 3002.15 | 0.0841905 | 0.124365 | 8177.16 | 4.87522 | 21.4131 | 4.3092 | 0.00724059 | 4.26558e-05 | 9.73665e-06 | 1280 | 1027.49ms | 3370 |

----
### Apache Builds Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3237.97 | 775.199 | 0.148086 | 0.0893939 | 6444.09 | 1.67438 | 6.73518 | 0.993161 | 0.00064341 | 3.44199e-05 | 1.71711e-05 | 4890 | 793.988ms | 2632 |
| simdjson (ondemand) | 2(Loss) | true | 2558.08 | 981.233 | 0.108569 | 0.159918 | 34.0471 | 2.09972 | 7.9753 | 1.40995 | 0.000379939 | 0 | 0 | 30 | 815.464ms | 2632 |

----
### Apache Builds Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3784.27 | 663.291 | 0.163892 | 0.0908466 | 378.157 | 1.44216 | 5.72606 | 0.74886 | 0.000996153 | 1.42477e-05 | 0 | 320 | 786.581ms | 2632 |
| simdjson (ondemand) | 2(Loss) | true | 2906.59 | 863.578 | 0.271749 | 0.516253 | 26930.7 | 1.85841 | 6.95023 | 1.16375 | 0.0010946 | 2.18329e-05 | 7.53663e-06 | 4890 | 809.561ms | 2632 |

----
### Apache Builds Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3911.6 | 821.629 | 0.134577 | 0.0155013 | 1564.96 | 1.38623 | 5.60326 | 0.807419 | 0.000891135 | 1.66914e-05 | 3.47737e-06 | 1280 | 795.375ms | 3370 |
| simdjson (ondemand) | 2(Loss) | true | 3245.77 | 990.174 | 0.0885483 | 0.0737472 | 1967.99 | 1.6587 | 6.36558 | 1.07953 | 0.00029975 | 1.70391e-05 | 9.50482e-06 | 2560 | 814.079ms | 3370 |

----
### Apache Builds Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 4609.52 | 697.227 | 0.360021 | 0.232189 | 16130.4 | 1.18136 | 4.80564 | 0.616321 | 0.00089751 | 3.54692e-05 | 1.75028e-05 | 2560 | 790.115ms | 3370 |
| simdjson (ondemand) | 2(Loss) | true | 3744.67 | 858.256 | 0.192135 | 0.0225697 | 870.16 | 1.45201 | 5.56499 | 0.88724 | 0.000593472 | 7.23294e-05 | 4.35831e-05 | 320 | 804.798ms | 3370 |

----
### Apache Builds Small Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2537.54 | 989.175 | 0.164087 | 0.0682853 | 105.379 | 2.11733 | 8.8997 | 1.44263 | 0.000759878 | 5.69909e-05 | 1.8997e-05 | 40 | 815.053ms | 2632 |
| simdjson (ondemand) | 2(Loss) | true | 2163.31 | 1160.29 | 0.0654316 | 0.186565 | 92.2213 | 2.46848 | 9.77736 | 1.77622 | 0.000759878 | 9.49848e-06 | 0 | 160 | 831.257ms | 2632 |

----
### Apache Builds Small Sparse Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2978.24 | 842.803 | 0.0870035 | 0.206102 | 172.058 | 1.81786 | 7.87842 | 1.19795 | 0.00113982 | 9.49848e-06 | 2.37462e-06 | 320 | 801.849ms | 2632 |
| simdjson (ondemand) | 2(Loss) | true | 2441.87 | 1027.93 | 0.0450591 | 0.0914232 | 137.3 | 2.19821 | 8.75228 | 1.53002 | 0.00204752 | 1.30604e-05 | 2.37462e-06 | 640 | 825.391ms | 2632 |

----
### Apache Builds Small Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3072.98 | 1045.85 | 0.151905 | 0.0200236 | 1615.34 | 1.74353 | 7.38991 | 1.1549 | 0.000586517 | 1.15912e-05 | 1.39095e-06 | 640 | 820.996ms | 3370 |
| simdjson (ondemand) | 2(Loss) | true | 2726.35 | 1178.82 | 0.0940083 | 0.0736752 | 3143.91 | 1.96565 | 7.7635 | 1.36558 | 0.00105967 | 6.7577e-05 | 3.88307e-05 | 2560 | 833.933ms | 3370 |

----
### Apache Builds Small Sparse Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3565.04 | 901.5 | 0.277672 | 0.367401 | 187.983 | 1.51255 | 6.5908 | 0.962315 | 0.000900099 | 0 | 0 | 30 | 808.445ms | 3370 |
| simdjson (ondemand) | 2(Loss) | true | 3175.89 | 1011.96 | 0.100236 | 0.186787 | 1317.01 | 1.69058 | 6.96319 | 1.17335 | 0.000897162 | 2.10961e-05 | 1.27504e-05 | 1280 | 821.452ms | 3370 |

----
### Canada Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 966.441 | 4887.57 | 0.0561018 | 0.0644987 | 19247.8 | 5.33502 | 25.2683 | 4.45165 | 0.00384529 | 0.000125634 | 6.92446e-05 | 2560 | 1215.6ms | 4953 |
| simdjson (ondemand) | 2(Loss) | true | 830.039 | 5690.75 | 0.0451139 | 0.122422 | 16873.3 | 6.21944 | 29.1014 | 5.09348 | 0.00697384 | 0.00013983 | 8.17055e-05 | 2560 | 1296.09ms | 4953 |

----
### Canada Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1160.18 | 4071.38 | 0.0412949 | 0.0390515 | 13822.4 | 4.44028 | 21.2669 | 3.54492 | 0.00295039 | 9.54989e-05 | 4.17421e-05 | 4890 | 1220.08ms | 4953 |
| simdjson (ondemand) | 2(Loss) | true | 973.703 | 4851.12 | 0.0491482 | 0.109415 | 14552.5 | 5.30953 | 25.0699 | 4.18191 | 0.00593146 | 7.76833e-05 | 3.75404e-05 | 2560 | 1300.97ms | 4953 |

----
### Canada Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2219 | 5115.2 | 0.183954 | 0.139259 | 2656.23 | 2.33913 | 11.2745 | 1.90052 | 0.00153476 | 0.000145634 | 9.52221e-05 | 30 | 1239.92ms | 11902 |
| simdjson (ondemand) | 2(Loss) | true | 1867.04 | 6079.48 | 0.125282 | 0.114759 | 18563.6 | 2.77572 | 12.9267 | 2.15964 | 0.00287977 | 4.09595e-05 | 2.17926e-05 | 320 | 1336.52ms | 11902 |

----
### Canada Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2613.54 | 4343 | 0.037256 | 0.0833706 | 12802.1 | 1.97734 | 9.60696 | 1.52243 | 0.000923166 | 3.53604e-05 | 1.81441e-05 | 4890 | 1253.97ms | 11902 |
| simdjson (ondemand) | 2(Loss) | true | 2180.38 | 5205.81 | 0.0422769 | 0.00696157 | 23686 | 2.37835 | 11.2443 | 1.77911 | 0.0024743 | 2.64258e-05 | 1.09964e-05 | 4890 | 1339.87ms | 11902 |

----
### Canada Small Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 875.348 | 5396.2 | 0.05996 | 0.195949 | 13400.1 | 5.82659 | 28.2118 | 5.10236 | 0.00430957 | 7.2557e-05 | 3.10733e-05 | 1280 | 1263.67ms | 4953 |
| simdjson (ondemand) | 2(Loss) | true | 760.614 | 6210.18 | 0.101594 | 0.00362296 | 3184.45 | 6.8211 | 33.2053 | 6.00242 | 0.00699071 | 4.5427e-05 | 1.00949e-05 | 80 | 1353.78ms | 4953 |

----
### Canada Small Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1061.66 | 4449.2 | 0.13799 | 0.0628931 | 1130.79 | 4.90307 | 24.2112 | 4.19544 | 0.00313615 | 0.000161518 | 7.40292e-05 | 30 | 1267.48ms | 4953 |
| simdjson (ondemand) | 2(Loss) | true | 866.55 | 5450.98 | 0.0321164 | 0.00746158 | 14986.9 | 5.96419 | 29.252 | 5.1064 | 0.00650941 | 0.000104376 | 5.47065e-05 | 4890 | 1361.24ms | 4953 |

----
### Canada Small Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2040.46 | 5562.79 | 0.0601655 | 0.030162 | 28676.1 | 2.52365 | 12.2667 | 2.12553 | 0.00164163 | 6.72484e-05 | 3.32468e-05 | 2560 | 1284ms | 11902 |
| simdjson (ondemand) | 2(Loss) | true | 1742.29 | 6514.79 | 0.0314897 | 0.0526898 | 20580 | 2.95153 | 14.4105 | 2.49311 | 0.00287503 | 5.47587e-05 | 2.9192e-05 | 4890 | 1382.58ms | 11902 |

----
### Canada Small Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2422.39 | 4685.72 | 0.0569532 | 0.103191 | 18231.8 | 2.12959 | 10.6012 | 1.74803 | 0.00107394 | 2.63874e-05 | 1.21434e-05 | 2560 | 1290.4ms | 11902 |
| simdjson (ondemand) | 2(Loss) | true | 1984.13 | 5720.7 | 0.0333808 | 0.029651 | 17832 | 2.60408 | 12.7218 | 2.11183 | 0.0029879 | 2.51371e-05 | 1.13229e-05 | 4890 | 1389.56ms | 11902 |

----
### Canada Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 8064.96 | 585.688 | 0.195845 | 0.00640314 | 105.256 | 0.686024 | 3.31415 | 0.429235 | 0.000403796 | 1.00949e-05 | 5.04745e-06 | 80 | 773.831ms | 4953 |
| simdjson (ondemand) | 2(Loss) | true | 7065.17 | 668.569 | 0.0920697 | 0.139096 | 60.6242 | 0.775303 | 3.85766 | 0.464567 | 0.000403796 | 8.83303e-06 | 1.26186e-06 | 160 | 780.603ms | 4953 |

----
### Canada Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 8268.48 | 571.271 | 0.0973146 | 0.0246906 | 791.19 | 0.671897 | 3.28346 | 0.421967 | 0.000404427 | 9.54283e-06 | 4.73198e-06 | 2560 | 769.26ms | 4953 |
| simdjson (ondemand) | 2(Loss) | true | 7245.54 | 651.925 | 0.124592 | 0.195193 | 52.7791 | 0.759355 | 3.82536 | 0.457299 | 0.000403796 | 5.04745e-06 | 0 | 80 | 781.405ms | 4953 |

----
### Canada Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 12881.6 | 881.152 | 0.0453287 | 0.0843003 | 102.101 | 0.412241 | 2.04747 | 0.203075 | 0.000168039 | 3.80713e-06 | 3.93841e-07 | 640 | 806.429ms | 11902 |
| simdjson (ondemand) | 2(Loss) | true | 11001 | 1031.78 | 0.0382207 | 0.0704115 | 760.466 | 0.48542 | 2.39918 | 0.228281 | 0.000168262 | 6.23703e-06 | 1.68383e-06 | 4890 | 819.62ms | 11902 |

----
### Canada Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 13176.4 | 861.439 | 0.0734013 | 0.290874 | 255.88 | 0.407345 | 2.03453 | 0.20005 | 0.000168039 | 8.00811e-06 | 3.28201e-06 | 640 | 804.426ms | 11902 |
| simdjson (ondemand) | 2(Loss) | true | 11119.9 | 1020.75 | 0.0705482 | 0.0623505 | 2535.82 | 0.480232 | 2.38573 | 0.225256 | 0.000168331 | 6.68376e-06 | 2.8522e-06 | 4890 | 818.169ms | 11902 |

----
### Canada Small Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 5994.15 | 788.026 | 0.115202 | 0.164622 | 4030.03 | 0.903969 | 4.71573 | 0.741369 | 0.000607386 | 1.77538e-05 | 1.12716e-05 | 4890 | 793.456ms | 4953 |
| simdjson (ondemand) | 2(Loss) | true | 5448.23 | 866.987 | 0.0684389 | 0.0542319 | 1721.63 | 0.986434 | 5.23945 | 0.77024 | 0.000606437 | 1.52765e-05 | 7.63826e-06 | 4890 | 801.995ms | 4953 |

----
### Canada Small Sparse Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 6142.31 | 769.019 | 0.102072 | 0.253398 | 98.5846 | 0.885656 | 4.68464 | 0.734101 | 0.000605694 | 8.83303e-06 | 1.26186e-06 | 160 | 791.349ms | 4953 |
| simdjson (ondemand) | 2(Loss) | true | 5507.71 | 857.625 | 0.1317 | 0.207396 | 102.06 | 0.980118 | 5.20715 | 0.762972 | 0.000605694 | 7.57117e-06 | 2.52372e-06 | 80 | 799.764ms | 4953 |

----
### Canada Small Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 10451.5 | 1086.03 | 0.0521139 | 0.0654789 | 1566.39 | 0.514127 | 2.63494 | 0.333641 | 0.000252351 | 7.52567e-06 | 4.07211e-06 | 4890 | 823.882ms | 11902 |
| simdjson (ondemand) | 2(Loss) | true | 9308.23 | 1219.42 | 0.064197 | 0.0181381 | 2996.7 | 0.573084 | 2.97421 | 0.355487 | 0.000253021 | 8.40195e-06 | 4.57039e-06 | 4890 | 834.016ms | 11902 |

----
### Canada Small Sparse Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 10606.5 | 1070.16 | 0.0682562 | 0.266769 | 85.3697 | 0.505756 | 2.62191 | 0.330533 | 0.000252058 | 4.7261e-06 | 5.25122e-07 | 160 | 822.379ms | 11902 |
| simdjson (ondemand) | 2(Loss) | true | 9398.08 | 1207.76 | 0.0310212 | 0.122146 | 89.8379 | 0.567446 | 2.96076 | 0.352462 | 0.000256259 | 3.41329e-06 | 3.93841e-07 | 640 | 834.105ms | 11902 |

----
### CitmCatalog Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1225.7 | 2507.7 | 0.0669507 | 0.238174 | 13783.9 | 4.22923 | 16.502 | 2.91188 | 0.00159354 | 9.8157e-05 | 4.61281e-05 | 4890 | 974.247ms | 3223 |
| simdjson (ondemand) | 2(Loss) | true | 1087.12 | 2827.36 | 0.0510894 | 0.156561 | 10203.1 | 4.78565 | 17.8958 | 3.21378 | 0.00275944 | 8.82588e-05 | 3.84506e-05 | 4890 | 1006.43ms | 3223 |

----
### CitmCatalog Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1484.53 | 2070.49 | 0.176985 | 0.332748 | 1074.25 | 3.60494 | 14.6202 | 2.45237 | 0.00110146 | 3.49054e-05 | 0 | 80 | 960.397ms | 3223 |
| simdjson (ondemand) | 2(Loss) | true | 1248.8 | 2461.31 | 0.0599962 | 0.367226 | 5582.37 | 4.1934 | 16.0074 | 2.75334 | 0.00364507 | 5.73272e-05 | 1.85435e-05 | 2560 | 984.726ms | 3223 |

----
### CitmCatalog Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2034.42 | 2737.15 | 0.0458123 | 0.223119 | 7689.02 | 2.56243 | 10.1043 | 1.68145 | 0.00105713 | 4.98026e-05 | 2.29751e-05 | 4890 | 993.402ms | 5839 |
| simdjson (ondemand) | 2(Loss) | true | 1905.3 | 2922.64 | 0.0933316 | 0.00192459 | 4761.98 | 2.73671 | 10.4114 | 1.78952 | 0.00163689 | 2.22106e-05 | 8.56311e-06 | 640 | 1017.84ms | 5839 |

----
### CitmCatalog Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2369.37 | 2350.21 | 0.0790003 | 0.0209379 | 4412.46 | 2.21366 | 9.10858 | 1.43638 | 0.000729604 | 2.79639e-05 | 8.42931e-06 | 1280 | 981.946ms | 5839 |
| simdjson (ondemand) | 2(Loss) | true | 2162.22 | 2575.36 | 0.131264 | 0.0243232 | 7313.91 | 2.42752 | 9.41291 | 1.54444 | 0.00200885 | 3.34496e-05 | 9.3659e-06 | 640 | 1000.27ms | 5839 |

----
### CitmCatalog Small Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 729.679 | 4212.39 | 0.110631 | 0.0409303 | 13899.3 | 7.12977 | 29.3993 | 5.0152 | 0.0042347 | 0.000102292 | 4.75101e-05 | 640 | 1141.4ms | 3223 |
| simdjson (ondemand) | 2(Loss) | true | 458.459 | 6704.39 | 0.0564307 | 0.186489 | 18321.4 | 11.2338 | 51.4958 | 10.5451 | 0.0120067 | 0.000100595 | 4.24197e-05 | 1280 | 1399.34ms | 3223 |

----
### CitmCatalog Small Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 795.657 | 3863.09 | 0.0405174 | 0.00513097 | 11980.1 | 6.52171 | 27.5138 | 4.55538 | 0.00422741 | 6.14195e-05 | 2.88697e-05 | 4890 | 1134.36ms | 3223 |
| simdjson (ondemand) | 2(Loss) | true | 489.534 | 6278.81 | 0.0319301 | 0.014448 | 19654.5 | 10.5415 | 49.6013 | 10.0828 | 0.012582 | 6.68762e-05 | 2.84255e-05 | 4890 | 1377.52ms | 3223 |

----
### CitmCatalog Small Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1230.09 | 4526.9 | 0.0487202 | 0.0961414 | 12452.6 | 4.18341 | 17.0026 | 2.87207 | 0.00230502 | 5.28504e-05 | 2.25451e-05 | 2560 | 1175.72ms | 5839 |
| simdjson (ondemand) | 2(Loss) | true | 819.017 | 6799.01 | 0.0373767 | 0.0398533 | 31579.2 | 6.31072 | 28.8924 | 5.81795 | 0.00828857 | 5.87685e-05 | 2.63723e-05 | 4890 | 1406.55ms | 5839 |

----
### CitmCatalog Small Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1342.83 | 4146.86 | 0.063728 | 0.189962 | 17878.8 | 3.86414 | 16.0041 | 2.62665 | 0.00237151 | 4.14107e-05 | 1.63903e-05 | 2560 | 1161.05ms | 5839 |
| simdjson (ondemand) | 2(Loss) | true | 870.638 | 6395.89 | 0.0765351 | 0.0759677 | 1916.96 | 5.95858 | 27.8477 | 5.56397 | 0.00819918 | 2.56893e-05 | 1.28447e-05 | 80 | 1385.13ms | 5839 |

----
### CitmCatalog Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 4900 | 627.284 | 0.208267 | 0.189436 | 8345.99 | 1.1223 | 4.69594 | 0.447099 | 0.000535707 | 5.01889e-05 | 2.60145e-05 | 4890 | 780.497ms | 3223 |
| simdjson (ondemand) | 2(Loss) | true | 4488.55 | 684.784 | 0.0887433 | 0.268976 | 118.176 | 1.23173 | 5.44648 | 0.683525 | 0.00121199 | 7.75675e-06 | 0 | 320 | 782.271ms | 3223 |

----
### CitmCatalog Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 5050.07 | 608.644 | 0.0737983 | 0.0533689 | 129.122 | 1.10213 | 4.52684 | 0.408936 | 0.000994318 | 1.21199e-05 | 4.36317e-06 | 640 | 776.996ms | 3223 |
| simdjson (ondemand) | 2(Loss) | true | 4709.33 | 652.681 | 0.149553 | 0.096623 | 152.445 | 1.1505 | 5.26714 | 0.644431 | 0.000913357 | 2.32702e-05 | 1.93919e-05 | 160 | 778.088ms | 3223 |

----
### CitmCatalog Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 7466.68 | 745.781 | 0.0675777 | 0.265854 | 1242.05 | 0.724759 | 3.15568 | 0.274533 | 0.00023714 | 1.01216e-05 | 4.41289e-06 | 4890 | 791.898ms | 5839 |
| simdjson (ondemand) | 2(Loss) | true | 6926.38 | 803.956 | 0.0883628 | 0.320538 | 80.7465 | 0.782407 | 3.57784 | 0.400754 | 0.000481675 | 7.49272e-06 | 6.42233e-06 | 160 | 797.404ms | 5839 |

----
### CitmCatalog Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 7710.38 | 722.209 | 0.170884 | 0.0570401 | 7447.96 | 0.706632 | 3.05994 | 0.253468 | 0.000448259 | 1.30636e-05 | 6.23408e-06 | 4890 | 789.141ms | 5839 |
| simdjson (ondemand) | 2(Loss) | true | 7268.16 | 766.15 | 0.205183 | 0.00217533 | 98.8487 | 0.761192 | 3.47885 | 0.379175 | 0.000680767 | 1.71262e-05 | 0 | 40 | 792.62ms | 5839 |

----
### CitmCatalog Small Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3304.2 | 930.238 | 0.0766638 | 0.198358 | 2487.01 | 1.63489 | 7.24356 | 0.946013 | 0.00140351 | 2.43013e-05 | 1.33245e-05 | 4890 | 809.853ms | 3223 |
| simdjson (ondemand) | 2(Loss) | true | 3029.6 | 1014.56 | 0.0627513 | 0.0165721 | 1982.01 | 1.75408 | 8.06981 | 1.25783 | 0.00104483 | 3.38822e-05 | 1.85274e-05 | 4890 | 819.005ms | 3223 |

----
### CitmCatalog Small Sparse Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3416.67 | 899.617 | 0.144472 | 0.0113751 | 4324.39 | 1.57718 | 7.07012 | 0.90785 | 0.00121078 | 2.8603e-05 | 1.32107e-05 | 2560 | 807.374ms | 3223 |
| simdjson (ondemand) | 2(Loss) | true | 3218.14 | 955.113 | 0.298146 | 0.136496 | 10379.5 | 1.65247 | 7.81198 | 1.20323 | 0.00127695 | 1.50287e-05 | 3.87837e-06 | 1280 | 813.216ms | 3223 |

----
### CitmCatalog Small Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 5141.78 | 1082.99 | 0.108689 | 0.0160121 | 1773.52 | 1.0386 | 4.66004 | 0.563453 | 0.000618952 | 5.88714e-06 | 2.67597e-06 | 1280 | 826.71ms | 5839 |
| simdjson (ondemand) | 2(Loss) | true | 4959.92 | 1122.7 | 0.125767 | 0.0846891 | 318.991 | 1.07927 | 5.02552 | 0.71776 | 0.00093552 | 1.17743e-05 | 7.49272e-06 | 160 | 827.088ms | 5839 |

----
### CitmCatalog Small Sparse Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 5405.08 | 1030.24 | 0.0597721 | 0.117944 | 970.755 | 0.990437 | 4.52047 | 0.533311 | 0.000659426 | 1.48516e-05 | 7.62652e-06 | 2560 | 821.31ms | 5839 |
| simdjson (ondemand) | 2(Loss) | true | 5158.29 | 1079.52 | 0.0717008 | 0.0914142 | 1533.74 | 1.03446 | 4.8832 | 0.687618 | 0.00106878 | 1.32461e-05 | 5.28504e-06 | 2560 | 823.059ms | 5839 |

----
### Discord Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1683.59 | 2751.26 | 0.141627 | 0.354899 | 9717.11 | 3.10493 | 12.803 | 2.20074 | 0.000221008 | 7.14175e-05 | 2.86314e-05 | 640 | 1000.45ms | 4857 |
| simdjson (ondemand) | 2(Loss) | true | 1449.31 | 3196.01 | 0.0570572 | 0.336615 | 16260.9 | 3.58246 | 14.1394 | 2.56969 | 0.000595645 | 0.000105723 | 5.22931e-05 | 4890 | 1043.14ms | 4857 |

----
### Discord Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2277.79 | 2033.55 | 0.0984784 | 0.0424315 | 641.67 | 2.31204 | 9.98106 | 1.57628 | 0.000772082 | 1.9302e-05 | 1.2868e-06 | 160 | 950.714ms | 4857 |
| simdjson (ondemand) | 2(Loss) | true | 1789.59 | 2588.3 | 0.148248 | 0.442342 | 588.933 | 2.93455 | 11.9086 | 2.0875 | 0.000509574 | 5.14721e-05 | 5.14721e-06 | 40 | 1003.81ms | 4857 |

----
### Discord Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2082.41 | 3068.83 | 0.114656 | 0.0809188 | 7923.48 | 2.50571 | 10.5254 | 1.73765 | 0.000153429 | 2.51828e-05 | 3.96396e-06 | 640 | 1031.43ms | 6701 |
| simdjson (ondemand) | 2(Loss) | true | 1943.92 | 3287.47 | 0.058443 | 0.0140547 | 9449.9 | 2.67539 | 10.6963 | 1.88927 | 0.000175638 | 9.50768e-05 | 5.1823e-05 | 2560 | 1053.92ms | 6701 |

----
### Discord Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2714.86 | 2353.93 | 0.0647158 | 0.156202 | 11347.9 | 1.92155 | 8.47411 | 1.28503 | 0.000563204 | 3.86049e-05 | 1.61744e-05 | 4890 | 979.956ms | 6701 |
| simdjson (ondemand) | 2(Loss) | true | 2386.47 | 2677.84 | 0.0500716 | 0.138679 | 575.309 | 2.19483 | 9.08909 | 1.54171 | 0.000166486 | 5.2231e-05 | 1.11924e-05 | 320 | 1015.24ms | 6701 |

----
### Discord Small Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 780.034 | 5938.2 | 0.106703 | 0.0198437 | 25694.7 | 6.63346 | 29.2112 | 4.85465 | 0.00332992 | 0.000129645 | 5.43674e-05 | 640 | 1323.18ms | 4857 |
| simdjson (ondemand) | 2(Loss) | true | 246.806 | 18767.8 | 0.0409216 | 0.0672752 | 150998 | 20.7155 | 105.831 | 22.6352 | 0.0484353 | 0.000150636 | 8.54919e-05 | 2560 | 2601.39ms | 4857 |

----
### Discord Small Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 885.326 | 5231.97 | 0.0606052 | 0.146331 | 12869.4 | 5.8482 | 26.3801 | 4.22854 | 0.00334263 | 3.45828e-05 | 1.04553e-05 | 1280 | 1278.8ms | 4857 |
| simdjson (ondemand) | 2(Loss) | true | 255.563 | 18124.7 | 0.0457918 | 0.274426 | 88171 | 20.1102 | 103.633 | 22.1573 | 0.0498153 | 0.000120155 | 5.95146e-05 | 1280 | 2571.63ms | 4857 |

----
### Discord Small Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 992.839 | 6436.67 | 0.0980743 | 0.0439427 | 25504.2 | 5.21571 | 22.5271 | 3.80466 | 0.00305108 | 4.52358e-05 | 1.28246e-05 | 640 | 1376.17ms | 6701 |
| simdjson (ondemand) | 2(Loss) | true | 339.12 | 18844.6 | 0.0292916 | 0.218448 | 78000.8 | 15.0911 | 76.8675 | 16.3716 | 0.0355452 | 9.04716e-05 | 4.646e-05 | 2560 | 2614.43ms | 6701 |

----
### Discord Small Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1128.47 | 5663.07 | 0.0493222 | 0.0430649 | 19972.3 | 4.58298 | 20.4998 | 3.35428 | 0.0026959 | 4.2904e-05 | 1.68468e-05 | 2560 | 1319.05ms | 6701 |
| simdjson (ondemand) | 2(Loss) | true | 351.154 | 18198.8 | 0.0408628 | 0.0454263 | 141573 | 14.6496 | 75.2741 | 16.0252 | 0.0365839 | 6.36565e-05 | 2.98463e-05 | 2560 | 2578.97ms | 6701 |

----
### Discord Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 4314.56 | 1073.57 | 0.0544947 | 0.339053 | 1673.71 | 1.24122 | 5.22895 | 0.717727 | 0.000206815 | 2.99359e-05 | 1.54522e-05 | 4890 | 824.144ms | 4857 |
| simdjson (ondemand) | 2(Loss) | true | 3935.13 | 1177.09 | 0.0823667 | 0.272203 | 4596.54 | 1.35679 | 5.825 | 0.832407 | 0.000334895 | 2.29888e-05 | 7.57871e-06 | 4890 | 836.877ms | 4857 |

----
### Discord Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 4912.24 | 942.95 | 0.291024 | 0.280245 | 301.228 | 1.09918 | 4.69199 | 0.596665 | 0.000411777 | 2.57361e-05 | 5.14721e-06 | 40 | 818.148ms | 4857 |
| simdjson (ondemand) | 2(Loss) | true | 4396.77 | 1053.5 | 0.24592 | 0.161107 | 201.362 | 1.21971 | 5.27939 | 0.709903 | 0.000995127 | 0 | 0 | 30 | 825.966ms | 4857 |

----
### Discord Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 5316.49 | 1202.03 | 0.0646939 | 0.0166358 | 387.023 | 0.994504 | 4.36174 | 0.577526 | 0.000189104 | 6.06253e-06 | 1.86539e-06 | 640 | 838.371ms | 6701 |
| simdjson (ondemand) | 2(Loss) | true | 5104.24 | 1252.01 | 0.111203 | 0.00898634 | 155.076 | 1.0619 | 4.63737 | 0.620803 | 0.000149231 | 1.11924e-05 | 0 | 80 | 844.733ms | 6701 |

----
### Discord Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 6037.37 | 1058.5 | 0.0755358 | 0.0913634 | 1636.55 | 0.891974 | 3.96612 | 0.489629 | 0.000541256 | 1.3699e-05 | 5.47959e-06 | 2560 | 827.441ms | 6701 |
| simdjson (ondemand) | 2(Loss) | true | 5695.19 | 1122.1 | 0.0587183 | 0.0748246 | 1111.34 | 0.941675 | 4.2419 | 0.53201 | 0.000383921 | 1.11924e-05 | 3.32273e-06 | 2560 | 833.811ms | 6701 |

----
### Discord Small Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3148.67 | 1471.1 | 0.319268 | 0.357638 | 107870 | 1.67274 | 7.00062 | 1.07618 | 0.000725915 | 7.19978e-05 | 5.77245e-05 | 4890 | 866.604ms | 4857 |
| simdjson (ondemand) | 2(Loss) | true | 2355.11 | 1966.78 | 0.0433749 | 0.0987756 | 3558.75 | 2.21507 | 9.95388 | 1.71382 | 0.00215122 | 2.33677e-05 | 1.18312e-05 | 4890 | 917.066ms | 4857 |

----
### Discord Small Sparse Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3537.66 | 1309.34 | 0.066491 | 0.0658296 | 242.538 | 1.50437 | 6.45481 | 0.95491 | 0.00107834 | 5.14721e-06 | 0 | 320 | 856.63ms | 4857 |
| simdjson (ondemand) | 2(Loss) | true | 2520.48 | 1837.74 | 0.0849221 | 0.231456 | 389.701 | 2.09112 | 9.40848 | 1.59131 | 0.00302013 | 7.72082e-06 | 0 | 160 | 910.211ms | 4857 |

----
### Discord Small Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 4012.21 | 1592.78 | 0.0959509 | 0.0757897 | 373.707 | 1.31918 | 5.67572 | 0.832563 | 0.000447694 | 1.21251e-05 | 7.46157e-06 | 160 | 878.808ms | 6701 |
| simdjson (ondemand) | 2(Loss) | true | 3205.8 | 1993.44 | 0.162825 | 0.072085 | 6742.66 | 1.64985 | 7.54604 | 1.23877 | 0.0010206 | 1.39904e-05 | 3.73079e-06 | 640 | 919.122ms | 6701 |

----
### Discord Small Sparse Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 4393.05 | 1454.7 | 0.107031 | 0.163531 | 193.934 | 1.20972 | 5.27891 | 0.743471 | 0.000852485 | 1.49231e-05 | 5.59618e-06 | 80 | 868.824ms | 6701 |
| simdjson (ondemand) | 2(Loss) | true | 3344.29 | 1910.89 | 0.0596662 | 0.000412104 | 6356.76 | 1.56638 | 7.15072 | 1.14998 | 0.00245759 | 1.24207e-05 | 5.06593e-06 | 4890 | 915.429ms | 6701 |

----
### Github Events Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1397.08 | 1154.31 | 0.123056 | 0.423951 | 5165.24 | 3.78139 | 13.1319 | 2.233 | 0.00155765 | 0.000158699 | 5.22065e-05 | 2560 | 838.78ms | 1691 |
| simdjson (ondemand) | 2(Loss) | true | 1242.39 | 1298.03 | 0.117703 | 0.24065 | 373.477 | 4.29151 | 15.162 | 2.88232 | 0.000927705 | 6.65287e-05 | 3.69604e-06 | 160 | 849.712ms | 1691 |

----
### Github Events Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1636.78 | 985.266 | 0.209157 | 0.137843 | 2717.89 | 3.23582 | 11.6747 | 1.86458 | 0.00149228 | 4.62005e-05 | 1.38601e-05 | 640 | 824.263ms | 1691 |
| simdjson (ondemand) | 2(Loss) | true | 1466.25 | 1099.86 | 0.0903288 | 0.141296 | 157.923 | 3.64803 | 13.5458 | 2.48315 | 0.000591366 | 7.39208e-05 | 7.39208e-06 | 160 | 837.874ms | 1691 |

----
### Github Events Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1622 | 1268.82 | 0.114856 | 0.704761 | 10385.2 | 3.26927 | 11.2822 | 1.91381 | 0.00121107 | 0.000127741 | 4.35911e-05 | 4890 | 844.394ms | 2158 |
| simdjson (ondemand) | 2(Loss) | true | 1537.44 | 1338.61 | 0.115018 | 0.0120242 | 3034.21 | 3.43232 | 12.1154 | 2.26321 | 0.000574534 | 8.50759e-05 | 1.95494e-05 | 1280 | 855.941ms | 2158 |

----
### Github Events Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1923.96 | 1069.68 | 0.173507 | 0.00372467 | 8818.36 | 2.79111 | 10.0408 | 1.60473 | 0.00119577 | 0.000106797 | 5.19506e-05 | 2560 | 835.044ms | 2158 |
| simdjson (ondemand) | 2(Loss) | true | 1790.24 | 1149.58 | 0.0834368 | 0.015681 | 4498.88 | 2.99106 | 10.8684 | 1.95412 | 0.000925931 | 9.95961e-05 | 3.28828e-05 | 4890 | 841.266ms | 2158 |

----
### Github Events Small Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 926.574 | 1740.46 | 0.162021 | 0.113335 | 5089.23 | 5.69103 | 20.6428 | 3.63335 | 0.00267224 | 8.87049e-05 | 7.39208e-06 | 640 | 895.286ms | 1691 |
| simdjson (ondemand) | 2(Loss) | true | 773.126 | 2085.9 | 0.0490039 | 0.0246971 | 5109.25 | 6.77777 | 27.3525 | 5.46541 | 0.00062172 | 0.000155763 | 5.32109e-05 | 4890 | 929.898ms | 1691 |

----
### Github Events Small Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1026.53 | 1570.99 | 0.0962482 | 0.062496 | 5852.93 | 5.14991 | 19.2099 | 3.26967 | 0.00250199 | 0.00010834 | 3.25713e-05 | 2560 | 883.626ms | 1691 |
| simdjson (ondemand) | 2(Loss) | true | 842.973 | 1913.07 | 0.141752 | 0.17979 | 220.616 | 6.24776 | 25.7605 | 5.07096 | 0.000611078 | 5.91366e-05 | 0 | 30 | 921.725ms | 1691 |

----
### Github Events Small Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1105.82 | 1861.08 | 0.0946574 | 0.0869075 | 7944.76 | 4.72059 | 17.2933 | 3.08944 | 0.00161463 | 0.000121278 | 4.59772e-05 | 2560 | 906.549ms | 2158 |
| simdjson (ondemand) | 2(Loss) | true | 962.033 | 2139.25 | 0.0548318 | 0.0834657 | 6728.16 | 5.42639 | 21.5931 | 4.27201 | 0.000995961 | 0.00013987 | 4.67183e-05 | 4890 | 937.319ms | 2158 |

----
### Github Events Small Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1236.88 | 1663.88 | 0.0857108 | 0.00596273 | 2603.31 | 4.2676 | 16.0514 | 2.78035 | 0.00170803 | 4.12709e-05 | 5.7924e-06 | 1280 | 904.579ms | 2158 |
| simdjson (ondemand) | 2(Loss) | true | 1061.67 | 1938.49 | 0.0715983 | 0.109502 | 308.214 | 4.95995 | 20.3457 | 3.96293 | 0.000472081 | 7.2405e-05 | 2.31696e-05 | 160 | 923.424ms | 2158 |

----
### Github Events Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 4647.8 | 346.973 | 0.0585436 | 0.277718 | 26.4077 | 1.24349 | 4.45121 | 0.55825 | 0.000591366 | 2.31002e-05 | 1.84802e-06 | 640 | 754.268ms | 1691 |
| simdjson (ondemand) | 2(Loss) | true | 4174.37 | 386.325 | 0.211428 | 0.0883621 | 26.6865 | 1.36897 | 5.01064 | 0.729746 | 0.000591366 | 0 | 0 | 40 | 754.719ms | 1691 |

----
### Github Events Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 5054.48 | 319.056 | 0.281446 | 0.205263 | 1032.13 | 1.14564 | 4.12537 | 0.483738 | 0.000593676 | 1.57082e-05 | 4.62005e-06 | 1280 | 749.675ms | 1691 |
| simdjson (ondemand) | 2(Loss) | true | 4617.72 | 349.233 | 0.338994 | 0.220011 | 42.0471 | 1.27284 | 4.69012 | 0.655234 | 0.000611078 | 0.000197122 | 0.000157698 | 30 | 751.865ms | 1691 |

----
### Github Events Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 5607.71 | 367 | 0.375246 | 0.750366 | 56.8966 | 1.02706 | 3.80769 | 0.460612 | 0.000463392 | 0 | 0 | 30 | 754.748ms | 2158 |
| simdjson (ondemand) | 2(Loss) | true | 4953.38 | 415.48 | 0.470134 | 0.447115 | 9767.52 | 1.14014 | 4.18397 | 0.581558 | 0.000469365 | 3.78316e-05 | 1.88253e-05 | 2560 | 760.044ms | 2158 |

----
### Github Events Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 6099.22 | 337.425 | 0.282131 | 0.126113 | 36.2506 | 0.935785 | 3.55236 | 0.402224 | 0.000463392 | 0 | 0 | 40 | 754.923ms | 2158 |
| simdjson (ondemand) | 2(Loss) | true | 5418.24 | 379.833 | 0.481014 | 0.193441 | 100.144 | 1.05454 | 3.93281 | 0.52317 | 0.000463392 | 0 | 0 | 30 | 756.737ms | 2158 |

----
### Github Events Small Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3169.72 | 508.772 | 0.0606149 | 0.227359 | 30.4337 | 1.76453 | 6.5275 | 0.978119 | 0.0017741 | 7.39208e-06 | 0 | 320 | 772.973ms | 1691 |
| simdjson (ondemand) | 2(Loss) | true | 2779.97 | 580.1 | 0.168706 | 0.0775127 | 76.6228 | 1.99058 | 8.3495 | 1.45476 | 0.000598758 | 3.69604e-05 | 7.39208e-06 | 80 | 778.177ms | 1691 |

----
### Github Events Small Sparse Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3353.14 | 480.941 | 0.0924604 | 0.123952 | 126.554 | 1.6801 | 6.20166 | 0.903607 | 0.00176763 | 2.21762e-05 | 3.69604e-06 | 640 | 769.411ms | 1691 |
| simdjson (ondemand) | 2(Loss) | true | 2924.12 | 551.504 | 0.225005 | 0.149815 | 7529.94 | 1.89567 | 8.02898 | 1.38025 | 0.000602734 | 5.53877e-05 | 2.16471e-05 | 4890 | 773.319ms | 1691 |

----
### Github Events Small Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3989.98 | 515.8 | 0.379572 | 0.0193911 | 114.993 | 1.42254 | 5.51761 | 0.797498 | 0.00140562 | 3.08928e-05 | 0 | 30 | 770.729ms | 2158 |
| simdjson (ondemand) | 2(Loss) | true | 3144.46 | 654.494 | 0.139247 | 0.473011 | 132.893 | 1.74594 | 6.80352 | 1.15107 | 0.00201576 | 1.15848e-05 | 0 | 160 | 779.951ms | 2158 |

----
### Github Events Small Sparse Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 4081.78 | 504.199 | 0.41208 | 0.0647376 | 21109.3 | 1.36896 | 5.26228 | 0.739111 | 0.00138733 | 3.0798e-05 | 8.05487e-06 | 4890 | 768.39ms | 2158 |
| simdjson (ondemand) | 2(Loss) | true | 3536.8 | 581.891 | 0.318445 | 0.0611854 | 2197.51 | 1.55839 | 6.55236 | 1.09268 | 0.000474977 | 1.08608e-05 | 2.8962e-06 | 640 | 775.863ms | 2158 |

----
### Google Maps Response Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1451.44 | 2884.47 | 0.0646338 | 0.0510537 | 4448.98 | 3.57283 | 16.6692 | 2.80387 | 0.0012516 | 5.99729e-05 | 3.11432e-05 | 1280 | 1010.51ms | 4390 |
| simdjson (ondemand) | 2(Loss) | true | 1162.4 | 3601.7 | 0.171954 | 0.0425906 | 1150.7 | 4.48879 | 18.885 | 3.56059 | 0.002612 | 4.55581e-05 | 0 | 30 | 1082.49ms | 4390 |

----
### Google Maps Response Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1642.85 | 2548.4 | 0.21328 | 0.073195 | 886.248 | 3.19098 | 15.2107 | 2.47449 | 0.00157175 | 3.03721e-05 | 7.59301e-06 | 30 | 1002.16ms | 4390 |
| simdjson (ondemand) | 2(Loss) | true | 1285.47 | 3256.89 | 0.0772341 | 0.0517192 | 30940.8 | 4.05156 | 17.3977 | 3.22984 | 0.00240303 | 7.04334e-05 | 4.18315e-05 | 4890 | 1069.43ms | 4390 |

----
### Google Maps Response Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2678.37 | 3339.18 | 0.225167 | 0.0014974 | 9044.96 | 1.93164 | 8.99776 | 1.42493 | 0.000750427 | 2.93239e-05 | 8.66389e-06 | 160 | 1062.59ms | 9378 |
| simdjson (ondemand) | 2(Loss) | true | 2334.35 | 3831.28 | 0.0512648 | 0.0457894 | 9875.67 | 2.22473 | 9.5337 | 1.701 | 0.000687822 | 6.16469e-05 | 3.83211e-05 | 2560 | 1101.66ms | 9378 |

----
### Google Maps Response Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2928.82 | 3053.64 | 0.0573413 | 0.159957 | 14992.7 | 1.76808 | 8.31734 | 1.27074 | 0.00110446 | 2.59276e-05 | 8.28637e-06 | 4890 | 1054.31ms | 9378 |
| simdjson (ondemand) | 2(Loss) | true | 2573.43 | 3475.34 | 0.0826477 | 0.0207307 | 10560.1 | 2.02354 | 8.83749 | 1.54617 | 0.000704108 | 1.41621e-05 | 1.66613e-06 | 1280 | 1091.76ms | 9378 |

----
### Google Maps Response Small Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 822.051 | 5092.91 | 0.0833332 | 0.0140801 | 23055.7 | 6.27649 | 28.1898 | 4.88451 | 0.0111632 | 9.34297e-05 | 4.78716e-05 | 1280 | 1236.16ms | 4390 |
| simdjson (ondemand) | 2(Loss) | true | 758.965 | 5516.23 | 0.0924762 | 0.00785622 | 780.668 | 6.84285 | 31.0237 | 6.04624 | 0.00864085 | 0.000121488 | 6.07441e-05 | 30 | 1276.47ms | 4390 |

----
### Google Maps Response Small Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 894.888 | 4678.38 | 0.0901219 | 0.0670855 | 5688.56 | 5.83112 | 26.7355 | 4.55513 | 0.0104727 | 2.49146e-05 | 1.42369e-06 | 320 | 1217.78ms | 4390 |
| simdjson (ondemand) | 2(Loss) | true | 811.598 | 5158.5 | 0.0754799 | 0.0329445 | 454.81 | 6.40273 | 29.5378 | 5.71549 | 0.00890661 | 7.59301e-06 | 7.59301e-06 | 30 | 1268.49ms | 4390 |

----
### Google Maps Response Small Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1720.7 | 5197.62 | 0.0947774 | 0.0164111 | 7765.47 | 3.01631 | 13.9475 | 2.34229 | 0.00515268 | 2.69914e-05 | 6.66453e-06 | 320 | 1249.27ms | 9378 |
| simdjson (ondemand) | 2(Loss) | true | 1549.05 | 5773.56 | 0.0949888 | 0.0430658 | 2406.15 | 3.28954 | 15.0666 | 2.83323 | 0.0035482 | 1.4662e-05 | 3.99872e-06 | 80 | 1292.91ms | 9378 |

----
### Google Maps Response Small Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1822.55 | 4907.17 | 0.0398995 | 0.0414056 | 18745.9 | 2.82025 | 13.2674 | 2.1881 | 0.00507261 | 3.80301e-05 | 1.2604e-05 | 4890 | 1234.63ms | 9378 |
| simdjson (ondemand) | 2(Loss) | true | 1674.14 | 5342.18 | 0.0375779 | 0.145721 | 19706.6 | 3.08334 | 14.3711 | 2.6784 | 0.00363081 | 2.30274e-05 | 7.26148e-06 | 4890 | 1283.54ms | 9378 |

----
### Google Maps Response Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2202.18 | 1901.13 | 0.107399 | 0.219003 | 10672.4 | 2.35792 | 10.8312 | 1.62597 | 0.0017006 | 6.16636e-05 | 3.60372e-05 | 2560 | 909.142ms | 4390 |
| simdjson (ondemand) | 2(Loss) | true | 2112.07 | 1982.24 | 0.102969 | 0.008867 | 5332.54 | 2.49304 | 11.0736 | 1.88816 | 0.0015205 | 1.24573e-05 | 3.02534e-06 | 1280 | 916.646ms | 4390 |

----
### Google Maps Response Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2361.11 | 1773.16 | 0.107508 | 0.0438642 | 4651.43 | 2.21766 | 10.4754 | 1.5451 | 0.00136923 | 3.06093e-05 | 9.78787e-06 | 1280 | 900.371ms | 4390 |
| simdjson (ondemand) | 2(Loss) | true | 2223.06 | 1883.27 | 0.0649129 | 0.355854 | 7307.98 | 2.36185 | 10.7166 | 1.80638 | 0.00141225 | 1.75152e-05 | 5.54337e-06 | 4890 | 911.016ms | 4390 |

----
### Google Maps Response Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 4401.65 | 2031.87 | 0.0489402 | 0.000929196 | 4835.37 | 1.20018 | 5.47036 | 0.780124 | 0.000798806 | 2.47719e-05 | 1.0576e-05 | 4890 | 922.824ms | 9378 |
| simdjson (ondemand) | 2(Loss) | true | 4023.19 | 2223 | 0.106605 | 0.154208 | 168.483 | 1.30589 | 5.87407 | 0.916827 | 0.000657567 | 1.06633e-05 | 3.55442e-06 | 30 | 939.859ms | 9378 |

----
### Google Maps Response Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 4600.73 | 1943.94 | 0.0702606 | 0.167801 | 9122.19 | 1.1342 | 5.30422 | 0.742269 | 0.000645312 | 1.84917e-05 | 5.60421e-06 | 4890 | 928.903ms | 9378 |
| simdjson (ondemand) | 2(Loss) | true | 4191.51 | 2133.73 | 0.0400125 | 0.348899 | 3564.36 | 1.24251 | 5.70697 | 0.878546 | 0.000540599 | 1.48064e-05 | 5.64782e-06 | 4890 | 935.652ms | 9378 |

----
### Google Maps Response Small Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1795.68 | 2331.51 | 0.0798428 | 0.0115256 | 554.453 | 2.92164 | 13.5777 | 2.22711 | 0.00333428 | 1.28132e-05 | 2.84738e-06 | 160 | 953.942ms | 4390 |
| simdjson (ondemand) | 2(Loss) | true | 1753.57 | 2387.49 | 0.0441091 | 0.100359 | 5423.14 | 2.96916 | 13.68 | 2.38884 | 0.00411607 | 3.18161e-05 | 1.41612e-05 | 4890 | 968.835ms | 4390 |

----
### Google Maps Response Small Sparse Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1882.25 | 2224.26 | 0.123424 | 0.0153515 | 9646.84 | 2.78336 | 13.2275 | 2.14628 | 0.00265572 | 1.31691e-05 | 4.62699e-06 | 1280 | 949.333ms | 4390 |
| simdjson (ondemand) | 2(Loss) | true | 1843.92 | 2270.51 | 0.137997 | 0.00316569 | 6283 | 2.84524 | 13.3267 | 2.3098 | 0.00400555 | 4.98292e-06 | 1.42369e-06 | 640 | 957.233ms | 4390 |

----
### Google Maps Response Small Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3539.16 | 2527.03 | 0.122467 | 0.231948 | 383.102 | 1.4537 | 6.86831 | 1.07091 | 0.00111698 | 1.06633e-05 | 1.06633e-05 | 40 | 974.443ms | 9378 |
| simdjson (ondemand) | 2(Loss) | true | 3470.89 | 2576.74 | 0.0661298 | 0.20146 | 7433.16 | 1.50265 | 7.09416 | 1.15121 | 0.00129992 | 1.39539e-05 | 4.83179e-06 | 2560 | 981.269ms | 9378 |

----
### Google Maps Response Small Sparse Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3728.06 | 2398.99 | 0.350571 | 0.0179731 | 22633.8 | 1.40062 | 6.70239 | 1.03306 | 0.0013619 | 1.19962e-05 | 4.66517e-06 | 320 | 997.594ms | 9378 |
| simdjson (ondemand) | 2(Loss) | true | 3619.54 | 2470.91 | 0.109508 | 0.328988 | 9371.55 | 1.44383 | 6.92706 | 1.11292 | 0.00148511 | 1.04133e-05 | 2.83243e-06 | 1280 | 979.721ms | 9378 |

----
### Instruments Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1857.46 | 2397.2 | 0.0538346 | 0.216004 | 8144.05 | 2.80472 | 11.8276 | 1.98115 | 0.00114448 | 4.27481e-05 | 1.38406e-05 | 4890 | 963.226ms | 4669 |
| simdjson (ondemand) | 2(Loss) | true | 1552.42 | 2868.23 | 0.174052 | 0.231109 | 121869 | 3.35485 | 14.6117 | 2.37546 | 0.000721199 | 6.1976e-05 | 2.86009e-05 | 4890 | 1040ms | 4669 |

----
### Instruments Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2022.33 | 2201.77 | 0.1866 | 0.161729 | 506.392 | 2.59809 | 11.1315 | 1.82416 | 0.00102092 | 2.85571e-05 | 0 | 30 | 950.644ms | 4669 |
| simdjson (ondemand) | 2(Loss) | true | 1666.38 | 2672.08 | 0.0865793 | 0.0792379 | 6850.75 | 3.12672 | 13.9081 | 2.21675 | 0.000822245 | 4.60149e-05 | 1.40555e-05 | 1280 | 998.797ms | 4669 |

----
### Instruments Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2815.55 | 2686.7 | 0.14943 | 0.201514 | 1289.45 | 1.85945 | 8.27244 | 1.30295 | 0.000852559 | 3.78215e-05 | 6.30358e-06 | 80 | 987.733ms | 7932 |
| simdjson (ondemand) | 2(Loss) | true | 2503.24 | 3021.9 | 0.0510469 | 0.206383 | 11636.2 | 2.06958 | 9.16884 | 1.42096 | 0.000309739 | 3.49082e-05 | 1.534e-05 | 4890 | 1026.65ms | 7932 |

----
### Instruments Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3033.75 | 2493.47 | 0.195423 | 0.0334095 | 712.326 | 1.72924 | 7.85918 | 1.21054 | 0.000769037 | 2.94167e-05 | 0 | 30 | 975.147ms | 7932 |
| simdjson (ondemand) | 2(Loss) | true | 2699.67 | 2802.03 | 0.104157 | 0.0880718 | 2725.66 | 1.92151 | 8.75466 | 1.32753 | 0.000163105 | 1.69409e-05 | 7.87948e-07 | 320 | 1007.93ms | 7932 |

----
### Instruments Small Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 653.512 | 6813.5 | 0.20658 | 0.0107641 | 7924.62 | 7.90808 | 36.1401 | 5.81859 | 0.00416577 | 5.88991e-05 | 3.21268e-05 | 40 | 1411.35ms | 4669 |
| simdjson (ondemand) | 2(Loss) | true | 284.067 | 15674.8 | 0.0532286 | 0.044947 | 178211 | 18.1226 | 92.2774 | 19.253 | 0.0383802 | 6.71818e-05 | 2.93659e-05 | 2560 | 2298.36ms | 4669 |

----
### Instruments Small Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 675.451 | 6592.2 | 0.156932 | 0.0192183 | 4280.98 | 7.67768 | 35.4515 | 5.6616 | 0.00461019 | 1.07089e-05 | 1.07089e-05 | 40 | 1390.33ms | 4669 |
| simdjson (ondemand) | 2(Loss) | true | 290.859 | 15308.8 | 0.0865033 | 0.121667 | 56117.5 | 17.7544 | 91.5806 | 19.0947 | 0.0377162 | 2.00792e-05 | 4.68516e-06 | 320 | 2273.46ms | 4669 |

----
### Instruments Small Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1025.97 | 7373.07 | 0.0746456 | 0.0103322 | 38771.7 | 5.02604 | 22.7879 | 3.72189 | 0.00261599 | 4.88527e-05 | 2.14716e-05 | 1280 | 1462.22ms | 7932 |
| simdjson (ondemand) | 2(Loss) | true | 481.88 | 15698 | 0.104596 | 0.119365 | 86272.2 | 10.5824 | 54.1849 | 11.1918 | 0.0253246 | 1.93047e-05 | 3.54576e-06 | 320 | 2286.11ms | 7932 |

----
### Instruments Small Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1050.41 | 7201.55 | 0.325229 | 0.0170073 | 43885.3 | 4.92205 | 22.3814 | 3.62948 | 0.00293274 | 9.14019e-05 | 3.93974e-05 | 80 | 1447.57ms | 7932 |
| simdjson (ondemand) | 2(Loss) | true | 491.498 | 15390.8 | 0.027303 | 0.0046217 | 86347.4 | 10.369 | 53.7748 | 11.0986 | 0.0239046 | 3.22527e-05 | 1.4747e-05 | 4890 | 2270.53ms | 7932 |

----
### Instruments Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 4903.86 | 908 | 0.176954 | 0.0146821 | 77.4483 | 1.09868 | 4.90233 | 0.638038 | 0.000856714 | 0 | 0 | 30 | 807.723ms | 4669 |
| simdjson (ondemand) | 2(Loss) | true | 4472.42 | 995.592 | 0.193501 | 0.00141246 | 4750.48 | 1.19577 | 5.44506 | 0.702721 | 0.000861065 | 9.37031e-06 | 3.51387e-06 | 1280 | 816.157ms | 4669 |

----
### Instruments Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 5297.13 | 840.589 | 0.0914995 | 0.196957 | 1514.42 | 1.0246 | 4.65142 | 0.581088 | 0.00102714 | 1.06253e-05 | 3.59753e-06 | 2560 | 800.163ms | 4669 |
| simdjson (ondemand) | 2(Loss) | true | 4826.08 | 922.633 | 0.136257 | 0.286232 | 47.4126 | 1.11948 | 5.18634 | 0.644463 | 0.00135646 | 5.71143e-05 | 7.13929e-06 | 30 | 809.942ms | 4669 |

----
### Instruments Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 7066.12 | 1070.54 | 0.0878747 | 0.216481 | 141.596 | 0.756371 | 3.47352 | 0.416919 | 0.00050665 | 9.45537e-06 | 7.87948e-07 | 160 | 826.171ms | 7932 |
| simdjson (ondemand) | 2(Loss) | true | 6605.94 | 1145.11 | 0.0752119 | 0.101415 | 59.3416 | 0.808891 | 3.75744 | 0.43356 | 0.00056417 | 9.45537e-06 | 3.15179e-06 | 80 | 829.843ms | 7932 |

----
### Instruments Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 7588.23 | 996.878 | 0.0673216 | 0.03729 | 144.126 | 0.707923 | 3.32564 | 0.383384 | 0.00050468 | 9.45537e-06 | 3.15179e-06 | 320 | 817.772ms | 7932 |
| simdjson (ondemand) | 2(Loss) | true | 6987.14 | 1082.64 | 0.0725401 | 0.0619899 | 3016 | 0.764252 | 3.60514 | 0.399269 | 0.000706388 | 1.11376e-05 | 3.73832e-06 | 4890 | 825.281ms | 7932 |

----
### Instruments Small Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3431.69 | 1297.53 | 0.0752772 | 0.0978938 | 4665.18 | 1.54409 | 7.03298 | 0.991433 | 0.00136711 | 1.67313e-05 | 7.05169e-06 | 4890 | 847.128ms | 4669 |
| simdjson (ondemand) | 2(Loss) | true | 2818.72 | 1579.69 | 0.0986004 | 0.353096 | 6210.72 | 1.87618 | 9.31484 | 1.55215 | 0.00234425 | 1.88243e-05 | 7.61338e-06 | 2560 | 873.792ms | 4669 |

----
### Instruments Small Sparse Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3642.61 | 1222.39 | 0.102857 | 0.0544485 | 7730.27 | 1.46622 | 6.78175 | 0.934462 | 0.00131442 | 1.34026e-05 | 5.21212e-06 | 4890 | 839.559ms | 4669 |
| simdjson (ondemand) | 2(Loss) | true | 2941.21 | 1513.9 | 0.083446 | 0.1632 | 63.8359 | 1.8008 | 9.05611 | 1.4939 | 0.00232384 | 1.07089e-05 | 0 | 40 | 867.272ms | 4669 |

----
### Instruments Small Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 5062.09 | 1494.35 | 0.0649943 | 0.395572 | 4612.81 | 1.03976 | 4.80232 | 0.624433 | 0.000907896 | 1.74025e-05 | 9.12666e-06 | 4890 | 870.175ms | 7932 |
| simdjson (ondemand) | 2(Loss) | true | 4386.73 | 1724.42 | 0.154459 | 0.0371365 | 4540.38 | 1.19851 | 6.01929 | 0.930283 | 0.00134365 | 9.65236e-06 | 3.74275e-06 | 640 | 891.048ms | 7932 |

----
### Instruments Small Sparse Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 5380.38 | 1405.95 | 0.198413 | 0.0724074 | 2490.17 | 0.985407 | 4.65368 | 0.590142 | 0.000757612 | 2.36384e-06 | 0 | 320 | 860.423ms | 7932 |
| simdjson (ondemand) | 2(Loss) | true | 4530.46 | 1669.71 | 0.12041 | 0.0165663 | 5173.88 | 1.15689 | 5.86699 | 0.895991 | 0.0014058 | 1.08343e-05 | 4.92467e-06 | 1280 | 884.911ms | 7932 |

----
### Marine IK Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 909.095 | 4829.77 | 0.0570787 | 0.0932267 | 9727.71 | 5.63977 | 24.2081 | 4.32124 | 0.00198316 | 0.000115389 | 6.04094e-05 | 1280 | 1208.3ms | 4604 |
| simdjson (ondemand) | 2(Loss) | true | 744.183 | 5900.05 | 0.119706 | 0.357485 | 1995.28 | 6.97513 | 27.8371 | 5.19353 | 0.00674414 | 8.14509e-05 | 2.71503e-05 | 40 | 1313.67ms | 4604 |

----
### Marine IK Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1055.89 | 4158.3 | 0.116833 | 0.0552805 | 708.079 | 4.93267 | 21.5122 | 3.69722 | 0.00188966 | 7.24008e-05 | 2.17202e-05 | 30 | 1196.87ms | 4604 |
| simdjson (ondemand) | 2(Loss) | true | 846.54 | 5186.66 | 0.0544475 | 0.194112 | 10208 | 6.15615 | 24.945 | 4.53193 | 0.00451034 | 9.06141e-05 | 2.27384e-05 | 1280 | 1310.55ms | 4604 |

----
### Marine IK Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3209.47 | 5421.4 | 0.0609189 | 0.00134736 | 27923.3 | 1.6053 | 6.95776 | 1.13856 | 0.000587318 | 3.98868e-05 | 2.41719e-05 | 2560 | 1269.68ms | 18245 |
| simdjson (ondemand) | 2(Loss) | true | 2641.96 | 6585.94 | 0.0763626 | 0.0520556 | 16187.4 | 1.92517 | 8.01721 | 1.34651 | 0.00125257 | 2.30371e-05 | 1.00199e-05 | 640 | 1377.57ms | 18245 |

----
### Marine IK Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3626.03 | 4798.57 | 0.0347019 | 0.0251878 | 13559.4 | 1.42532 | 6.27904 | 0.98142 | 0.000381235 | 2.41655e-05 | 9.34788e-06 | 4890 | 1264.8ms | 18245 |
| simdjson (ondemand) | 2(Loss) | true | 2988.26 | 5822.72 | 0.0874392 | 0.164814 | 33179.8 | 1.72754 | 7.28742 | 1.17956 | 0.000902559 | 3.42131e-05 | 1.68711e-05 | 1280 | 1372.36ms | 18245 |

----
### Marine IK Small Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 403.51 | 10881.3 | 0.025348 | 0.0893927 | 37201.3 | 12.7677 | 57.3907 | 10.0224 | 0.010242 | 0.000236791 | 0.000143069 | 4890 | 1815.9ms | 4604 |
| simdjson (ondemand) | 2(Loss) | true | 255.234 | 17202.7 | 0.0502986 | 0.0506058 | 191666 | 20.0846 | 101.657 | 21.3371 | 0.0198745 | 0.000284315 | 0.000156029 | 2560 | 2446.04ms | 4604 |

----
### Marine IK Small Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 440.764 | 9961.6 | 0.0922399 | 0.102372 | 27017.5 | 11.7285 | 53.379 | 9.10795 | 0.0086657 | 7.80571e-05 | 2.5114e-05 | 320 | 1810.65ms | 4604 |
| simdjson (ondemand) | 2(Loss) | true | 271.151 | 16192.9 | 0.031582 | 0.392126 | 66952.7 | 18.8062 | 97.3245 | 20.3608 | 0.0190162 | 0.000178004 | 9.36685e-05 | 2560 | 2435.2ms | 4604 |

----
### Marine IK Small Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1495.87 | 11631.9 | 0.225214 | 0.0220348 | 54901.2 | 3.4489 | 15.5239 | 2.62379 | 0.00278981 | 2.05536e-05 | 0 | 80 | 1898.75ms | 18245 |
| simdjson (ondemand) | 2(Loss) | true | 982.688 | 17706.3 | 0.0363243 | 0.00615914 | 105899 | 5.22363 | 26.6001 | 5.40998 | 0.00511341 | 6.03119e-05 | 3.31855e-05 | 2560 | 2507.27ms | 18245 |

----
### Marine IK Small Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1607.39 | 10824.9 | 0.0285015 | 0.0764293 | 46547.1 | 3.18655 | 14.5642 | 2.4045 | 0.00223919 | 2.97249e-05 | 1.26096e-05 | 4890 | 1909.34ms | 18245 |
| simdjson (ondemand) | 2(Loss) | true | 1026.73 | 16946.9 | 0.0488923 | 0.0878561 | 87875.9 | 4.97509 | 25.5069 | 5.16361 | 0.00495774 | 4.69307e-05 | 2.29515e-05 | 1280 | 2513.9ms | 18245 |

----
### Marine IK Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 4015.95 | 1093.32 | 0.0435111 | 0.130212 | 1106.63 | 1.3244 | 5.99701 | 0.507178 | 0.000435693 | 1.65234e-05 | 8.39494e-06 | 4890 | 826.027ms | 4604 |
| simdjson (ondemand) | 2(Loss) | true | 3681.43 | 1192.67 | 0.331382 | 0.0398109 | 9997.15 | 1.44886 | 6.99718 | 0.978931 | 0.000692333 | 7.80571e-06 | 4.07255e-06 | 640 | 833.221ms | 4604 |

----
### Marine IK Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 4149.26 | 1058.19 | 0.0688659 | 0.103648 | 2596.85 | 1.29259 | 5.91964 | 0.488706 | 0.000435249 | 2.57178e-05 | 1.41248e-05 | 4890 | 822.971ms | 4604 |
| simdjson (ondemand) | 2(Loss) | true | 3807.74 | 1153.1 | 0.211498 | 0.547739 | 7613.06 | 1.40378 | 6.91659 | 0.960252 | 0.000606131 | 1.30661e-05 | 4.07255e-06 | 1280 | 834.084ms | 4604 |

----
### Marine IK Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 11069.9 | 1571.81 | 0.130429 | 0.00427471 | 2689.86 | 0.482405 | 2.351 | 0.160318 | 0.000111418 | 9.84859e-06 | 1.11332e-06 | 640 | 875.038ms | 18245 |
| simdjson (ondemand) | 2(Loss) | true | 9199.82 | 1891.32 | 0.0875939 | 0.0849584 | 7026.14 | 0.579095 | 2.7641 | 0.284845 | 0.000194938 | 1.05551e-05 | 2.29087e-06 | 2560 | 905.701ms | 18245 |

----
### Marine IK Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 11137.8 | 1562.22 | 0.119589 | 0.00480061 | 139.615 | 0.475306 | 2.33127 | 0.155604 | 0.000109619 | 1.78131e-05 | 9.59167e-06 | 40 | 874.555ms | 18245 |
| simdjson (ondemand) | 2(Loss) | true | 9192.99 | 1892.72 | 0.0613691 | 0.111893 | 6597.55 | 0.571664 | 2.74377 | 0.280132 | 0.000185579 | 7.59936e-06 | 1.24414e-06 | 4890 | 906.363ms | 18245 |

----
### Marine IK Small Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2777.14 | 1581.02 | 0.0814744 | 0.0289731 | 4247.73 | 1.90277 | 8.85165 | 0.835144 | 0.000674855 | 1.34903e-05 | 5.26037e-06 | 2560 | 872.658ms | 4604 |
| simdjson (ondemand) | 2(Loss) | true | 2016.23 | 2177.68 | 0.0419188 | 0.619623 | 4074.89 | 2.59989 | 13.3136 | 2.37424 | 0.00152033 | 2.41632e-05 | 1.46134e-05 | 4890 | 944.521ms | 4604 |

----
### Marine IK Small Sparse Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2830.55 | 1551.19 | 0.0599637 | 0.0176497 | 2214.85 | 1.86976 | 8.77346 | 0.816464 | 0.000656868 | 1.62053e-05 | 5.68459e-06 | 2560 | 874.51ms | 4604 |
| simdjson (ondemand) | 2(Loss) | true | 1893.32 | 2319.06 | 0.0527359 | 0.0792974 | 119.654 | 2.772 | 13.2333 | 2.35556 | 0.00130593 | 1.08601e-05 | 0 | 80 | 953.206ms | 4604 |

----
### Marine IK Small Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 8354.71 | 2082.63 | 0.106462 | 0.120185 | 147.482 | 0.629438 | 3.06303 | 0.243793 | 0.000179044 | 7.30794e-06 | 0 | 30 | 929.707ms | 18245 |
| simdjson (ondemand) | 2(Loss) | true | 5892.21 | 2953.01 | 0.135232 | 0.312419 | 10206.3 | 0.88948 | 4.35878 | 0.637106 | 0.000385722 | 9.42039e-06 | 8.56399e-07 | 640 | 1018.92ms | 18245 |

----
### Marine IK Small Sparse Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 8488.81 | 2049.73 | 0.0519137 | 0.206004 | 181.166 | 0.619905 | 3.04319 | 0.23897 | 0.000170937 | 5.13839e-06 | 1.02768e-06 | 160 | 925.137ms | 18245 |
| simdjson (ondemand) | 2(Loss) | true | 6223.92 | 2795.63 | 0.050181 | 0.0953491 | 9623.8 | 0.836594 | 4.3385 | 0.632393 | 0.000389013 | 8.85471e-06 | 2.01753e-06 | 4890 | 1000.78ms | 18245 |

----
### Mesh Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 954.406 | 1218.07 | 0.0594483 | 0.0953228 | 2564.06 | 5.56399 | 21.3372 | 3.68253 | 0.00447683 | 0.000138402 | 6.39164e-05 | 4890 | 839.562ms | 1219 |
| simdjson (ondemand) | 2(Loss) | true | 737.435 | 1576.45 | 0.10937 | 0.074479 | 3805.13 | 7.14027 | 28.8409 | 4.99426 | 0.00540787 | 0.000230081 | 9.42114e-05 | 1280 | 874.536ms | 1219 |

----
### Mesh Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1190.41 | 976.575 | 0.138833 | 0.0895186 | 147.058 | 4.5186 | 17.6153 | 2.85726 | 0.00242002 | 7.17801e-05 | 2.05086e-05 | 80 | 831.891ms | 1219 |
| simdjson (ondemand) | 2(Loss) | true | 987.139 | 1177.67 | 0.106282 | 0.014862 | 250.661 | 5.41209 | 22.2141 | 3.51107 | 0.00246103 | 0.000312756 | 0.000169196 | 160 | 847.693ms | 1219 |

----
### Mesh Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1622.51 | 1267.84 | 0.115959 | 0.284571 | 2766.61 | 3.28524 | 12.9078 | 2.17478 | 0.00212861 | 2.0645e-05 | 3.25974e-06 | 1280 | 841.995ms | 2157 |
| simdjson (ondemand) | 2(Loss) | true | 1323.14 | 1554.69 | 0.15595 | 0.187688 | 470.268 | 4.0024 | 16.6815 | 2.80204 | 0.00231803 | 6.37459e-05 | 3.47705e-05 | 80 | 872.857ms | 2157 |

----
### Mesh Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1957.1 | 1051.08 | 0.0810222 | 0.297899 | 232.077 | 2.74263 | 10.8044 | 1.70839 | 0.00159944 | 2.02828e-05 | 0 | 320 | 834.162ms | 2157 |
| simdjson (ondemand) | 2(Loss) | true | 1716.19 | 1198.63 | 0.0872765 | 0.235464 | 5351.46 | 3.13159 | 13.0538 | 1.98702 | 0.00157313 | 6.1435e-05 | 2.3607e-05 | 4890 | 848.992ms | 2157 |

----
### Mesh Small Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 822.371 | 1413.63 | 0.0652174 | 0.0318432 | 4156.31 | 6.44712 | 26.0172 | 4.31501 | 0.0026048 | 0.00013404 | 6.67683e-05 | 4890 | 859.878ms | 1219 |
| simdjson (ondemand) | 2(Loss) | true | 531.254 | 2188.27 | 0.0732778 | 0.19668 | 12573.5 | 9.85653 | 43.5654 | 8.24122 | 0.00455987 | 0.000217081 | 9.74683e-05 | 4890 | 936.176ms | 1219 |

----
### Mesh Small Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 970.118 | 1198.34 | 0.275 | 0.279813 | 6950.32 | 5.47373 | 22.2953 | 3.48975 | 0.00183168 | 4.2299e-05 | 1.28179e-05 | 640 | 854.151ms | 1219 |
| simdjson (ondemand) | 2(Loss) | true | 639.886 | 1816.78 | 0.113726 | 0.32858 | 341.518 | 8.09823 | 37.146 | 6.79902 | 0.0038146 | 5.12715e-05 | 0 | 80 | 912.049ms | 1219 |

----
### Mesh Small Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1369.04 | 1502.56 | 0.099725 | 0.0174212 | 5747.96 | 3.87381 | 15.5262 | 2.54659 | 0.00139643 | 0.000122602 | 5.451e-05 | 2560 | 868.175ms | 2157 |
| simdjson (ondemand) | 2(Loss) | true | 932.341 | 2206.35 | 0.0506406 | 0.073247 | 6104.59 | 5.59912 | 25.1168 | 4.65879 | 0.00256842 | 9.6324e-05 | 4.19048e-05 | 4890 | 938.545ms | 2157 |

----
### Mesh Small Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1608.71 | 1278.71 | 0.0589381 | 0.180714 | 2777.43 | 3.29003 | 13.4228 | 2.0802 | 0.00104079 | 0.000112915 | 5.64102e-05 | 4890 | 861.397ms | 2157 |
| simdjson (ondemand) | 2(Loss) | true | 1146.09 | 1794.87 | 0.0640596 | 0.0951095 | 1692.17 | 4.6161 | 21.4891 | 3.84376 | 0.00207609 | 4.41875e-05 | 9.05482e-06 | 1280 | 911.162ms | 2157 |

----
### Mesh Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2933.9 | 396.241 | 0.111615 | 0.0260191 | 62.5908 | 1.94492 | 7.64233 | 0.884331 | 0.000820345 | 7.17801e-05 | 1.28179e-05 | 320 | 759.819ms | 1219 |
| simdjson (ondemand) | 2(Loss) | true | 2185.01 | 532.047 | 0.359428 | 0.0779585 | 9361.91 | 2.55644 | 10.0189 | 1.44709 | 0.000825792 | 6.60121e-05 | 3.49287e-05 | 2560 | 770.939ms | 1219 |

----
### Mesh Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3064.68 | 379.331 | 0.147253 | 0.120133 | 49.921 | 1.87538 | 7.48975 | 0.843314 | 0.000820345 | 3.07629e-05 | 0 | 160 | 755.636ms | 1219 |
| simdjson (ondemand) | 2(Loss) | true | 2615.03 | 444.556 | 0.158868 | 0.343262 | 79.8081 | 2.15937 | 8.74405 | 1.15258 | 0.000820345 | 4.10172e-05 | 0 | 160 | 762.318ms | 1219 |

----
### Mesh Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 4589.64 | 448.2 | 0.27858 | 0.145235 | 124.719 | 1.22305 | 4.82244 | 0.516458 | 0.000880853 | 4.63607e-05 | 2.89754e-05 | 80 | 764.737ms | 2157 |
| simdjson (ondemand) | 2(Loss) | true | 3808.16 | 540.175 | 0.162699 | 0.0138825 | 61.7918 | 1.48742 | 6.16551 | 0.823366 | 0.000463607 | 2.31803e-05 | 0 | 80 | 772.166ms | 2157 |

----
### Mesh Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 4803.13 | 428.278 | 0.218175 | 0.489526 | 4269.44 | 1.17304 | 4.73633 | 0.493303 | 0.000466925 | 2.17108e-05 | 6.25727e-06 | 4890 | 762.798ms | 2157 |
| simdjson (ondemand) | 2(Loss) | true | 4485.68 | 458.587 | 0.142049 | 0.0122674 | 135.792 | 1.25291 | 5.44506 | 0.656931 | 0.000463607 | 2.46291e-05 | 8.69263e-06 | 320 | 763.18ms | 2157 |

----
### Mesh Small Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2793.53 | 416.15 | 0.138984 | 0 | 26.762 | 2.03152 | 8.23134 | 0.983593 | 0.000820345 | 2.05086e-05 | 0 | 80 | 762.061ms | 1219 |
| simdjson (ondemand) | 2(Loss) | true | 2129.5 | 545.917 | 0.370662 | 0.098647 | 5241.07 | 2.61085 | 10.6038 | 1.57424 | 0.000823549 | 3.46083e-05 | 5.76805e-06 | 1280 | 771.365ms | 1219 |

----
### Mesh Small Sparse Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2832.21 | 410.467 | 0.205576 | 0.0812744 | 21.3609 | 2.01113 | 8.07875 | 0.942576 | 0.000820345 | 5.46896e-05 | 0 | 30 | 760.523ms | 1219 |
| simdjson (ondemand) | 2(Loss) | true | 2553.51 | 455.267 | 0.263904 | 0.0292954 | 43.3057 | 2.24545 | 9.32896 | 1.27974 | 0.000820345 | 0 | 0 | 30 | 761.786ms | 1219 |

----
### Mesh Small Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 4344.75 | 473.462 | 0.170363 | 0.140123 | 52.0492 | 1.28928 | 5.20445 | 0.573945 | 0.000463607 | 0 | 0 | 80 | 765.313ms | 2157 |
| simdjson (ondemand) | 2(Loss) | true | 3682.06 | 558.675 | 0.185352 | 0.0223694 | 42.8917 | 1.50547 | 6.49606 | 0.895225 | 0.000463607 | 0 | 0 | 40 | 779.955ms | 2157 |

----
### Mesh Small Sparse Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 4478.96 | 459.275 | 0.145854 | 0.327672 | 35.8981 | 1.25612 | 5.11822 | 0.550765 | 0.000463607 | 0 | 0 | 80 | 761.98ms | 2157 |
| simdjson (ondemand) | 2(Loss) | true | 4202.59 | 489.478 | 0.592164 | 0.208333 | 2688.44 | 1.33158 | 5.77562 | 0.728791 | 0.000470851 | 3.76681e-05 | 1.59365e-05 | 320 | 769.616ms | 2157 |

----
### Semantic Scholar Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2169.57 | 1516.51 | 0.0832093 | 0.143937 | 4076.37 | 2.43511 | 9.40319 | 1.50812 | 0.000297441 | 7.28034e-05 | 2.79665e-05 | 2560 | 872.829ms | 3450 |
| simdjson (ondemand) | 2(Loss) | true | 1835.89 | 1792.14 | 0.108887 | 0.488878 | 2437.09 | 2.86176 | 10.4223 | 1.82957 | 0.00113768 | 6.56703e-05 | 2.08333e-05 | 640 | 898.298ms | 3450 |

----
### Semantic Scholar Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2681.02 | 1227.21 | 0.0873094 | 0.0934512 | 5613.95 | 1.98865 | 8.12986 | 1.19507 | 0.000295012 | 4.86648e-05 | 1.79011e-05 | 4890 | 856.725ms | 3450 |
| simdjson (ondemand) | 2(Loss) | true | 2181.87 | 1507.96 | 0.146563 | 0.0339747 | 390.771 | 2.43032 | 9.14899 | 1.51565 | 0.00101087 | 2.17391e-05 | 0 | 80 | 884.798ms | 3450 |

----
### Semantic Scholar Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2492.5 | 1653.29 | 0.101405 | 0.212757 | 3597.77 | 2.12097 | 8.10993 | 1.22287 | 0.000467918 | 6.20154e-05 | 2.42276e-05 | 1280 | 884.558ms | 4321 |
| simdjson (ondemand) | 2(Loss) | true | 2234.87 | 1843.88 | 0.0772637 | 0.085345 | 324.739 | 2.3623 | 8.60912 | 1.47466 | 0.00128009 | 3.90535e-05 | 5.7857e-06 | 160 | 906.481ms | 4321 |

----
### Semantic Scholar Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3003.75 | 1371.89 | 0.0528086 | 0.0778816 | 2566.6 | 1.76421 | 7.09327 | 0.972923 | 0.000233274 | 4.42979e-05 | 1.39614e-05 | 4890 | 872.509ms | 4321 |
| simdjson (ondemand) | 2(Loss) | true | 2608.53 | 1579.75 | 0.0670351 | 0.699589 | 717.732 | 2.01557 | 7.59246 | 1.22402 | 0.00117341 | 2.53124e-05 | 7.95533e-06 | 640 | 888.316ms | 4321 |

----
### Semantic Scholar Small Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1059.31 | 3105.96 | 0.0454703 | 0.637901 | 9753.41 | 4.91721 | 19.8679 | 3.24668 | 0.001274 | 7.70576e-05 | 3.68098e-05 | 4890 | 1031.93ms | 3450 |
| simdjson (ondemand) | 2(Loss) | true | 684.546 | 4806.36 | 0.0377771 | 0.0546733 | 16121.2 | 7.58107 | 31.6267 | 6.43797 | 0.000872529 | 7.16636e-05 | 3.04081e-05 | 4890 | 1199.15ms | 3450 |

----
### Semantic Scholar Small Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1173.21 | 2804.42 | 0.0690875 | 0.328321 | 9610.02 | 4.44733 | 18.5968 | 2.93391 | 0.00111413 | 4.93659e-05 | 2.24185e-05 | 2560 | 1015.15ms | 3450 |
| simdjson (ondemand) | 2(Loss) | true | 729.734 | 4508.74 | 0.0490343 | 0.0433865 | 12512.6 | 7.15008 | 30.3557 | 6.12435 | 0.00100294 | 6.601e-05 | 3.11368e-05 | 2560 | 1188.95ms | 3450 |

----
### Semantic Scholar Small Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1243.46 | 3314.01 | 0.125546 | 0.182789 | 5539.44 | 4.19293 | 16.9678 | 2.80375 | 0.00105806 | 0.000109928 | 6.43659e-05 | 320 | 1053.22ms | 4321 |
| simdjson (ondemand) | 2(Loss) | true | 865.944 | 4758.77 | 0.072591 | 0.152706 | 58353 | 5.96264 | 24.9801 | 5.02986 | 0.000886998 | 7.32145e-05 | 3.81454e-05 | 4890 | 1197.8ms | 4321 |

----
### Semantic Scholar Small Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1383.57 | 2978.4 | 0.177222 | 0.0134318 | 1114.45 | 3.78887 | 15.953 | 2.55404 | 0.00123814 | 1.15714e-05 | 0 | 40 | 1032.81ms | 4321 |
| simdjson (ondemand) | 2(Loss) | true | 917.188 | 4492.89 | 0.0586261 | 0.0871885 | 17761.3 | 5.63867 | 23.9653 | 4.77945 | 0.00137383 | 4.22175e-05 | 1.40122e-05 | 2560 | 1179.03ms | 4321 |

----
### Semantic Scholar Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 5470.86 | 601.4 | 0.184738 | 0.0221656 | 49.3744 | 1.00795 | 3.90058 | 0.512754 | 0.000289855 | 0 | 0 | 40 | 777.704ms | 3450 |
| simdjson (ondemand) | 2(Loss) | true | 5106.18 | 644.352 | 0.160019 | 0.38829 | 5198.76 | 1.07489 | 4.18058 | 0.515652 | 0.000290981 | 2.09834e-05 | 1.09659e-05 | 4890 | 778.962ms | 3450 |

----
### Semantic Scholar Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 5971.42 | 550.987 | 0.0658253 | 0.0590198 | 42.0939 | 0.930691 | 3.64435 | 0.456232 | 0.000289855 | 7.24638e-06 | 9.05797e-07 | 320 | 776.206ms | 3450 |
| simdjson (ondemand) | 2(Loss) | true | 5530.41 | 594.924 | 0.218221 | 0.0614344 | 8241.82 | 1.0007 | 3.93131 | 0.459131 | 0.000301058 | 2.82149e-05 | 1.45224e-05 | 4890 | 777.579ms | 3450 |

----
### Semantic Scholar Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 6029.89 | 683.4 | 0.197837 | 0.519191 | 73.1179 | 0.909193 | 3.55774 | 0.44249 | 0.000231428 | 0 | 0 | 40 | 789.012ms | 4321 |
| simdjson (ondemand) | 2(Loss) | true | 5945.5 | 693.1 | 0.26911 | 0.158456 | 104.369 | 0.919509 | 3.62092 | 0.424207 | 0.000455142 | 2.31428e-05 | 0 | 30 | 785.742ms | 4321 |

----
### Semantic Scholar Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 6508.78 | 633.118 | 0.18628 | 0.0764779 | 6801.61 | 0.844188 | 3.35316 | 0.397362 | 0.000232564 | 1.11218e-05 | 4.0701e-06 | 4890 | 785.328ms | 4321 |
| simdjson (ondemand) | 2(Loss) | true | 6412.63 | 642.611 | 0.216101 | 0.281061 | 9430.13 | 0.851478 | 3.42189 | 0.379079 | 0.000234646 | 1.58071e-05 | 8.37684e-06 | 4890 | 784.065ms | 4321 |

----
### Semantic Scholar Small Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 4096.43 | 803.181 | 0.118563 | 0.0350293 | 145.093 | 1.32324 | 5.17014 | 0.801449 | 0.00109601 | 7.24638e-06 | 0 | 160 | 798.307ms | 3450 |
| simdjson (ondemand) | 2(Loss) | true | 3756.86 | 875.779 | 0.122207 | 0.00597647 | 1466.2 | 1.44551 | 6.09797 | 0.933623 | 0.000295969 | 9.05797e-06 | 3.17029e-06 | 1280 | 803.589ms | 3450 |

----
### Semantic Scholar Small Sparse Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 4383.34 | 750.609 | 0.0860559 | 0.0303827 | 133.518 | 1.24275 | 4.91391 | 0.744928 | 0.00110507 | 3.62319e-06 | 0 | 320 | 796.416ms | 3450 |
| simdjson (ondemand) | 2(Loss) | true | 3978.22 | 827.047 | 0.0509146 | 0.203247 | 56.7407 | 1.36157 | 5.8487 | 0.877101 | 0.000289855 | 1.08696e-05 | 0 | 320 | 801.76ms | 3450 |

----
### Semantic Scholar Small Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 4605.81 | 894.702 | 0.132755 | 0.0398418 | 6898.65 | 1.17643 | 4.61375 | 0.693127 | 0.000940241 | 1.59964e-05 | 6.95704e-06 | 4890 | 803.215ms | 4321 |
| simdjson (ondemand) | 2(Loss) | true | 4412.84 | 933.826 | 0.101599 | 0.172849 | 2304.38 | 1.22647 | 5.1826 | 0.764869 | 0.000243723 | 1.2385e-05 | 5.24329e-06 | 2560 | 807.039ms | 4321 |

----
### Semantic Scholar Small Sparse Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 5025.54 | 819.977 | 0.234854 | 0.106633 | 2373.44 | 1.10749 | 4.40916 | 0.647998 | 0.00114014 | 8.31694e-06 | 3.25445e-06 | 640 | 797.258ms | 4321 |
| simdjson (ondemand) | 2(Loss) | true | 4629.52 | 890.12 | 0.0873114 | 0.00263314 | 1546.25 | 1.16285 | 4.98357 | 0.719741 | 0.000232422 | 3.94151e-05 | 1.95267e-05 | 2560 | 805.29ms | 4321 |

----
### Twitter Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2545.4 | 1082.41 | 0.153455 | 0.158106 | 3531.49 | 2.0886 | 8.02388 | 1.24784 | 0.000349115 | 5.70591e-05 | 2.78535e-05 | 1280 | 826.826ms | 2889 |
| simdjson (ondemand) | 2(Loss) | true | 2151.21 | 1280.75 | 0.2026 | 0.0975039 | 269.321 | 2.48209 | 9.0983 | 1.55106 | 0.000692281 | 3.46141e-05 | 0 | 40 | 844.103ms | 2889 |

----
### Twitter Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2839.52 | 970.294 | 0.0841538 | 0.184526 | 213.355 | 1.89872 | 7.5019 | 1.11007 | 0.000348304 | 1.29803e-05 | 0 | 320 | 820.061ms | 2889 |
| simdjson (ondemand) | 2(Loss) | true | 2270.18 | 1213.64 | 0.0886077 | 0.0235227 | 2960.46 | 2.34738 | 8.69713 | 1.44618 | 0.000349115 | 7.73408e-05 | 4.08338e-05 | 2560 | 842.398ms | 2889 |

----
### Twitter Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2993.12 | 1213.31 | 0.0590468 | 0.130608 | 2509.85 | 1.78901 | 6.97978 | 1.02757 | 0.000265129 | 4.35527e-05 | 2.12125e-05 | 4890 | 834.465ms | 3808 |
| simdjson (ondemand) | 2(Loss) | true | 2740.05 | 1325.38 | 0.1421 | 0.0207532 | 141.881 | 1.94951 | 7.25341 | 1.19354 | 0.00076812 | 6.56513e-06 | 0 | 40 | 847.583ms | 3808 |

----
### Twitter Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3249.47 | 1117.59 | 0.117852 | 0.0330758 | 4441.05 | 1.64544 | 6.58246 | 0.923057 | 0.000264862 | 3.87753e-05 | 2.18496e-05 | 2560 | 832.822ms | 3808 |
| simdjson (ondemand) | 2(Loss) | true | 2961.74 | 1226.17 | 0.20247 | 0.0652014 | 184.902 | 1.83388 | 6.94905 | 1.11397 | 0.000262605 | 1.7507e-05 | 0 | 30 | 848.724ms | 3808 |

----
### Twitter Small Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 823.932 | 3343.92 | 0.0794366 | 0.0208124 | 9031.56 | 6.33038 | 26.8335 | 4.05504 | 0.00284268 | 0.000109251 | 7.13915e-05 | 1280 | 1059.31ms | 2889 |
| simdjson (ondemand) | 2(Loss) | true | 440.313 | 6257.29 | 0.119105 | 0.00826467 | 35547.8 | 11.7703 | 54.5497 | 11.3607 | 0.00708452 | 5.5707e-05 | 3.08281e-05 | 640 | 1352.67ms | 2889 |

----
### Twitter Small Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 856.018 | 3218.58 | 0.0424249 | 0.127731 | 9117.61 | 6.09578 | 26.3081 | 3.91727 | 0.00214175 | 8.48009e-05 | 4.67891e-05 | 4890 | 1049.31ms | 2889 |
| simdjson (ondemand) | 2(Loss) | true | 441.739 | 6237.09 | 0.0649315 | 0.0442719 | 20993.5 | 11.6577 | 54.1475 | 11.2558 | 0.00775409 | 3.86704e-05 | 7.3014e-06 | 1280 | 1353.35ms | 2889 |

----
### Twitter Small Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1002.82 | 3621.38 | 0.143738 | 0.103315 | 17340.9 | 5.19333 | 21.7622 | 3.34409 | 0.00221532 | 1.64128e-05 | 4.1032e-07 | 640 | 1085.45ms | 3808 |
| simdjson (ondemand) | 2(Loss) | true | 581.756 | 6242.46 | 0.0825197 | 0.0809196 | 33965.4 | 8.90203 | 41.1145 | 8.49134 | 0.00710059 | 8.80137e-05 | 4.55456e-05 | 1280 | 1345.85ms | 3808 |

----
### Twitter Small Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1027.62 | 3533.99 | 0.0375591 | 0.541795 | 8615.28 | 5.07666 | 21.3632 | 3.2395 | 0.002692 | 4.95674e-05 | 2.72271e-05 | 4890 | 1077.15ms | 3808 |
| simdjson (ondemand) | 2(Loss) | true | 589.617 | 6159.23 | 0.126161 | 0.142317 | 19322.1 | 8.80039 | 40.8094 | 8.41177 | 0.00714122 | 3.85701e-05 | 1.06683e-05 | 320 | 1347.24ms | 3808 |

----
### Twitter Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 6178.97 | 445.894 | 0.208001 | 0.280946 | 137.63 | 0.913149 | 3.47179 | 0.408792 | 0.000692281 | 6.49013e-06 | 2.16338e-06 | 160 | 764.406ms | 2889 |
| simdjson (ondemand) | 2(Loss) | true | 5824.87 | 473 | 0.219234 | 0.148211 | 86.0253 | 0.963807 | 3.89097 | 0.438906 | 0.000346141 | 2.16338e-05 | 4.32676e-06 | 80 | 764.467ms | 2889 |

----
### Twitter Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 6349.04 | 433.95 | 0.315302 | 0.0345781 | 149.77 | 0.891909 | 3.40222 | 0.391831 | 0.000692281 | 0 | 0 | 80 | 761.351ms | 2889 |
| simdjson (ondemand) | 2(Loss) | true | 6026.21 | 457.197 | 0.110807 | 0.0826367 | 82.1273 | 0.934343 | 3.81862 | 0.421945 | 0.000349386 | 5.40845e-06 | 1.08169e-06 | 320 | 763.627ms | 2889 |

----
### Twitter Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 7021.21 | 517.232 | 0.0999178 | 0.245523 | 683.748 | 0.790931 | 3.07799 | 0.340336 | 0.000526338 | 2.20547e-05 | 8.10383e-06 | 2560 | 771.106ms | 3808 |
| simdjson (ondemand) | 2(Loss) | true | 6857.55 | 529.575 | 0.296634 | 0.0157269 | 12067.2 | 0.806606 | 3.29832 | 0.348477 | 0.000265022 | 2.53476e-05 | 9.98866e-06 | 4890 | 771.956ms | 3808 |

----
### Twitter Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 7145.94 | 508.203 | 0.27126 | 0.0823782 | 9292.96 | 0.779133 | 3.02468 | 0.327469 | 0.00052623 | 2.73346e-05 | 1.29423e-05 | 4890 | 770.618ms | 3808 |
| simdjson (ondemand) | 2(Loss) | true | 7070.51 | 513.625 | 0.170714 | 0.383049 | 30.7532 | 0.803486 | 3.24343 | 0.335609 | 0.000262605 | 2.62605e-05 | 0 | 40 | 770.387ms | 3808 |

----
### Twitter Small Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 4577.52 | 601.891 | 0.0814644 | 0.235678 | 153.869 | 1.2057 | 4.94635 | 0.700935 | 0.000872382 | 5.40845e-06 | 0 | 640 | 777.467ms | 2889 |
| simdjson (ondemand) | 2(Loss) | true | 3864.36 | 712.969 | 0.0588199 | 0.250461 | 112.556 | 1.41354 | 5.86881 | 0.873659 | 0.000732844 | 9.19436e-06 | 1.62253e-06 | 640 | 787.821ms | 2889 |

----
### Twitter Small Sparse Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 4858.34 | 567.1 | 0.298411 | 0.456381 | 114.554 | 1.15952 | 4.87608 | 0.683974 | 0.000752856 | 0.000103842 | 1.7307e-05 | 40 | 774.482ms | 2889 |
| simdjson (ondemand) | 2(Loss) | true | 3954.59 | 696.7 | 0.26947 | 0.133786 | 140.985 | 1.38429 | 5.79647 | 0.856698 | 0.000692281 | 3.46141e-05 | 2.59605e-05 | 40 | 785.873ms | 2889 |

----
### Twitter Small Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 5541.56 | 655.337 | 0.285488 | 0.712694 | 280.024 | 0.991492 | 4.21901 | 0.559874 | 0.000761555 | 1.96954e-05 | 0 | 80 | 781.009ms | 3808 |
| simdjson (ondemand) | 2(Loss) | true | 4716.35 | 770 | 0.167082 | 0.264768 | 49.6552 | 1.15811 | 4.81013 | 0.680453 | 0.000761555 | 6.12745e-05 | 8.7535e-06 | 30 | 794.288ms | 3808 |

----
### Twitter Small Sparse Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 5581.97 | 650.594 | 0.173875 | 0.0124902 | 204.746 | 0.985631 | 4.16544 | 0.546744 | 0.000945378 | 1.47715e-05 | 4.92384e-06 | 160 | 783.576ms | 3808 |
| simdjson (ondemand) | 2(Loss) | true | 4823.04 | 752.967 | 0.237274 | 0.159116 | 95.7575 | 1.12767 | 4.75499 | 0.667542 | 0.000744048 | 0 | 0 | 30 | 796.166ms | 3808 |

----
### Update Center Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2532.02 | 1716.37 | 0.0563486 | 0.315066 | 4574.01 | 2.073 | 8.158 | 1.37766 | 0.000247759 | 5.25496e-05 | 2.50407e-05 | 4890 | 897.346ms | 4557 |
| simdjson (ondemand) | 2(Loss) | true | 2283.17 | 1903.45 | 0.0721861 | 0.153164 | 9232.05 | 2.30168 | 8.61312 | 1.56068 | 0.000884322 | 5.36266e-05 | 3.0336e-05 | 4890 | 911.418ms | 4557 |

----
### Update Center Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3059.47 | 1420.47 | 0.0627086 | 0.0457803 | 253.905 | 1.74172 | 6.97498 | 1.09765 | 0.000461515 | 2.263e-05 | 5.48607e-06 | 320 | 886.13ms | 4557 |
| simdjson (ondemand) | 2(Loss) | true | 2472.08 | 1757.99 | 0.292926 | 0.0667044 | 8485.95 | 2.1133 | 8.0564 | 1.41453 | 0.000824281 | 3.9774e-05 | 1.78297e-05 | 320 | 913.834ms | 4557 |

----
### Update Center Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2695.12 | 1879.67 | 0.0476177 | 0.203191 | 3917.48 | 1.94771 | 7.62651 | 1.2323 | 0.000539659 | 9.25481e-05 | 5.05088e-05 | 4890 | 910.117ms | 5312 |
| simdjson (ondemand) | 2(Loss) | true | 2677.12 | 1892.3 | 0.203446 | 0.0334802 | 444.631 | 1.96942 | 7.54085 | 1.33528 | 0.000445532 | 0.000106677 | 5.64759e-05 | 30 | 910.074ms | 5312 |

----
### Update Center Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3162.11 | 1602.07 | 0.0961375 | 0.129688 | 759.099 | 1.68474 | 6.6105 | 0.992093 | 0.000761248 | 2.35316e-05 | 1.17658e-06 | 320 | 903.078ms | 5312 |
| simdjson (ondemand) | 2(Loss) | true | 2929.71 | 1729.15 | 0.0448334 | 0.408628 | 2938.85 | 1.80528 | 7.06325 | 1.2099 | 0.000297471 | 3.08365e-05 | 1.02019e-05 | 4890 | 910.131ms | 5312 |

----
### Update Center Small Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1708.82 | 2543.21 | 0.052821 | 0.0403701 | 8824.39 | 3.05153 | 12.7443 | 2.1828 | 0.000674214 | 8.84053e-05 | 4.39783e-05 | 4890 | 976.181ms | 4557 |
| simdjson (ondemand) | 2(Loss) | true | 1126.88 | 3856.57 | 0.0740123 | 0.179765 | 10428.4 | 4.61389 | 19.0968 | 3.82423 | 0.0017636 | 3.94311e-05 | 1.66296e-05 | 1280 | 1109.18ms | 4557 |

----
### Update Center Small Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1924.97 | 2257.64 | 0.0484117 | 0.130781 | 5841.43 | 2.7259 | 11.5574 | 1.90257 | 0.000703518 | 7.40002e-05 | 4.53694e-05 | 4890 | 969.147ms | 4557 |
| simdjson (ondemand) | 2(Loss) | true | 1162.1 | 3739.68 | 0.119046 | 0.107746 | 1585.56 | 4.40233 | 18.5398 | 3.67786 | 0.00185978 | 3.29164e-05 | 1.92012e-05 | 80 | 1110.72ms | 4557 |

----
### Update Center Small Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1807.75 | 2802.33 | 0.051874 | 0.351659 | 10333.4 | 2.86678 | 11.8191 | 2.03878 | 0.00112652 | 4.76985e-05 | 2.03652e-05 | 4890 | 1002.83ms | 5312 |
| simdjson (ondemand) | 2(Loss) | true | 1313.03 | 3858.18 | 0.10167 | 0.0157109 | 9847.67 | 3.96306 | 16.5633 | 3.28012 | 0.0018387 | 2.70614e-05 | 9.11851e-06 | 640 | 1107.63ms | 5312 |

----
### Update Center Small Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2027.34 | 2498.8 | 0.0889343 | 0.211233 | 12642.7 | 2.58112 | 10.8008 | 1.79838 | 0.000794339 | 0.000106186 | 4.69897e-05 | 2560 | 995.76ms | 5312 |
| simdjson (ondemand) | 2(Loss) | true | 1377.51 | 3677.59 | 0.0489946 | 0.00232492 | 15875.6 | 3.78585 | 16.0855 | 3.15456 | 0.00155996 | 3.17605e-05 | 1.11258e-05 | 4890 | 1100.8ms | 5312 |

----
### Update Center Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 8380.56 | 518.569 | 0.257913 | 0.19997 | 8747.19 | 0.661715 | 2.60456 | 0.276937 | 0.000220879 | 1.68284e-05 | 4.84659e-06 | 4890 | 770.513ms | 4557 |
| simdjson (ondemand) | 2(Loss) | true | 7266.65 | 598.06 | 0.224764 | 0.298559 | 8835.91 | 0.759331 | 2.99781 | 0.353742 | 0.000220699 | 1.66489e-05 | 8.61615e-06 | 4890 | 777.758ms | 4557 |

----
### Update Center Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 8940.33 | 486.1 | 0.63536 | 0.423353 | 286.162 | 0.626984 | 2.50933 | 0.253895 | 0.000219443 | 7.31475e-06 | 7.31475e-06 | 30 | 769.707ms | 4557 |
| simdjson (ondemand) | 2(Loss) | true | 7651.05 | 568.013 | 0.11102 | 0.296867 | 127.254 | 0.723465 | 2.90213 | 0.3307 | 0.000219443 | 9.60061e-06 | 2.05727e-06 | 320 | 777.467ms | 4557 |

----
### Update Center Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 8546.29 | 592.763 | 0.146977 | 0.194384 | 242.89 | 0.638637 | 2.56156 | 0.271837 | 0.000188253 | 4.70633e-06 | 5.88291e-07 | 320 | 779.857ms | 5312 |
| simdjson (ondemand) | 2(Loss) | true | 7936.99 | 638.267 | 0.25891 | 0.915912 | 81.9264 | 0.692953 | 2.77617 | 0.310994 | 0.000188253 | 3.76506e-05 | 3.76506e-05 | 30 | 784.744ms | 5312 |

----
### Update Center Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 9045.42 | 560.053 | 0.0786502 | 0.426426 | 248.352 | 0.614357 | 2.47986 | 0.252071 | 0.0001884 | 8.53021e-06 | 2.94145e-06 | 1280 | 778.047ms | 5312 |
| simdjson (ondemand) | 2(Loss) | true | 8248.31 | 614.177 | 0.102842 | 0.0924346 | 255.335 | 0.667528 | 2.69409 | 0.291227 | 0.000188547 | 4.41218e-06 | 2.05902e-06 | 640 | 780.739ms | 5312 |

----
### Update Center Small Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 6601.54 | 658.316 | 0.180056 | 0.251194 | 1798.42 | 0.824708 | 3.21681 | 0.434058 | 0.0002203 | 1.37152e-05 | 5.82894e-06 | 1280 | 787.116ms | 4557 |
| simdjson (ondemand) | 2(Loss) | true | 6185.74 | 702.567 | 0.252936 | 0.0474676 | 94.7368 | 0.882093 | 3.56638 | 0.478385 | 0.000219443 | 0 | 0 | 30 | 791.011ms | 4557 |

----
### Update Center Small Sparse Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 7080.99 | 613.741 | 0.108751 | 0.131702 | 142.556 | 0.77756 | 3.12157 | 0.411016 | 0.000219443 | 1.64582e-05 | 2.74303e-06 | 320 | 784.239ms | 4557 |
| simdjson (ondemand) | 2(Loss) | true | 6428.6 | 676.025 | 0.139465 | 0.0221935 | 142.226 | 0.851649 | 3.4707 | 0.455343 | 0.000219443 | 4.11455e-05 | 9.60061e-06 | 160 | 788.137ms | 4557 |

----
### Update Center Small Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 6921.3 | 731.931 | 0.472204 | 0.0153727 | 15290.1 | 0.783543 | 3.13027 | 0.398344 | 0.000189577 | 5.58876e-06 | 7.35363e-07 | 1280 | 795.786ms | 5312 |
| simdjson (ondemand) | 2(Loss) | true | 6610.36 | 766.361 | 0.137793 | 0.439473 | 713.671 | 0.813998 | 3.28426 | 0.421875 | 0.000188841 | 1.14717e-05 | 0 | 640 | 798.215ms | 5312 |

----
### Update Center Small Sparse Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 7194.54 | 704.133 | 0.17635 | 0.213483 | 46.2575 | 0.745695 | 3.04857 | 0.378577 | 0.000188253 | 1.25502e-05 | 0 | 30 | 794.703ms | 5312 |
| simdjson (ondemand) | 2(Loss) | true | 6922.27 | 731.829 | 0.156289 | 0.0871413 | 1674.51 | 0.779662 | 3.20218 | 0.402109 | 0.000188694 | 9.41265e-06 | 3.82389e-06 | 1280 | 795.108ms | 5312 |

----
### Amazon Cellphones Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Amazon%20Cellphones%20Test%20%28NDJSON%29.ndjson):

<p align="left"><a href="./graphs/Linux-GCC/Amazon%20Cellphones%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Amazon%20Cellphones%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 5985.09 | 44244.9 | 0.105552 | 0.0931443 | 697920 | 0.849478 | 4.02463 | 0.622927 | 0.00204967 | 1.94698e-06 | 1.12542e-06 | 320 | 5180.54ms | 277673 |
| simdjson (ondemand) | 2(Loss) | true | 4684.31 | 56531.2 | 0.185641 | 0.00625998 | 2.81944e+07 | 1.08295 | 4.38125 | 0.697108 | 0.00304907 | 1.16073e-05 | 8.97104e-06 | 2560 | 6385.45ms | 277673 |

----
### Large Amazon Cellphones Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Amazon%20Cellphones%20Test%20%28NDJSON%29.ndjson):

<p align="left"><a href="./graphs/Linux-GCC/Large%20Amazon%20Cellphones%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Large%20Amazon%20Cellphones%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 4678.06 | 2.15042e+06 | 0.228547 | 0.126561 | 9.66178e+08 | 1.08573 | 4.02301 | 0.623604 | 0.00944152 | 0.0173243 | 0.000614364 | 40 | 6697.86ms | 10548466 |
| simdjson (ondemand) | 2(Loss) | true | 4040.85 | 2.48953e+06 | 0.103326 | 0.437688 | 1.0587e+09 | 1.25638 | 4.37855 | 0.697485 | 0.00863992 | 0.0174016 | 0.000808391 | 160 | 7746.81ms | 10548466 |

----
### Stream Formats Small Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Stream%20Formats%20Small%20Test%20%28NDJSON%29.ndjson):

<p align="left"><a href="./graphs/Linux-GCC/Stream%20Formats%20Small%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Stream%20Formats%20Small%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3857.88 | 3.95587e+06 | 0.155399 | 0.0482655 | 1.1337e+09 | 1.31711 | 7.26522 | 1.11333 | 0.00081356 | 0.0334243 | 0.00123539 | 30 | 5964.06ms | 16002592 |
| simdjson (ondemand) | 2(Loss) | true | 3403.19 | 4.4844e+06 | 0.0991944 | 0.298469 | 1.58297e+09 | 1.49196 | 7.84029 | 1.15606 | 0.0015392 | 0.0374558 | 0.00188356 | 80 | 6744.14ms | 16002592 |

----
### Stream Formats Small Test (Comma-Separated) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Stream%20Formats%20Small%20Test%20%28Comma-Separated%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Stream%20Formats%20Small%20Test%20%28Comma-Separated%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Stream%20Formats%20Small%20Test%20%28Comma-Separated%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 3866.95 | 3.94659e+06 | 0.143358 | 0.0359329 | 1.28041e+09 | 1.31018 | 7.36202 | 1.17382 | 0.000797124 | 0.0368199 | 0.00139804 | 40 | 5919.5ms | 16002591 |
| simdjson (ondemand) | 2(Loss) | true | 1761.28 | 8.66489e+06 | 0.148751 | 0.268128 | 4.98387e+09 | 2.88685 | 12.8172 | 2.69796 | 0.00157292 | 0.0544314 | 0.00321881 | 30 | 6059.67ms | 16002591 |

----
### Stream Formats Large Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Stream%20Formats%20Large%20Test%20%28NDJSON%29.ndjson):

<p align="left"><a href="./graphs/Linux-GCC/Stream%20Formats%20Large%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Stream%20Formats%20Large%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 19440.8 | 794554 | 0.167359 | 0.117055 | 1.4146e+08 | 0.261181 | 1.34509 | 0.0685422 | 7.85396e-05 | 0.0157109 | 0.000231302 | 80 | 5073.07ms | 16197086 |
| simdjson (ondemand) | 2(Loss) | true | 18556.7 | 832409 | 0.184046 | 0.204717 | 7.5106e+08 | 0.272674 | 1.28888 | 0.0733286 | 9.43179e-05 | 0.0157368 | 0.000270363 | 320 | 5319.87ms | 16197086 |

----
### Stream Formats Large Test (Comma-Separated) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Stream%20Formats%20Large%20Test%20%28Comma-Separated%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Stream%20Formats%20Large%20Test%20%28Comma-Separated%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Stream%20Formats%20Large%20Test%20%28Comma-Separated%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 19149.2 | 806651 | 0.129138 | 0.210682 | 3.4724e+08 | 0.265346 | 1.34607 | 0.0694799 | 9.21503e-05 | 0.0157143 | 0.000281195 | 320 | 5140.28ms | 16197085 |
| simdjson (ondemand) | 2(Loss) | true | 17077.8 | 904493 | 0.247566 | 0.30201 | 8.02259e+08 | 0.296976 | 1.37108 | 0.0989034 | 0.000104573 | 0.0157489 | 0.000299846 | 160 | 5773.84ms | 16197085 |

----
### Apache Builds Stream Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Stream%20Test%20%28NDJSON%29.ndjson):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Stream%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Stream%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2011.96 | 1.99649e+06 | 0.119147 | 0.025605 | 1.69756e+08 | 2.51116 | 11.6493 | 1.9471 | 0.0116791 | 0.0697748 | 0.001616 | 30 | 8031.88ms | 4212000 |
| simdjson (ondemand) | 2(Loss) | true | 1560.01 | 2.5749e+06 | 0.120811 | 0.1481 | 3.87075e+08 | 3.25166 | 12.2835 | 2.35125 | 0.0155104 | 0.0697566 | 0.00159385 | 40 | 9837.71ms | 4212000 |

----
### Apache Builds Stream Test (Comma-Separated) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Stream%20Test%20%28Comma-Separated%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Stream%20Test%20%28Comma-Separated%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Stream%20Test%20%28Comma-Separated%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1902.36 | 2.11153e+06 | 0.0714032 | 0.0336866 | 3.63704e+08 | 2.66368 | 12.4673 | 2.12527 | 0.0124389 | 0.0711455 | 0.00113893 | 160 | 8415.48ms | 4211999 |
| simdjson (ondemand) | 2(Loss) | true | 1295.45 | 3.10075e+06 | 0.168024 | 0.0731756 | 8.1432e+08 | 3.93482 | 14.7568 | 3.11852 | 0.0159595 | 0.0700664 | 0.00190146 | 30 | 5556.47ms | 4211999 |

----
### Apache Builds Stream Reverse Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Stream%20Test%20%28NDJSON%29.ndjson):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Stream%20Reverse%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Stream%20Reverse%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1606.15 | 2.50094e+06 | 0.152578 | 0.219542 | 4.36831e+08 | 3.16382 | 15.1979 | 2.71355 | 0.0120377 | 0.0698131 | 0.00111778 | 30 | 9640.57ms | 4212000 |
| simdjson (ondemand) | 2(Loss) | true | 1348.59 | 2.97858e+06 | 0.110309 | 0.110582 | 8.63639e+08 | 3.77178 | 15.2854 | 2.9033 | 0.0157221 | 0.0696299 | 0.00163314 | 80 | 5360.98ms | 4212000 |

----
### Apache Builds Stream Reverse Test (Comma-Separated) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Stream%20Test%20%28Comma-Separated%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Stream%20Reverse%20Test%20%28Comma-Separated%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Stream%20Reverse%20Test%20%28Comma-Separated%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1577.83 | 2.54582e+06 | 0.104399 | 0.03506 | 5.65113e+08 | 3.19643 | 15.2599 | 2.73305 | 0.0125817 | 0.0712629 | 0.00115851 | 80 | 9761.2ms | 4211999 |
| simdjson (ondemand) | 2(Loss) | true | 1136.23 | 3.53526e+06 | 0.153797 | 0.0609588 | 8.86874e+08 | 4.50598 | 17.7581 | 3.67041 | 0.0160982 | 0.0702884 | 0.00240336 | 30 | 6220.88ms | 4211999 |

----
### CitmCatalog Stream Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Stream%20Test%20%28NDJSON%29.ndjson):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Stream%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Stream%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1540.46 | 2.80144e+06 | 0.150485 | 0.0338878 | 5.33176e+08 | 3.29935 | 16.2936 | 2.50514 | 0.0102974 | 0.0815855 | 0.00152968 | 30 | 9402.72ms | 4525120 |
| simdjson (ondemand) | 2(Loss) | true | 1409.9 | 3.06086e+06 | 0.0994517 | 0.0242372 | 7.41311e+08 | 3.6218 | 15.8997 | 2.6613 | 0.0150468 | 0.0811189 | 0.00140925 | 80 | 10250ms | 4525120 |

----
### CitmCatalog Stream Test (Comma-Separated) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Stream%20Test%20%28Comma-Separated%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Stream%20Test%20%28Comma-Separated%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Stream%20Test%20%28Comma-Separated%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1367.59 | 3.15554e+06 | 0.167226 | 0.0110748 | 1.11382e+09 | 3.72693 | 18.507 | 3.05823 | 0.0109241 | 0.0817591 | 0.00189327 | 40 | 5098.93ms | 4525119 |
| simdjson (ondemand) | 2(Loss) | true | 1015.12 | 4.2512e+06 | 0.12132 | 0.0382489 | 2.12804e+09 | 5.00511 | 21.1007 | 4.20212 | 0.017981 | 0.096338 | 0.00286033 | 80 | 6713.37ms | 4525119 |

----
### CitmCatalog Stream Reverse Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Stream%20Test%20%28NDJSON%29.ndjson):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Stream%20Reverse%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Stream%20Reverse%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 826.115 | 5.22384e+06 | 0.0824268 | 0.299065 | 7.41611e+08 | 6.11946 | 30.2439 | 5.01357 | 0.0148787 | 0.0820149 | 0.00214684 | 40 | 8202.02ms | 4525120 |
| simdjson (ondemand) | 2(Loss) | true | 633.496 | 6.81219e+06 | 0.0756207 | 0.133583 | 2.12298e+09 | 8.03693 | 41.022 | 8.09922 | 0.0263601 | 0.0816365 | 0.00296532 | 80 | 10636.8ms | 4525120 |

----
### CitmCatalog Stream Reverse Test (Comma-Separated) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Stream%20Test%20%28Comma-Separated%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Stream%20Reverse%20Test%20%28Comma-Separated%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Stream%20Reverse%20Test%20%28Comma-Separated%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 819.298 | 5.2673e+06 | 0.076623 | 0.259189 | 1.30312e+09 | 6.18607 | 29.9668 | 5.01335 | 0.0150427 | 0.0823247 | 0.0055072 | 80 | 8264.65ms | 4525119 |
| simdjson (ondemand) | 2(Loss) | true | 541.895 | 7.9637e+06 | 0.109724 | 0.0393779 | 3.05415e+09 | 9.38281 | 46.223 | 9.64006 | 0.0295934 | 0.0967428 | 0.00602838 | 40 | 5772.07ms | 4525119 |

----
### Google Maps Response Stream Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Stream%20Test%20%28NDJSON%29.ndjson):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Stream%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Stream%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1320.09 | 3.03643e+06 | 0.0764008 | 0.101603 | 8.61077e+08 | 3.83264 | 17.524 | 2.89208 | 0.0175902 | 0.0961572 | 0.00148889 | 160 | 9980.33ms | 4203059 |
| simdjson (ondemand) | 2(Loss) | true | 1052.22 | 3.80941e+06 | 0.120867 | 0.236191 | 1.69597e+09 | 4.83892 | 18.3424 | 3.49038 | 0.0284281 | 0.0949673 | 0.00448609 | 80 | 5996.79ms | 4203059 |

----
### Google Maps Response Stream Test (Comma-Separated) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Stream%20Test%20%28Comma-Separated%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Stream%20Test%20%28Comma-Separated%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Stream%20Test%20%28Comma-Separated%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1197.17 | 3.34819e+06 | 0.320566 | 0.0395455 | 3.45602e+09 | 4.25197 | 19.6574 | 3.4245 | 0.0187057 | 0.0948167 | 0.00224245 | 30 | 5299.72ms | 4203058 |
| simdjson (ondemand) | 2(Loss) | true | 821.365 | 4.88011e+06 | 0.0919538 | 0.0129671 | 1.61097e+09 | 6.19287 | 23.4448 | 5.05241 | 0.0296172 | 0.109357 | 0.00391054 | 80 | 7602.1ms | 4203058 |

----
### Google Maps Response Stream Reverse Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Stream%20Test%20%28NDJSON%29.ndjson):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Stream%20Reverse%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Stream%20Reverse%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 880.727 | 4.55118e+06 | 0.0804554 | 0.217737 | 1.07263e+09 | 5.74317 | 26.641 | 4.76091 | 0.0230673 | 0.0953793 | 0.00387482 | 80 | 7096.22ms | 4203059 |
| simdjson (ondemand) | 2(Loss) | true | 790.636 | 5.06978e+06 | 0.119138 | 0.065867 | 2.91857e+09 | 6.43911 | 26.2268 | 5.0202 | 0.0316425 | 0.0933119 | 0.00405194 | 80 | 7909.49ms | 4203059 |

----
### Google Maps Response Stream Reverse Test (Comma-Separated) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Stream%20Test%20%28Comma-Separated%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Stream%20Reverse%20Test%20%28Comma-Separated%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Stream%20Reverse%20Test%20%28Comma-Separated%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 828.277 | 4.83938e+06 | 0.0743158 | 0.12667 | 1.03474e+09 | 6.12319 | 28.7744 | 5.29337 | 0.0243181 | 0.0947779 | 0.00301395 | 80 | 7546.74ms | 4203058 |
| simdjson (ondemand) | 2(Loss) | true | 643.941 | 6.22472e+06 | 0.0994507 | 0.00386378 | 1.14968e+09 | 7.8749 | 31.3299 | 6.58241 | 0.0328451 | 0.107539 | 0.00419627 | 30 | 9610.74ms | 4203058 |

----
### Instruments Stream Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Stream%20Test%20%28NDJSON%29.ndjson):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Stream%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Stream%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2042.56 | 1.95981e+06 | 0.10713 | 0.155313 | 7.05297e+08 | 2.4748 | 14.3188 | 2.3283 | 0.000535642 | 0.0824789 | 0.000669415 | 160 | 6349.52ms | 4197496 |
| simdjson (ondemand) | 2(Loss) | true | 1604.92 | 2.49424e+06 | 0.0638823 | 0.00830895 | 4.06216e+08 | 3.15379 | 15.8145 | 2.59762 | 0.00761827 | 0.0815115 | 0.000997689 | 160 | 8009.72ms | 4197496 |

----
### Instruments Stream Test (Comma-Separated) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Stream%20Test%20%28Comma-Separated%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Stream%20Test%20%28Comma-Separated%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Stream%20Test%20%28Comma-Separated%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1824.59 | 2.19394e+06 | 0.21877 | 0.088854 | 6.91104e+08 | 2.77449 | 16.2576 | 2.82253 | 0.000581355 | 0.0847478 | 0.000655288 | 30 | 7068.97ms | 4197495 |
| simdjson (ondemand) | 2(Loss) | true | 1061.44 | 3.77133e+06 | 0.165949 | 0.437166 | 3.13347e+09 | 4.78067 | 21.5061 | 4.37498 | 0.00912897 | 0.102214 | 0.00226426 | 80 | 5819.63ms | 4197495 |

----
### Instruments Stream Reverse Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Stream%20Test%20%28NDJSON%29.ndjson):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Stream%20Reverse%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Stream%20Reverse%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1166.29 | 3.43228e+06 | 0.104216 | 0.229167 | 5.11795e+08 | 4.33108 | 25.555 | 4.81686 | 0.000651805 | 0.0828143 | 0.00112681 | 40 | 5298.31ms | 4197496 |
| simdjson (ondemand) | 2(Loss) | true | 855.714 | 4.67802e+06 | 0.0781992 | 0.00589505 | 1.07058e+09 | 5.94018 | 29.3097 | 5.32707 | 0.0121799 | 0.0818633 | 0.00242608 | 80 | 7166.94ms | 4197496 |

----
### Instruments Stream Reverse Test (Comma-Separated) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Stream%20Test%20%28Comma-Separated%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Stream%20Reverse%20Test%20%28Comma-Separated%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Stream%20Reverse%20Test%20%28Comma-Separated%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1140.48 | 3.50996e+06 | 0.107684 | 0.0068752 | 4.28579e+08 | 4.45175 | 25.5508 | 4.86583 | 0.000694708 | 0.0850244 | 0.00085073 | 30 | 5417.77ms | 4197495 |
| simdjson (ondemand) | 2(Loss) | true | 656.487 | 6.09768e+06 | 0.115847 | 0.139814 | 3.99196e+09 | 7.71927 | 35.0012 | 7.10442 | 0.0170547 | 0.102506 | 0.00457238 | 80 | 9246.06ms | 4197495 |

----
### Semantic Scholar Stream Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Stream%20Test%20%28NDJSON%29.ndjson):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Stream%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Stream%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1921.6 | 4.26234e+06 | 0.134764 | 0.0633502 | 2.63958e+09 | 2.62601 | 9.21175 | 1.47343 | 0.0217002 | 0.064621 | 0.0101723 | 80 | 8421.98ms | 8588349 |
| simdjson (ondemand) | 2(Loss) | true | 1752.47 | 4.67368e+06 | 0.215326 | 0.50381 | 4.0511e+09 | 2.88922 | 9.46899 | 1.66256 | 0.0237612 | 0.0643115 | 0.0101982 | 40 | 9067.53ms | 8588349 |

----
### Semantic Scholar Stream Test (Comma-Separated) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Stream%20Test%20%28Comma-Separated%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Stream%20Test%20%28Comma-Separated%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Stream%20Test%20%28Comma-Separated%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1814.81 | 4.51315e+06 | 0.175209 | 0.201684 | 2.5011e+09 | 2.7864 | 9.85488 | 1.63469 | 0.0223183 | 0.0644802 | 0.00994293 | 40 | 8833.44ms | 8588348 |
| simdjson (ondemand) | 2(Loss) | true | 1487.43 | 5.50646e+06 | 0.219776 | 0.0448523 | 4.39367e+09 | 3.39259 | 11.02 | 2.13241 | 0.026164 | 0.0639578 | 0.0134035 | 30 | 10309.2ms | 8588348 |

----
### Semantic Scholar Stream Reverse Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Stream%20Test%20%28NDJSON%29.ndjson):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Stream%20Reverse%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Stream%20Reverse%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1064.26 | 7.69597e+06 | 0.167339 | 0.206338 | 6.63409e+09 | 4.78923 | 17.1769 | 2.86913 | 0.0305269 | 0.0646391 | 0.0176653 | 40 | 6359.24ms | 8588349 |
| simdjson (ondemand) | 2(Loss) | true | 599.04 | 1.36727e+07 | 0.165795 | 0.0439043 | 1.5416e+10 | 8.43183 | 25.6403 | 5.1855 | 0.0789149 | 0.0648177 | 0.020064 | 30 | 10526.3ms | 8588349 |

----
### Semantic Scholar Stream Reverse Test (Comma-Separated) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Stream%20Test%20%28Comma-Separated%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Stream%20Reverse%20Test%20%28Comma-Separated%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Stream%20Reverse%20Test%20%28Comma-Separated%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1058.4 | 7.73855e+06 | 0.152116 | 0.396507 | 5.54281e+09 | 4.79388 | 17.1056 | 2.87234 | 0.0307645 | 0.0646864 | 0.0153566 | 40 | 6351.43ms | 8588348 |
| simdjson (ondemand) | 2(Loss) | true | 563.406 | 1.45375e+07 | 0.143067 | 0.288077 | 1.2977e+10 | 8.95692 | 27.1902 | 5.6549 | 0.0819281 | 0.064429 | 0.0209202 | 30 | 11153.2ms | 8588348 |

----
### Twitter Stream Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Stream%20Test%20%28NDJSON%29.ndjson):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Stream%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Stream%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2946.72 | 1.35898e+06 | 0.089016 | 0.1909 | 4.6829e+08 | 1.71159 | 6.26407 | 0.849629 | 0.0112136 | 0.0430517 | 0.000682496 | 320 | 9618.44ms | 4199076 |
| simdjson (ondemand) | 2(Loss) | true | 2680.96 | 1.4937e+06 | 0.156099 | 0.266547 | 4.3493e+08 | 1.88819 | 6.57594 | 1.01059 | 0.0121751 | 0.0436784 | 0.000814447 | 80 | 5153.11ms | 4199076 |

----
### Twitter Stream Test (Comma-Separated) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Stream%20Test%20%28Comma-Separated%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Stream%20Test%20%28Comma-Separated%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Stream%20Test%20%28Comma-Separated%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 2690.28 | 1.48852e+06 | 0.146188 | 0.118092 | 7.57622e+08 | 1.8853 | 7.20051 | 1.08376 | 0.0113527 | 0.0427411 | 0.000929327 | 160 | 5139.58ms | 4199075 |
| simdjson (ondemand) | 2(Loss) | true | 1970.89 | 2.03185e+06 | 0.22423 | 0.0207091 | 6.22722e+08 | 2.56531 | 8.81576 | 1.7063 | 0.0140536 | 0.0442602 | 0.000979628 | 30 | 6844.82ms | 4199075 |

----
### Twitter Stream Reverse Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Stream%20Test%20%28NDJSON%29.ndjson):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Stream%20Reverse%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Stream%20Reverse%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1025.39 | 3.90539e+06 | 0.229549 | 0.241073 | 3.21469e+09 | 4.93875 | 20.0559 | 2.93253 | 0.0174894 | 0.0437363 | 0.00153022 | 40 | 6111.72ms | 4199076 |
| simdjson (ondemand) | 2(Loss) | true | 466.246 | 8.58892e+06 | 0.162971 | 0.123114 | 5.87782e+09 | 10.7996 | 44.4352 | 9.24728 | 0.0657267 | 0.0443171 | 0.00602167 | 30 | 6133.24ms | 4199076 |

----
### Twitter Stream Reverse Test (Comma-Separated) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Stream%20Test%20%28Comma-Separated%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Stream%20Reverse%20Test%20%28Comma-Separated%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Stream%20Reverse%20Test%20%28Comma-Separated%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1031.12 | 3.88368e+06 | 0.150928 | 0.304591 | 2.74865e+09 | 4.93032 | 19.942 | 2.93348 | 0.0172576 | 0.0440824 | 0.00185368 | 80 | 6110.61ms | 4199075 |
| simdjson (ondemand) | 2(Loss) | true | 443.105 | 9.03747e+06 | 0.136382 | 0.107488 | 4.5575e+09 | 11.453 | 46.6749 | 9.94296 | 0.0679883 | 0.0445144 | 0.00514448 | 30 | 6492.72ms | 4199075 |

----
### Update Center Stream Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Stream%20Test%20%28NDJSON%29.ndjson):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Stream%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Stream%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1362.08 | 3.27761e+06 | 0.21135 | 0.312965 | 1.91946e+09 | 3.71735 | 12.8829 | 2.16166 | 0.02967 | 0.0692165 | 0.00307023 | 40 | 5956.61ms | 4681224 |
| simdjson (ondemand) | 2(Loss) | true | 1181.92 | 3.7772e+06 | 0.096055 | 0.061635 | 1.0531e+09 | 4.29829 | 13.8048 | 2.58982 | 0.033837 | 0.0689485 | 0.0035575 | 80 | 6727.69ms | 4681224 |

----
### Update Center Stream Test (Comma-Separated) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Stream%20Test%20%28Comma-Separated%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Stream%20Test%20%28Comma-Separated%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Stream%20Test%20%28Comma-Separated%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 1302.21 | 3.42831e+06 | 0.105918 | 0.163218 | 1.05485e+09 | 3.90321 | 13.7871 | 2.39011 | 0.031176 | 0.069333 | 0.00330778 | 80 | 6200.33ms | 4681223 |
| simdjson (ondemand) | 2(Loss) | true | 1018.26 | 4.38431e+06 | 0.126535 | 0.144925 | 2.46216e+09 | 5.00785 | 16.0557 | 3.28363 | 0.0379841 | 0.0688607 | 0.0037709 | 80 | 7624.73ms | 4681223 |

----
### Update Center Stream Reverse Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Stream%20Test%20%28NDJSON%29.ndjson):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Stream%20Reverse%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Stream%20Reverse%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 912.244 | 4.89383e+06 | 0.108021 | 0.0926391 | 2.23564e+09 | 5.57098 | 21.2263 | 3.96081 | 0.0335206 | 0.0695157 | 0.00536845 | 80 | 8434.84ms | 4681224 |
| simdjson (ondemand) | 2(Loss) | true | 500.682 | 8.91656e+06 | 0.0933924 | 0.266846 | 2.08036e+09 | 10.1263 | 31.2347 | 6.34058 | 0.0973611 | 0.0689357 | 0.00936474 | 30 | 6722.69ms | 4681224 |

----
### Update Center Stream Reverse Test (Comma-Separated) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Stream%20Test%20%28Comma-Separated%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Stream%20Reverse%20Test%20%28Comma-Separated%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Stream%20Reverse%20Test%20%28Comma-Separated%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (generic) | 1(Win) | true | 903.074 | 4.94352e+06 | 0.115076 | 0.018491 | 1.2945e+09 | 5.61767 | 21.1211 | 3.96449 | 0.0342441 | 0.0698393 | 0.00436613 | 40 | 8476.74ms | 4681223 |
| simdjson (ondemand) | 2(Loss) | true | 469.749 | 9.50371e+06 | 0.13482 | 0.380261 | 4.9251e+09 | 10.8766 | 33.4848 | 7.03414 | 0.102599 | 0.0689821 | 0.00979686 | 30 | 7144.57ms | 4681223 |
