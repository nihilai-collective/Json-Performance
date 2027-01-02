# Json-Performance: Jsonifier (Fused vs Two-Stage) vs Glaze vs simdjson
Just a bit of performance profiling of some JSON libraries (compiled and run on macOS 25.6.0 using the GCC 16.2.0 compiler).  

Latest results: (Jan 01, 2027)
#### Here are the commits we used:
----
| Jsonifier: [951e1d3](https://github.com/nihilai-collective/Jsonifier/commit/951e1d3)  
| Glaze: [5f35c55c](https://github.com/stephenberry/glaze/commit/5f35c55c)  
| simdjson: [e14847559](https://github.com/simdjson/simdjson/commit/e14847559)  

#### How We Benchmarked & What We Tested

| Library | Active Implementation / Backends |
| :--- | :--- |
| **Jsonifier** | `NEON` |
| **simdjson (ondemand)** | `arm64` |
| **simdjson (reflection)** | `arm64` |
| **Glaze** | utf8: `NEON64`, escape: `NEON`, float: `NEON`, struct-skip: `NEON64` |

> **How the sampling/convergence works (Apple M1 (Virtual)-NEON):**  
> The iterations grow geometrically (100 → 200 → 400 ...) up to a max of 100000.  
> Scores come from a trailing window of `max(iterations/10, 30)` (capped at 100000) over at most 5s.  
> The epoch that counts is whichever one has the lowest (RSE + epoch-over-epoch mean shift).  
> Converged means RSE ≤ 5% and mean shift ≤ 2.5%. Ties get called using Welch's t-test with Bessel-corrected variance.

---

##### The Test Variants
* **Standard vs. (Reused):** Standard builds, parses/serializes, and tears everything down every iteration. `(Reused)` keeps the buffer/object around across iterations and clears it outside the timed region, so you just see the raw parse/format throughput.
* **Document Sizes:** "Small" tests cap minified payloads at 5 KiB (via `GenerateSmallJson.py`), so dispatch/setup/small-alloc latency dominates instead of bulk SIMD throughput.
* **Sparse:** Same doc, only a few fields per record of the main arrays. Read only.

##### A Few Details
* **simdjson (ondemand):** Includes the harness mapping layer (`include/common.hpp`). On MSVC it uses `find_field` / `find_field_unordered` instead, because of some pretty severe compiler overhead when instantiating `object::for_each`.
* **simdjson (reflection):** The C++26 static reflection API (P2996). Minified serialization only, for now.
* **Jsonifier:** We test both the fused scalar structural iteration and the two-stage indexing. On the Sparse tests that means skipping unwanted values straight from the bytes vs. walking the structural index.
* **Summary Rows:** `*(combined)` rows are the best rank across each library's variants, they don't sum with the per-test rows.

---
*Generated with BenchmarkSuite commit: [55f39cf](https://github.com/nihilai-collective/benchmarksuite/commit/55f39cf)*

----
### Bool Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/macOS-GCC/Bool%20Test%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Bool%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1016.93 | 448009 | 4.7479 | 2.01198 | 1.35737e+10 | 30 | 5916.05ms | 477723 |
| Glaze | 2(Loss) | true | 812.477 | 560745 | 1.39189 | 0.568419 | 3.89872e+10 | 640 | 7373.93ms | 477723 |
| simdjson (reflection) | 3(Loss) | true | 662.296 | 687898 | 0.79767 | 1.33069 | 4.81741e+09 | 160 | 8715.61ms | 477723 |
| simdjson (ondemand) | 4(Loss) | true | 482.184 | 944851 | 0.48115 | 1.5027 | 8.26701e+08 | 40 | 6828.53ms | 477723 |

----
### Bool Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/macOS-GCC/Bool%20Test%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Bool%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1194.65 | 381360 | 0.326086 | 1.09665 | 9.89724e+08 | 640 | 10032.2ms | 477723 |
| simdjson (reflection) DID NOT CONVERGE | -(Loss) | false | 154.966 | 2.93996e+06 | 0.913199 | 6.64029 | 2.16239e+10 | 30 | 8819.79ms | 477723 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 46.2217 | 9.85667e+06 | 0.9852 | 14.1615 | 3.77198e+11 | 40 | 8547.8ms | 477723 |

----
### Bool Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/macOS-GCC/Bool%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Bool%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1690.71 | 269467 | 0.66756 | 0.168318 | 5.17741e+08 | 160 | 9542.42ms | 477723 |
| simdjson (reflection) DID NOT CONVERGE | -(Loss) | false | 812.592 | 560666 | 9.1462 | 0.214143 | 1.05184e+11 | 40 | 10121.3ms | 477723 |
| Glaze | 3(Loss) | true | 180.74 | 2.52071e+06 | 0.497896 | 1.24259 | 1.26013e+10 | 80 | 5541.61ms | 477723 |

----
### Double Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/macOS-GCC/Double%20Test%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Double%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 588.728 | 2.31172e+06 | 1.66798 | 3.96317 | 1.18945e+11 | 80 | 7643.39ms | 1427089 |
| Glaze STATISTICAL TIE | 1(Tie) | true | 570.995 | 2.38352e+06 | 1.18253 | 1.49424 | 6.35557e+10 | 80 | 7621.81ms | 1427089 |
| simdjson (ondemand) STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 279.677 | 4.86626e+06 | 1.17043 | 9.46783 | 2.5952e+11 | 80 | 8206.78ms | 1427089 |
| simdjson (reflection) STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 275.993 | 4.93121e+06 | 1.38767 | 2.69728 | 1.40475e+11 | 30 | 7750.72ms | 1427089 |

----
### Double Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/macOS-GCC/Double%20Test%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Double%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 308.097 | 4.18142e+06 | 1.38253 | 0.64522 | 2.67352e+11 | 80 | 6243.44ms | 1350860 |
| simdjson (reflection) | 2(Loss) | true | 262.132 | 4.91463e+06 | 0.572342 | 1.11469 | 6.32971e+10 | 80 | 7302.1ms | 1350860 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 110.247 | 1.16847e+07 | 1.21005 | 6.98576 | 7.99662e+11 | 40 | 8483.45ms | 1350784 |

----
### Double Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/macOS-GCC/Double%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Double%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 788.961 | 1.63288e+06 | 2.98641 | 1.70696 | 9.51192e+10 | 40 | 5211.84ms | 1350860 |
| simdjson (reflection) | 2(Loss) | true | 515.365 | 2.49975e+06 | 1.46959 | 0.0828837 | 4.0486e+10 | 30 | 9479.29ms | 1350860 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 258.281 | 4.98762e+06 | 0.843556 | 3.51799 | 1.41613e+11 | 80 | 9190.14ms | 1350784 |

----
### Int64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/macOS-GCC/Int64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Int64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 599.479 | 798042 | 1.06796 | 2.50844 | 2.90551e+09 | 40 | 5458.07ms | 501648 |
| Glaze | 2(Loss) | true | 405.124 | 1.1809e+06 | 0.572122 | 0.206871 | 7.30332e+09 | 160 | 7790.1ms | 501648 |
| simdjson (reflection) | 3(Loss) | true | 346.145 | 1.3821e+06 | 0.744606 | 0.818993 | 1.69455e+10 | 160 | 8959.21ms | 501648 |
| simdjson (ondemand) DID NOT CONVERGE | -(Loss) | false | 180.276 | 2.65376e+06 | 0.455846 | 3.45816 | 4.39019e+09 | 30 | 8275.64ms | 501648 |

----
### Int64 Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/macOS-GCC/Int64%20Test%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Int64%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 736.527 | 649547 | 0.405844 | 1.41607 | 4.44754e+09 | 640 | 8453.39ms | 501648 |
| simdjson (reflection) DID NOT CONVERGE | -(Loss) | false | 146.346 | 3.26903e+06 | 1.60256 | 3.75028 | 2.19563e+11 | 80 | 5401.33ms | 501648 |
| Glaze | 3(Loss) | true | 39.7505 | 1.20353e+07 | 1.02565 | 2.07533 | 4.57121e+11 | 30 | 9474.58ms | 501648 |

----
### Int64 Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/macOS-GCC/Int64%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Int64%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1015.8 | 470970 | 1.48874 | 0.498035 | 1.96645e+09 | 40 | 6809.03ms | 501648 |
| simdjson (reflection) DID NOT CONVERGE | -(Loss) | false | 856.897 | 558304 | 0.798531 | 8.72804 | 1.59006e+09 | 80 | 5720.8ms | 501648 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 118.652 | 4.03203e+06 | 4.97828 | 3.08663 | 1.61163e+12 | 40 | 6749.36ms | 501648 |

----
### String Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/macOS-GCC/String%20Test%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/String%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 967.255 | 6.04107e+06 | 0.888184 | 7.40306 | 2.30316e+11 | 80 | 9794.92ms | 6127099 |
| Glaze STATISTICAL TIE | 2(Tie) | true | 763.246 | 7.6558e+06 | 1.21304 | 0.540601 | 2.58733e+11 | 30 | 5348.67ms | 6127099 |
| simdjson (reflection) STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 761.15 | 7.67688e+06 | 1.27682 | 4.17012 | 3.84318e+11 | 40 | 5771.41ms | 6127099 |
| simdjson (ondemand) DID NOT CONVERGE | -(Loss) | false | 613.931 | 9.51778e+06 | 1.48029 | 8.44706 | 7.94008e+11 | 40 | 6660.47ms | 6127099 |

----
### String Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/macOS-GCC/String%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/String%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1769.88 | 3.3015e+06 | 2.03313 | 0.486835 | 1.80224e+11 | 40 | 10450.9ms | 6127099 |
| Glaze | 2(Loss) | true | 1292.48 | 4.52096e+06 | 1.3836 | 0.441628 | 3.13019e+11 | 80 | 7239.03ms | 6127099 |
| simdjson (reflection) DID NOT CONVERGE | -(Loss) | false | 944.974 | 6.18351e+06 | 1.30206 | 8.33183 | 2.59294e+11 | 40 | 10093ms | 6127099 |
| simdjson (ondemand) DID NOT CONVERGE | -(Loss) | false | 687.872 | 8.49469e+06 | 2.36107 | 27.4191 | 1.60906e+12 | 40 | 6187.58ms | 6127099 |

----
### String Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/macOS-GCC/String%20Test%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/String%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 801.777 | 7.28788e+06 | 1.82207 | 13.5594 | 5.28999e+11 | 30 | 5516.73ms | 6127099 |
| simdjson (reflection) | 2(Loss) | true | 621.969 | 9.39476e+06 | 3.56788 | 0.268409 | 3.37066e+12 | 30 | 6580.19ms | 6127099 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 440.911 | 1.32527e+07 | 2.26905 | 4.13006 | 2.71281e+12 | 30 | 10097.4ms | 6127095 |

----
### String Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/macOS-GCC/String%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/String%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 2598.75 | 2.24849e+06 | 1.46902 | 10.1474 | 4.36413e+10 | 40 | 9170.99ms | 6127099 |
| simdjson (reflection) STATISTICAL TIE | 1(Tie) | true | 2540.84 | 2.29973e+06 | 0.888339 | 2.07122 | 1.25208e+10 | 30 | 10464.1ms | 6127099 |
| Glaze | 3(Loss) | true | 1249.41 | 4.67679e+06 | 2.12268 | 1.56891 | 3.94207e+11 | 40 | 9070.96ms | 6127095 |

----
### Uint64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/macOS-GCC/Uint64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Uint64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 485.524 | 985984 | 4.61397 | 3.19558 | 6.20884e+10 | 30 | 5758.43ms | 501973 |
| Glaze | 2(Loss) | true | 423.938 | 1.12922e+06 | 0.878534 | 0.216318 | 7.87342e+09 | 80 | 7242.82ms | 501973 |
| simdjson (reflection) DID NOT CONVERGE | -(Loss) | false | 385.558 | 1.24163e+06 | 0.747597 | 6.66437 | 3.44649e+09 | 40 | 8562.93ms | 501973 |
| simdjson (ondemand) DID NOT CONVERGE | -(Loss) | false | 187.629 | 2.55141e+06 | 0.841635 | 2.7121 | 7.37782e+10 | 160 | 8180.75ms | 501973 |

----
### Uint64 Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/macOS-GCC/Uint64%20Test%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Uint64%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 773.788 | 618669 | 1.71023 | 0.248893 | 8.95599e+09 | 80 | 7982.94ms | 501973 |
| simdjson (reflection) DID NOT CONVERGE | -(Loss) | false | 134.211 | 3.5669e+06 | 4.6093 | 5.08849 | 1.08121e+12 | 40 | 9685.66ms | 501973 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 39.6906 | 1.20612e+07 | 0.718832 | 25.7902 | 3.00677e+11 | 40 | 9017.55ms | 501973 |

----
### Uint64 Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/macOS-GCC/Uint64%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Uint64%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1372.04 | 348911 | 0.961687 | 1.58852 | 3.37768e+08 | 30 | 6036.25ms | 501973 |
| simdjson (reflection) | 2(Loss) | true | 858.593 | 557562 | 0.87808 | 0.785516 | 3.83507e+09 | 160 | 5609.99ms | 501973 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 142.805 | 3.35226e+06 | 0.936252 | 7.91395 | 7.88046e+10 | 80 | 6312.68ms | 501973 |

----
### Apache Builds Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 961.003 | 93931.2 | 1.58441 | 1.45336 | 3.54384e+08 | 160 | 5690.48ms | 94653 |
| Glaze | 2(Loss) | true | 809.899 | 111456 | 0.761972 | 0.46723 | 4.61598e+08 | 640 | 5916.49ms | 94653 |
| Jsonifier (two-stage) | 3(Loss) | true | 745.362 | 121106 | 1.27266 | 2.45061 | 7.60166e+08 | 320 | 6345.49ms | 94653 |
| simdjson (reflection) STATISTICAL TIE | 4(Tie) | true | 677.763 | 133185 | 0.493955 | 0.466178 | 1.10797e+09 | 2560 | 6660.66ms | 94653 |
| simdjson (ondemand) STATISTICAL TIE | 4(Tie) | true | 668.815 | 134967 | 0.787652 | 2.40137 | 3.61639e+08 | 320 | 7331.96ms | 94653 |

----
### Apache Builds Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Apache%20Builds%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Apache%20Builds%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1408.19 | 64102.4 | 2.76019 | 2.13972 | 5.00893e+08 | 160 | 9651.56ms | 94653 |
| Jsonifier (two-stage) | 2(Loss) | true | 1231.77 | 73283.2 | 0.947508 | 2.44241 | 3.08571e+08 | 640 | 5418.86ms | 94653 |
| Glaze | 3(Loss) | true | 1195.48 | 75507.6 | 0.770641 | 1.24322 | 4.33406e+08 | 1280 | 5415.34ms | 94653 |
| simdjson (reflection) STATISTICAL TIE | 4(Tie) | true | 820.521 | 110013 | 1.14252 | 1.66769 | 4.04442e+09 | 2560 | 7397.12ms | 94653 |
| simdjson (ondemand) STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 800.275 | 112796 | 1.34012 | 3.98895 | 1.46236e+09 | 640 | 6823.14ms | 94653 |

----
### Apache Builds Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Apache%20Builds%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Apache%20Builds%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 12361.7 | 7302.23 | 0.738167 | 1.4956 | 1.42079e+07 | 4890 | 776.065ms | 94653 |
| simdjson (reflection) | 2(Loss) | true | 9835.7 | 9177.6 | 0.672845 | 2.40333 | 4.88088e+06 | 1280 | 1073.39ms | 94653 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 3515.22 | 25679.2 | 2.97664 | 3.49068 | 1.86967e+08 | 320 | 2468.57ms | 94653 |

----
### Apache Builds Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Apache%20Builds%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Apache%20Builds%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 12737.9 | 7086.6 | 1.0326 | 0.172453 | 1.37082e+07 | 2560 | 753.754ms | 94653 |
| simdjson (reflection) | 2(Loss) | true | 8664.8 | 10417.8 | 1.16573 | 1.51074 | 3.7756e+07 | 2560 | 1042.83ms | 94653 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 5274.89 | 17112.8 | 0.60205 | 3.32844 | 1.35868e+07 | 1280 | 2493.29ms | 94653 |

----
### Apache Builds Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier STATISTICAL TIE | 1(Tie) | true | 995.411 | 119373 | 1.28625 | 1.66596 | 7.54417e+08 | 320 | 6312ms | 124597 |
| Glaze STATISTICAL TIE | 1(Tie) | true | 986.682 | 120429 | 0.450342 | 0.0749552 | 7.52983e+08 | 2560 | 6968.93ms | 124597 |
| Jsonifier (two-stage) | 3(Loss) | true | 866.918 | 137066 | 1.18343 | 1.12825 | 1.68394e+09 | 640 | 7130.21ms | 124597 |
| simdjson (reflection) DID NOT CONVERGE | -(Loss) | false | 827.317 | 143627 | 1.31976 | 6.80731 | 9.19815e+09 | 2560 | 7638.84ms | 124597 |
| simdjson (ondemand) | 5(Loss) | true | 651.993 | 182249 | 1.38402 | 1.67456 | 4.07185e+09 | 640 | 8430.35ms | 124597 |

----
### Apache Builds Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1592.86 | 74598.4 | 4.14689 | 1.97131 | 3.82793e+08 | 40 | 5818.98ms | 124597 |
| Glaze | 2(Loss) | true | 1310.01 | 90705.6 | 0.576989 | 1.25261 | 7.01202e+08 | 2560 | 6312.82ms | 124597 |
| Jsonifier (two-stage) | 3(Loss) | true | 1251.57 | 94940.4 | 1.14231 | 1.32293 | 1.50549e+09 | 1280 | 6138.36ms | 124597 |
| simdjson (reflection) DID NOT CONVERGE | -(Loss) | false | 995.171 | 119402 | 0.918758 | 2.78603 | 1.5404e+09 | 1280 | 7513.17ms | 124597 |
| simdjson (ondemand) | 5(Loss) | true | 935.55 | 127011 | 1.0597 | 2.1125 | 1.15938e+09 | 640 | 8269.92ms | 124597 |

----
### Apache Builds Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 11933.5 | 10871.5 | 2.08408 | 0.546448 | 1.54002e+06 | 30 | 1404.33ms | 136037 |
| Glaze | 2(Loss) | true | 3740.21 | 34696.5 | 1.54027 | 1.23877 | 8.56819e+06 | 30 | 4125.88ms | 136076 |
| simdjson (reflection) | 3(Loss) | true | 295.041 | 439718 | 2.83521 | 0.088221 | 6.21697e+09 | 40 | 5440.71ms | 136037 |

----
### Apache Builds Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 11954.6 | 10852.3 | 0.768777 | 4.43717 | 3.40372e+07 | 4890 | 1102.19ms | 136037 |
| Glaze | 2(Loss) | true | 3739.73 | 34701 | 0.53594 | 0.764171 | 1.69131e+08 | 4890 | 3472.05ms | 136076 |
| simdjson (reflection) | 3(Loss) | true | 314.057 | 413093 | 1.00706 | 2.2533 | 1.10761e+10 | 640 | 5695.21ms | 136037 |

----
### Apache Builds Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Apache%20Builds%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Apache%20Builds%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1196.23 | 75460.7 | 0.422809 | 0.065901 | 4.97782e+08 | 4890 | 7954.45ms | 94653 |
| simdjson (reflection) STATISTICAL TIE | 2(Tie) | true | 1131.99 | 79743.2 | 0.289975 | 1.44711 | 2.61467e+08 | 4890 | 8188.37ms | 94653 |
| Jsonifier (two-stage) STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 1112.69 | 81126.4 | 8.75122 | 1.33873 | 1.51211e+09 | 30 | 7346.43ms | 94653 |
| Glaze | 4(Loss) | true | 1073.23 | 84109 | 0.432444 | 1.08438 | 6.46924e+08 | 4890 | 8617.48ms | 94653 |
| simdjson (ondemand) | 5(Loss) | true | 842.137 | 107189 | 0.983149 | 1.72513 | 1.42152e+09 | 1280 | 5294.04ms | 94653 |

----
### Apache Builds Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Apache%20Builds%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Apache%20Builds%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 1990.27 | 45354.7 | 1.86028 | 0.643817 | 2.13561e+07 | 30 | 6272.89ms | 94653 |
| Jsonifier | 2(Loss) | true | 1607.93 | 56139.5 | 0.438939 | 2.44415 | 2.9693e+08 | 4890 | 6889.84ms | 94653 |
| Glaze | 3(Loss) | true | 1447.84 | 62346.8 | 1.00519 | 0.453069 | 2.51364e+08 | 640 | 7603.1ms | 94653 |
| simdjson (reflection) | 4(Loss) | true | 1186.05 | 76108.4 | 0.90802 | 0.308933 | 6.11316e+08 | 1280 | 8794.07ms | 94653 |
| simdjson (ondemand) | 5(Loss) | true | 1092.5 | 82625.6 | 0.669575 | 0.393674 | 3.91776e+08 | 1280 | 5068.55ms | 94653 |

----
### Apache Builds Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Apache%20Builds%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Apache%20Builds%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) DID NOT CONVERGE | -(Win) | false | 1657.32 | 71697.1 | 1.42689 | 5.41484 | 3.13982e+07 | 30 | 7980.69ms | 124597 |
| Jsonifier | 2(Loss) | true | 1554.19 | 76454.4 | 0.82532 | 0.747757 | 6.37045e+07 | 160 | 8038.98ms | 124597 |
| Glaze | 3(Loss) | true | 1445.19 | 82220.8 | 0.673428 | 2.23975 | 1.22633e+07 | 40 | 5226.35ms | 124597 |
| simdjson (reflection) | 4(Loss) | true | 1313.42 | 90470.2 | 0.923975 | 1.02848 | 8.94419e+08 | 1280 | 8624.95ms | 124597 |
| simdjson (ondemand) DID NOT CONVERGE | -(Loss) | false | 1175.26 | 101105 | 0.443608 | 3.92126 | 2.57487e+08 | 1280 | 5652.75ms | 124597 |

----
### Apache Builds Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Apache%20Builds%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Apache%20Builds%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) STATISTICAL TIE | 1(Tie) | true | 2082.22 | 57066.6 | 0.357386 | 0.550798 | 5.32414e+07 | 1280 | 7950.32ms | 124597 |
| Jsonifier STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 2081.15 | 57095.7 | 0.329982 | 2.81141 | 9.08715e+07 | 2560 | 7122.06ms | 124597 |
| Glaze | 3(Loss) | true | 1685.89 | 70482.1 | 1.30701 | 0.0256869 | 2.17248e+09 | 2560 | 8751.19ms | 124597 |
| simdjson (reflection) | 4(Loss) | true | 1596.65 | 74421.4 | 0.348954 | 2.24237 | 8.63258e+07 | 1280 | 9305.4ms | 124597 |
| simdjson (ondemand) | 5(Loss) | true | 1438.75 | 82588.8 | 0.949668 | 1.83475 | 9.84252e+07 | 160 | 9623.89ms | 124597 |

----
### Canada Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Canada%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Canada%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) DID NOT CONVERGE | -(Win) | false | 537.93 | 3.99075e+06 | 2.23871 | 10.269 | 3.19274e+11 | 40 | 6141.02ms | 2251027 |
| simdjson (reflection) | 2(Loss) | true | 479.415 | 4.47785e+06 | 0.906136 | 1.12384 | 1.31709e+11 | 80 | 7025.38ms | 2251027 |
| Jsonifier DID NOT CONVERGE | -(Loss) | false | 453.07 | 4.73823e+06 | 2.38557 | 4.17828 | 5.11067e+11 | 40 | 7434.06ms | 2251027 |
| simdjson (ondemand) STATISTICAL TIE | 4(Tie) | true | 382.055 | 5.61895e+06 | 2.75807 | 0.668054 | 9.60683e+11 | 40 | 8453.5ms | 2251027 |
| Glaze STATISTICAL TIE | 4(Tie) | true | 358.718 | 5.98449e+06 | 3.4798 | 1.74615 | 1.7347e+12 | 40 | 8720.93ms | 2251027 |

----
### Canada Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Canada%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Canada%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 638.961 | 3.35974e+06 | 1.33577 | 3.12937 | 8.05636e+10 | 40 | 6432.16ms | 2251027 |
| Jsonifier (two-stage) DID NOT CONVERGE | -(Loss) | false | 590.17 | 3.6375e+06 | 1.85266 | 9.59312 | 3.63318e+11 | 80 | 6565.14ms | 2251027 |
| Glaze STATISTICAL TIE | 3(Tie) | true | 496.511 | 4.32366e+06 | 0.921191 | 1.34409 | 4.75909e+10 | 30 | 8345.56ms | 2251027 |
| simdjson (reflection) STATISTICAL TIE | 3(Tie) | true | 487.19 | 4.40638e+06 | 3.71828 | 0.500271 | 1.07376e+12 | 40 | 7034.54ms | 2251027 |
| simdjson (ondemand) DID NOT CONVERGE | -(Loss) | false | 447.113 | 4.80135e+06 | 2.88386 | 3.38027 | 7.66896e+11 | 40 | 8337.59ms | 2251027 |

----
### Canada Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Canada%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Canada%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1607.55 | 1.24008e+06 | 0.554623 | 2.32539 | 1.89214e+09 | 40 | 8461.31ms | 2090326 |
| simdjson (reflection) DID NOT CONVERGE | -(Loss) | false | 1469.14 | 1.35691e+06 | 2.35858 | 3.14325 | 3.27755e+11 | 320 | 8322.5ms | 2090326 |
| Glaze | 3(Loss) | true | 1358.37 | 1.46749e+06 | 0.852314 | 1.94437 | 6.25766e+09 | 40 | 10121.8ms | 2090234 |

----
### Canada Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Canada%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Canada%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1580.82 | 1.26105e+06 | 0.547568 | 0.453737 | 3.81443e+09 | 80 | 8229.48ms | 2090326 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 1400.7 | 1.42315e+06 | 1.03916 | 4.11285 | 8.74841e+09 | 40 | 9579.6ms | 2090234 |
| simdjson (reflection) | 3(Loss) | true | 1228.52 | 1.62268e+06 | 3.59499 | 1.60151 | 5.44475e+11 | 160 | 9343.24ms | 2090326 |

----
### Canada Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Canada%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Canada%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) DID NOT CONVERGE | -(Win) | false | 1142.2 | 4.48632e+06 | 1.62415 | 4.56806 | 1.59279e+11 | 30 | 7007.53ms | 5373214 |
| Jsonifier DID NOT CONVERGE | -(Loss) | false | 1010.05 | 5.07329e+06 | 3.44126 | 7.34752 | 9.14401e+11 | 30 | 7305.74ms | 5373214 |
| simdjson (reflection) STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 876.905 | 5.84362e+06 | 2.12568 | 6.78161 | 4.62895e+11 | 30 | 8427.07ms | 5373214 |
| simdjson (ondemand) STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 845.171 | 6.06303e+06 | 2.1642 | 6.68045 | 5.1653e+11 | 30 | 5044.37ms | 5373214 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 788.653 | 6.49753e+06 | 2.02658 | 3.69944 | 6.93559e+11 | 40 | 10453.7ms | 5373214 |

----
### Canada Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Canada%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Canada%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 1385.63 | 3.69817e+06 | 3.85736 | 4.36461 | 8.13979e+11 | 40 | 7126.2ms | 5373214 |
| Jsonifier (two-stage) DID NOT CONVERGE | -(Loss) | false | 1190.93 | 4.30276e+06 | 4.03177 | 7.68443 | 1.20378e+12 | 40 | 7649.34ms | 5373214 |
| simdjson (reflection) | 3(Loss) | true | 1058.43 | 4.8414e+06 | 2.7736 | 1.95261 | 5.40941e+11 | 30 | 8184.51ms | 5373214 |
| simdjson (ondemand) STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 815.095 | 6.28675e+06 | 2.90253 | 3.94909 | 2.66377e+12 | 80 | 10278.1ms | 5373214 |
| Glaze STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 796.819 | 6.43094e+06 | 5.36165 | 2.65456 | 3.56671e+12 | 30 | 9994.26ms | 5373214 |

----
### Canada Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Canada%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Canada%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 3574.18 | 1.77757e+06 | 1.62296 | 6.83093 | 1.33165e+11 | 160 | 6082.53ms | 6661989 |
| Glaze | 2(Loss) | true | 2358.13 | 2.6942e+06 | 2.40038 | 1.19456 | 3.34587e+11 | 80 | 9186.51ms | 6661897 |
| simdjson (reflection) DID NOT CONVERGE | -(Loss) | false | 259.579 | 2.44756e+07 | 4.44728 | 3.25606 | 3.55451e+13 | 30 | 7381.86ms | 6661989 |

----
### Canada Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Canada%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Canada%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3302.31 | 1.92391e+06 | 4.16229 | 0.743405 | 1.02602e+12 | 160 | 5550.39ms | 6661989 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 2681.4 | 2.36939e+06 | 1.01032 | 15.0119 | 9.16882e+10 | 160 | 8391.07ms | 6661897 |
| simdjson (reflection) DID NOT CONVERGE | -(Loss) | false | 287.096 | 2.21297e+07 | 1.93401 | 4.76836 | 5.4953e+12 | 30 | 7481.68ms | 6661989 |

----
### Canada Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Canada%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Canada%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 9775.86 | 219597 | 3.65233 | 6.26161 | 1.9298e+09 | 30 | 6536.21ms | 2251027 |
| Glaze | 2(Loss) | true | 6180.6 | 347336 | 2.64615 | 0.580427 | 1.08128e+11 | 1280 | 8854.11ms | 2251027 |
| simdjson (reflection) STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 3370.86 | 636854 | 2.54561 | 3.90666 | 2.10259e+10 | 80 | 5046.29ms | 2251027 |
| Jsonifier (two-stage) STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 3289.08 | 652690 | 2.00769 | 6.56421 | 5.49485e+10 | 320 | 8489.95ms | 2251027 |
| simdjson (ondemand) DID NOT CONVERGE | -(Loss) | false | 2413.43 | 889501 | 2.03976 | 8.38683 | 2.10684e+11 | 640 | 9915.36ms | 2251027 |

----
### Canada Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Canada%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Canada%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 10766.1 | 199398 | 1.09519 | 3.77953 | 1.43069e+08 | 30 | 7057.59ms | 2251027 |
| Glaze | 2(Loss) | true | 7565.13 | 283769 | 2.35312 | 1.50725 | 2.85362e+10 | 640 | 7639.13ms | 2251027 |
| Jsonifier (two-stage) | 3(Loss) | true | 3846.53 | 558099 | 1.72201 | 0.197995 | 3.69448e+09 | 40 | 8398.66ms | 2251027 |
| simdjson (ondemand) DID NOT CONVERGE | -(Loss) | false | 3308.25 | 648907 | 1.89256 | 5.15183 | 2.41314e+10 | 160 | 9561.5ms | 2251027 |
| simdjson (reflection) DID NOT CONVERGE | -(Loss) | false | 2753.95 | 779515 | 3.36143 | 6.44177 | 1.09854e+11 | 160 | 9616.32ms | 2251027 |

----
### Canada Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Canada%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Canada%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 8645.58 | 592707 | 2.93465 | 6.51448 | 9.68149e+10 | 320 | 7594.19ms | 5373214 |
| Glaze STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 7622.94 | 672221 | 5.40915 | 0.208461 | 1.05772e+11 | 80 | 5106.03ms | 5373214 |
| Jsonifier (two-stage) DID NOT CONVERGE | -(Loss) | false | 4771.09 | 1.07403e+06 | 4.81354 | 5.91582 | 8.01834e+10 | 30 | 7844.15ms | 5373214 |
| simdjson (reflection) STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 3655.94 | 1.40163e+06 | 6.57667 | 1.49097 | 2.54919e+11 | 30 | 8913.8ms | 5373214 |
| simdjson (ondemand) STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 3486.96 | 1.46956e+06 | 3.46633 | 6.4822 | 4.15179e+11 | 160 | 8481.19ms | 5373214 |

----
### Canada Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Canada%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Canada%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 9998.77 | 512493 | 3.11743 | 8.99789 | 1.02101e+10 | 40 | 7963.73ms | 5373214 |
| Glaze | 2(Loss) | true | 6407.54 | 799729 | 3.17068 | 1.96086 | 4.115e+11 | 640 | 9784.81ms | 5373214 |
| simdjson (ondemand) DID NOT CONVERGE | -(Loss) | false | 4798.41 | 1.06792e+06 | 0.840987 | 4.45017 | 1.29054e+10 | 160 | 7582.07ms | 5373214 |
| Jsonifier (two-stage) STATISTICAL TIE | 4(Tie) | true | 3977.99 | 1.28816e+06 | 2.98822 | 1.32726 | 4.74149e+11 | 320 | 7578.05ms | 5373214 |
| simdjson (reflection) STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 3912.15 | 1.30984e+06 | 6.12413 | 1.33354 | 1.9304e+11 | 30 | 8938.75ms | 5373214 |

----
### CitmCatalog Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 1284.05 | 371575 | 1.94794 | 3.75312 | 3.35291e+10 | 640 | 5023.32ms | 500299 |
| simdjson (reflection) STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 855.325 | 557826 | 1.549 | 4.9106 | 1.19459e+10 | 160 | 7692.3ms | 500299 |
| simdjson (ondemand) STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 828.793 | 575683 | 1.35075 | 6.13338 | 9.67467e+09 | 160 | 9259.42ms | 500299 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 809.182 | 589636 | 2.08001 | 11.9688 | 9.62672e+10 | 640 | 8151.89ms | 500299 |
| Jsonifier (two-stage) DID NOT CONVERGE | -(Loss) | false | 552.282 | 863910 | 7.99347 | 8.12489 | 1.90752e+11 | 40 | 7494.27ms | 500299 |

----
### CitmCatalog Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/CitmCatalog%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/CitmCatalog%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1550.94 | 307634 | 3.87405 | 0.479217 | 2.27258e+10 | 160 | 5030.27ms | 500299 |
| Glaze STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 1176.97 | 405382 | 3.20337 | 4.79237 | 6.74535e+09 | 40 | 6917.95ms | 500299 |
| Jsonifier (two-stage) STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 1135.96 | 420018 | 1.98824 | 16.3847 | 2.23163e+10 | 320 | 6897.88ms | 500299 |
| simdjson (reflection) | 4(Loss) | true | 878.901 | 542862 | 2.92576 | 0.410474 | 4.03625e+10 | 160 | 7800.66ms | 500299 |
| simdjson (ondemand) DID NOT CONVERGE | -(Loss) | false | 788.33 | 605232 | 1.60003 | 4.74883 | 6.00178e+10 | 640 | 9300.8ms | 500299 |

----
### CitmCatalog Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/CitmCatalog%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/CitmCatalog%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (reflection) | 1(Win) | true | 8616.45 | 55373.4 | 1.24 | 0.133455 | 6.0347e+08 | 1280 | 6028.68ms | 500299 |
| Jsonifier | 2(Loss) | true | 7378.8 | 64661.2 | 0.875074 | 0.732594 | 8.19629e+08 | 2560 | 6886.19ms | 500299 |
| Glaze | 3(Loss) | true | 1488.4 | 320560 | 0.695202 | 0.341108 | 3.17849e+09 | 640 | 8677.03ms | 500299 |

----
### CitmCatalog Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/CitmCatalog%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/CitmCatalog%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (reflection) | 1(Win) | true | 9110.77 | 52369.1 | 0.584393 | 0.195918 | 2.80984e+06 | 30 | 6028.46ms | 500299 |
| Jsonifier | 2(Loss) | true | 8345.65 | 57170.2 | 0.744962 | 0.89279 | 8.86984e+08 | 4890 | 6765.02ms | 500299 |
| Glaze | 3(Loss) | true | 1538.87 | 310046 | 0.521588 | 0.132257 | 3.34748e+09 | 1280 | 8031.83ms | 500299 |

----
### CitmCatalog Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier STATISTICAL TIE | 1(Tie) | true | 2087.55 | 526241 | 1.92478 | 2.47782 | 3.28308e+10 | 320 | 7283.06ms | 1151920 |
| simdjson (reflection) STATISTICAL TIE | 1(Tie) | true | 2026.21 | 542174 | 1.00391 | 1.46117 | 8.88771e+08 | 30 | 8077.63ms | 1151920 |
| Jsonifier (two-stage) DID NOT CONVERGE | -(Loss) | false | 1666.82 | 659072 | 2.18639 | 3.42966 | 6.64465e+10 | 320 | 7921.58ms | 1151920 |
| simdjson (ondemand) | 4(Loss) | true | 1557.55 | 705312 | 2.18576 | 2.15133 | 1.90133e+10 | 80 | 5192.49ms | 1151920 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 1272.92 | 863018 | 1.94317 | 5.85495 | 2.24983e+10 | 80 | 5575.82ms | 1151920 |

----
### CitmCatalog Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/CitmCatalog%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/CitmCatalog%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier STATISTICAL TIE | 1(Tie) | true | 2312.28 | 475096 | 3.66169 | 0.814037 | 4.84225e+10 | 160 | 7193.19ms | 1151920 |
| simdjson (reflection) STATISTICAL TIE | 1(Tie) | true | 2295.95 | 478477 | 0.848813 | 0.140196 | 6.59789e+08 | 40 | 7689.7ms | 1151920 |
| Jsonifier (two-stage) STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 2127.3 | 516410 | 2.99664 | 4.91081 | 9.57897e+09 | 40 | 7264.99ms | 1151920 |
| simdjson (ondemand) DID NOT CONVERGE | -(Loss) | false | 1583.97 | 693546 | 3.70764 | 4.01635 | 5.28976e+10 | 80 | 5036.36ms | 1151920 |
| Glaze | 5(Loss) | true | 1017.05 | 1.08014e+06 | 4.30192 | 0.884727 | 3.45467e+11 | 160 | 6607.41ms | 1151920 |

----
### CitmCatalog Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/CitmCatalog%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/CitmCatalog%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 13366.4 | 102710 | 0.416799 | 0.226919 | 1.46613e+07 | 80 | 5686.29ms | 1439562 |
| Glaze | 2(Loss) | true | 3322.68 | 413189 | 0.703108 | 1.51141 | 2.70079e+09 | 320 | 5652.61ms | 1439584 |
| simdjson (reflection) DID NOT CONVERGE | -(Loss) | false | 237.69 | 5.77591e+06 | 6.71917 | 3.3437 | 4.51849e+12 | 30 | 6917.78ms | 1439562 |

----
### CitmCatalog Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/CitmCatalog%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/CitmCatalog%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 14988.2 | 91596.8 | 1.11319 | 0.177322 | 4.15875e+07 | 40 | 5535.43ms | 1439562 |
| Glaze | 2(Loss) | true | 4050.32 | 338959 | 0.165087 | 0.176641 | 4.00804e+08 | 1280 | 9022.67ms | 1439584 |
| simdjson (reflection) DID NOT CONVERGE | -(Loss) | false | 318.864 | 4.30551e+06 | 1.59257 | 4.12685 | 3.76127e+11 | 80 | 7023.33ms | 1439562 |

----
### CitmCatalog Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/CitmCatalog%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/CitmCatalog%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 5079.47 | 93931.6 | 0.425844 | 1.76198 | 4.09604e+08 | 2560 | 5319.96ms | 500299 |
| Glaze | 2(Loss) | true | 3922.34 | 121642 | 0.436105 | 2.35879 | 3.60214e+08 | 1280 | 6411.77ms | 500299 |
| Jsonifier (two-stage) STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 2576.66 | 185171 | 6.38689 | 6.14758 | 5.59482e+09 | 40 | 5620.76ms | 500299 |
| simdjson (ondemand) STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 2417.64 | 197350 | 1.94355 | 5.48449 | 5.88472e+08 | 40 | 6068.97ms | 500299 |
| simdjson (reflection) STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 2391.66 | 199494 | 3.04031 | 2.938 | 1.47148e+09 | 40 | 5410.43ms | 500299 |

----
### CitmCatalog Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/CitmCatalog%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/CitmCatalog%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 5544.15 | 86058.7 | 0.967665 | 1.44855 | 2.08047e+07 | 30 | 5543.04ms | 500299 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 3893.71 | 122537 | 0.704778 | 8.5409 | 9.54655e+08 | 1280 | 6498.42ms | 500299 |
| Jsonifier (two-stage) | 3(Loss) | true | 2773.83 | 172008 | 0.501819 | 0.18936 | 1.90736e+09 | 2560 | 9742.35ms | 500299 |
| simdjson (ondemand) STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 2456.23 | 194250 | 0.592898 | 2.87811 | 1.69782e+09 | 1280 | 5456.47ms | 500299 |
| simdjson (reflection) STATISTICAL TIE | 4(Tie) | true | 2416.78 | 197421 | 1.94052 | 1.45037 | 2.34825e+09 | 160 | 5451.12ms | 500299 |

----
### CitmCatalog Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/CitmCatalog%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/CitmCatalog%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 6959.3 | 157854 | 0.795818 | 0.116953 | 4.04e+09 | 2560 | 7866.2ms | 1151920 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 5074.26 | 216496 | 4.78821 | 3.04806 | 8.59679e+09 | 80 | 5851.47ms | 1151920 |
| simdjson (reflection) STATISTICAL TIE | 3(Tie) | true | 3903.87 | 281402 | 1.03716 | 0.459567 | 3.40728e+08 | 40 | 8138.53ms | 1151920 |
| Jsonifier (two-stage) STATISTICAL TIE | 3(Tie) | true | 3839.07 | 286152 | 1.00562 | 2.27582 | 1.05992e+10 | 1280 | 7327.08ms | 1151920 |
| simdjson (ondemand) | 5(Loss) | true | 3490.85 | 314696 | 0.668765 | 0.885086 | 5.66943e+09 | 1280 | 8182.98ms | 1151920 |

----
### CitmCatalog Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/CitmCatalog%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/CitmCatalog%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7518.32 | 146117 | 1.33649 | 1.01738 | 2.4407e+09 | 640 | 8037.61ms | 1151920 |
| Glaze | 2(Loss) | true | 5474.81 | 200657 | 0.856707 | 1.14229 | 3.78252e+09 | 1280 | 5468.22ms | 1151920 |
| Jsonifier (two-stage) DID NOT CONVERGE | -(Loss) | false | 4633.98 | 237066 | 1.07026 | 4.22861 | 5.14999e+08 | 80 | 6723ms | 1151920 |
| simdjson (reflection) | 4(Loss) | true | 4001.65 | 274526 | 0.544398 | 0.7558 | 6.70071e+07 | 30 | 8132.05ms | 1151920 |
| simdjson (ondemand) | 5(Loss) | true | 3607.41 | 304528 | 0.84058 | 2.12809 | 5.24206e+08 | 80 | 8492.33ms | 1151920 |

----
### Discord Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Discord%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Discord%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1460.21 | 36815.1 | 0.810805 | 1.12105 | 4.35707e+08 | 4890 | 3805.94ms | 56369 |
| Jsonifier (two-stage) | 2(Loss) | true | 1213.21 | 44310.4 | 1.19831 | 1.30435 | 2.25547e+07 | 80 | 5060.46ms | 56369 |
| Glaze | 3(Loss) | true | 1081.97 | 49684.8 | 1.30229 | 1.03136 | 1.33972e+08 | 320 | 5036.18ms | 56369 |
| simdjson (reflection) DID NOT CONVERGE | -(Loss) | false | 883.713 | 60831.6 | 0.776471 | 5.5495 | 5.71148e+08 | 2560 | 6838.78ms | 56369 |
| simdjson (ondemand) | 5(Loss) | true | 770.957 | 69728.5 | 0.845771 | 0.614551 | 8.90361e+08 | 2560 | 7002.71ms | 56369 |

----
### Discord Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Discord%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Discord%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 2017.33 | 26648 | 0.706115 | 2.65579 | 1.73136e+08 | 4890 | 3432.22ms | 56369 |
| Jsonifier (two-stage) | 2(Loss) | true | 1584.69 | 33923.2 | 0.484772 | 1.1193 | 4.32701e+06 | 160 | 4620.04ms | 56369 |
| Glaze | 3(Loss) | true | 1442.36 | 37270.7 | 0.71851 | 0.668682 | 1.83586e+08 | 2560 | 4986.79ms | 56369 |
| simdjson (ondemand) STATISTICAL TIE | 4(Tie) | true | 998.827 | 53820.8 | 2.59806 | 0.459921 | 1.56419e+08 | 80 | 6706.41ms | 56369 |
| simdjson (reflection) STATISTICAL TIE | 4(Tie) | true | 979.102 | 54905.1 | 0.760942 | 0.543323 | 4.46857e+08 | 2560 | 6071.06ms | 56369 |

----
### Discord Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Discord%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Discord%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 10169.2 | 5286.32 | 0.921303 | 1.14458 | 1.1599e+07 | 4890 | 530.157ms | 56369 |
| simdjson (reflection) DID NOT CONVERGE | -(Loss) | false | 8696.96 | 6181.2 | 1.6325 | 2.92122 | 1.30336e+07 | 1280 | 620.743ms | 56369 |
| Glaze | 3(Loss) | true | 2085.88 | 25772.2 | 0.940015 | 0.199838 | 7.51246e+07 | 1280 | 2790.21ms | 56369 |

----
### Discord Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Discord%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Discord%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 10582.5 | 5079.85 | 1.0116 | 1.81975 | 1.29129e+07 | 4890 | 491.206ms | 56369 |
| simdjson (reflection) | 2(Loss) | true | 9121.05 | 5893.8 | 1.13396 | 1.73301 | 1.14348e+07 | 2560 | 695.216ms | 56369 |
| Glaze | 3(Loss) | true | 2256.9 | 23819.2 | 2.68686 | 0.0469988 | 6.55338e+07 | 160 | 2338.79ms | 56369 |

----
### Discord Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Discord%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Discord%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 1671.62 | 47898.8 | 1.06981 | 3.99276 | 1.28401e+09 | 4890 | 4711.65ms | 83958 |
| Jsonifier (two-stage) | 2(Loss) | true | 1504.34 | 53225.2 | 0.739395 | 0.553795 | 1.98243e+08 | 1280 | 5419.89ms | 83958 |
| Glaze | 3(Loss) | true | 1267.51 | 63169.9 | 0.51188 | 0.471633 | 5.11287e+08 | 4890 | 6448.59ms | 83958 |
| simdjson (reflection) DID NOT CONVERGE | -(Loss) | false | 1207.77 | 66294.7 | 0.695479 | 2.7917 | 5.44209e+08 | 2560 | 6875.83ms | 83958 |
| simdjson (ondemand) | 5(Loss) | true | 1116.21 | 71732.6 | 0.486406 | 0.101088 | 5.95305e+08 | 4890 | 7290.39ms | 83958 |

----
### Discord Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Discord%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Discord%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2209.3 | 36241.6 | 2.50314 | 1.4012 | 1.31676e+08 | 160 | 4522.41ms | 83958 |
| Glaze | 2(Loss) | true | 1970.81 | 40627.2 | 0.634226 | 0.210482 | 2.65572e+06 | 40 | 5519.99ms | 83958 |
| Jsonifier (two-stage) | 3(Loss) | true | 1809.59 | 44246.9 | 0.581972 | 0.878334 | 3.24248e+08 | 4890 | 5228.71ms | 83958 |
| simdjson (ondemand) | 4(Loss) | true | 1441.08 | 55561.6 | 0.441468 | 0.687091 | 1.54024e+08 | 2560 | 6499.79ms | 83958 |
| simdjson (reflection) | 5(Loss) | true | 1378.64 | 58078 | 0.654965 | 1.24433 | 3.70424e+08 | 2560 | 6719.8ms | 83958 |

----
### Discord Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Discord%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Discord%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 13210.2 | 6812.8 | 0.670101 | 0.234302 | 166733 | 80 | 819.505ms | 94370 |
| Glaze | 2(Loss) | true | 2201.78 | 40875.2 | 0.389776 | 0.245998 | 4.06135e+06 | 160 | 4933.65ms | 94370 |
| simdjson (reflection) | 3(Loss) | true | 353.767 | 254400 | 0.419072 | 2.28934 | 4.54643e+07 | 40 | 7614.88ms | 94370 |

----
### Discord Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Discord%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Discord%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 12996.5 | 6924.8 | 1.3184 | 3.13339 | 666808 | 80 | 766.502ms | 94370 |
| Glaze | 2(Loss) | true | 2001.05 | 44975.6 | 1.64846 | 1.02518 | 3.51798e+08 | 640 | 4369.72ms | 94370 |
| simdjson (reflection) | 3(Loss) | true | 312.112 | 288352 | 2.25865 | 0.244288 | 1.6967e+09 | 40 | 7598.41ms | 94370 |

----
### Discord Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Discord%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Discord%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 1733.58 | 31009.6 | 1.10249 | 6.26557 | 1.49607e+08 | 1280 | 3383.89ms | 56369 |
| Jsonifier (two-stage) | 2(Loss) | true | 1693.12 | 31750.6 | 0.185824 | 0.0598056 | 4.45574e+06 | 1280 | 3313.12ms | 56369 |
| simdjson (ondemand) | 3(Loss) | true | 1122.28 | 47900.3 | 0.945313 | 1.43728 | 5.24889e+08 | 2560 | 5386.28ms | 56369 |
| simdjson (reflection) DID NOT CONVERGE | -(Loss) | false | 1054.56 | 50976.5 | 0.553872 | 4.52946 | 3.89824e+08 | 4890 | 5092.31ms | 56369 |
| Glaze | 5(Loss) | true | 891.074 | 60329 | 0.884678 | 0.386467 | 1.39294e+09 | 4890 | 6280.89ms | 56369 |

----
### Discord Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Discord%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Discord%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier STATISTICAL TIE | 1(Tie) | true | 2017.39 | 26647.2 | 2.49979 | 0.4857 | 1.41991e+08 | 320 | 3307.09ms | 56369 |
| Jsonifier (two-stage) STATISTICAL TIE | 1(Tie) | true | 1980.77 | 27139.8 | 0.39441 | 0.25946 | 1.46663e+07 | 1280 | 3739.54ms | 56369 |
| simdjson (ondemand) DID NOT CONVERGE | -(Loss) | false | 1098.65 | 48930.8 | 1.63518 | 6.43634 | 8.19416e+08 | 1280 | 5766.06ms | 56369 |
| simdjson (reflection) STATISTICAL TIE | 4(Tie) | true | 965.205 | 55695.6 | 2.18406 | 1.38122 | 9.47001e+08 | 640 | 5848.97ms | 56369 |
| Glaze STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 944.339 | 56926.2 | 0.548941 | 4.35299 | 4.77512e+08 | 4890 | 6100.13ms | 56369 |

----
### Discord Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Discord%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Discord%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier STATISTICAL TIE | 1(Tie) | true | 2209.33 | 36241.1 | 1.58881 | 0.0942729 | 9.94648e+06 | 30 | 4028.04ms | 83958 |
| Jsonifier (two-stage) STATISTICAL TIE | 1(Tie) | true | 2132.21 | 37552 | 0.867638 | 0.987175 | 8.49246e+06 | 80 | 4190.91ms | 83958 |
| simdjson (reflection) | 3(Loss) | true | 1806.39 | 44325.2 | 0.498956 | 1.32864 | 1.25218e+08 | 2560 | 4856.19ms | 83958 |
| simdjson (ondemand) | 4(Loss) | true | 1757.12 | 45568 | 0.377359 | 0.985746 | 4.73096e+06 | 160 | 5774.16ms | 83958 |
| Glaze | 5(Loss) | true | 1026.8 | 77978.8 | 1.40527 | 0.68318 | 7.6851e+08 | 640 | 8252.06ms | 83958 |

----
### Discord Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Discord%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Discord%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2947.66 | 27163.4 | 0.141802 | 0.091951 | 1.89908e+06 | 1280 | 3507.64ms | 83958 |
| Jsonifier (two-stage) | 2(Loss) | true | 2311.66 | 34636.8 | 1.60845 | 0.196705 | 9.31131e+06 | 30 | 4419.53ms | 83958 |
| simdjson (ondemand) | 3(Loss) | true | 2004.16 | 39951.2 | 0.428079 | 0.791168 | 7.4877e+07 | 2560 | 4596.59ms | 83958 |
| simdjson (reflection) | 4(Loss) | true | 1728.6 | 46320 | 1.15478 | 0.618657 | 1.83111e+08 | 640 | 4743.85ms | 83958 |
| Glaze | 5(Loss) | true | 1398.67 | 57246.1 | 0.166672 | 0.617106 | 4.45172e+07 | 4890 | 6600.99ms | 83958 |

----
### Github Events Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Github%20Events%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Github%20Events%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 1213.53 | 41911.2 | 0.387518 | 2.44134 | 8.44102e+06 | 320 | 5190.6ms | 53331 |
| Jsonifier | 2(Loss) | true | 1180.62 | 43079.4 | 1.17457 | 0.957563 | 3.27725e+08 | 1280 | 4412.15ms | 53331 |
| simdjson (reflection) STATISTICAL TIE | 3(Tie) | true | 942.605 | 53957.3 | 0.730925 | 1.26752 | 3.98186e+08 | 2560 | 5440.56ms | 53331 |
| Glaze STATISTICAL TIE | 3(Tie) | true | 935.071 | 54392 | 1.59989 | 0.602222 | 9.69309e+08 | 1280 | 5049.98ms | 53331 |
| simdjson (ondemand) DID NOT CONVERGE | -(Loss) | false | 864.985 | 58799.2 | 2.36776 | 2.98186 | 6.20251e+08 | 320 | 5781.6ms | 53331 |

----
### Github Events Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Github%20Events%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Github%20Events%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier STATISTICAL TIE | 1(Tie) | true | 1673.78 | 30386.5 | 0.745849 | 1.22935 | 2.51173e+08 | 4890 | 4027.91ms | 53331 |
| Jsonifier (two-stage) STATISTICAL TIE | 1(Tie) | true | 1647.42 | 30872.8 | 0.895346 | 0.343456 | 2.44503e+07 | 320 | 4859.3ms | 53331 |
| Glaze | 3(Loss) | true | 1381.27 | 36821.6 | 1.82809 | 1.21163 | 1.44994e+08 | 320 | 4589.92ms | 53331 |
| simdjson (ondemand) | 4(Loss) | true | 1242.81 | 40923.8 | 0.730045 | 0.146887 | 1.14251e+08 | 1280 | 5337.84ms | 53331 |
| simdjson (reflection) DID NOT CONVERGE | -(Loss) | false | 1148.2 | 44295.6 | 0.978283 | 3.3168 | 1.20179e+08 | 640 | 6141.32ms | 53331 |

----
### Github Events Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Github%20Events%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Github%20Events%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 13199.5 | 4232.53 | 4.03643 | 3.87597 | 875621 | 30 | 635.281ms | 58581 |
| simdjson (reflection) | 2(Loss) | true | 10277.8 | 5435.73 | 2.17389 | 2.45023 | 418903 | 30 | 589.01ms | 58581 |
| Glaze | 3(Loss) | true | 3111.2 | 17956.8 | 1.34347 | 1.41876 | 1.86236e+07 | 320 | 1822.02ms | 58581 |

----
### Github Events Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Github%20Events%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Github%20Events%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 12476.6 | 4477.75 | 1.21311 | 2.18985 | 1.44288e+07 | 4890 | 456.587ms | 58581 |
| simdjson (reflection) | 2(Loss) | true | 11326.9 | 4932.27 | 2.47526 | 0.696864 | 447151 | 30 | 539.953ms | 58581 |
| Glaze | 3(Loss) | true | 3897.97 | 14332.4 | 0.602488 | 0.763105 | 3.64622e+07 | 4890 | 1500.68ms | 58581 |

----
### Github Events Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1491.1 | 41638.4 | 0.739133 | 1.37941 | 7.57745e+06 | 80 | 5247.39ms | 65103 |
| simdjson (ondemand) STATISTICAL TIE | 2(Tie) | true | 1125.08 | 55184.8 | 1.372 | 2.2295 | 3.66883e+08 | 640 | 5787.06ms | 65103 |
| Glaze STATISTICAL TIE | 2(Tie) | true | 1120.77 | 55396.6 | 0.747436 | 0.654051 | 8.38346e+08 | 4890 | 5717.48ms | 65103 |
| simdjson (reflection) STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 1118.9 | 55489.4 | 0.749126 | 7.60206 | 4.42353e+08 | 2560 | 5966.98ms | 65103 |
| Jsonifier (two-stage) DID NOT CONVERGE | -(Loss) | false | 1058.7 | 58644.5 | 0.990222 | 5.03812 | 1.64903e+09 | 4890 | 6372.38ms | 65103 |

----
### Github Events Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Github%20Events%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Github%20Events%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1915.04 | 32420.8 | 2.157 | 1.17538 | 7.8247e+07 | 160 | 4814.07ms | 65103 |
| Glaze STATISTICAL TIE | 2(Tie) | true | 1560.34 | 39790.8 | 1.78279 | 1.25176 | 3.22065e+08 | 640 | 4973.92ms | 65103 |
| Jsonifier (two-stage) STATISTICAL TIE | 2(Tie) | true | 1519.66 | 40856 | 2.68857 | 0.491932 | 3.86105e+08 | 320 | 5374.58ms | 65103 |
| simdjson (ondemand) | 4(Loss) | true | 1400.28 | 44339 | 0.655758 | 0.102309 | 4.13397e+08 | 4890 | 5740.63ms | 65103 |
| simdjson (reflection) | 5(Loss) | true | 981.635 | 63248.6 | 1.7453 | 0.590654 | 1.55973e+09 | 1280 | 6048.49ms | 65103 |

----
### Github Events Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Github%20Events%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Github%20Events%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 11578.2 | 6488.8 | 1.76884 | 14.0738 | 3.37244e+07 | 2560 | 805.998ms | 78778 |
| Glaze | 2(Loss) | true | 2721.76 | 27602.9 | 0.994789 | 0.267731 | 1.93024e+08 | 2560 | 2847.06ms | 78778 |
| simdjson (reflection) | 3(Loss) | true | 323.918 | 231937 | 1.87677 | 1.39681 | 6.06336e+09 | 320 | 6152.38ms | 78778 |

----
### Github Events Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Github%20Events%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Github%20Events%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 14826.4 | 5067.2 | 0.704145 | 1.52363 | 203695 | 160 | 603.3ms | 78778 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 4075.98 | 18432 | 1.03164 | 3.82903 | 1.08473e+06 | 30 | 2514.72ms | 78778 |
| simdjson (reflection) | 3(Loss) | true | 352.893 | 212894 | 1.01159 | 0.691125 | 2.96835e+09 | 640 | 5529.27ms | 78778 |

----
### Github Events Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Github%20Events%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Github%20Events%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 4454.33 | 11418.2 | 1.42663 | 3.61785 | 3.39647e+07 | 1280 | 1236.76ms | 53331 |
| Jsonifier (two-stage) DID NOT CONVERGE | -(Loss) | false | 4172.06 | 12190.7 | 0.87642 | 7.50014 | 5.58205e+07 | 4890 | 1199.64ms | 53331 |
| Glaze | 3(Loss) | true | 3981.43 | 12774.4 | 0.369796 | 0 | 178523 | 80 | 1534.67ms | 53331 |
| simdjson (reflection) | 4(Loss) | true | 3572.23 | 14237.7 | 0.608401 | 0.322971 | 3.66919e+07 | 4890 | 1442.66ms | 53331 |
| simdjson (ondemand) DID NOT CONVERGE | -(Loss) | false | 2324.93 | 21876.1 | 1.54097 | 2.65694 | 2.90915e+08 | 2560 | 1869.17ms | 53331 |

----
### Github Events Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Github%20Events%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Github%20Events%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) DID NOT CONVERGE | -(Win) | false | 5443.11 | 9344 | 0.91717 | 3.01151 | 220337 | 30 | 1343.47ms | 53331 |
| Jsonifier | 2(Loss) | true | 4665.07 | 10902.4 | 3.56603 | 0.176419 | 2.41843e+07 | 160 | 1110.1ms | 53331 |
| simdjson (reflection) STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 3756.53 | 13539.2 | 6.66967 | 2.64435 | 6.52357e+07 | 80 | 1904.45ms | 53331 |
| Glaze STATISTICAL TIE | 3(Tie) | true | 3333.65 | 15256.7 | 0.740799 | 1.32736 | 6.24638e+07 | 4890 | 1763.03ms | 53331 |
| simdjson (ondemand) | 5(Loss) | true | 3156.37 | 16113.6 | 3.04546 | 1.89195 | 7.70623e+07 | 320 | 1624.88ms | 53331 |

----
### Github Events Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Github%20Events%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Github%20Events%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 5662.12 | 10965.3 | 1.73442 | 1.1811 | 1.08511e+06 | 30 | 1513.1ms | 65103 |
| Jsonifier (two-stage) DID NOT CONVERGE | -(Loss) | false | 4463.6 | 13909.6 | 0.546148 | 8.83284 | 2.82203e+07 | 4890 | 1510.61ms | 65103 |
| simdjson (reflection) DID NOT CONVERGE | -(Loss) | false | 4182.64 | 14844 | 1.16372 | 4.07786 | 9.54872e+06 | 320 | 1704.47ms | 65103 |
| simdjson (ondemand) | 4(Loss) | true | 3873.47 | 16028.8 | 0.687502 | 0.139553 | 1.94299e+06 | 160 | 1854.45ms | 65103 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 3134.57 | 19807.2 | 3.77307 | 3.23563 | 3.5745e+08 | 640 | 1947.72ms | 65103 |

----
### Github Events Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Github%20Events%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Github%20Events%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier STATISTICAL TIE | 1(Tie) | true | 5100.47 | 12172.8 | 1.8643 | 0.453594 | 2.06001e+06 | 40 | 1664.76ms | 65103 |
| Jsonifier (two-stage) STATISTICAL TIE | 1(Tie) | true | 4988.68 | 12445.6 | 2.28359 | 1.97227 | 2.58474e+07 | 320 | 1492.45ms | 65103 |
| Glaze STATISTICAL TIE | 3(Tie) | true | 4315.44 | 14387.2 | 1.25501 | 1.63361 | 978068 | 30 | 2125.87ms | 65103 |
| simdjson (reflection) STATISTICAL TIE | 3(Tie) | true | 4233.29 | 14666.4 | 1.27726 | 1.06395 | 1.12295e+07 | 320 | 1630.82ms | 65103 |
| simdjson (ondemand) DID NOT CONVERGE | -(Loss) | false | 4159.99 | 14924.8 | 1.14887 | 11.7113 | 882024 | 30 | 1985.91ms | 65103 |

----
### Google Maps Response Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1484.09 | 7590.4 | 0.987863 | 0.753138 | 449793 | 80 | 868.725ms | 11812 |
| Jsonifier (two-stage) DID NOT CONVERGE | -(Loss) | false | 1165.13 | 9668.27 | 1.61927 | 4.22654 | 735284 | 30 | 1122.77ms | 11812 |
| simdjson (reflection) DID NOT CONVERGE | -(Loss) | false | 830.67 | 13561.1 | 1.08064 | 3.41249 | 5.49786e+07 | 2560 | 1322.2ms | 11812 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 720.558 | 15633.4 | 1.04621 | 3.34817 | 1.30814e+08 | 4890 | 1583.54ms | 11812 |
| simdjson (ondemand) DID NOT CONVERGE | -(Loss) | false | 635.998 | 17712 | 1.59289 | 2.79241 | 6.36793e+06 | 80 | 2325.22ms | 11812 |

----
### Google Maps Response Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1586.46 | 7100.57 | 0.701076 | 1.58735 | 1.21179e+07 | 4890 | 849.256ms | 11812 |
| Jsonifier (two-stage) DID NOT CONVERGE | -(Loss) | false | 1086.54 | 10367.6 | 1.1714 | 3.20664 | 7.21234e+07 | 4890 | 1160.18ms | 11812 |
| simdjson (reflection) DID NOT CONVERGE | -(Loss) | false | 996.233 | 11307.4 | 1.50992 | 2.75714 | 3.73116e+07 | 1280 | 1331.77ms | 11812 |
| Glaze | 4(Loss) | true | 945.034 | 11920 | 0.300447 | 0.134048 | 102607 | 80 | 1797.44ms | 11812 |
| simdjson (ondemand) | 5(Loss) | true | 605.439 | 18606 | 1.57827 | 0.198466 | 2.20755e+08 | 2560 | 1933.99ms | 11812 |

----
### Google Maps Response Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier STATISTICAL TIE | 1(Tie) | true | 9958.28 | 1131.2 | 2.36123 | 0.422535 | 114150 | 160 | 139.629ms | 11812 |
| simdjson (reflection) STATISTICAL TIE | 1(Tie) | true | 9488.55 | 1187.2 | 1.9017 | 0.13459 | 163111 | 320 | 152.748ms | 11812 |
| Glaze | 3(Loss) | true | 1633.34 | 6896.8 | 0.375883 | 1.25988 | 430111 | 640 | 956.255ms | 11812 |

----
### Google Maps Response Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 11282.9 | 998.4 | 1.42843 | 3.30579 | 6101.63 | 30 | 128.322ms | 11812 |
| simdjson (reflection) | 2(Loss) | true | 9644.52 | 1168 | 2.54638 | 0.544959 | 141531 | 160 | 143.957ms | 11812 |
| Glaze | 3(Loss) | true | 1426.5 | 7896.8 | 2.5311 | 2.48131 | 1.27841e+07 | 320 | 733.345ms | 11812 |

----
### Google Maps Response Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2127.13 | 11382.4 | 3.40045 | 0.764873 | 2.39696e+07 | 160 | 1269.46ms | 25388 |
| Jsonifier (two-stage) STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 1551.94 | 15601 | 1.13341 | 4.33999 | 8.00426e+07 | 2560 | 1508.3ms | 25388 |
| simdjson (reflection) STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 1513.7 | 15995.2 | 1.25735 | 2.88989 | 5.17732e+07 | 1280 | 1894.33ms | 25388 |
| simdjson (ondemand) STATISTICAL TIE | 4(Tie) | true | 1149.18 | 21068.8 | 2.15015 | 1.73053 | 6.15654e+06 | 30 | 2420.38ms | 25388 |
| Glaze STATISTICAL TIE | 4(Tie) | true | 1130.79 | 21411.5 | 1.02638 | 1.07969 | 1.23637e+08 | 2560 | 2058.18ms | 25388 |

----
### Google Maps Response Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 2628.67 | 9210.7 | 0.144511 | 4.26065 | 453551 | 2560 | 1338.66ms | 25388 |
| simdjson (reflection) | 2(Loss) | true | 1711.57 | 14146 | 0.618973 | 2.49305 | 3.74904e+07 | 4890 | 1663.53ms | 25388 |
| Jsonifier (two-stage) DID NOT CONVERGE | -(Loss) | false | 1525.5 | 15871.4 | 1.96369 | 3.52909 | 4.74992e+08 | 4890 | 1841.59ms | 25388 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 1209.65 | 20015.7 | 0.730686 | 3.99005 | 1.04595e+08 | 4890 | 2065.47ms | 25388 |
| simdjson (ondemand) | 5(Loss) | true | 1150.45 | 21045.6 | 1.14711 | 1.70297 | 7.46e+07 | 1280 | 2330.81ms | 25388 |

----
### Google Maps Response Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 14854.4 | 2005.33 | 0.883463 | 8.91473 | 9416.09 | 30 | 236.702ms | 31235 |
| Glaze | 2(Loss) | true | 3262.71 | 9129.83 | 0.924954 | 2.4153 | 3.48718e+07 | 4890 | 989.587ms | 31235 |
| simdjson (reflection) | 3(Loss) | true | 316.019 | 94260.1 | 0.580748 | 2.47806 | 1.46535e+09 | 4890 | 9234.21ms | 31235 |

----
### Google Maps Response Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 15743.8 | 1892.04 | 0.766487 | 2.36119 | 1.02844e+06 | 4890 | 213.347ms | 31235 |
| Glaze | 2(Loss) | true | 4121.5 | 7227.47 | 0.845725 | 1.54382 | 1.82701e+07 | 4890 | 759.726ms | 31235 |
| simdjson (reflection) | 3(Loss) | true | 328.812 | 90592.8 | 0.47019 | 0.468912 | 8.87244e+08 | 4890 | 9519.15ms | 31235 |

----
### Google Maps Response Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Google%20Maps%20Response%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Google%20Maps%20Response%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 1769.64 | 6365.6 | 0.538643 | 0.163646 | 376210 | 320 | 745.669ms | 11812 |
| Jsonifier STATISTICAL TIE | 2(Tie) | true | 1477.54 | 7624 | 1.03509 | 2.14089 | 1.59427e+07 | 2560 | 778.465ms | 11812 |
| simdjson (reflection) STATISTICAL TIE | 2(Tie) | true | 1460.43 | 7713.35 | 0.795277 | 0.353205 | 1.84006e+07 | 4890 | 783.283ms | 11812 |
| Glaze | 4(Loss) | true | 1344.63 | 8377.6 | 0.908779 | 1.43072 | 231855 | 40 | 1028.47ms | 11812 |
| simdjson (ondemand) | 5(Loss) | true | 1229.55 | 9161.7 | 1.04953 | 0.38679 | 2.36692e+07 | 2560 | 1090.7ms | 11812 |

----
### Google Maps Response Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Google%20Maps%20Response%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Google%20Maps%20Response%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) STATISTICAL TIE | 1(Tie) | true | 1673.92 | 6729.61 | 0.812542 | 0.0997567 | 1.46211e+07 | 4890 | 775.115ms | 11812 |
| simdjson (reflection) STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 1607.05 | 7009.6 | 2.60841 | 2.53615 | 1.06977e+07 | 320 | 756.97ms | 11812 |
| Jsonifier DID NOT CONVERGE | -(Loss) | false | 1466.05 | 7683.77 | 0.789485 | 2.55692 | 1.79947e+07 | 4890 | 777.939ms | 11812 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 1348.19 | 8355.5 | 0.189629 | 11.0265 | 642677 | 2560 | 987.694ms | 11812 |
| simdjson (ondemand) | 5(Loss) | true | 1288.11 | 8745.2 | 1.88768 | 1.36696 | 1.74412e+07 | 640 | 949.81ms | 11812 |

----
### Google Maps Response Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Google%20Maps%20Response%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Google%20Maps%20Response%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) DID NOT CONVERGE | -(Win) | false | 3005.22 | 8056.6 | 0.568765 | 3.21705 | 2.68769e+06 | 1280 | 936.513ms | 25388 |
| Jsonifier | 2(Loss) | true | 2538.94 | 9536.2 | 1.00251 | 0.520724 | 2.33976e+07 | 2560 | 944.574ms | 25388 |
| simdjson (reflection) | 3(Loss) | true | 2266.86 | 10680.8 | 3.14814 | 2.02896 | 1.44719e+08 | 1280 | 1126.99ms | 25388 |
| Glaze | 4(Loss) | true | 1899.15 | 12748.8 | 0.691186 | 0.648379 | 621182 | 80 | 1565.52ms | 25388 |
| simdjson (ondemand) | 5(Loss) | true | 1622.24 | 14925 | 1.77162 | 1.06585 | 8.94915e+07 | 1280 | 1412.97ms | 25388 |

----
### Google Maps Response Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Google%20Maps%20Response%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Google%20Maps%20Response%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier STATISTICAL TIE | 1(Tie) | true | 3117.95 | 7765.33 | 2.1978 | 1.19435 | 873813 | 30 | 986.483ms | 25388 |
| Jsonifier (two-stage) STATISTICAL TIE | 1(Tie) | true | 3055.05 | 7925.2 | 0.519896 | 2.39276 | 1.08651e+06 | 640 | 974.283ms | 25388 |
| simdjson (reflection) | 3(Loss) | true | 2919.06 | 8294.4 | 1.08341 | 0.917431 | 242257 | 30 | 1110.55ms | 25388 |
| simdjson (ondemand) DID NOT CONVERGE | -(Loss) | false | 2306.6 | 10496.8 | 1.01661 | 2.79301 | 3.64392e+06 | 320 | 1249.76ms | 25388 |
| Glaze | 5(Loss) | true | 1598.12 | 15150.2 | 1.81371 | 0.730034 | 9.66453e+07 | 1280 | 1687.13ms | 25388 |

----
### Instruments Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Instruments%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Instruments%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1826.46 | 56555.1 | 0.712431 | 0.145662 | 7.93847e+08 | 4890 | 5792.67ms | 108313 |
| Jsonifier (two-stage) STATISTICAL TIE | 2(Tie) | true | 1200.87 | 86017 | 1.2541 | 1.8266 | 1.4895e+09 | 1280 | 8536.45ms | 108313 |
| simdjson (reflection) STATISTICAL TIE | 2(Tie) | true | 1171.98 | 88137.6 | 0.515718 | 0.845782 | 1.65287e+07 | 80 | 10518.9ms | 108313 |
| simdjson (ondemand) DID NOT CONVERGE | -(Loss) | false | 1085.12 | 95192.4 | 0.514059 | 3.72547 | 1.53253e+08 | 640 | 5575.82ms | 108313 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 1048.71 | 98497.7 | 0.773133 | 4.34034 | 1.48457e+09 | 2560 | 5537.63ms | 108313 |

----
### Instruments Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Instruments%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Instruments%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1955.02 | 52836 | 2.33569 | 0.884429 | 4.87348e+08 | 320 | 5577.22ms | 108313 |
| Jsonifier (two-stage) STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 1284.29 | 80430 | 1.42994 | 5.34975 | 1.6931e+09 | 1280 | 8127.06ms | 108313 |
| Glaze STATISTICAL TIE | 2(Tie) | true | 1253.97 | 82374.4 | 2.45989 | 0.173216 | 1.64238e+08 | 40 | 9506.72ms | 108313 |
| simdjson (ondemand) DID NOT CONVERGE | -(Loss) | false | 1066.54 | 96851.2 | 2.31145 | 2.73171 | 4.00931e+08 | 80 | 6130.94ms | 108313 |
| simdjson (reflection) | 5(Loss) | true | 811.671 | 127263 | 1.26562 | 1.0794 | 6.64121e+09 | 2560 | 6116.34ms | 108313 |

----
### Instruments Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Instruments%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Instruments%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (reflection) | 1(Win) | true | 12648.8 | 8166.4 | 0.841557 | 0.419727 | 141693 | 30 | 1259.52ms | 108313 |
| Jsonifier DID NOT CONVERGE | -(Loss) | false | 10276.9 | 10051.2 | 3.59113 | 3.1866 | 2.08458e+07 | 160 | 1077.52ms | 108313 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 1341.02 | 77027.2 | 0.464185 | 2.68247 | 6.25142e+08 | 4890 | 7894.94ms | 108313 |

----
### Instruments Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Instruments%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Instruments%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 13072.3 | 7901.87 | 0.756737 | 1.17396 | 107268 | 30 | 1052.44ms | 108313 |
| simdjson (reflection) | 2(Loss) | true | 9180.01 | 11252.2 | 1.9998 | 0.791747 | 6.48126e+07 | 1280 | 971.014ms | 108313 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 1387.16 | 74465.2 | 1.0791 | 2.63406 | 3.15747e+09 | 4890 | 7507.9ms | 108313 |

----
### Instruments Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Instruments%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Instruments%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2523.51 | 69414.4 | 0.889137 | 0.374809 | 2.4379e+08 | 640 | 7608.09ms | 183677 |
| Jsonifier (two-stage) | 2(Loss) | true | 2176.07 | 80497.5 | 0.256395 | 1.70766 | 2.08302e+08 | 4890 | 8846.17ms | 183677 |
| Glaze | 3(Loss) | true | 1762.83 | 99367.6 | 0.613211 | 1.16098 | 2.37623e+08 | 640 | 5422.42ms | 183677 |
| simdjson (ondemand) STATISTICAL TIE | 4(Tie) | true | 1650.98 | 106099 | 1.111 | 1.16556 | 1.11159e+08 | 80 | 6046.22ms | 183677 |
| simdjson (reflection) STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 1626.64 | 107687 | 1.54851 | 5.17972 | 8.89824e+08 | 320 | 5783.26ms | 183677 |

----
### Instruments Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Instruments%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Instruments%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2797.34 | 62619.5 | 0.705617 | 2.19126 | 4.99801e+08 | 2560 | 6894.55ms | 183677 |
| Jsonifier (two-stage) | 2(Loss) | true | 2372.62 | 73828.8 | 0.29363 | 1.92214 | 2.29806e+08 | 4890 | 8149.75ms | 183677 |
| simdjson (ondemand) | 3(Loss) | true | 1793.02 | 97694.4 | 0.287511 | 0.921674 | 5.04928e+07 | 640 | 5235.19ms | 183677 |
| simdjson (reflection) STATISTICAL TIE | 4(Tie) | true | 1697.48 | 103193 | 0.877099 | 1.75078 | 5.243e+08 | 640 | 5971.95ms | 183677 |
| Glaze STATISTICAL TIE | 4(Tie) | true | 1578.2 | 110992 | 3.99471 | 2.27409 | 1.25816e+10 | 640 | 5624.44ms | 183677 |

----
### Instruments Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Instruments%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Instruments%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 13219.2 | 15436 | 2.754 | 1.33463 | 5.78292e+07 | 320 | 1663.22ms | 213963 |
| Glaze | 2(Loss) | true | 2039.77 | 100036 | 0.241856 | 0.553912 | 3.74637e+07 | 640 | 5685.79ms | 213963 |
| simdjson (reflection) DID NOT CONVERGE | -(Loss) | false | 206.914 | 986162 | 3.51868 | 8.93597 | 1.92653e+11 | 160 | 5591.64ms | 213963 |

----
### Instruments Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Instruments%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Instruments%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 15081.8 | 13529.6 | 4.10295 | 0.221239 | 1.2326e+07 | 40 | 1851.43ms | 213963 |
| Glaze | 2(Loss) | true | 2149.21 | 94942.4 | 0.608885 | 0.350064 | 5.34701e+07 | 160 | 5633.89ms | 213963 |
| simdjson (reflection) DID NOT CONVERGE | -(Loss) | false | 278.102 | 733728 | 2.4725 | 4.07025 | 1.31644e+10 | 40 | 5449.71ms | 213963 |

----
### Instruments Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Instruments%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Instruments%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3698.84 | 27926.4 | 2.37422 | 1.65652 | 3.51691e+07 | 80 | 2939.47ms | 108313 |
| Jsonifier (two-stage) | 2(Loss) | true | 2539.84 | 40670 | 0.570793 | 0.279521 | 6.89788e+07 | 1280 | 4022.74ms | 108313 |
| simdjson (ondemand) STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 2424.09 | 42612 | 1.63854 | 2.66566 | 1.56001e+08 | 320 | 4620.85ms | 108313 |
| simdjson (reflection) STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 2400.01 | 43039.6 | 0.52345 | 3.043 | 1.29935e+08 | 2560 | 4553.2ms | 108313 |
| Glaze | 5(Loss) | true | 1445.01 | 71484.4 | 1.16074 | 0.626675 | 8.81258e+08 | 1280 | 6896.57ms | 108313 |

----
### Instruments Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Instruments%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Instruments%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3803.94 | 27154.8 | 0.708678 | 0.265911 | 2.37012e+07 | 640 | 2902.6ms | 108313 |
| Jsonifier (two-stage) STATISTICAL TIE | 2(Tie) | true | 2545.32 | 40582.4 | 3.84588 | 0.704666 | 1.94876e+08 | 80 | 4333.36ms | 108313 |
| simdjson (ondemand) STATISTICAL TIE | 2(Tie) | true | 2487.65 | 41523.2 | 0.574441 | 0.557967 | 9.10316e+06 | 160 | 4474.75ms | 108313 |
| simdjson (reflection) DID NOT CONVERGE | -(Loss) | false | 2306.36 | 44787.2 | 0.671839 | 5.26375 | 2.31781e+08 | 2560 | 4294.73ms | 108313 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 1482.16 | 69692.4 | 1.33434 | 2.67908 | 1.10691e+09 | 1280 | 6228.47ms | 108313 |

----
### Instruments Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Instruments%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Instruments%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4765.62 | 36756.6 | 0.484986 | 1.14676 | 8.13522e+07 | 2560 | 3925.37ms | 183677 |
| Jsonifier (two-stage) | 2(Loss) | true | 3482.84 | 50294.6 | 0.737901 | 0.483981 | 1.76299e+08 | 1280 | 5670.51ms | 183677 |
| simdjson (ondemand) STATISTICAL TIE | 3(Tie) | true | 2990.36 | 58577.6 | 1.23037 | 0.288998 | 3.32442e+08 | 640 | 6267.03ms | 183677 |
| simdjson (reflection) STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 2694.61 | 65006.9 | 9.13432 | 0.0131285 | 1.05777e+09 | 30 | 6795.84ms | 183677 |
| Glaze | 5(Loss) | true | 2463.64 | 71101.3 | 0.217975 | 0.829404 | 1.17457e+08 | 4890 | 7360.15ms | 183677 |

----
### Instruments Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Instruments%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Instruments%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4587.81 | 38181.2 | 0.486816 | 1.9516 | 1.68942e+08 | 4890 | 4135.04ms | 183677 |
| Jsonifier (two-stage) | 2(Loss) | true | 3376.09 | 51884.8 | 0.657647 | 0.230915 | 5.69344e+08 | 4890 | 5291.51ms | 183677 |
| simdjson (reflection) STATISTICAL TIE | 3(Tie) | true | 2757.32 | 63528.5 | 0.77474 | 0.367905 | 1.18456e+09 | 4890 | 6479.71ms | 183677 |
| simdjson (ondemand) STATISTICAL TIE | 3(Tie) | true | 2742.44 | 63873.1 | 0.693573 | 0.471674 | 9.59687e+08 | 4890 | 6190.08ms | 183677 |
| Glaze | 5(Loss) | true | 2440.7 | 71769.6 | 2.2229 | 0.280196 | 1.01808e+08 | 40 | 7795.81ms | 183677 |

----
### Marine IK Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (reflection) STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 473.327 | 3.6956e+06 | 2.03334 | 11.1163 | 1.69399e+11 | 30 | 6426.05ms | 1834197 |
| Jsonifier STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 455.647 | 3.839e+06 | 1.56049 | 6.4463 | 2.87109e+11 | 80 | 6056.81ms | 1834197 |
| Jsonifier (two-stage) | 3(Loss) | true | 409.741 | 4.2691e+06 | 1.55021 | 1.25415 | 1.31394e+11 | 30 | 6766.27ms | 1834197 |
| Glaze STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 343.517 | 5.09211e+06 | 1.94427 | 5.97219 | 3.92076e+11 | 40 | 7657.56ms | 1834197 |
| simdjson (ondemand) STATISTICAL TIE | 4(Tie) | true | 324.985 | 5.38248e+06 | 3.51973 | 0.816415 | 1.07672e+12 | 30 | 8851.47ms | 1834197 |

----
### Marine IK Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 546.922 | 3.19831e+06 | 3.82359 | 0.1055 | 4.48646e+11 | 30 | 5840.94ms | 1834197 |
| simdjson (reflection) STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 449.588 | 3.89073e+06 | 2.0349 | 2.7164 | 5.01465e+11 | 80 | 6986.76ms | 1834197 |
| Jsonifier (two-stage) STATISTICAL TIE | 2(Tie) | true | 438.377 | 3.99024e+06 | 4.1357 | 0.677129 | 8.16992e+11 | 30 | 7181.36ms | 1834197 |
| Glaze STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 377.085 | 4.63881e+06 | 1.79546 | 7.26472 | 5.54949e+11 | 80 | 7766.04ms | 1834197 |
| simdjson (ondemand) STATISTICAL TIE | 4(Tie) | true | 369.515 | 4.73385e+06 | 3.76971 | 1.24734 | 1.27381e+12 | 40 | 8159.24ms | 1834197 |

----
### Marine IK Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1058.53 | 1.73183e+06 | 1.52352 | 0.71386 | 5.56926e+10 | 80 | 6195.38ms | 1922245 |
| simdjson (reflection) | 2(Loss) | true | 761.636 | 2.40692e+06 | 4.09388 | 1.86461 | 3.88376e+11 | 40 | 6686.19ms | 1922245 |
| Glaze | 3(Loss) | true | 533.584 | 3.27715e+06 | 3.83001 | 2.27212 | 6.30162e+11 | 40 | 5067.38ms | 1833577 |

----
### Marine IK Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1049.24 | 1.74716e+06 | 1.81931 | 0.334235 | 8.08294e+10 | 80 | 5793.25ms | 1922245 |
| simdjson (reflection) | 2(Loss) | true | 851.483 | 2.15294e+06 | 2.35785 | 0.225688 | 4.12303e+11 | 160 | 7118.81ms | 1922245 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 563.279 | 3.10438e+06 | 5.24766 | 5.73899 | 7.96164e+11 | 30 | 5002.49ms | 1833577 |

----
### Marine IK Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier STATISTICAL TIE | 1(Tie) | true | 1376.62 | 5.09309e+06 | 3.70365 | 1.32022 | 1.06744e+12 | 30 | 8777.9ms | 7351818 |
| simdjson (reflection) STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 1321.28 | 5.30641e+06 | 2.54044 | 4.00155 | 5.4518e+11 | 30 | 8295.04ms | 7351818 |
| Jsonifier (two-stage) | 3(Loss) | true | 1211.8 | 5.7858e+06 | 4.87212 | 0.910583 | 3.1785e+12 | 40 | 8793.77ms | 7351818 |
| Glaze | 4(Loss) | true | 1017.7 | 6.88931e+06 | 1.48798 | 1.3754 | 3.15259e+11 | 30 | 11061.6ms | 7351818 |
| simdjson (ondemand) DID NOT CONVERGE | -(Loss) | false | 801.408 | 8.74865e+06 | 4.81712 | 5.98076 | 7.10423e+12 | 40 | 5625.24ms | 7351818 |

----
### Marine IK Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 1476.48 | 4.74861e+06 | 1.36003 | 5.62481 | 3.33674e+11 | 80 | 8296.16ms | 7351818 |
| Jsonifier STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 1473.47 | 4.7583e+06 | 1.98053 | 5.82593 | 3.55246e+11 | 40 | 8464.54ms | 7351818 |
| simdjson (reflection) STATISTICAL TIE | 1(Tie) | true | 1413.33 | 4.9608e+06 | 3.14816 | 0.287185 | 9.75611e+11 | 40 | 8022.03ms | 7351818 |
| simdjson (ondemand) | 4(Loss) | true | 1284.45 | 5.45853e+06 | 1.39742 | 0.205958 | 4.65477e+11 | 80 | 10548.3ms | 7351818 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 1016.74 | 6.89581e+06 | 2.74305 | 4.08035 | 2.86238e+12 | 80 | 10973.9ms | 7351818 |

----
### Marine IK Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4485.8 | 2.13e+06 | 2.67712 | 0.970027 | 5.20254e+11 | 160 | 7441.92ms | 10018896 |
| Glaze | 2(Loss) | true | 1864 | 5.08059e+06 | 1.24319 | 0.668059 | 3.19147e+11 | 80 | 8187.26ms | 9930228 |
| simdjson (reflection) DID NOT CONVERGE | -(Loss) | false | 231.717 | 4.12346e+07 | 4.35648 | 10.721 | 9.68091e+13 | 30 | 11530.1ms | 10018896 |

----
### Marine IK Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3510.81 | 2.72153e+06 | 4.28587 | 1.80516 | 4.08155e+11 | 30 | 7375.49ms | 10018896 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 2041.96 | 4.63779e+06 | 1.80336 | 5.50098 | 2.798e+11 | 40 | 7334.44ms | 9930228 |
| simdjson (reflection) | 3(Loss) | true | 250.71 | 3.81108e+07 | 3.86172 | 1.15469 | 6.49798e+13 | 30 | 11026.6ms | 10018896 |

----
### Marine IK Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 9278.58 | 188523 | 0.821892 | 1.59022 | 3.07304e+09 | 1280 | 9980.51ms | 1834197 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 7706.65 | 226976 | 1.27894 | 5.6396 | 1.07863e+10 | 1280 | 5857.75ms | 1834197 |
| simdjson (reflection) STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 1830.11 | 955802 | 1.87745 | 6.93918 | 2.57608e+10 | 80 | 6618.39ms | 1834197 |
| simdjson (ondemand) STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 1812.37 | 965159 | 0.931148 | 4.65652 | 2.58455e+10 | 320 | 6219.82ms | 1834197 |
| Jsonifier (two-stage) STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 1760.58 | 993553 | 1.24466 | 4.79023 | 4.89365e+10 | 320 | 6783.13ms | 1834197 |

----
### Marine IK Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 9486.04 | 184400 | 2.11934 | 0.172096 | 2.44368e+09 | 160 | 5079.27ms | 1834197 |
| Glaze | 2(Loss) | true | 8013.15 | 218294 | 1.11779 | 1.20222 | 7.62108e+09 | 1280 | 5984.89ms | 1834197 |
| simdjson (ondemand) | 3(Loss) | true | 1872.39 | 934221 | 1.30978 | 1.9911 | 4.79121e+10 | 320 | 6135.75ms | 1834197 |
| simdjson (reflection) | 4(Loss) | true | 1798.92 | 972378 | 1.19464 | 0.667043 | 4.31812e+10 | 320 | 6188.51ms | 1834197 |
| Jsonifier (two-stage) | 5(Loss) | true | 1515.09 | 1.15454e+06 | 2.0684 | 2.38482 | 9.12447e+10 | 160 | 6901.32ms | 1834197 |

----
### Marine IK Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 9599.47 | 730378 | 1.23032 | 0.614949 | 6.45981e+09 | 80 | 9801.07ms | 7351818 |
| Glaze | 2(Loss) | true | 7951.38 | 881764 | 1.11709 | 0.127852 | 3.10476e+10 | 320 | 5936.3ms | 7351818 |
| Jsonifier (two-stage) DID NOT CONVERGE | -(Loss) | false | 3572.75 | 1.96242e+06 | 4.23812 | 8.38537 | 2.07516e+11 | 30 | 5744.72ms | 7351818 |
| simdjson (reflection) STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 3043.72 | 2.30351e+06 | 4.20078 | 9.03235 | 7.49082e+11 | 80 | 6683.93ms | 7351818 |
| simdjson (ondemand) STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 2970.52 | 2.36027e+06 | 2.78118 | 8.51562 | 6.8945e+11 | 160 | 6471.5ms | 7351818 |

----
### Marine IK Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 9243.32 | 758519 | 2.68691 | 1.04353 | 1.24612e+10 | 30 | 9877.3ms | 7351818 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 7787.75 | 900291 | 0.980707 | 2.65859 | 2.49456e+10 | 320 | 5903.06ms | 7351818 |
| Jsonifier (two-stage) | 3(Loss) | true | 4091.9 | 1.71344e+06 | 1.44669 | 0.376925 | 1.84336e+10 | 30 | 5814.64ms | 7351818 |
| simdjson (reflection) STATISTICAL TIE | 4(Tie) | true | 3664.66 | 1.9132e+06 | 2.90387 | 1.71944 | 1.23463e+11 | 40 | 6621.25ms | 7351818 |
| simdjson (ondemand) STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 3583.11 | 1.95675e+06 | 1.62112 | 10.8409 | 1.60999e+11 | 160 | 6771.2ms | 7351818 |

----
### Mesh Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Mesh%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Mesh%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 785.459 | 789901 | 2.83005 | 0.729516 | 7.99565e+10 | 160 | 9514.89ms | 650573 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 738.07 | 840618 | 1.1192 | 10.4775 | 1.41622e+10 | 160 | 5925.13ms | 650573 |
| Jsonifier (two-stage) | 3(Loss) | true | 688.752 | 900810 | 1.14488 | 0.0131455 | 1.70179e+10 | 160 | 5861.46ms | 650573 |
| simdjson (reflection) | 4(Loss) | true | 640.966 | 967968 | 1.61623 | 2.01293 | 9.7901e+09 | 40 | 6717.2ms | 650573 |
| simdjson (ondemand) DID NOT CONVERGE | -(Loss) | false | 586.022 | 1.05872e+06 | 2.73121 | 4.02386 | 1.33781e+11 | 160 | 6568.07ms | 650573 |

----
### Mesh Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Mesh%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Mesh%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 938.557 | 661052 | 7.78194 | 1.14374 | 7.93904e+10 | 30 | 9875.9ms | 650573 |
| Glaze STATISTICAL TIE | 1(Tie) | true | 821.528 | 755221 | 1.61112 | 2.10814 | 2.36878e+10 | 160 | 5701.39ms | 650573 |
| Jsonifier (two-stage) STATISTICAL TIE | 1(Tie) | true | 803.779 | 771898 | 2.63093 | 2.3567 | 3.29934e+10 | 80 | 6224.24ms | 650573 |
| simdjson (ondemand) DID NOT CONVERGE | -(Loss) | false | 710.864 | 872789 | 3.23839 | 4.41389 | 2.39662e+10 | 30 | 6415.08ms | 650573 |
| simdjson (reflection) DID NOT CONVERGE | -(Loss) | false | 580.45 | 1.06889e+06 | 7.01837 | 1.74393 | 1.68833e+11 | 30 | 7551.95ms | 650573 |

----
### Mesh Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Mesh%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Mesh%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (reflection) DID NOT CONVERGE | -(Win) | false | 1336.02 | 469530 | 4.70027 | 5.39391 | 1.46114e+10 | 30 | 6796.27ms | 657773 |
| Jsonifier | 2(Loss) | true | 1025.51 | 611696 | 4.98166 | 0.940467 | 1.48573e+11 | 160 | 7123.12ms | 657773 |
| Glaze | 3(Loss) | true | 747.035 | 820469 | 1.32506 | 0.236717 | 1.8911e+10 | 160 | 5358.9ms | 642692 |

----
### Mesh Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Mesh%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Mesh%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (reflection) STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 1358.88 | 461631 | 1.54049 | 2.53695 | 1.6183e+10 | 320 | 6104.4ms | 657773 |
| Jsonifier STATISTICAL TIE | 1(Tie) | true | 1314.51 | 477213 | 1.30172 | 1.61315 | 2.46969e+10 | 640 | 6408.71ms | 657773 |
| Glaze | 3(Loss) | true | 813.321 | 753600 | 1.68659 | 0.900522 | 1.29238e+10 | 80 | 5291.18ms | 642692 |

----
### Mesh Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Mesh%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Mesh%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) DID NOT CONVERGE | -(Win) | false | 1094.48 | 929004 | 0.991459 | 12.76 | 2.71478e+10 | 320 | 6754.9ms | 1066167 |
| Jsonifier STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 945.602 | 1.07527e+06 | 3.02514 | 4.82262 | 1.69296e+11 | 160 | 6362.74ms | 1066167 |
| Glaze STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 902.134 | 1.12708e+06 | 4.95813 | 2.96335 | 1.24912e+11 | 40 | 6641.58ms | 1066167 |
| simdjson (reflection) STATISTICAL TIE | 2(Tie) | true | 894.007 | 1.13732e+06 | 3.30898 | 0.885138 | 1.13305e+11 | 80 | 7413.23ms | 1066167 |
| simdjson (ondemand) STATISTICAL TIE | 2(Tie) | true | 875.605 | 1.16123e+06 | 3.07114 | 2.23021 | 2.03495e+11 | 160 | 7237.73ms | 1066167 |

----
### Mesh Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Mesh%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Mesh%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier STATISTICAL TIE | 1(Tie) | true | 1189.64 | 854693 | 1.9674 | 1.75224 | 4.52403e+10 | 160 | 6237.35ms | 1066167 |
| Jsonifier (two-stage) STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 1128.52 | 900986 | 2.71978 | 4.47371 | 2.40195e+10 | 40 | 7214.14ms | 1066167 |
| simdjson (ondemand) | 3(Loss) | true | 997.205 | 1.01963e+06 | 2.12753 | 2.37928 | 3.76463e+10 | 80 | 7081.23ms | 1066167 |
| simdjson (reflection) STATISTICAL TIE | 4(Tie) | true | 883.218 | 1.15122e+06 | 2.13529 | 0.760559 | 1.93365e+11 | 320 | 7603.91ms | 1066167 |
| Glaze STATISTICAL TIE | 4(Tie) | true | 866.511 | 1.17341e+06 | 4.67668 | 2.38789 | 2.40917e+11 | 80 | 6923.4ms | 1066167 |

----
### Mesh Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Mesh%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Mesh%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2225.45 | 531824 | 1.10514 | 1.09016 | 2.21079e+10 | 640 | 7170.87ms | 1241040 |
| Glaze | 2(Loss) | true | 1148.82 | 1.01772e+06 | 1.57069 | 0.475783 | 4.0884e+10 | 160 | 6570.47ms | 1225970 |
| simdjson (reflection) DID NOT CONVERGE | -(Loss) | false | 190.816 | 6.20255e+06 | 5.07104 | 3.6272 | 3.95726e+12 | 40 | 8917.59ms | 1241040 |

----
### Mesh Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Mesh%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Mesh%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 2247.01 | 526722 | 1.25497 | 7.03982 | 2.79645e+10 | 640 | 6456.74ms | 1241040 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 1169 | 1.00015e+06 | 1.00467 | 2.834 | 3.23094e+10 | 320 | 6521.88ms | 1225970 |
| simdjson (reflection) DID NOT CONVERGE | -(Loss) | false | 222.29 | 5.32434e+06 | 2.23059 | 4.87647 | 1.12839e+12 | 80 | 8783.86ms | 1241040 |

----
### Mesh Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Mesh%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Mesh%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2139.93 | 289933 | 1.0655 | 0.00147163 | 3.81735e+08 | 40 | 8989.89ms | 650573 |
| Glaze | 2(Loss) | true | 1597.45 | 388390 | 2.99934 | 1.97073 | 1.08562e+10 | 80 | 5207.5ms | 650573 |
| Jsonifier (two-stage) DID NOT CONVERGE | -(Loss) | false | 1361.3 | 455767 | 1.80047 | 4.85815 | 2.1548e+10 | 320 | 6291.73ms | 650573 |
| simdjson (ondemand) | 4(Loss) | true | 1176.25 | 527469 | 2.46799 | 1.80091 | 2.71144e+10 | 160 | 7644.7ms | 650573 |
| simdjson (reflection) | 5(Loss) | true | 688.74 | 900826 | 3.71029 | 2.1637 | 1.78738e+11 | 160 | 8713.61ms | 650573 |

----
### Mesh Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Mesh%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Mesh%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2394.84 | 259072 | 0.750289 | 0.716561 | 1.51133e+08 | 40 | 7317.21ms | 650573 |
| Glaze | 2(Loss) | true | 1673.24 | 370799 | 0.766856 | 0.598235 | 1.03494e+10 | 1280 | 9863.28ms | 650573 |
| Jsonifier (two-stage) | 3(Loss) | true | 1310.49 | 473437 | 1.21688 | 2.00214 | 1.06212e+10 | 320 | 6835.29ms | 650573 |
| simdjson (ondemand) | 4(Loss) | true | 1088.97 | 569743 | 2.31838 | 1.90057 | 5.58315e+10 | 320 | 7131.74ms | 650573 |
| simdjson (reflection) | 5(Loss) | true | 997.201 | 622176 | 1.60747 | 1.2618 | 4.00103e+09 | 40 | 7986.72ms | 650573 |

----
### Mesh Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Mesh%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Mesh%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Glaze | 1(Win) | true | 2668.36 | 381050 | 0.883018 | 0.171023 | 9.05716e+08 | 80 | 5334.53ms | 1066167 |
| Jsonifier (two-stage) DID NOT CONVERGE | -(Loss) | false | 2355.04 | 431744 | 0.396508 | 5.83539 | 4.68895e+08 | 160 | 6191.91ms | 1066167 |
| Jsonifier DID NOT CONVERGE | -(Loss) | false | 2169.11 | 468754 | 3.04182 | 3.01029 | 3.25295e+10 | 160 | 5108.68ms | 1066167 |
| simdjson (ondemand) | 4(Loss) | true | 1898.43 | 535587 | 0.825353 | 1.13801 | 1.2506e+10 | 640 | 6852.86ms | 1066167 |
| simdjson (reflection) | 5(Loss) | true | 1441.38 | 705417 | 1.96903 | 0.3947 | 5.78788e+09 | 30 | 8955.72ms | 1066167 |

----
### Mesh Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Mesh%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Mesh%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3126.34 | 325229 | 0.631499 | 0.0203385 | 1.68726e+08 | 40 | 8634.97ms | 1066167 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 2500.12 | 406692 | 1.17275 | 4.09248 | 1.45588e+10 | 640 | 5044.88ms | 1066167 |
| Jsonifier (two-stage) | 3(Loss) | true | 2404.74 | 422821 | 0.311864 | 2.1567 | 2.78204e+08 | 160 | 5949.54ms | 1066167 |
| simdjson (ondemand) DID NOT CONVERGE | -(Loss) | false | 2010.83 | 505650 | 0.736949 | 3.74871 | 8.88698e+09 | 640 | 7022.81ms | 1066167 |
| simdjson (reflection) | 5(Loss) | true | 1500.31 | 677711 | 0.549255 | 1.13051 | 8.86782e+09 | 640 | 8668.47ms | 1066167 |

----
### Semantic Scholar Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Semantic%20Scholar%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Semantic%20Scholar%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 975.357 | 8.39742e+06 | 0.7303 | 4.05017 | 1.12828e+11 | 30 | 6810.98ms | 8588350 |
| Jsonifier (two-stage) STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 815.207 | 1.00471e+07 | 1.40773 | 9.77419 | 8.00174e+11 | 40 | 7322.44ms | 8588350 |
| Glaze STATISTICAL TIE | 2(Tie) | true | 811.443 | 1.00937e+07 | 0.88868 | 0.710887 | 2.41388e+11 | 30 | 7315.81ms | 8588350 |
| simdjson (reflection) DID NOT CONVERGE | -(Loss) | false | 728.453 | 1.12437e+07 | 1.87884 | 7.1484 | 1.33881e+12 | 30 | 8242.47ms | 8588350 |
| simdjson (ondemand) DID NOT CONVERGE | -(Loss) | false | 657.984 | 1.24479e+07 | 1.78959 | 19.4734 | 1.98498e+12 | 40 | 8686.44ms | 8588350 |

----
### Semantic Scholar Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Semantic%20Scholar%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Semantic%20Scholar%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 1142.34 | 7.16993e+06 | 2.94992 | 11.4809 | 1.78941e+12 | 40 | 6741.25ms | 8588350 |
| Glaze STATISTICAL TIE | 1(Tie) | true | 1117.28 | 7.33074e+06 | 1.31893 | 0.701334 | 2.80452e+11 | 30 | 6724.37ms | 8588350 |
| Jsonifier (two-stage) STATISTICAL TIE | 1(Tie) | true | 1082.25 | 7.56799e+06 | 1.85866 | 1.85663 | 7.91441e+11 | 40 | 7156.51ms | 8588350 |
| simdjson (ondemand) | 4(Loss) | true | 947.652 | 8.64293e+06 | 1.79127 | 1.86754 | 9.58748e+11 | 40 | 7974.95ms | 8588350 |
| simdjson (reflection) | 5(Loss) | true | 861.175 | 9.51084e+06 | 1.47974 | 2.24047 | 7.92265e+11 | 40 | 8079.59ms | 8588350 |

----
### Semantic Scholar Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Semantic%20Scholar%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Semantic%20Scholar%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (reflection) | 1(Win) | true | 4888.91 | 1.67536e+06 | 2.28812 | 1.01022 | 1.17561e+11 | 80 | 5554.05ms | 8588566 |
| Jsonifier | 2(Loss) | true | 4169.5 | 1.96443e+06 | 0.804938 | 1.27584 | 4.00054e+10 | 160 | 6340.37ms | 8588566 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 2508.07 | 3.26573e+06 | 1.04105 | 4.41449 | 9.24683e+10 | 80 | 5054.5ms | 8588562 |

----
### Semantic Scholar Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Semantic%20Scholar%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Semantic%20Scholar%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (reflection) | 1(Win) | true | 4825.01 | 1.69755e+06 | 1.40873 | 0.831863 | 9.15002e+10 | 160 | 5289.27ms | 8588566 |
| Jsonifier DID NOT CONVERGE | -(Loss) | false | 4164.61 | 1.96674e+06 | 1.75436 | 3.05981 | 4.76204e+10 | 40 | 6200.99ms | 8588566 |
| Glaze | 3(Loss) | true | 2980.86 | 2.74776e+06 | 1.1807 | 1.15828 | 3.15761e+10 | 30 | 8843.76ms | 8588562 |

----
### Semantic Scholar Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Semantic%20Scholar%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Semantic%20Scholar%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1081.22 | 9.15366e+06 | 1.73179 | 0.625966 | 7.53875e+11 | 30 | 6913.92ms | 10377903 |
| Glaze | 2(Loss) | true | 956.349 | 1.03489e+07 | 1.15894 | 0.995729 | 5.75395e+11 | 40 | 7695.56ms | 10377903 |
| Jsonifier (two-stage) DID NOT CONVERGE | -(Loss) | false | 925.228 | 1.0697e+07 | 0.92651 | 28.8302 | 3.929e+11 | 40 | 8325.24ms | 10377903 |
| simdjson (reflection) STATISTICAL TIE | 4(Tie) | true | 855.603 | 1.15674e+07 | 1.01541 | 1.81853 | 4.13883e+11 | 30 | 8173.01ms | 10377903 |
| simdjson (ondemand) STATISTICAL TIE | 4(Tie) | true | 831.331 | 1.19052e+07 | 1.25004 | 1.4538 | 8.85895e+11 | 40 | 8512.45ms | 10377903 |

----
### Semantic Scholar Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Semantic%20Scholar%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Semantic%20Scholar%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1540.93 | 6.42284e+06 | 1.56341 | 2.13472 | 3.02495e+11 | 30 | 6283.99ms | 10377903 |
| Glaze | 2(Loss) | true | 1281.55 | 7.72278e+06 | 1.46435 | 0.869359 | 5.11558e+11 | 40 | 7130.97ms | 10377903 |
| Jsonifier (two-stage) | 3(Loss) | true | 1195.04 | 8.28184e+06 | 1.80611 | 2.06949 | 8.94959e+11 | 40 | 7681.14ms | 10377903 |
| simdjson (reflection) STATISTICAL TIE | 4(Tie) | true | 1051.25 | 9.41466e+06 | 1.26069 | 0.930126 | 5.63488e+11 | 40 | 8499.17ms | 10377903 |
| simdjson (ondemand) STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 1014.06 | 9.75995e+06 | 2.63704 | 15.3832 | 2.64965e+12 | 40 | 8237.22ms | 10377903 |

----
### Semantic Scholar Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Semantic%20Scholar%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Semantic%20Scholar%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 2844.93 | 3.71373e+06 | 1.96817 | 3.74765 | 4.27401e+11 | 80 | 5503.66ms | 11078530 |
| Glaze STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 2775.68 | 3.80638e+06 | 1.72748 | 7.6268 | 1.29709e+11 | 30 | 6126.63ms | 11078526 |
| simdjson (reflection) DID NOT CONVERGE | -(Loss) | false | 270.493 | 3.90595e+07 | 2.5251 | 18.6773 | 2.91831e+13 | 30 | 10247.7ms | 11078530 |

----
### Semantic Scholar Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Semantic%20Scholar%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Semantic%20Scholar%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 5970.48 | 1.76959e+06 | 0.942393 | 4.9878 | 8.34317e+09 | 30 | 6153.58ms | 11078530 |
| Glaze | 2(Loss) | true | 3122.59 | 3.38351e+06 | 1.10393 | 1.50733 | 1.11611e+11 | 80 | 5119.94ms | 11078526 |
| simdjson (reflection) DID NOT CONVERGE | -(Loss) | false | 295.292 | 3.57791e+07 | 1.49864 | 7.71816 | 8.62531e+12 | 30 | 10195.6ms | 11078530 |

----
### Semantic Scholar Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Semantic%20Scholar%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Semantic%20Scholar%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3236.67 | 2.53053e+06 | 1.54001 | 0.801161 | 4.55608e+10 | 30 | 7938.58ms | 8588350 |
| Jsonifier (two-stage) | 2(Loss) | true | 2842.18 | 2.88176e+06 | 0.895012 | 1.18653 | 5.32186e+10 | 80 | 9512.79ms | 8588350 |
| simdjson (ondemand) STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 2274.35 | 3.60125e+06 | 3.19889 | 9.38039 | 5.30842e+11 | 40 | 5106.57ms | 8588350 |
| simdjson (reflection) STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 2103.02 | 3.89463e+06 | 3.75465 | 3.68178 | 6.41495e+11 | 30 | 5209.56ms | 8588350 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 1972.63 | 4.15207e+06 | 0.612641 | 2.68699 | 5.17645e+10 | 80 | 6181.19ms | 8588350 |

----
### Semantic Scholar Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Semantic%20Scholar%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Semantic%20Scholar%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 3961.22 | 2.06767e+06 | 1.39193 | 7.11194 | 2.48495e+10 | 30 | 8063.96ms | 8588350 |
| Jsonifier (two-stage) DID NOT CONVERGE | -(Loss) | false | 2983.83 | 2.74496e+06 | 1.2223 | 3.4092 | 4.50283e+10 | 40 | 8980.14ms | 8588350 |
| simdjson (ondemand) STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 2545.91 | 3.21711e+06 | 1.99818 | 4.20907 | 1.65296e+11 | 40 | 5130.27ms | 8588350 |
| simdjson (reflection) STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 2405.81 | 3.40447e+06 | 6.0239 | 5.72508 | 1.26176e+12 | 30 | 5372.32ms | 8588350 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 2204.31 | 3.71567e+06 | 1.1014 | 4.37623 | 1.33984e+11 | 80 | 6223.65ms | 8588350 |

----
### Semantic Scholar Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Semantic%20Scholar%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Semantic%20Scholar%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3497.83 | 2.82951e+06 | 2.3723 | 1.48936 | 1.35171e+11 | 30 | 9638.71ms | 10377903 |
| Jsonifier (two-stage) STATISTICAL TIE | 2(Tie) | true | 2744.26 | 3.60648e+06 | 2.08312 | 0.685935 | 4.51528e+11 | 80 | 5184.5ms | 10377903 |
| simdjson (ondemand) STATISTICAL TIE | 2(Tie) | true | 2735.56 | 3.61796e+06 | 2.01948 | 2.23949 | 2.13534e+11 | 40 | 5855.24ms | 10377903 |
| simdjson (reflection) STATISTICAL TIE | 4(Tie) | true | 2479.95 | 3.99087e+06 | 2.04464 | 1.31337 | 2.66335e+11 | 40 | 6701.55ms | 10377903 |
| Glaze STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 2431.59 | 4.07023e+06 | 1.06996 | 7.7977 | 5.68975e+10 | 30 | 6824.14ms | 10377903 |

----
### Semantic Scholar Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Semantic%20Scholar%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Semantic%20Scholar%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3835.66 | 2.58029e+06 | 1.34658 | 1.12639 | 4.82904e+10 | 40 | 9275.8ms | 10377903 |
| simdjson (ondemand) STATISTICAL TIE | 2(Tie) | true | 3259.67 | 3.03624e+06 | 0.437567 | 2.00805 | 7.06029e+09 | 40 | 5430.64ms | 10377903 |
| Jsonifier (two-stage) STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 3121.96 | 3.17017e+06 | 2.72736 | 3.25666 | 5.98052e+11 | 80 | 5087.23ms | 10377903 |
| simdjson (reflection) | 4(Loss) | true | 2719 | 3.63999e+06 | 3.08557 | 0.463266 | 3.78435e+11 | 30 | 6156.49ms | 10377903 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 2377.51 | 4.16281e+06 | 0.598525 | 4.52566 | 4.96625e+10 | 80 | 6968.12ms | 10377903 |

----
### Twitter Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Twitter%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Twitter%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 1446.01 | 307935 | 2.05612 | 6.77399 | 1.28282e+10 | 320 | 9141.88ms | 466906 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 1244.76 | 357722 | 2.28524 | 8.84668 | 2.67309e+09 | 40 | 5164.88ms | 466906 |
| simdjson (ondemand) | 3(Loss) | true | 1098.64 | 405299 | 0.685208 | 0.812939 | 3.085e+08 | 40 | 6058.14ms | 466906 |
| simdjson (reflection) | 4(Loss) | true | 953.845 | 466822 | 1.75282 | 1.59338 | 5.35634e+09 | 80 | 5707.45ms | 466906 |
| Jsonifier (two-stage) | 5(Loss) | true | 878.42 | 506906 | 2.56164 | 0.881633 | 5.3956e+10 | 320 | 6199.64ms | 466906 |

----
### Twitter Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Twitter%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Twitter%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1835.13 | 242640 | 1.24016 | 1.08802 | 1.15902e+10 | 1280 | 8411.27ms | 466906 |
| Jsonifier (two-stage) STATISTICAL TIE | 2(Tie) | true | 1491.3 | 298584 | 1.28142 | 2.17628 | 9.36902e+09 | 640 | 9383.59ms | 466906 |
| Glaze STATISTICAL TIE | 2(Tie) | true | 1461.23 | 304726 | 0.875519 | 0.056476 | 9.11088e+09 | 1280 | 8558.92ms | 466906 |
| simdjson (ondemand) | 4(Loss) | true | 1307.15 | 340646 | 0.821288 | 1.74462 | 3.13082e+08 | 40 | 5693.85ms | 466906 |
| simdjson (reflection) | 5(Loss) | true | 1245.19 | 357598 | 1.33344 | 1.91644 | 6.8212e+08 | 30 | 6146.95ms | 466906 |

----
### Twitter Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Twitter%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Twitter%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 12564.6 | 36125.8 | 0.775595 | 1.95356 | 1.00488e+08 | 1280 | 3872.31ms | 475954 |
| simdjson (reflection) | 2(Loss) | true | 9801.62 | 46309.2 | 1.08891 | 2.16339 | 3.25486e+08 | 1280 | 5078.3ms | 475954 |
| Glaze | 3(Loss) | true | 3004.5 | 151075 | 1.28074 | 0.752265 | 1.198e+09 | 320 | 7626.87ms | 475954 |

----
### Twitter Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Twitter%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Twitter%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 13109.6 | 34624 | 1.42582 | 5.31439 | 1.94974e+07 | 80 | 3719.06ms | 475954 |
| simdjson (reflection) | 2(Loss) | true | 11090.3 | 40928 | 3.46584 | 0.402973 | 8.04856e+07 | 40 | 4524.38ms | 475954 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 3659.96 | 124019 | 0.558628 | 3.85632 | 1.53594e+08 | 320 | 6788.4ms | 475954 |

----
### Twitter Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Twitter%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Twitter%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 1752.77 | 343604 | 1.44726 | 5.78173 | 1.58267e+10 | 640 | 8895.56ms | 631514 |
| Jsonifier (two-stage) STATISTICAL TIE | 1(Tie) | true | 1661.64 | 362448 | 2.36219 | 0.990402 | 5.86421e+09 | 80 | 9133.13ms | 631514 |
| Glaze | 3(Loss) | true | 1502.83 | 400749 | 1.11461 | 0.437893 | 7.9809e+08 | 40 | 5858.44ms | 631514 |
| simdjson (ondemand) DID NOT CONVERGE | -(Loss) | false | 1092.25 | 551395 | 1.68449 | 8.06314 | 2.76065e+10 | 320 | 7590.91ms | 631514 |
| simdjson (reflection) | 5(Loss) | true | 983.166 | 612570 | 2.46704 | 1.57851 | 7.30828e+10 | 320 | 8210.41ms | 631514 |

----
### Twitter Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Twitter%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Twitter%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2523.38 | 238671 | 1.5638 | 0.261796 | 4.45773e+09 | 320 | 7769.63ms | 631514 |
| Jsonifier (two-stage) | 2(Loss) | true | 2179.37 | 276346 | 0.98257 | 0.388264 | 2.94912e+08 | 40 | 5015.52ms | 631514 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 1774.24 | 339446 | 1.01578 | 3.02086 | 3.80445e+09 | 320 | 5065.64ms | 631514 |
| simdjson (reflection) STATISTICAL TIE | 4(Tie) | true | 1206.59 | 499141 | 3.67819 | 0.847662 | 5.39304e+10 | 160 | 6654.86ms | 631514 |
| simdjson (ondemand) STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 1167.79 | 515723 | 1.32499 | 8.98034 | 2.9884e+10 | 640 | 7543.5ms | 631514 |

----
### Twitter Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Twitter%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Twitter%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7871.17 | 86795.1 | 1.34776 | 0.629572 | 3.50312e+09 | 2560 | 8459.91ms | 716365 |
| Glaze | 2(Loss) | true | 3532.58 | 193394 | 0.18778 | 1.67254 | 8.4404e+07 | 640 | 5559.37ms | 716365 |
| simdjson (reflection) | 3(Loss) | true | 375.356 | 1.82008e+06 | 1.85091 | 2.23543 | 3.40466e+10 | 30 | 6512.84ms | 716365 |

----
### Twitter Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Twitter%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Twitter%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 8813.89 | 77511.6 | 1.08638 | 0.503697 | 4.53811e+08 | 640 | 8059.13ms | 716365 |
| Glaze | 2(Loss) | true | 3665.37 | 186387 | 0.617197 | 0.462244 | 8.46955e+08 | 640 | 5102.59ms | 716365 |
| simdjson (reflection) | 3(Loss) | true | 392.698 | 1.73971e+06 | 0.723701 | 0.142818 | 6.34058e+09 | 40 | 5918.22ms | 716365 |

----
### Twitter Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Twitter%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Twitter%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 4819.59 | 92388.8 | 1.36721 | 3.17426 | 2.04229e+09 | 1280 | 9450.58ms | 466906 |
| Jsonifier (two-stage) DID NOT CONVERGE | -(Loss) | false | 4044.64 | 110090 | 1.36835 | 2.54175 | 1.45235e+09 | 640 | 5493.28ms | 466906 |
| simdjson (ondemand) STATISTICAL TIE | 3(Tie) | true | 3375 | 131934 | 1.63059 | 1.34635 | 1.38844e+08 | 30 | 7247.78ms | 466906 |
| simdjson (reflection) STATISTICAL TIE | 3(Tie) | true | 3336.03 | 133475 | 0.430264 | 0.96942 | 4.22163e+08 | 1280 | 7656.21ms | 466906 |
| Glaze | 5(Loss) | true | 1662.32 | 267864 | 0.577335 | 0.115895 | 3.06122e+09 | 1280 | 6752.24ms | 466906 |

----
### Twitter Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Twitter%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Twitter%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 5528.17 | 80546.8 | 0.235434 | 0.827133 | 1.75851e+08 | 4890 | 9217.92ms | 466906 |
| Jsonifier (two-stage) | 2(Loss) | true | 4341.04 | 102574 | 1.46682 | 1.41102 | 1.44879e+09 | 640 | 5756.24ms | 466906 |
| simdjson (ondemand) | 3(Loss) | true | 3580.93 | 124346 | 0.168766 | 0.517787 | 1.40924e+07 | 320 | 7228.07ms | 466906 |
| simdjson (reflection) | 4(Loss) | true | 3362.06 | 132442 | 1.07793 | 0.20337 | 8.15253e+07 | 40 | 7970.65ms | 466906 |
| Glaze | 5(Loss) | true | 1611 | 276397 | 3.30306 | 0.0749243 | 3.33396e+09 | 40 | 7045.87ms | 466906 |

----
### Twitter Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Twitter%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Twitter%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4497.81 | 133900 | 1.10148 | 1.22455 | 2.78436e+09 | 1280 | 6857.51ms | 631514 |
| Jsonifier (two-stage) DID NOT CONVERGE | -(Loss) | false | 4226.22 | 142505 | 0.559079 | 2.71 | 1.62498e+09 | 2560 | 7588.49ms | 631514 |
| simdjson (ondemand) DID NOT CONVERGE | -(Loss) | false | 3725.91 | 161641 | 0.504705 | 2.63353 | 2.12974e+08 | 320 | 9321.43ms | 631514 |
| simdjson (reflection) | 4(Loss) | true | 3104.02 | 194026 | 4.05912 | 1.2942 | 4.96217e+09 | 80 | 9667.06ms | 631514 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 1827.9 | 329481 | 0.619397 | 6.10295 | 5.331e+09 | 1280 | 8595.01ms | 631514 |

----
### Twitter Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Twitter%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Twitter%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4591.64 | 131164 | 1.11628 | 1.60269 | 2.744e+09 | 1280 | 6051.48ms | 631514 |
| simdjson (ondemand) DID NOT CONVERGE | -(Loss) | false | 3637.09 | 165588 | 0.513457 | 3.4696 | 9.25287e+08 | 1280 | 9046.93ms | 631514 |
| simdjson (reflection) DID NOT CONVERGE | -(Loss) | false | 3574.21 | 168501 | 0.660079 | 2.94463 | 1.58346e+09 | 1280 | 9459.86ms | 631514 |
| Jsonifier (two-stage) | 4(Loss) | true | 3404.98 | 176876 | 1.56924 | 0.00520167 | 9.86108e+09 | 1280 | 8284.34ms | 631514 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 1602.45 | 375837 | 1.55634 | 3.02768 | 2.1897e+10 | 640 | 8976.91ms | 631514 |

----
### Update Center Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Update%20Center%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Update%20Center%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 846.867 | 600176 | 0.479501 | 2.68659 | 6.6256e+08 | 80 | 8381.5ms | 532959 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 728.634 | 697565 | 1.45693 | 3.71298 | 1.65259e+10 | 160 | 9515.44ms | 532959 |
| simdjson (ondemand) STATISTICAL TIE | 3(Tie) | true | 628.17 | 809126 | 0.860268 | 0.566799 | 1.93803e+09 | 40 | 5427.54ms | 532959 |
| Jsonifier (two-stage) STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 614.151 | 827597 | 6.00702 | 4.99854 | 7.41441e+10 | 30 | 5116.26ms | 532959 |
| simdjson (reflection) | 5(Loss) | true | 549.176 | 925513 | 1.73929 | 0.217266 | 8.29196e+10 | 320 | 5725.64ms | 532959 |

----
### Update Center Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Update%20Center%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Update%20Center%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1186.09 | 428524 | 1.30092 | 2.26132 | 9.94493e+09 | 320 | 8499.82ms | 532959 |
| Glaze STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 915.028 | 555469 | 2.31023 | 2.95285 | 6.58701e+09 | 40 | 9966.4ms | 532959 |
| Jsonifier (two-stage) STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 906.091 | 560947 | 4.29487 | 3.125 | 1.74127e+10 | 30 | 9350.68ms | 532959 |
| simdjson (ondemand) DID NOT CONVERGE | -(Loss) | false | 796.697 | 637970 | 0.717986 | 3.54 | 6.71403e+09 | 320 | 5612.56ms | 532959 |
| simdjson (reflection) DID NOT CONVERGE | -(Loss) | false | 747.212 | 680221 | 1.05281 | 4.55721 | 4.10291e+09 | 80 | 5392.63ms | 532959 |

----
### Update Center Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Update%20Center%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Update%20Center%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 9147.19 | 58984.2 | 0.655266 | 1.24898 | 7.30491e+08 | 4890 | 6148.41ms | 565748 |
| simdjson (reflection) DID NOT CONVERGE | -(Loss) | false | 7592.62 | 71061 | 0.994348 | 5.9308 | 6.39072e+08 | 1280 | 7951.91ms | 565748 |
| Glaze | 3(Loss) | true | 1864.6 | 289360 | 2.10435 | 1.36398 | 4.74596e+10 | 1280 | 6315.39ms | 565748 |

----
### Update Center Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Update%20Center%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Update%20Center%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 8787.06 | 61401.6 | 2.9261 | 4.2515 | 1.29121e+08 | 40 | 6776.05ms | 565748 |
| simdjson (reflection) | 2(Loss) | true | 7156.91 | 75387.2 | 0.939493 | 0.590011 | 2.45296e+09 | 4890 | 8396.02ms | 565748 |
| Glaze | 3(Loss) | true | 2807.78 | 192159 | 0.421159 | 0.298507 | 1.67669e+09 | 2560 | 10185.5ms | 565748 |

----
### Update Center Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Update%20Center%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Update%20Center%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 980.434 | 685549 | 1.27665 | 0.429143 | 3.06394e+09 | 40 | 9117.38ms | 704785 |
| Glaze STATISTICAL TIE | 2(Tie) | true | 816.693 | 822996 | 0.975043 | 0.807333 | 2.0606e+10 | 320 | 5590.47ms | 704785 |
| Jsonifier (two-stage) STATISTICAL TIE | 2(Tie) | true | 803.367 | 836648 | 1.9707 | 1.56601 | 4.34957e+10 | 160 | 5218.7ms | 704785 |
| simdjson (reflection) STATISTICAL TIE | 4(Tie) | true | 672.772 | 999054 | 4.05601 | 0.555347 | 2.62722e+11 | 160 | 6375.67ms | 704785 |
| simdjson (ondemand) STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 635.527 | 1.0576e+06 | 2.45518 | 2.66876 | 5.39387e+10 | 80 | 6144.62ms | 704785 |

----
### Update Center Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Update%20Center%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Update%20Center%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 1250.47 | 537506 | 3.02748 | 2.5873 | 7.94422e+09 | 30 | 9558.48ms | 704785 |
| Jsonifier (two-stage) STATISTICAL TIE | 1(Tie) | true | 1187.79 | 565870 | 1.45212 | 1.98242 | 1.08034e+10 | 160 | 5384.47ms | 704785 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 1103.38 | 609158 | 0.949543 | 6.74736 | 1.07063e+10 | 320 | 5239.82ms | 704785 |
| simdjson (reflection) DID NOT CONVERGE | -(Loss) | false | 988.453 | 679987 | 1.76665 | 5.73163 | 5.77246e+09 | 40 | 6016ms | 704785 |
| simdjson (ondemand) | 5(Loss) | true | 935.218 | 718694 | 0.747414 | 0.607542 | 9.23338e+09 | 320 | 5872.6ms | 704785 |

----
### Update Center Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Update%20Center%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Update%20Center%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 2561.78 | 306992 | 2.38035 | 3.04736 | 3.41754e+10 | 640 | 6696.66ms | 824646 |
| Glaze STATISTICAL TIE | 1(Tie) | true | 2481.14 | 316969 | 0.695202 | 0.62783 | 6.21534e+09 | 1280 | 8296.79ms | 824646 |
| simdjson (reflection) | 3(Loss) | true | 290.552 | 2.70672e+06 | 2.27515 | 0.478752 | 6.06776e+11 | 160 | 8723.83ms | 824646 |

----
### Update Center Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Update%20Center%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Update%20Center%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3423.42 | 229725 | 1.75247 | 1.15686 | 2.59321e+09 | 160 | 5890.14ms | 824646 |
| Glaze | 2(Loss) | true | 3238.76 | 242822 | 0.566044 | 2.15339 | 7.5568e+07 | 40 | 7480.69ms | 824646 |
| simdjson (reflection) DID NOT CONVERGE | -(Loss) | false | 339.817 | 2.31432e+06 | 1.40795 | 4.9863 | 3.18525e+10 | 30 | 8219.22ms | 824646 |

----
### Update Center Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Update%20Center%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Update%20Center%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 2396.8 | 212062 | 2.12805 | 0.344869 | 6.10956e+08 | 30 | 6055.59ms | 532959 |
| simdjson (reflection) | 2(Loss) | true | 2284.79 | 222458 | 0.958752 | 1.02403 | 1.81956e+08 | 40 | 6982.24ms | 532959 |
| simdjson (ondemand) STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 1833.43 | 277224 | 0.695967 | 3.35792 | 2.38242e+09 | 640 | 7770.65ms | 532959 |
| Jsonifier STATISTICAL TIE | 3(Tie) | true | 1822.61 | 278869 | 2.148 | 0.553846 | 1.07644e+09 | 30 | 7325.17ms | 532959 |
| Glaze | 5(Loss) | true | 1562.39 | 325316 | 0.859642 | 0.351158 | 2.50263e+09 | 320 | 8918.78ms | 532959 |

----
### Update Center Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Update%20Center%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Update%20Center%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) DID NOT CONVERGE | -(Win) | false | 2962.94 | 171542 | 1.30963 | 5.33379 | 1.61506e+09 | 320 | 5436.95ms | 532959 |
| simdjson (reflection) | 2(Loss) | true | 2190.45 | 232038 | 3.62347 | 1.16448 | 2.82767e+09 | 40 | 6228.37ms | 532959 |
| Jsonifier | 3(Loss) | true | 1987.92 | 255679 | 0.44682 | 2.30884 | 1.67058e+09 | 1280 | 7165.5ms | 532959 |
| simdjson (ondemand) | 4(Loss) | true | 1888.83 | 269092 | 2.29687 | 0.70326 | 1.22243e+10 | 320 | 7685.72ms | 532959 |
| Glaze | 5(Loss) | true | 1709.4 | 297337 | 0.457218 | 0.908674 | 2.36568e+09 | 1280 | 8713.46ms | 532959 |

----
### Update Center Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Update%20Center%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Update%20Center%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 2384.34 | 281895 | 1.659 | 0.154338 | 6.99873e+09 | 320 | 8019.91ms | 704785 |
| simdjson (reflection) | 2(Loss) | true | 2229.77 | 301437 | 0.656298 | 0.951927 | 5.00962e+09 | 1280 | 7768.22ms | 704785 |
| simdjson (ondemand) STATISTICAL TIE | 3(Tie) | true | 2161.04 | 311024 | 0.585449 | 0.692164 | 4.24402e+09 | 1280 | 7966.57ms | 704785 |
| Jsonifier STATISTICAL TIE | 3(Tie) | true | 2019.29 | 332858 | 3.21719 | 0.65771 | 4.58702e+09 | 40 | 8091.04ms | 704785 |
| Glaze | 5(Loss) | true | 1441.67 | 466219 | 2.30734 | 0.733932 | 1.8515e+10 | 160 | 5403.89ms | 704785 |

----
### Update Center Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Update%20Center%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Update%20Center%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 3125.63 | 215040 | 1.25523 | 0.351932 | 2.91437e+08 | 40 | 7093.97ms | 704785 |
| simdjson (reflection) | 2(Loss) | true | 2601.72 | 258342 | 1.46219 | 1.31011 | 5.7077e+08 | 40 | 7465.4ms | 704785 |
| simdjson (ondemand) | 3(Loss) | true | 2428.85 | 276730 | 0.878532 | 0.779052 | 3.78276e+09 | 640 | 7765.21ms | 704785 |
| Jsonifier | 4(Loss) | true | 2062.18 | 325934 | 1.80633 | 1.6005 | 1.10918e+10 | 320 | 8256.82ms | 704785 |
| Glaze | 5(Loss) | true | 1753.73 | 383260 | 1.17811 | 1.08133 | 6.52393e+09 | 320 | 5001.14ms | 704785 |

----
### Apache Builds Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1373.73 | 1827.2 | 2.3479 | 0.175439 | 147238 | 80 | 218.474ms | 2632 |
| Jsonifier (two-stage) | 2(Loss) | true | 1194.82 | 2100.8 | 1.20363 | 0.530303 | 102300 | 160 | 243.564ms | 2632 |
| Glaze | 3(Loss) | true | 989.151 | 2537.6 | 0.909386 | 0.506971 | 340818 | 640 | 321.397ms | 2632 |
| simdjson (reflection) | 4(Loss) | true | 843.721 | 2975 | 1.34219 | 0.00672314 | 4.08173e+06 | 2560 | 306.926ms | 2632 |
| simdjson (ondemand) | 5(Loss) | true | 756.41 | 3318.4 | 2.86995 | 0.336377 | 2.90239e+06 | 320 | 353.269ms | 2632 |

----
### Apache Builds Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 1819.68 | 1379.4 | 1.23415 | 3.06336 | 741923 | 2560 | 188.827ms | 2632 |
| Jsonifier (two-stage) DID NOT CONVERGE | -(Loss) | false | 1513.91 | 1658 | 1.20954 | 2.88191 | 257390 | 640 | 240.807ms | 2632 |
| Glaze | 3(Loss) | true | 1427.96 | 1757.8 | 1.34755 | 2.43117 | 718188 | 1280 | 225.415ms | 2632 |
| simdjson (reflection) DID NOT CONVERGE | -(Loss) | false | 1134.34 | 2212.8 | 1.5053 | 2.74889 | 177522 | 160 | 263.919ms | 2632 |
| simdjson (ondemand) | 5(Loss) | true | 1063.7 | 2359.75 | 0.872692 | 0.365031 | 2.07379e+06 | 4890 | 288.344ms | 2632 |

----
### Apache Builds Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (reflection) STATISTICAL TIE | 1(Tie) | true | 6421.26 | 390.9 | 4.06746 | 0.747423 | 647168 | 2560 | 41.7272ms | 2632 |
| Jsonifier STATISTICAL TIE | 1(Tie) | true | 6311.47 | 397.7 | 4.29141 | 1.76561 | 745678 | 2560 | 37.9901ms | 2632 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 2390.32 | 1050.1 | 12.1738 | 7.05435 | 4.18365e+07 | 2560 | 133.516ms | 2632 |

----
### Apache Builds Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (reflection) DID NOT CONVERGE | -(Win) | false | 7151.2 | 351 | 5.39169 | 1.73572 | 458431 | 1280 | 40.0609ms | 2632 |
| Jsonifier DID NOT CONVERGE | -(Loss) | false | 6342.1 | 395.779 | 2.37052 | 9.30817 | 430430 | 4890 | 36.2529ms | 2632 |
| Glaze | 3(Loss) | true | 3717.52 | 675.2 | 2.76812 | 1.93237 | 223571 | 640 | 73.6612ms | 2632 |

----
### Apache Builds Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1472.1 | 2183.2 | 1.0648 | 0.474106 | 172930 | 320 | 236.405ms | 3370 |
| Jsonifier (two-stage) STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 1308.16 | 2456.8 | 2.32193 | 4.44928 | 4.1653e+06 | 1280 | 267.885ms | 3370 |
| Glaze STATISTICAL TIE | 2(Tie) | true | 1207.14 | 2662.4 | 3.37524 | 2.29508 | 242257 | 30 | 321.211ms | 3370 |
| simdjson (reflection) | 4(Loss) | true | 1074.01 | 2992.4 | 2.99543 | 0.12045 | 5.14208e+06 | 640 | 307.807ms | 3370 |
| simdjson (ondemand) | 5(Loss) | true | 900.374 | 3569.5 | 0.575781 | 2.05857 | 2.06556e+06 | 4890 | 395.179ms | 3370 |

----
### Apache Builds Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2032.56 | 1581.2 | 0.982922 | 0.304491 | 309187 | 1280 | 213.737ms | 3370 |
| Jsonifier (two-stage) | 2(Loss) | true | 1820.28 | 1765.6 | 1.42327 | 0.409463 | 202072 | 320 | 230.873ms | 3370 |
| Glaze | 3(Loss) | true | 1531.5 | 2098.52 | 2.31497 | 0.000925776 | 1.15405e+07 | 4890 | 249.463ms | 3370 |
| simdjson (reflection) STATISTICAL TIE | 4(Tie) | true | 1321.5 | 2432 | 3.83537 | 0 | 261014 | 30 | 287.754ms | 3370 |
| simdjson (ondemand) STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 1306.03 | 2460.8 | 2.2928 | 5.05464 | 254668 | 80 | 296.791ms | 3370 |

----
### Apache Builds Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 9672.15 | 359.2 | 7.5084 | 2.98165 | 232765 | 320 | 43.594ms | 3643 |
| Glaze | 2(Loss) | true | 3400.57 | 1032.6 | 0.378519 | 1.67587 | 39109.3 | 2560 | 118.324ms | 3682 |
| simdjson (reflection) DID NOT CONVERGE | -(Loss) | false | 288.711 | 12033.6 | 2.98459 | 5.10061 | 8.25542e+07 | 640 | 1285.01ms | 3643 |

----
### Apache Builds Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 11716.7 | 296.52 | 2.2124 | 0.447238 | 210448 | 4890 | 33.8281ms | 3643 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 3588.95 | 978.4 | 0.966851 | 2.89798 | 114541 | 1280 | 112.787ms | 3682 |
| simdjson (reflection) | 3(Loss) | true | 304.385 | 11413.9 | 0.811415 | 1.99848 | 4.19436e+07 | 4890 | 1112.25ms | 3643 |

----
### Apache Builds Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Apache%20Builds%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Apache%20Builds%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 2166.84 | 1158.4 | 1.15544 | 3.91506 | 229309 | 1280 | 133.022ms | 2632 |
| simdjson (reflection) DID NOT CONVERGE | -(Loss) | false | 1673.23 | 1500.14 | 0.507658 | 4.34617 | 283606 | 4890 | 162.249ms | 2632 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 1592.32 | 1576.36 | 0.963908 | 2.80163 | 1.129e+06 | 4890 | 179.453ms | 2632 |
| simdjson (ondemand) | 4(Loss) | true | 1235.92 | 2030.93 | 3.77103 | 0 | 175968 | 30 | 203.77ms | 2632 |
| Jsonifier (two-stage) DID NOT CONVERGE | -(Loss) | false | 764.52 | 3283.2 | 2.43209 | 2.6 | 255044 | 40 | 129.368ms | 2632 |

----
### Apache Builds Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Apache%20Builds%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Apache%20Builds%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 2954.41 | 849.6 | 3.39387 | 2.02952 | 133027 | 160 | 105.115ms | 2632 |
| Jsonifier STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 2080.28 | 1206.6 | 3.26348 | 2.88152 | 1.98472e+06 | 1280 | 132.767ms | 2632 |
| simdjson (reflection) STATISTICAL TIE | 2(Tie) | true | 1949.42 | 1287.6 | 1.00185 | 1.09925 | 212998 | 1280 | 159.91ms | 2632 |
| Glaze | 4(Loss) | true | 1853.07 | 1354.55 | 2.12504 | 0.27753 | 4.05167e+06 | 4890 | 147.125ms | 2632 |
| simdjson (ondemand) | 5(Loss) | true | 1702.03 | 1474.75 | 1.34823 | 1.239 | 1.93319e+06 | 4890 | 158.868ms | 2632 |

----
### Apache Builds Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Apache%20Builds%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Apache%20Builds%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 2505.82 | 1282.57 | 0.816938 | 2.37001 | 536842 | 4890 | 146.391ms | 3370 |
| Jsonifier | 2(Loss) | true | 2315.14 | 1388.2 | 2.5401 | 0.303468 | 1.59153e+06 | 1280 | 160.093ms | 3370 |
| simdjson (reflection) DID NOT CONVERGE | -(Loss) | false | 1917.25 | 1676.3 | 2.25908 | 3.26062 | 3.6712e+06 | 2560 | 186.665ms | 3370 |
| simdjson (ondemand) | 4(Loss) | true | 1749.72 | 1836.8 | 1.2569 | 1.62811 | 170558 | 320 | 206.78ms | 3370 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 1533.93 | 2095.2 | 1.02681 | 5.64744 | 296219 | 640 | 224.143ms | 3370 |

----
### Apache Builds Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Apache%20Builds%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Apache%20Builds%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 2894.35 | 1110.4 | 1.59983 | 1.31387 | 100985 | 320 | 143.383ms | 3370 |
| Jsonifier | 2(Loss) | true | 2475.26 | 1298.4 | 2.15665 | 2.34657 | 250916 | 320 | 146.533ms | 3370 |
| simdjson (ondemand) | 3(Loss) | true | 2182.45 | 1472.6 | 1.84967 | 1.80048 | 1.89931e+06 | 2560 | 176.654ms | 3370 |
| simdjson (reflection) | 4(Loss) | true | 2071.05 | 1551.81 | 1.34973 | 1.39724 | 2.14527e+06 | 4890 | 188.985ms | 3370 |
| Glaze | 5(Loss) | true | 1847.6 | 1739.49 | 1.06683 | 2.23281 | 1.68401e+06 | 4890 | 185.497ms | 3370 |

----
### Canada Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Canada%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Canada%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 594.127 | 7950.4 | 1.33203 | 0.404122 | 3.58886e+06 | 320 | 867.869ms | 4953 |
| Jsonifier (two-stage) | 2(Loss) | true | 545.436 | 8660.13 | 0.588456 | 0.629613 | 1.26995e+07 | 4890 | 920.395ms | 4953 |
| simdjson (reflection) STATISTICAL TIE | 3(Tie) | true | 449.314 | 10512.8 | 2.83991 | 0.98704 | 2.85231e+07 | 320 | 1029.84ms | 4953 |
| Glaze STATISTICAL TIE | 3(Tie) | true | 423.318 | 11158.4 | 2.23752 | 1.96795 | 1.99475e+07 | 320 | 1167.19ms | 4953 |
| simdjson (ondemand) | 5(Loss) | true | 417.337 | 11318.3 | 0.383541 | 1.92794 | 4.8242e+06 | 2560 | 1227.46ms | 4953 |

----
### Canada Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Canada%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Canada%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 667.168 | 7080 | 2.44543 | 3.15888 | 1.91848e+07 | 640 | 852.267ms | 4953 |
| Jsonifier (two-stage) STATISTICAL TIE | 1(Tie) | true | 645.249 | 7320.5 | 0.801392 | 0.934833 | 1.68298e+07 | 4890 | 879.498ms | 4953 |
| simdjson (reflection) | 3(Loss) | true | 635.432 | 7433.6 | 0.550833 | 0.300429 | 536522 | 320 | 951.742ms | 4953 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 478.324 | 9875.2 | 1.27698 | 5.27931 | 1.27219e+06 | 80 | 1220.4ms | 4953 |
| simdjson (ondemand) | 5(Loss) | true | 397.02 | 11897.5 | 0.998957 | 1.28358 | 3.61614e+07 | 2560 | 1334.85ms | 4953 |

----
### Canada Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Canada%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Canada%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (reflection) | 1(Win) | true | 1658.1 | 2663 | 2.11097 | 0.688143 | 4.04498e+06 | 1280 | 263.766ms | 4630 |
| Jsonifier STATISTICAL TIE | 2(Tie) | true | 1367.88 | 3228 | 2.21682 | 0.950713 | 6.55446e+06 | 1280 | 323.405ms | 4630 |
| Glaze STATISTICAL TIE | 2(Tie) | true | 1313.05 | 3362.8 | 2.14701 | 1.10643 | 6.67239e+06 | 1280 | 360.942ms | 4630 |

----
### Canada Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Canada%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Canada%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (reflection) | 1(Win) | true | 1929.86 | 2288 | 2.19255 | 1.85185 | 201326 | 80 | 266.537ms | 4630 |
| Jsonifier | 2(Loss) | true | 1429.3 | 3089.28 | 1.18725 | 1.59974 | 6.57818e+06 | 4890 | 346.299ms | 4630 |
| Glaze | 3(Loss) | true | 1344.67 | 3283.71 | 0.993337 | 0.0209953 | 5.20274e+06 | 4890 | 329.282ms | 4630 |

----
### Canada Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Canada%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Canada%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) DID NOT CONVERGE | -(Win) | false | 1257.23 | 9028.27 | 1.59091 | 3.90554 | 618901 | 30 | 1047.09ms | 11902 |
| Jsonifier DID NOT CONVERGE | -(Loss) | false | 1162.49 | 9764.07 | 0.78328 | 3.26282 | 2.86025e+07 | 4890 | 1003.51ms | 11902 |
| simdjson (reflection) | 3(Loss) | true | 1028.28 | 11038.5 | 1.4251 | 0.331371 | 6.33508e+07 | 2560 | 1077.49ms | 11902 |
| simdjson (ondemand) DID NOT CONVERGE | -(Loss) | false | 966.143 | 11748.4 | 0.202131 | 4.04143 | 721825 | 1280 | 1297.12ms | 11902 |
| Glaze | 5(Loss) | true | 857.562 | 13235.9 | 0.54918 | 1.44576 | 2.58373e+07 | 4890 | 1408.98ms | 11902 |

----
### Canada Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Canada%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Canada%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (reflection) STATISTICAL TIE | 1(Tie) | true | 1376.97 | 8243.2 | 2.50226 | 1.25786 | 1.27637e+06 | 30 | 1064.61ms | 11902 |
| Jsonifier (two-stage) STATISTICAL TIE | 1(Tie) | true | 1354.01 | 8383 | 1.29836 | 1.386 | 1.51636e+07 | 1280 | 1011.15ms | 11902 |
| Jsonifier STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 1300.01 | 8731.2 | 3.77154 | 2.51876 | 6.94008e+07 | 640 | 1008.05ms | 11902 |
| simdjson (ondemand) | 4(Loss) | true | 1098.16 | 10336 | 0.74561 | 0.798526 | 237568 | 40 | 1287.83ms | 11902 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 953.002 | 11910.4 | 2.2161 | 4.01006 | 2.22937e+07 | 320 | 1372.27ms | 11902 |

----
### Canada Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Canada%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Canada%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4697.36 | 3003.73 | 0.699866 | 0 | 13257.9 | 30 | 355.704ms | 14795 |
| Glaze | 2(Loss) | true | 2368.97 | 5956 | 1.3313 | 1.08941 | 1.60954e+07 | 2560 | 607.522ms | 14795 |
| simdjson (reflection) | 3(Loss) | true | 305.719 | 46152.2 | 0.767917 | 0.460157 | 3.21553e+08 | 2560 | 4662.71ms | 14795 |

----
### Canada Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Canada%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Canada%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4182.11 | 3373.8 | 1.44918 | 0.0651659 | 6.11961e+06 | 2560 | 355.198ms | 14795 |
| Glaze | 2(Loss) | true | 2878.1 | 4902.4 | 2.06986 | 0.087108 | 411869 | 40 | 520.76ms | 14795 |
| simdjson (reflection) | 3(Loss) | true | 299.613 | 47092.7 | 0.708721 | 0.809769 | 5.44713e+08 | 4890 | 4521.83ms | 14795 |

----
### Canada Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Canada%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Canada%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 8252.18 | 572.4 | 3.60829 | 0.59754 | 1.09205e+06 | 2560 | 62.0439ms | 4953 |
| Glaze | 2(Loss) | true | 6763.39 | 698.4 | 3.12462 | 1.57068 | 1.21911e+06 | 2560 | 74.1711ms | 4953 |
| Jsonifier (two-stage) | 3(Loss) | true | 4723.55 | 1000 | 0.591767 | 0.159744 | 5603.02 | 160 | 119.445ms | 4953 |
| simdjson (reflection) STATISTICAL TIE | 4(Tie) | true | 3907.63 | 1208.8 | 2.1193 | 0.0662252 | 210012 | 320 | 137.322ms | 4953 |
| simdjson (ondemand) STATISTICAL TIE | 4(Tie) | true | 3829.08 | 1233.6 | 1.35634 | 0 | 179170 | 640 | 137.575ms | 4953 |

----
### Canada Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Canada%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Canada%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 8154.29 | 579.272 | 2.12242 | 3.03664 | 739158 | 4890 | 61.024ms | 4953 |
| Glaze | 2(Loss) | true | 6983.37 | 676.4 | 3.16042 | 0.894988 | 1.16987e+06 | 2560 | 73.4431ms | 4953 |
| Jsonifier (two-stage) STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 4033.08 | 1171.2 | 5.1848 | 0.919118 | 147498 | 40 | 129.005ms | 4953 |
| simdjson (ondemand) STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 3726.09 | 1267.7 | 1.27156 | 4.22571 | 1.27061e+06 | 4890 | 135.205ms | 4953 |
| simdjson (reflection) | 5(Loss) | true | 3609.62 | 1308.6 | 1.01592 | 1.04356 | 226226 | 1280 | 170.183ms | 4953 |

----
### Canada Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Canada%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Canada%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 9144.06 | 1241.31 | 1.62459 | 0.996007 | 1.98864e+06 | 4890 | 125.272ms | 11902 |
| Glaze | 2(Loss) | true | 7713.12 | 1471.6 | 2.51635 | 1.7704 | 1.75523e+06 | 1280 | 161.135ms | 11902 |
| Jsonifier (two-stage) | 3(Loss) | true | 6274.3 | 1809.07 | 4.12335 | 0.473934 | 166928 | 30 | 219.259ms | 11902 |
| simdjson (ondemand) | 4(Loss) | true | 5338.46 | 2126.2 | 0.624875 | 0.458801 | 225946 | 1280 | 253.432ms | 11902 |
| simdjson (reflection) | 5(Loss) | true | 4561.74 | 2488.23 | 1.91618 | 0.63393 | 1.11163e+07 | 4890 | 252.327ms | 11902 |

----
### Canada Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Canada%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Canada%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 10556.8 | 1075.2 | 2.88514 | 2.43902 | 76984.1 | 80 | 130.232ms | 11902 |
| simdjson (reflection) STATISTICAL TIE | 2(Tie) | true | 5477.05 | 2072.4 | 0.376692 | 0.368074 | 78006.4 | 1280 | 226.052ms | 11902 |
| Jsonifier (two-stage) STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 5454.94 | 2080.8 | 4.72048 | 3.13243 | 3.08733e+06 | 320 | 212.214ms | 11902 |
| simdjson (ondemand) | 4(Loss) | true | 4706.68 | 2411.6 | 1.88358 | 1.84122 | 1.32056e+06 | 640 | 263.906ms | 11902 |
| Glaze | 5(Loss) | true | 2926.63 | 3878.4 | 1.34839 | 2.13483 | 109395 | 40 | 154.281ms | 11902 |

----
### CitmCatalog Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 988.922 | 3108.12 | 1.67308 | 1.40032 | 1.32233e+07 | 4890 | 316.247ms | 3223 |
| Jsonifier (two-stage) STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 788.612 | 3897.6 | 2.73744 | 4.04328 | 455349 | 40 | 393.912ms | 3223 |
| Glaze STATISTICAL TIE | 2(Tie) | true | 778.386 | 3948.8 | 0.670238 | 0.488599 | 56037.4 | 80 | 450.379ms | 3223 |
| simdjson (reflection) STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 750.413 | 4096 | 2.43449 | 4.34783 | 298302 | 30 | 654.192ms | 3223 |
| simdjson (ondemand) | 5(Loss) | true | 699.414 | 4394.67 | 2.27047 | 2.46212 | 298678 | 30 | 498.667ms | 3223 |

----
### CitmCatalog Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1715.23 | 1792 | 1.72749 | 0.53286 | 153330 | 160 | 292.715ms | 3223 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 1024.02 | 3001.6 | 0.609804 | 2.56233 | 13401.3 | 40 | 402.395ms | 3223 |
| simdjson (reflection) | 3(Loss) | true | 996.399 | 3084.8 | 1.10376 | 0.823045 | 92745.9 | 80 | 458.787ms | 3223 |
| simdjson (ondemand) | 4(Loss) | true | 933.156 | 3293.87 | 2.73156 | 0.258398 | 242860 | 30 | 497.799ms | 3223 |
| Jsonifier (two-stage) DID NOT CONVERGE | -(Loss) | false | 372.876 | 8243.2 | 1.99994 | 3.42612 | 815358 | 30 | 465.785ms | 3223 |

----
### CitmCatalog Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (reflection) STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 7445.96 | 412.8 | 9.50787 | 3.2 | 246471 | 160 | 50.4008ms | 3223 |
| Jsonifier STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 7371.29 | 416.982 | 2.30047 | 3.92129 | 449963 | 4890 | 51.627ms | 3223 |
| Glaze | 3(Loss) | true | 1427.13 | 2153.75 | 1.21021 | 0.367742 | 3.32218e+06 | 4890 | 220.636ms | 3223 |

----
### CitmCatalog Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (reflection) STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 8827.38 | 348.2 | 3.84041 | 4.55044 | 228888 | 1280 | 60.7708ms | 3223 |
| Jsonifier STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 8063.2 | 381.2 | 4.50315 | 3.68873 | 754360 | 2560 | 42.164ms | 3223 |
| Glaze | 3(Loss) | true | 1675.58 | 1834.4 | 1.47234 | 0.482033 | 233428 | 320 | 188.423ms | 3223 |

----
### CitmCatalog Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1694.41 | 3286.4 | 1.46941 | 1.28205 | 186560 | 80 | 425.232ms | 5839 |
| Jsonifier (two-stage) | 2(Loss) | true | 1400.34 | 3976.53 | 2.72141 | 1.27119 | 351333 | 30 | 466.374ms | 5839 |
| simdjson (reflection) | 3(Loss) | true | 1302.51 | 4275.2 | 0.844167 | 0.3003 | 208396 | 160 | 550.34ms | 5839 |
| Glaze | 4(Loss) | true | 1128.99 | 4932.27 | 1.19174 | 0.521739 | 103652 | 30 | 571.841ms | 5839 |
| simdjson (ondemand) DID NOT CONVERGE | -(Loss) | false | 926.083 | 6012.96 | 1.33388 | 5.41476 | 3.14573e+07 | 4890 | 584.677ms | 5839 |

----
### CitmCatalog Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2297.24 | 2424 | 1.58339 | 0.980392 | 235700 | 160 | 401.014ms | 5839 |
| Jsonifier (two-stage) | 2(Loss) | true | 1754.19 | 3174.4 | 3.03476 | 1.91781 | 278415 | 30 | 455.762ms | 5839 |
| simdjson (ondemand) DID NOT CONVERGE | -(Loss) | false | 1460.63 | 3812.4 | 0.938796 | 3.08241 | 819822 | 640 | 552.773ms | 5839 |
| simdjson (reflection) STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 1361.89 | 4088.8 | 2.06682 | 5.63191 | 9.14127e+06 | 1280 | 496.174ms | 5839 |
| Glaze STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 1310.36 | 4249.6 | 1.98629 | 4.23077 | 284998 | 40 | 557.434ms | 5839 |

----
### CitmCatalog Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 12109.4 | 546.4 | 5.12875 | 0.441176 | 251301 | 320 | 68.181ms | 6938 |
| Glaze | 2(Loss) | true | 2330.61 | 2848 | 2.18733 | 0.373134 | 155228 | 40 | 404.958ms | 6960 |
| simdjson (reflection) | 3(Loss) | true | 361.515 | 18302.4 | 0.42697 | 0.469851 | 1.95416e+06 | 320 | 2272.23ms | 6938 |

----
### CitmCatalog Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 12171.3 | 543.62 | 2.10875 | 2.53121 | 642617 | 4890 | 67.3101ms | 6938 |
| Glaze | 2(Loss) | true | 2575.1 | 2577.6 | 1.10713 | 0.186567 | 260601 | 320 | 308.141ms | 6960 |
| simdjson (reflection) DID NOT CONVERGE | -(Loss) | false | 347.277 | 19052.8 | 3.61717 | 2.98662 | 1.89983e+07 | 40 | 2278.59ms | 6938 |

----
### CitmCatalog Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/CitmCatalog%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/CitmCatalog%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 3534.33 | 869.667 | 2.59456 | 10.5462 | 2.48968e+06 | 4890 | 96.3502ms | 3223 |
| Jsonifier (two-stage) DID NOT CONVERGE | -(Loss) | false | 3300.79 | 931.2 | 1.77585 | 7.47218 | 87508 | 320 | 139.762ms | 3223 |
| simdjson (reflection) STATISTICAL TIE | 3(Tie) | true | 2772.59 | 1108.6 | 0.846751 | 0.0902853 | 112790 | 1280 | 162.171ms | 3223 |
| simdjson (ondemand) STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 2708.26 | 1134.93 | 5.58657 | 2.20588 | 120601 | 30 | 149.785ms | 3223 |
| Glaze | 5(Loss) | true | 2341.33 | 1312.8 | 2.02035 | 0.905797 | 225112 | 320 | 155.152ms | 3223 |

----
### CitmCatalog Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/CitmCatalog%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/CitmCatalog%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4476.69 | 686.6 | 1.90543 | 0.733568 | 219081 | 1280 | 77.0719ms | 3223 |
| Jsonifier (two-stage) | 2(Loss) | true | 3246.4 | 946.8 | 2.2304 | 0.294861 | 285405 | 640 | 140.41ms | 3223 |
| Glaze | 3(Loss) | true | 2640.63 | 1164 | 0.919433 | 0.27416 | 146607 | 1280 | 131.276ms | 3223 |
| simdjson (ondemand) STATISTICAL TIE | 4(Tie) | true | 904.453 | 3398.4 | 1.32905 | 1.11732 | 326402 | 160 | 136.275ms | 3223 |
| simdjson (reflection) STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 861.718 | 3566.93 | 2.68613 | 2.95567 | 275402 | 30 | 139.037ms | 3223 |

----
### CitmCatalog Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/CitmCatalog%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/CitmCatalog%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 6084.47 | 915.2 | 3.58047 | 1.37931 | 85901.9 | 80 | 126.322ms | 5839 |
| Jsonifier (two-stage) | 2(Loss) | true | 4534.61 | 1228 | 1.37827 | 0.903809 | 183336 | 640 | 156.357ms | 5839 |
| simdjson (reflection) | 3(Loss) | true | 4014.2 | 1387.2 | 2.80311 | 0.115473 | 241924 | 160 | 177.333ms | 5839 |
| Glaze | 4(Loss) | true | 3446.28 | 1615.8 | 0.980389 | 0.310405 | 321205 | 1280 | 184.894ms | 5839 |
| simdjson (ondemand) DID NOT CONVERGE | -(Loss) | false | 2632.33 | 2115.43 | 1.6653 | 5.55699 | 6.06865e+06 | 4890 | 212.485ms | 5839 |

----
### CitmCatalog Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/CitmCatalog%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/CitmCatalog%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 6000.54 | 928 | 4.70477 | 1.13636 | 76248.6 | 40 | 150.755ms | 5839 |
| Jsonifier (two-stage) DID NOT CONVERGE | -(Loss) | false | 4252.71 | 1309.4 | 1.74114 | 3.16735 | 665307 | 1280 | 207.437ms | 5839 |
| simdjson (reflection) STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 3683.07 | 1511.92 | 3.27033 | 2.97644 | 1.1955e+07 | 4890 | 185.469ms | 5839 |
| simdjson (ondemand) STATISTICAL TIE | 3(Tie) | true | 3682.87 | 1512 | 4.02539 | 1.0989 | 2.37082e+06 | 640 | 170.586ms | 5839 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 2306.71 | 2414.04 | 1.17773 | 13.2344 | 3.9527e+06 | 4890 | 207.31ms | 5839 |

----
### Discord Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Discord%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Discord%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 1236.12 | 3747.2 | 2.09177 | 0.601375 | 491510 | 80 | 567.266ms | 4857 |
| Glaze | 2(Loss) | true | 1069.75 | 4330 | 0.460056 | 1.28579 | 253967 | 640 | 563.752ms | 4857 |
| simdjson (reflection) DID NOT CONVERGE | -(Loss) | false | 891.111 | 5198 | 0.557351 | 3.35416 | 537168 | 640 | 675.535ms | 4857 |
| simdjson (ondemand) | 4(Loss) | true | 708.776 | 6535.2 | 2.27614 | 1.4477 | 1.41611e+07 | 640 | 711.221ms | 4857 |
| Jsonifier | 5(Loss) | true | 544.582 | 8505.6 | 0.948645 | 0.325 | 260422 | 40 | 423.53ms | 4857 |

----
### Discord Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Discord%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Discord%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 2095.8 | 2210.13 | 3.53358 | 2.77778 | 182973 | 30 | 433.772ms | 4857 |
| Jsonifier (two-stage) | 2(Loss) | true | 1671.48 | 2771.2 | 2.33626 | 0.231481 | 167663 | 40 | 421.922ms | 4857 |
| Glaze | 3(Loss) | true | 1504.09 | 3079.6 | 1.18567 | 0.471851 | 3.41314e+06 | 2560 | 426.044ms | 4857 |
| simdjson (reflection) DID NOT CONVERGE | -(Loss) | false | 1069.84 | 4329.6 | 1.2344 | 4.65116 | 457011 | 160 | 665.14ms | 4857 |
| simdjson (ondemand) | 5(Loss) | true | 915.366 | 5060.27 | 2.50536 | 0.508475 | 482179 | 30 | 628.482ms | 4857 |

----
### Discord Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Discord%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Discord%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 10737.1 | 431.4 | 3.22662 | 2.22749 | 248008 | 1280 | 46.5449ms | 4857 |
| simdjson (reflection) | 2(Loss) | true | 8015.8 | 577.858 | 1.99089 | 1.80824 | 647215 | 4890 | 64.7869ms | 4857 |
| Glaze | 3(Loss) | true | 2220.94 | 2085.6 | 0.578439 | 0.539915 | 93144.6 | 640 | 224.222ms | 4857 |

----
### Discord Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Discord%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Discord%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 11543.2 | 401.276 | 2.12441 | 3.12021 | 355364 | 4890 | 45.045ms | 4857 |
| simdjson (reflection) | 2(Loss) | true | 8452.27 | 548.018 | 2.42129 | 0.124295 | 860979 | 4890 | 57.3041ms | 4857 |
| Glaze | 3(Loss) | true | 2580.21 | 1795.2 | 0.921548 | 0.402685 | 175163 | 640 | 193.484ms | 4857 |

----
### Discord Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Discord%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Discord%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1768.87 | 3612.8 | 1.86538 | 0.440917 | 363341 | 80 | 452.607ms | 6701 |
| Jsonifier (two-stage) | 2(Loss) | true | 1605.35 | 3980.8 | 0.890313 | 0.533049 | 50244.3 | 40 | 547.373ms | 6701 |
| Glaze | 3(Loss) | true | 1304.41 | 4899.2 | 0.60317 | 1.03426 | 139717 | 160 | 622.754ms | 6701 |
| simdjson (reflection) | 4(Loss) | true | 1165.82 | 5481.6 | 0.991547 | 1.66475 | 472673 | 160 | 777.625ms | 6701 |
| simdjson (ondemand) | 5(Loss) | true | 638.929 | 10002 | 2.56453 | 2.30132 | 4.21086e+07 | 640 | 946.873ms | 6701 |

----
### Discord Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Discord%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Discord%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2459.43 | 2598.4 | 2.76616 | 1.75439 | 413292 | 80 | 438.926ms | 6701 |
| simdjson (reflection) DID NOT CONVERGE | -(Loss) | false | 1500.42 | 4259.2 | 1.26622 | 3.41074 | 232684 | 80 | 664.222ms | 6701 |
| Glaze | 3(Loss) | true | 1404.1 | 4551.36 | 1.35352 | 0.0627772 | 1.85575e+07 | 4890 | 496.337ms | 6701 |
| Jsonifier (two-stage) DID NOT CONVERGE | -(Loss) | false | 1308.82 | 4882.7 | 2.88469 | 5.54244 | 5.07875e+07 | 2560 | 606.85ms | 6701 |
| simdjson (ondemand) | 5(Loss) | true | 880.511 | 7257.8 | 1.55563 | 0.176674 | 3.26336e+07 | 2560 | 960.205ms | 6701 |

----
### Discord Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Discord%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Discord%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 12246.3 | 574.4 | 6.86441 | 1.91257 | 248746 | 160 | 92.1981ms | 7376 |
| Glaze | 2(Loss) | true | 2233.96 | 3148.8 | 1.8457 | 0.539084 | 135105 | 40 | 682.372ms | 7376 |
| simdjson (reflection) | 3(Loss) | true | 305.033 | 23060.8 | 1.47147 | 2.39063 | 1.84234e+07 | 160 | 3651.38ms | 7376 |

----
### Discord Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Discord%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Discord%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 4298.38 | 1636.5 | 2.20612 | 2.64049 | 3.33679e+06 | 2560 | 107.232ms | 7376 |
| Glaze | 2(Loss) | true | 1893.79 | 3714.4 | 1.94816 | 0.584922 | 3.35125e+06 | 640 | 387.165ms | 7376 |
| simdjson (reflection) | 3(Loss) | true | 181.625 | 38729.8 | 1.70069 | 0.771186 | 5.55331e+08 | 1280 | 3728.84ms | 7376 |

----
### Discord Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Discord%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Discord%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 2762.4 | 1676.8 | 3.18931 | 4.8 | 228795 | 80 | 208.431ms | 4857 |
| Jsonifier (two-stage) | 2(Loss) | true | 2548.13 | 1817.8 | 0.724098 | 2.18467 | 221767 | 1280 | 211.739ms | 4857 |
| simdjson (reflection) DID NOT CONVERGE | -(Loss) | false | 2236.17 | 2071.4 | 0.370659 | 4.64924 | 150910 | 2560 | 225.133ms | 4857 |
| simdjson (ondemand) | 4(Loss) | true | 2087.39 | 2219.03 | 0.289688 | 0.759802 | 202068 | 4890 | 240.514ms | 4857 |
| Glaze | 5(Loss) | true | 1320.71 | 3507.2 | 2.99324 | 2.23881 | 330618 | 30 | 422.949ms | 4857 |

----
### Discord Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Discord%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Discord%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 3636.93 | 1273.6 | 5.55102 | 0.167785 | 199927 | 40 | 201.616ms | 4857 |
| Jsonifier (two-stage) | 2(Loss) | true | 2708.14 | 1710.4 | 2.2455 | 1.42315 | 944065 | 640 | 229.437ms | 4857 |
| simdjson (ondemand) STATISTICAL TIE | 3(Tie) | true | 2508.66 | 1846.4 | 2.49944 | 0.17301 | 170383 | 80 | 312.105ms | 4857 |
| simdjson (reflection) STATISTICAL TIE | 3(Tie) | true | 2452.22 | 1888.9 | 0.451616 | 0.31333 | 186293 | 2560 | 213.482ms | 4857 |
| Glaze | 5(Loss) | true | 1720.65 | 2692 | 1.10165 | 0.207592 | 281439 | 320 | 372.405ms | 4857 |

----
### Discord Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Discord%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Discord%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 3007.04 | 2125.2 | 1.21121 | 2.76354 | 848104 | 1280 | 239.884ms | 6701 |
| Jsonifier STATISTICAL TIE | 1(Tie) | true | 2976.23 | 2147.2 | 0.591666 | 0.449102 | 206590 | 1280 | 238.046ms | 6701 |
| simdjson (ondemand) STATISTICAL TIE | 3(Tie) | true | 2627.7 | 2432 | 1.65386 | 0.131752 | 258847 | 160 | 274.99ms | 6701 |
| simdjson (reflection) STATISTICAL TIE | 3(Tie) | true | 2582.26 | 2474.8 | 0.917614 | 0.241857 | 330050 | 640 | 265.061ms | 6701 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 1681.02 | 3801.6 | 2.73377 | 6.60377 | 432033 | 40 | 426.713ms | 6701 |

----
### Discord Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Discord%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Discord%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3725.85 | 1715.2 | 1.54032 | 0.648749 | 223357 | 320 | 221.199ms | 6701 |
| simdjson (ondemand) | 2(Loss) | true | 3214.9 | 1987.8 | 0.286502 | 0.0906344 | 41515.6 | 1280 | 234.753ms | 6701 |
| simdjson (reflection) | 3(Loss) | true | 3101.01 | 2060.8 | 0.698988 | 1.57729 | 66398.9 | 320 | 263.5ms | 6701 |
| Glaze | 4(Loss) | true | 1777.33 | 3595.6 | 0.630529 | 1.47421 | 1.31581e+06 | 2560 | 383.003ms | 6701 |
| Jsonifier (two-stage) DID NOT CONVERGE | -(Loss) | false | 1394.68 | 4582.1 | 2.23925 | 11.4536 | 2.6951e+07 | 2560 | 355.685ms | 6701 |

----
### Github Events Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier STATISTICAL TIE | 1(Tie) | true | 1122.28 | 1436.95 | 1.0837 | 0.405426 | 1.18579e+06 | 4890 | 160.28ms | 1691 |
| Jsonifier (two-stage) STATISTICAL TIE | 1(Tie) | true | 1106.52 | 1457.42 | 0.528814 | 0.197217 | 290458 | 4890 | 158.143ms | 1691 |
| Glaze STATISTICAL TIE | 1(Tie) | true | 1091.7 | 1477.2 | 1.34114 | 0.618945 | 251194 | 640 | 173.6ms | 1691 |
| simdjson (ondemand) STATISTICAL TIE | 4(Tie) | true | 1001.53 | 1610.2 | 1.03137 | 1.52585 | 353017 | 1280 | 181.03ms | 1691 |
| simdjson (reflection) STATISTICAL TIE | 4(Tie) | true | 986.097 | 1635.4 | 0.860059 | 1.55309 | 253229 | 1280 | 188.973ms | 1691 |

----
### Github Events Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 1472.48 | 1095.2 | 2.84315 | 5.63272 | 310268 | 320 | 157.714ms | 1691 |
| Glaze STATISTICAL TIE | 2(Tie) | true | 1354.22 | 1190.84 | 1.24536 | 1.39563 | 1.07549e+06 | 4890 | 147.701ms | 1691 |
| Jsonifier (two-stage) STATISTICAL TIE | 2(Tie) | true | 1337.64 | 1205.6 | 1.88446 | 1.14094 | 165170 | 320 | 164.244ms | 1691 |
| simdjson (ondemand) DID NOT CONVERGE | -(Loss) | false | 1287.11 | 1252.93 | 0.851158 | 4.76329 | 556142 | 4890 | 172.398ms | 1691 |
| simdjson (reflection) | 5(Loss) | true | 1146.66 | 1406.4 | 1.10599 | 2.14306 | 309692 | 1280 | 200.021ms | 1691 |

----
### Github Events Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (reflection) STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 9367.79 | 203.2 | 5.55736 | 21.9662 | 163228 | 1280 | 29.2941ms | 1996 |
| Jsonifier STATISTICAL TIE | 1(Tie) | true | 9304.11 | 204.591 | 3.45649 | 0.780508 | 244541 | 4890 | 28.841ms | 1996 |
| Glaze | 3(Loss) | true | 2654.86 | 717 | 1.73237 | 1.27119 | 394968 | 2560 | 84.9889ms | 1996 |

----
### Github Events Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 12100 | 157.317 | 3.3514 | 6.07942 | 135929 | 4890 | 21.6161ms | 1996 |
| simdjson (reflection) DID NOT CONVERGE | -(Loss) | false | 9750.73 | 195.22 | 2.91475 | 4.86373 | 158329 | 4890 | 28.0348ms | 1996 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 3483.77 | 546.4 | 5.12875 | 3.79939 | 251301 | 320 | 81.4029ms | 1996 |

----
### Github Events Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 1539.52 | 1336.8 | 2.01596 | 3.18656 | 232406 | 320 | 157.989ms | 2158 |
| Glaze STATISTICAL TIE | 2(Tie) | true | 1349 | 1525.6 | 2.40935 | 0.365726 | 432347 | 320 | 178.493ms | 2158 |
| simdjson (ondemand) STATISTICAL TIE | 2(Tie) | true | 1246.38 | 1651.2 | 4.80595 | 1.27551 | 251893 | 40 | 200.628ms | 2158 |
| simdjson (reflection) DID NOT CONVERGE | -(Loss) | false | 1141.32 | 1803.2 | 4.58939 | 5.37364 | 2.19153e+06 | 320 | 270.868ms | 2158 |
| Jsonifier (two-stage) DID NOT CONVERGE | -(Loss) | false | 754.193 | 2728.78 | 3.05928 | 6.68278 | 3.4079e+07 | 4890 | 339.223ms | 2158 |

----
### Github Events Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2021.64 | 1018 | 0.808428 | 1.66151 | 43346.9 | 640 | 144.441ms | 2158 |
| Glaze STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 1750.99 | 1175.35 | 0.511791 | 3.76248 | 176941 | 4890 | 192.049ms | 2158 |
| Jsonifier (two-stage) STATISTICAL TIE | 2(Tie) | true | 1688.02 | 1219.2 | 1.93393 | 1.29534 | 177903 | 320 | 173.857ms | 2158 |
| simdjson (reflection) STATISTICAL TIE | 4(Tie) | true | 1524.01 | 1350.4 | 3.98987 | 2.31481 | 232238 | 80 | 236.489ms | 2158 |
| simdjson (ondemand) STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 1504.41 | 1368 | 1.45385 | 3.60767 | 253157 | 640 | 250.297ms | 2158 |

----
### Github Events Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 10800.4 | 253.068 | 4.13692 | 6.89172 | 535968 | 4890 | 37.4129ms | 2866 |
| Glaze | 2(Loss) | true | 2453.97 | 1113.8 | 3.94395 | 0.741679 | 2.46995e+06 | 1280 | 112.547ms | 2866 |
| simdjson (reflection) | 3(Loss) | true | 359.182 | 7609.6 | 1.23517 | 1.81668 | 706752 | 80 | 935.098ms | 2866 |

----
### Github Events Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 12502.1 | 218.621 | 2.7358 | 5.39989 | 174929 | 4890 | 40.802ms | 2866 |
| Glaze | 2(Loss) | true | 3444.09 | 793.6 | 2.89259 | 0.8 | 168627 | 320 | 117.608ms | 2866 |
| simdjson (reflection) | 3(Loss) | true | 140.606 | 19438.9 | 0.450634 | 0.219974 | 230205 | 30 | 973.464ms | 2866 |

----
### Github Events Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Github%20Events%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Github%20Events%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 3289.81 | 490.2 | 2.86516 | 4.12065 | 252496 | 1280 | 58.135ms | 1691 |
| Jsonifier (two-stage) STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 3208.64 | 502.6 | 2.79492 | 7.61029 | 252576 | 1280 | 77.898ms | 1691 |
| simdjson (reflection) STATISTICAL TIE | 3(Tie) | true | 2820.91 | 571.681 | 1.29372 | 0.74983 | 267482 | 4890 | 60.5399ms | 1691 |
| simdjson (ondemand) STATISTICAL TIE | 3(Tie) | true | 2702.18 | 596.8 | 3.27357 | 1.06101 | 244275 | 640 | 70.2858ms | 1691 |
| Glaze | 5(Loss) | true | 2390.55 | 674.6 | 3.08289 | 1.90332 | 553629 | 1280 | 75.6191ms | 1691 |

----
### Github Events Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Github%20Events%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Github%20Events%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier STATISTICAL TIE | 1(Tie) | true | 3415.94 | 472.1 | 2.16894 | 1.78956 | 268414 | 2560 | 53.8529ms | 1691 |
| simdjson (reflection) STATISTICAL TIE | 1(Tie) | true | 3235.68 | 498.4 | 3.99035 | 2.1978 | 253139 | 640 | 59.2248ms | 1691 |
| Jsonifier (two-stage) DID NOT CONVERGE | -(Loss) | false | 3148.45 | 512.209 | 2.54931 | 4.38503 | 833778 | 4890 | 57.5949ms | 1691 |
| Glaze STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 2706.26 | 595.9 | 1.6478 | 4.32423 | 246830 | 2560 | 65.396ms | 1691 |
| simdjson (ondemand) STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 2612.31 | 617.332 | 1.48588 | 3.45763 | 411449 | 4890 | 69.291ms | 1691 |

----
### Github Events Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Github%20Events%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Github%20Events%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier STATISTICAL TIE | 1(Tie) | true | 3751.42 | 548.6 | 2.60219 | 1.68459 | 260855 | 1280 | 70.0741ms | 2158 |
| Jsonifier (two-stage) STATISTICAL TIE | 1(Tie) | true | 3714.85 | 554 | 3.64586 | 0.787966 | 261095 | 640 | 74.9688ms | 2158 |
| simdjson (reflection) | 3(Loss) | true | 3351.84 | 614 | 3.15882 | 0.854139 | 240750 | 640 | 68.1761ms | 2158 |
| simdjson (ondemand) | 4(Loss) | true | 2745.87 | 749.5 | 1.15521 | 2.44669 | 191912 | 2560 | 81.356ms | 2158 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 2440.16 | 843.4 | 1.44026 | 3.50114 | 188869 | 1280 | 95.616ms | 2158 |

----
### Github Events Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Github%20Events%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Github%20Events%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 3620.1 | 568.5 | 1.73975 | 2.61733 | 250422 | 2560 | 67.5661ms | 2158 |
| simdjson (reflection) STATISTICAL TIE | 1(Tie) | true | 3559.22 | 578.225 | 1.49209 | 0.560861 | 363990 | 4890 | 66.0419ms | 2158 |
| Jsonifier STATISTICAL TIE | 3(Tie) | true | 3339.98 | 616.18 | 2.83504 | 2.47463 | 1.49225e+06 | 4890 | 66.987ms | 2158 |
| simdjson (ondemand) STATISTICAL TIE | 3(Tie) | true | 3154.01 | 652.512 | 1.05254 | 0.074722 | 230654 | 4890 | 72.416ms | 2158 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 2582.87 | 796.8 | 4.08853 | 2.89256 | 169806 | 160 | 86.5848ms | 2158 |

----
### Google Maps Response Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1336.84 | 3131.73 | 2.2061 | 1.10193 | 143200 | 30 | 442.58ms | 4390 |
| Jsonifier (two-stage) DID NOT CONVERGE | -(Loss) | false | 983.886 | 4255.2 | 0.59752 | 4.50928 | 827475 | 1280 | 459.018ms | 4390 |
| simdjson (reflection) | 3(Loss) | true | 886.247 | 4724 | 0.718267 | 0.3569 | 368419 | 320 | 533.447ms | 4390 |
| Glaze | 4(Loss) | true | 800.075 | 5232.8 | 0.986288 | 0.350396 | 1.70473e+06 | 640 | 544.912ms | 4390 |
| simdjson (ondemand) | 5(Loss) | true | 607.762 | 6888.6 | 0.370618 | 1.91651 | 834306 | 1280 | 769.455ms | 4390 |

----
### Google Maps Response Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1506.85 | 2778.4 | 1.16698 | 1.44722 | 672815 | 640 | 343.357ms | 4390 |
| Jsonifier (two-stage) | 2(Loss) | true | 1164.76 | 3594.4 | 0.699509 | 0.354846 | 404594 | 640 | 428.359ms | 4390 |
| Glaze STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 941.69 | 4445.87 | 2.0932 | 4.40882 | 259809 | 30 | 612.615ms | 4390 |
| simdjson (reflection) STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 917.276 | 4564.2 | 1.04476 | 3.31854 | 2.91051e+06 | 1280 | 665.873ms | 4390 |
| simdjson (ondemand) | 5(Loss) | true | 684.448 | 6116.8 | 1.4327 | 1.89232 | 2.45758e+06 | 320 | 755.455ms | 4390 |

----
### Google Maps Response Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 9222.83 | 453.942 | 1.9001 | 1.18809 | 363799 | 4890 | 48.308ms | 4390 |
| simdjson (reflection) | 2(Loss) | true | 8254.4 | 507.2 | 4.38574 | 1.70543 | 316683 | 640 | 55.626ms | 4390 |
| Glaze | 3(Loss) | true | 1545.57 | 2708.8 | 0.782518 | 1.74115 | 287556 | 640 | 287.735ms | 4390 |

----
### Google Maps Response Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 9338.9 | 448.3 | 3.05133 | 2.50109 | 479022 | 2560 | 49.5841ms | 4390 |
| simdjson (reflection) STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 8359.88 | 500.8 | 5.62805 | 2.62295 | 254211 | 320 | 51.125ms | 4390 |
| Glaze | 3(Loss) | true | 1734.03 | 2414.4 | 1.62188 | 0.066313 | 245345 | 160 | 274.583ms | 4390 |

----
### Google Maps Response Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 1817.21 | 4921.6 | 0.768425 | 0.162285 | 457684 | 320 | 595.69ms | 9378 |
| Jsonifier | 2(Loss) | true | 1739.21 | 5142.3 | 1.30027 | 1.79329 | 1.14452e+07 | 2560 | 515.857ms | 9378 |
| simdjson (reflection) | 3(Loss) | true | 1607.31 | 5564.31 | 0.301671 | 0.388306 | 1.37784e+06 | 4890 | 571.148ms | 9378 |
| Glaze | 4(Loss) | true | 1383.51 | 6464.4 | 0.424973 | 0.993626 | 966028 | 1280 | 687.623ms | 9378 |
| simdjson (ondemand) DID NOT CONVERGE | -(Loss) | false | 1159.69 | 7712 | 1.22447 | 3.83455 | 1.42675e+06 | 160 | 832.542ms | 9378 |

----
### Google Maps Response Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 2443.06 | 3660.8 | 2.46728 | 5.92105 | 244743 | 30 | 515.059ms | 9378 |
| Jsonifier (two-stage) | 2(Loss) | true | 2032.63 | 4400 | 0.968123 | 1.00792 | 290327 | 160 | 549.579ms | 9378 |
| simdjson (reflection) | 3(Loss) | true | 1733.23 | 5160.05 | 0.357705 | 0.0958552 | 1.66596e+06 | 4890 | 594.763ms | 9378 |
| simdjson (ondemand) | 4(Loss) | true | 1375.09 | 6504 | 0.635221 | 1.27055 | 273105 | 160 | 886.686ms | 9378 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 1052.11 | 8500.56 | 1.83291 | 3.9148 | 1.18709e+08 | 4890 | 867.835ms | 9378 |

----
### Google Maps Response Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 13484.6 | 814.8 | 4.91047 | 2.25904 | 1.02454e+06 | 640 | 94.4269ms | 11521 |
| Glaze | 2(Loss) | true | 3520.38 | 3121.05 | 0.796697 | 1.64644 | 3.02342e+06 | 4890 | 353.666ms | 11521 |
| simdjson (reflection) DID NOT CONVERGE | -(Loss) | false | 362.799 | 30284.8 | 1.03008 | 2.73381 | 7.78534e+06 | 80 | 3724.62ms | 11521 |

----
### Google Maps Response Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 15980.7 | 687.535 | 1.00462 | 27.6202 | 233296 | 4890 | 85.9272ms | 11521 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 3662.06 | 3000.3 | 1.89911 | 3.29477 | 8.31127e+06 | 2560 | 285.374ms | 11521 |
| simdjson (reflection) | 3(Loss) | true | 360.32 | 30493.1 | 0.26015 | 1.25216 | 1.61098e+07 | 2560 | 3241.35ms | 11521 |

----
### Google Maps Response Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (reflection) | 1(Win) | true | 1667.45 | 2510.8 | 0.919128 | 0.805942 | 340845 | 640 | 275.117ms | 4390 |
| Jsonifier STATISTICAL TIE | 2(Tie) | true | 1570.61 | 2665.6 | 1.2186 | 0.664653 | 1.35059e+06 | 1280 | 294.069ms | 4390 |
| Jsonifier (two-stage) STATISTICAL TIE | 2(Tie) | true | 1550.14 | 2700.8 | 2.93823 | 0.471698 | 251893 | 40 | 307.659ms | 4390 |
| simdjson (ondemand) | 4(Loss) | true | 1377.18 | 3040 | 0.476617 | 0.742312 | 67179.5 | 320 | 354.907ms | 4390 |
| Glaze | 5(Loss) | true | 1339.81 | 3124.8 | 0.593864 | 0.102512 | 110197 | 320 | 351.704ms | 4390 |

----
### Google Maps Response Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (reflection) STATISTICAL TIE | 1(Tie) | true | 1710.92 | 2447 | 0.724788 | 0.221166 | 402624 | 1280 | 265.525ms | 4390 |
| Jsonifier (two-stage) STATISTICAL TIE | 1(Tie) | true | 1684.35 | 2485.6 | 1.13949 | 0.384739 | 513411 | 640 | 267.789ms | 4390 |
| simdjson (ondemand) STATISTICAL TIE | 3(Tie) | true | 1541.02 | 2716.8 | 1.95837 | 0.592417 | 226462 | 80 | 319.238ms | 4390 |
| Jsonifier STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 1527.52 | 2740.8 | 1.63885 | 4.7066 | 322814 | 160 | 298.785ms | 4390 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 1405 | 2979.8 | 0.324982 | 3.94559 | 240067 | 2560 | 336.515ms | 4390 |

----
### Google Maps Response Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2953.08 | 3028.55 | 0.278217 | 0.271732 | 347172 | 4890 | 312.23ms | 9378 |
| Jsonifier (two-stage) | 2(Loss) | true | 2870.2 | 3116 | 0.774569 | 0.966184 | 372816 | 640 | 353.57ms | 9378 |
| simdjson (reflection) DID NOT CONVERGE | -(Loss) | false | 2689.95 | 3324.8 | 1.18048 | 2.76954 | 246471 | 160 | 401.47ms | 9378 |
| simdjson (ondemand) | 4(Loss) | true | 2356.54 | 3795.2 | 1.80557 | 0.0561798 | 187828 | 40 | 422.043ms | 9378 |
| Glaze | 5(Loss) | true | 1228.26 | 7281.5 | 1.71937 | 2.36027 | 4.01253e+07 | 2560 | 686.899ms | 9378 |

----
### Google Maps Response Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier STATISTICAL TIE | 1(Tie) | true | 3165.19 | 2825.6 | 1.6233 | 0.113379 | 168309 | 80 | 324.436ms | 9378 |
| Jsonifier (two-stage) STATISTICAL TIE | 1(Tie) | true | 3156.85 | 2833.07 | 2.5607 | 0 | 157889 | 30 | 346.275ms | 9378 |
| simdjson (reflection) | 3(Loss) | true | 2899.23 | 3084.8 | 1.14257 | 0 | 99382.4 | 80 | 358.034ms | 9378 |
| simdjson (ondemand) DID NOT CONVERGE | -(Loss) | false | 2069.5 | 4321.6 | 5.15193 | 0.93423 | 7.9314e+06 | 160 | 390.488ms | 9378 |
| Glaze | 5(Loss) | true | 1749.65 | 5111.62 | 0.854116 | 0.876692 | 9.32095e+06 | 4890 | 557.485ms | 9378 |

----
### Instruments Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Instruments%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Instruments%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2229.92 | 1996.8 | 0.82117 | 0 | 10754.6 | 40 | 216.326ms | 4669 |
| Jsonifier (two-stage) | 2(Loss) | true | 1571.69 | 2833.07 | 2.5607 | 0 | 157889 | 30 | 306.897ms | 4669 |
| Glaze | 3(Loss) | true | 1184.77 | 3758.3 | 0.352823 | 1.14419 | 450128 | 2560 | 420.217ms | 4669 |
| simdjson (reflection) | 4(Loss) | true | 1098.02 | 4055.2 | 1.18394 | 0.316644 | 2.95048e+06 | 1280 | 441.622ms | 4669 |
| simdjson (ondemand) | 5(Loss) | true | 1004.94 | 4430.8 | 0.487535 | 0.306003 | 597291 | 1280 | 625.445ms | 4669 |

----
### Instruments Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Instruments%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Instruments%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2586.38 | 1721.6 | 1.08556 | 0.560748 | 223540 | 640 | 193.983ms | 4669 |
| Jsonifier (two-stage) | 2(Loss) | true | 1706.74 | 2608.9 | 1.0574 | 0.111282 | 1.94819e+06 | 2560 | 296.052ms | 4669 |
| Glaze | 3(Loss) | true | 1363.31 | 3266.1 | 0.37065 | 1.85998 | 375169 | 2560 | 356.016ms | 4669 |
| simdjson (ondemand) STATISTICAL TIE | 4(Tie) | true | 1114.96 | 3993.6 | 2.94157 | 1.88679 | 414007 | 30 | 526.37ms | 4669 |
| simdjson (reflection) STATISTICAL TIE | 4(Tie) | true | 1096.22 | 4061.87 | 2.92561 | 0.421941 | 423649 | 30 | 560.366ms | 4669 |

----
### Instruments Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Instruments%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Instruments%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (reflection) STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 11087.4 | 401.6 | 4.85161 | 5.46218 | 242963 | 640 | 53.995ms | 4669 |
| Jsonifier STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 10850.1 | 410.385 | 3.47535 | 3.29355 | 994696 | 4890 | 50.8649ms | 4669 |
| Glaze | 3(Loss) | true | 1385.26 | 3214.34 | 1.36531 | 1.62007 | 9.41792e+06 | 4890 | 322ms | 4669 |

----
### Instruments Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Instruments%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Instruments%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (reflection) DID NOT CONVERGE | -(Win) | false | 11644.1 | 382.4 | 10.143 | 1.23967 | 240708 | 160 | 41.8811ms | 4669 |
| Jsonifier DID NOT CONVERGE | -(Loss) | false | 4281.45 | 1040 | 2.28977 | 6.20915 | 45367.1 | 80 | 61.5089ms | 4669 |
| Glaze | 3(Loss) | true | 1800.96 | 2472.4 | 0.823698 | 1.19885 | 265432 | 640 | 277.557ms | 4669 |

----
### Instruments Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2476.52 | 3054.5 | 1.95211 | 0.342577 | 9.10187e+06 | 2560 | 304.936ms | 7932 |
| Jsonifier (two-stage) | 2(Loss) | true | 2288.4 | 3305.6 | 0.486639 | 0.7068 | 331226 | 1280 | 370.049ms | 7932 |
| simdjson (reflection) DID NOT CONVERGE | -(Loss) | false | 1735.07 | 4359.8 | 0.369814 | 8.19928 | 332743 | 1280 | 500.385ms | 7932 |
| simdjson (ondemand) STATISTICAL TIE | 4(Tie) | true | 1462.26 | 5173.2 | 1.14346 | 0.0849815 | 4.47893e+06 | 1280 | 542.779ms | 7932 |
| Glaze STATISTICAL TIE | 4(Tie) | true | 1417.87 | 5335.17 | 1.11472 | 1.41551 | 1.72957e+07 | 4890 | 604.796ms | 7932 |

----
### Instruments Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3212.39 | 2354.8 | 0.934498 | 1.25559 | 309916 | 640 | 268.482ms | 7932 |
| Jsonifier (two-stage) DID NOT CONVERGE | -(Loss) | false | 2130.94 | 3549.87 | 2.67234 | 3.25581 | 269978 | 30 | 413.009ms | 7932 |
| Glaze STATISTICAL TIE | 3(Tie) | true | 1898.35 | 3984.8 | 0.522268 | 1.67785 | 138596 | 320 | 497.305ms | 7932 |
| simdjson (reflection) STATISTICAL TIE | 3(Tie) | true | 1878.11 | 4027.73 | 1.09595 | 0.425532 | 58455.1 | 30 | 483.754ms | 7932 |
| simdjson (ondemand) | 5(Loss) | true | 1774.71 | 4262.4 | 0.967678 | 0.0751315 | 272201 | 160 | 494.634ms | 7932 |

----
### Instruments Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 5659.99 | 1558.4 | 3.65216 | 3.75494 | 259147 | 80 | 78.837ms | 9249 |
| Glaze | 2(Loss) | true | 1721.79 | 5122.9 | 1.40171 | 2.31676 | 1.32004e+07 | 2560 | 548.976ms | 9249 |
| simdjson (reflection) DID NOT CONVERGE | -(Loss) | false | 290.027 | 30412.8 | 1.00014 | 5.38995 | 2.36851e+08 | 2560 | 3034.59ms | 9249 |

----
### Instruments Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 16220.2 | 543.8 | 2.57686 | 4.19309 | 251345 | 1280 | 73.353ms | 9249 |
| Glaze | 2(Loss) | true | 1931.49 | 4566.69 | 0.910302 | 0.242595 | 8.45053e+06 | 4890 | 459.506ms | 9249 |
| simdjson (reflection) | 3(Loss) | true | 292.572 | 30148.3 | 1.75479 | 2.27466 | 1.36862e+09 | 4890 | 2971.98ms | 9249 |

----
### Instruments Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Instruments%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Instruments%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4044.97 | 1100.8 | 2.26632 | 1.9943 | 99581.7 | 160 | 132.537ms | 4669 |
| Jsonifier (two-stage) | 2(Loss) | true | 2968.47 | 1500 | 1.88303 | 1.2118 | 255297 | 320 | 192.841ms | 4669 |
| simdjson (reflection) | 3(Loss) | true | 2522.05 | 1765.51 | 1.81207 | 1.86704 | 5.00497e+06 | 4890 | 186.609ms | 4669 |
| simdjson (ondemand) DID NOT CONVERGE | -(Loss) | false | 2406.04 | 1850.63 | 1.55232 | 2.57257 | 4.03564e+06 | 4890 | 195.09ms | 4669 |
| Glaze | 5(Loss) | true | 2114.3 | 2106 | 0.607712 | 1.68019 | 104832 | 640 | 333.456ms | 4669 |

----
### Instruments Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Instruments%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Instruments%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4105.39 | 1084.6 | 1.11438 | 0.092285 | 186989 | 1280 | 117.28ms | 4669 |
| Jsonifier (two-stage) | 2(Loss) | true | 3168.73 | 1405.2 | 1.40718 | 0.42517 | 250239 | 640 | 157.007ms | 4669 |
| simdjson (reflection) STATISTICAL TIE | 3(Tie) | true | 2944.91 | 1512 | 2.40939 | 0.421496 | 424687 | 320 | 221.848ms | 4669 |
| simdjson (ondemand) STATISTICAL TIE | 3(Tie) | true | 2927.84 | 1520.82 | 0.89899 | 2.36373 | 914056 | 4890 | 167.27ms | 4669 |
| Glaze | 5(Loss) | true | 1982.15 | 2246.4 | 3.27675 | 0.862069 | 216731 | 40 | 289.314ms | 4669 |

----
### Instruments Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Instruments%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Instruments%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4763.93 | 1587.88 | 1.86105 | 0.327627 | 4.27031e+06 | 4890 | 156.563ms | 7932 |
| Jsonifier (two-stage) | 2(Loss) | true | 4049.54 | 1868 | 1.19703 | 0.975403 | 159998 | 320 | 221.594ms | 7932 |
| simdjson (reflection) | 3(Loss) | true | 3756.35 | 2013.8 | 0.360499 | 0.881675 | 134921 | 2560 | 219.63ms | 7932 |
| simdjson (ondemand) DID NOT CONVERGE | -(Loss) | false | 3628.78 | 2084.6 | 0.607089 | 2.66942 | 205003 | 1280 | 218.393ms | 7932 |
| Glaze | 5(Loss) | true | 2630.96 | 2875.2 | 1.55148 | 0.503356 | 318383 | 160 | 312.287ms | 7932 |

----
### Instruments Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Instruments%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Instruments%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 5484.73 | 1379.2 | 2.83621 | 0.936768 | 244822 | 160 | 151.346ms | 7932 |
| simdjson (ondemand) STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 3788.33 | 1996.8 | 3.80914 | 7.50988 | 173557 | 30 | 301.407ms | 7932 |
| simdjson (reflection) STATISTICAL TIE | 2(Tie) | true | 3738.35 | 2023.5 | 1.19677 | 0.73178 | 1.5013e+06 | 2560 | 229.927ms | 7932 |
| Jsonifier (two-stage) STATISTICAL TIE | 2(Tie) | true | 3677.82 | 2056.8 | 3.49256 | 0.387447 | 3.30257e+06 | 640 | 207.999ms | 7932 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 1370.79 | 5518.4 | 0.889588 | 8.75661 | 385588 | 160 | 335.832ms | 7932 |

----
### Marine IK Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 571.708 | 7680 | 1.64516 | 1.46561 | 638556 | 40 | 876.695ms | 4604 |
| Jsonifier (two-stage) | 2(Loss) | true | 514.537 | 8533.33 | 1.12648 | 0.806452 | 277210 | 30 | 1014.1ms | 4604 |
| Glaze STATISTICAL TIE | 3(Tie) | true | 373.665 | 11750.4 | 0.593067 | 0.437637 | 194255 | 40 | 1370.61ms | 4604 |
| simdjson (reflection) STATISTICAL TIE | 3(Tie) | true | 354.485 | 12386.2 | 2.81353 | 0.766352 | 1.55449e+08 | 1280 | 1198.32ms | 4604 |
| simdjson (ondemand) | 5(Loss) | true | 303.692 | 14457.8 | 1.11095 | 2.02618 | 3.30218e+07 | 1280 | 1579.81ms | 4604 |

----
### Marine IK Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 675.495 | 6500 | 1.66152 | 0.944217 | 1.49295e+07 | 1280 | 1090.07ms | 4604 |
| Jsonifier (two-stage) | 2(Loss) | true | 559.142 | 7852.6 | 1.60618 | 1.42355 | 2.03621e+07 | 1280 | 979.229ms | 4604 |
| simdjson (reflection) | 3(Loss) | true | 496.822 | 8837.6 | 3.30199 | 0.888211 | 2.72502e+07 | 320 | 1122.25ms | 4604 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 391.888 | 11204 | 2.58567 | 3.69465 | 2.68561e+07 | 320 | 1650.82ms | 4604 |
| simdjson (ondemand) | 5(Loss) | true | 345.293 | 12715.9 | 0.800923 | 0.860551 | 5.07208e+07 | 4890 | 1445.11ms | 4604 |

----
### Marine IK Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1882.47 | 2491.5 | 2.04719 | 0.800287 | 6.66008e+06 | 2560 | 262.058ms | 4918 |
| simdjson (reflection) | 2(Loss) | true | 1190.16 | 3940.8 | 3.45806 | 1.52514 | 5.9427e+06 | 320 | 370.685ms | 4918 |
| Glaze | 3(Loss) | true | 780.283 | 5627.08 | 0.887682 | 1.1006 | 1.22009e+07 | 4890 | 579.027ms | 4604 |

----
### Marine IK Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 1876.73 | 2499.11 | 1.31117 | 4.05175 | 5.25047e+06 | 4890 | 269.293ms | 4918 |
| simdjson (reflection) | 2(Loss) | true | 1711.62 | 2740.2 | 1.61473 | 1.65455 | 5.01192e+06 | 2560 | 322.707ms | 4918 |
| Glaze | 3(Loss) | true | 820.48 | 5351.4 | 1.19547 | 1.04294 | 1.04774e+07 | 2560 | 544.804ms | 4604 |

----
### Marine IK Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 1717.81 | 10129.1 | 1.57385 | 0 | 762402 | 30 | 1171.74ms | 18245 |
| simdjson (reflection) STATISTICAL TIE | 2(Tie) | true | 1557.71 | 11170.1 | 1.5481 | 0.228659 | 897090 | 30 | 1311.7ms | 18245 |
| Jsonifier STATISTICAL TIE | 2(Tie) | true | 1531.57 | 11360.7 | 0.830374 | 1.08188 | 4.35181e+07 | 4890 | 1163.09ms | 18245 |
| simdjson (ondemand) STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 1025.59 | 16965.6 | 2.98501 | 5.23521 | 8.2069e+07 | 320 | 1813.9ms | 18245 |
| Glaze STATISTICAL TIE | 4(Tie) | true | 965.636 | 18019 | 1.0568 | 1.11786 | 9.2829e+07 | 2560 | 1796.33ms | 18245 |

----
### Marine IK Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) DID NOT CONVERGE | -(Win) | false | 2157.71 | 8064 | 0.604067 | 3.07692 | 71185.7 | 30 | 1154.71ms | 18245 |
| Jsonifier STATISTICAL TIE | 2(Tie) | true | 1850.31 | 9403.73 | 3.07202 | 0.731261 | 2.50363e+06 | 30 | 1455.48ms | 18245 |
| simdjson (reflection) STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 1816.11 | 9580.8 | 1.017 | 6.08532 | 759512 | 80 | 1326.23ms | 18245 |
| simdjson (ondemand) | 4(Loss) | true | 1379.59 | 12612.3 | 0.73432 | 0 | 257323 | 30 | 1793.12ms | 18245 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 1134.22 | 15340.8 | 3.07154 | 7.156 | 7.10489e+07 | 320 | 2110.52ms | 18245 |

----
### Marine IK Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 6985.59 | 3398.4 | 2.38194 | 0.18797 | 262102 | 40 | 380.285ms | 24893 |
| Glaze | 2(Loss) | true | 2462.53 | 9518.8 | 0.745716 | 0.271329 | 2.46389e+07 | 4890 | 989.728ms | 24579 |
| simdjson (reflection) | 3(Loss) | true | 336.268 | 70597.8 | 0.462641 | 0.327192 | 5.2165e+08 | 4890 | 7386.14ms | 24893 |

----
### Marine IK Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7011.17 | 3386 | 0.884259 | 2.29686 | 573737 | 640 | 443.621ms | 24893 |
| Glaze | 2(Loss) | true | 2822.37 | 8305.2 | 1.44979 | 1.12857 | 1.85576e+07 | 1280 | 979.763ms | 24579 |
| simdjson (reflection) | 3(Loss) | true | 340.745 | 69670.4 | 2.04057 | 0.486154 | 8.08464e+07 | 40 | 8048.96ms | 24893 |

----
### Marine IK Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 6130.57 | 716.2 | 2.24475 | 1.44476 | 330836 | 1280 | 87.1731ms | 4604 |
| Glaze | 2(Loss) | true | 4397.75 | 998.4 | 0.865452 | 0 | 5972.9 | 80 | 117.919ms | 4604 |
| simdjson (ondemand) STATISTICAL TIE | 3(Tie) | true | 2266.68 | 1937.07 | 2.5094 | 0 | 70884.3 | 30 | 228.323ms | 4604 |
| Jsonifier (two-stage) STATISTICAL TIE | 3(Tie) | true | 2155.69 | 2036.8 | 1.73844 | 1.67732 | 200604 | 160 | 234.359ms | 4604 |
| simdjson (reflection) DID NOT CONVERGE | -(Loss) | false | 1976.84 | 2221.07 | 1.38275 | 3.33945 | 4.61233e+06 | 4890 | 220.424ms | 4604 |

----
### Marine IK Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 5778.93 | 759.781 | 2.05578 | 1.03468 | 1.193e+06 | 4890 | 92.9859ms | 4604 |
| Glaze | 2(Loss) | true | 4024.49 | 1091 | 2.35695 | 0.813158 | 1.69274e+06 | 2560 | 113.768ms | 4604 |
| simdjson (reflection) STATISTICAL TIE | 3(Tie) | true | 2377.99 | 1846.4 | 2.29649 | 0.17301 | 143837 | 80 | 223.063ms | 4604 |
| Jsonifier (two-stage) STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 2373.87 | 1849.6 | 2.29623 | 2.84698 | 144304 | 80 | 217.831ms | 4604 |
| simdjson (ondemand) STATISTICAL TIE | 3(Tie) | true | 2341.47 | 1875.2 | 3.02859 | 1.4574 | 129013 | 40 | 219.665ms | 4604 |

----
### Marine IK Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 8311.57 | 2093.44 | 1.4378 | 0.0600893 | 4.43023e+06 | 4890 | 212.942ms | 18245 |
| Glaze | 2(Loss) | true | 6579.36 | 2644.6 | 1.6364 | 1.79725 | 4.79446e+06 | 2560 | 277.746ms | 18245 |
| Jsonifier (two-stage) | 3(Loss) | true | 4813.86 | 3614.52 | 1.3259 | 0.382508 | 1.12313e+07 | 4890 | 347.423ms | 18245 |
| simdjson (reflection) STATISTICAL TIE | 4(Tie) | true | 4380.61 | 3972 | 4.36118 | 1.9926 | 9.60234e+06 | 320 | 395.022ms | 18245 |
| simdjson (ondemand) STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 4223.86 | 4119.4 | 1.51515 | 3.32079 | 9.97291e+06 | 2560 | 417.909ms | 18245 |

----
### Marine IK Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 9727.07 | 1788.8 | 3.07084 | 0.179211 | 241394 | 80 | 210.77ms | 18245 |
| Glaze STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 5109.66 | 3405.27 | 3.70393 | 6.57436 | 7.77925e+07 | 4890 | 327.392ms | 18245 |
| simdjson (reflection) STATISTICAL TIE | 2(Tie) | true | 4980.48 | 3493.6 | 0.874266 | 1.55546 | 298527 | 320 | 506.5ms | 18245 |
| Jsonifier (two-stage) | 4(Loss) | true | 1865.01 | 9329.6 | 0.811216 | 0.0514227 | 916471 | 160 | 372.157ms | 18245 |
| simdjson (ondemand) | 5(Loss) | true | 1631.23 | 10666.7 | 0.791681 | 0.63593 | 213934 | 30 | 419.094ms | 18245 |

----
### Mesh Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Mesh%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Mesh%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 731.334 | 1589.6 | 0.881418 | 0.947159 | 251275 | 1280 | 175.831ms | 1219 |
| Jsonifier (two-stage) | 2(Loss) | true | 588.146 | 1976.6 | 0.858903 | 1.19964 | 737846 | 2560 | 207.489ms | 1219 |
| simdjson (reflection) STATISTICAL TIE | 3(Tie) | true | 540.611 | 2150.4 | 2.72272 | 0.8 | 137121 | 40 | 237.116ms | 1219 |
| Glaze STATISTICAL TIE | 3(Tie) | true | 521.969 | 2227.2 | 2.16781 | 0.854701 | 186487 | 80 | 267.835ms | 1219 |
| simdjson (ondemand) | 5(Loss) | true | 400.983 | 2899.2 | 2.2478 | 1.56951 | 339750 | 80 | 295.049ms | 1219 |

----
### Mesh Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Mesh%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Mesh%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier STATISTICAL TIE | 1(Tie) | true | 796.908 | 1458.8 | 3.67721 | 0.327958 | 3.68332e+06 | 1280 | 166.727ms | 1219 |
| Glaze STATISTICAL TIE | 1(Tie) | true | 777.299 | 1495.6 | 0.743864 | 0.940522 | 316853 | 2560 | 187.049ms | 1219 |
| Jsonifier (two-stage) DID NOT CONVERGE | -(Loss) | false | 736.897 | 1577.6 | 1.78237 | 3.5225 | 253012 | 320 | 213.057ms | 1219 |
| simdjson (ondemand) | 4(Loss) | true | 598.501 | 1942.4 | 2.74865 | 0.247729 | 3.64861e+06 | 1280 | 307.537ms | 1219 |
| simdjson (reflection) DID NOT CONVERGE | -(Loss) | false | 553.796 | 2099.2 | 2.76736 | 3.79747 | 101242 | 30 | 237.894ms | 1219 |

----
### Mesh Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Mesh%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Mesh%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (reflection) STATISTICAL TIE | 1(Tie) | true | 1551.02 | 769.2 | 2.19506 | 0.470219 | 182453 | 640 | 85.8312ms | 1251 |
| Jsonifier STATISTICAL TIE | 1(Tie) | true | 1458.14 | 818.2 | 2.77128 | 0.788372 | 1.31619e+06 | 2560 | 84.501ms | 1251 |
| Glaze | 3(Loss) | true | 905.96 | 1243.2 | 2.84526 | 0.387597 | 200191 | 160 | 144.505ms | 1181 |

----
### Mesh Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Mesh%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Mesh%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (reflection) STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 1644.22 | 725.6 | 3.48188 | 3.3049 | 204255 | 320 | 82.933ms | 1251 |
| Jsonifier STATISTICAL TIE | 1(Tie) | true | 1527.62 | 780.983 | 2.42943 | 1.92349 | 1.76036e+06 | 4890 | 81.036ms | 1251 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 961.654 | 1171.2 | 5.41593 | 6.39535 | 160941 | 40 | 155.826ms | 1181 |

----
### Mesh Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Mesh%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Mesh%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 1030.19 | 1996.8 | 0.82117 | 0 | 10754.6 | 40 | 229.187ms | 2157 |
| simdjson (reflection) STATISTICAL TIE | 2(Tie) | true | 937.079 | 2195.2 | 2.94927 | 0.290698 | 167663 | 40 | 259.323ms | 2157 |
| Jsonifier STATISTICAL TIE | 2(Tie) | true | 916.399 | 2244.74 | 1.37347 | 1.47745 | 4.64816e+06 | 4890 | 228.684ms | 2157 |
| simdjson (ondemand) | 4(Loss) | true | 765.851 | 2686 | 0.724319 | 1.12952 | 242243 | 640 | 335.554ms | 2157 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 682.326 | 3014.8 | 2.53417 | 3.31734 | 7.47131e+06 | 1280 | 382.081ms | 2157 |

----
### Mesh Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Mesh%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Mesh%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Glaze STATISTICAL TIE | 1(Tie) | true | 1173.59 | 1752.8 | 1.41303 | 2.01252 | 196299 | 320 | 229.529ms | 2157 |
| Jsonifier (two-stage) STATISTICAL TIE | 1(Tie) | true | 1152.04 | 1785.6 | 2.20892 | 0.722022 | 248913 | 160 | 219.125ms | 2157 |
| simdjson (ondemand) STATISTICAL TIE | 1(Tie) | true | 1120.66 | 1835.6 | 1.90226 | 0.282486 | 780323 | 640 | 240.216ms | 2157 |
| Jsonifier STATISTICAL TIE | 4(Tie) | true | 1093.49 | 1881.2 | 1.60533 | 1.04156 | 2.33474e+06 | 2560 | 214.387ms | 2157 |
| simdjson (reflection) STATISTICAL TIE | 4(Tie) | true | 1078.58 | 1907.2 | 2.58595 | 1.10619 | 97295.8 | 40 | 422.239ms | 2157 |

----
### Mesh Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Mesh%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Mesh%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 2411.85 | 1014.63 | 1.85942 | 3.54414 | 1.74051e+06 | 4890 | 128.805ms | 2566 |
| Glaze | 2(Loss) | true | 1193.76 | 2002.8 | 2.35151 | 1.11066 | 1.41954e+06 | 640 | 241.585ms | 2507 |
| simdjson (reflection) | 3(Loss) | true | 217.747 | 11238.4 | 2.14675 | 0.528701 | 1.7462e+06 | 30 | 1379.2ms | 2566 |

----
### Mesh Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Mesh%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Mesh%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 3022.64 | 809.6 | 1.40283 | 3.26531 | 165106 | 1280 | 91.4801ms | 2566 |
| Glaze | 2(Loss) | true | 1367.61 | 1748.2 | 0.773819 | 1.65392 | 234245 | 1280 | 183.396ms | 2507 |
| simdjson (reflection) | 3(Loss) | true | 231.683 | 10562.4 | 1.04838 | 0.00757346 | 3.92383e+06 | 320 | 1453.37ms | 2566 |

----
### Mesh Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Mesh%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Mesh%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 1775.4 | 654.8 | 1.44615 | 2.58852 | 229554 | 2560 | 78.743ms | 1219 |
| Glaze STATISTICAL TIE | 1(Tie) | true | 1751.32 | 663.8 | 2.00546 | 0.390156 | 226836 | 1280 | 79.1222ms | 1219 |
| Jsonifier STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 1620.93 | 717.2 | 4.61751 | 9.8652 | 701902 | 640 | 77.6351ms | 1219 |
| simdjson (reflection) STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 1348.85 | 861.867 | 7.46603 | 0.980392 | 124217 | 30 | 111.903ms | 1219 |
| simdjson (ondemand) STATISTICAL TIE | 4(Tie) | true | 1284.56 | 905 | 1.73184 | 1.4574 | 314430 | 1280 | 92.49ms | 1219 |

----
### Mesh Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Mesh%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Mesh%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 2549.41 | 456 | 6.14416 | 0.352113 | 251191 | 320 | 57.9341ms | 1219 |
| Glaze | 2(Loss) | true | 2167.93 | 536.239 | 2.2781 | 1.69774 | 729745 | 4890 | 57.2772ms | 1219 |
| simdjson (ondemand) | 3(Loss) | true | 1860.64 | 624.8 | 2.18213 | 0.951173 | 237932 | 1280 | 67.8651ms | 1219 |
| Jsonifier (two-stage) | 4(Loss) | true | 1737.57 | 669.055 | 1.01381 | 0.260105 | 224979 | 4890 | 70.3181ms | 1219 |
| simdjson (reflection) | 5(Loss) | true | 1486.8 | 781.9 | 1.09349 | 1.00025 | 187144 | 2560 | 82.623ms | 1219 |

----
### Mesh Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Mesh%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Mesh%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3015.61 | 682.143 | 1.10861 | 0.0229885 | 279650 | 4890 | 71.9332ms | 2157 |
| Jsonifier (two-stage) | 2(Loss) | true | 2818.14 | 729.94 | 0.899461 | 1.14568 | 210789 | 4890 | 77.737ms | 2157 |
| Glaze | 3(Loss) | true | 2627.84 | 782.8 | 1.05545 | 0.584201 | 174748 | 2560 | 82.537ms | 2157 |
| simdjson (ondemand) | 4(Loss) | true | 2182.81 | 942.4 | 2.03481 | 0.511945 | 58835.6 | 160 | 110.307ms | 2157 |
| simdjson (reflection) | 5(Loss) | true | 822.041 | 2502.4 | 3.22442 | 0.0853242 | 260422 | 40 | 128.703ms | 2157 |

----
### Mesh Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Mesh%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Mesh%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Glaze STATISTICAL TIE | 1(Tie) | true | 3236.69 | 635.55 | 1.1878 | 0.102153 | 278672 | 4890 | 66.8838ms | 2157 |
| Jsonifier STATISTICAL TIE | 1(Tie) | true | 3104.55 | 662.6 | 2.07189 | 1.25306 | 241239 | 1280 | 66.8452ms | 2157 |
| Jsonifier (two-stage) STATISTICAL TIE | 3(Tie) | true | 2964.09 | 694 | 2.65182 | 1.86652 | 216763 | 640 | 88.0681ms | 2157 |
| simdjson (ondemand) STATISTICAL TIE | 3(Tie) | true | 2791.9 | 736.8 | 1.68907 | 0.326797 | 198247 | 1280 | 93.9909ms | 2157 |
| simdjson (reflection) | 5(Loss) | true | 2416.68 | 851.2 | 4.80843 | 0 | 134017 | 80 | 115.343ms | 2157 |

----
### Semantic Scholar Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1448.14 | 2272 | 2.18081 | 2.20386 | 196401 | 80 | 273.666ms | 3450 |
| Jsonifier (two-stage) | 2(Loss) | true | 1278.04 | 2574.4 | 1.63827 | 0.679012 | 284605 | 160 | 336.649ms | 3450 |
| Glaze | 3(Loss) | true | 1141.15 | 2883.2 | 0.987972 | 2.03851 | 129825 | 160 | 346.511ms | 3450 |
| simdjson (ondemand) STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 972.504 | 3383.2 | 3.22894 | 4.01725 | 3.81878e+06 | 320 | 408.684ms | 3450 |
| simdjson (reflection) STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 958.407 | 3432.97 | 1.26379 | 5.27138 | 9.20438e+06 | 4890 | 363.555ms | 3450 |

----
### Semantic Scholar Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 1886.57 | 1744 | 3.05745 | 5.70934 | 227458 | 80 | 303.857ms | 3450 |
| Jsonifier (two-stage) | 2(Loss) | true | 1674.56 | 1964.8 | 1.50359 | 1.18026 | 34910.5 | 40 | 382.68ms | 3450 |
| Glaze | 3(Loss) | true | 1432.01 | 2297.6 | 1.69379 | 0.701262 | 242318 | 160 | 401.761ms | 3450 |
| simdjson (ondemand) DID NOT CONVERGE | -(Loss) | false | 1222.57 | 2691.2 | 1.4657 | 5.71749 | 248944 | 160 | 391.968ms | 3450 |
| simdjson (reflection) | 5(Loss) | true | 1006.29 | 3269.6 | 4.1039 | 0.0733496 | 1.15229e+07 | 640 | 407.822ms | 3450 |

----
### Semantic Scholar Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (reflection) | 1(Win) | true | 9061.06 | 363.112 | 1.90276 | 1.9677 | 233430 | 4890 | 47.8641ms | 3450 |
| Jsonifier DID NOT CONVERGE | -(Loss) | false | 3719.45 | 884.587 | 2.95076 | 2.79922 | 3.33164e+06 | 4890 | 60.6638ms | 3450 |
| Glaze | 3(Loss) | true | 2920.97 | 1126.4 | 4.80054 | 2.32558 | 116957 | 40 | 143.884ms | 3450 |

----
### Semantic Scholar Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 12933.1 | 254.4 | 9.64608 | 4.60526 | 192702 | 320 | 42.9719ms | 3450 |
| simdjson (reflection) STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 12105.1 | 271.8 | 3.24755 | 5.95156 | 199457 | 2560 | 34.5789ms | 3450 |
| Glaze | 3(Loss) | true | 1717.57 | 1915.6 | 3.03034 | 0.440436 | 2.15662e+06 | 640 | 133.289ms | 3450 |

----
### Semantic Scholar Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 1600.69 | 2574.4 | 1.5505 | 5.12972 | 254928 | 160 | 398.808ms | 4321 |
| Jsonifier STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 1582.01 | 2604.8 | 3.02222 | 5.70518 | 3.96625e+06 | 640 | 317.343ms | 4321 |
| simdjson (reflection) | 3(Loss) | true | 1341.41 | 3072 | 0.643685 | 0.104058 | 250247 | 640 | 321.394ms | 4321 |
| simdjson (ondemand) STATISTICAL TIE | 4(Tie) | true | 1277.7 | 3225.2 | 0.510512 | 0.711966 | 694010 | 2560 | 340.985ms | 4321 |
| Glaze STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 1240.54 | 3321.8 | 1.40021 | 4.6884 | 2.76913e+06 | 1280 | 411.181ms | 4321 |

----
### Semantic Scholar Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier STATISTICAL TIE | 1(Tie) | true | 1717.58 | 2399.2 | 4.56653 | 0.365449 | 3.8411e+06 | 320 | 281.194ms | 4321 |
| simdjson (reflection) STATISTICAL TIE | 1(Tie) | true | 1683.62 | 2447.6 | 0.841246 | 1.07367 | 271336 | 640 | 373.93ms | 4321 |
| simdjson (ondemand) STATISTICAL TIE | 1(Tie) | true | 1643.07 | 2508 | 1.35987 | 1.71966 | 372219 | 320 | 390.7ms | 4321 |
| Jsonifier (two-stage) STATISTICAL TIE | 1(Tie) | true | 1592.54 | 2587.59 | 1.02149 | 0.239442 | 3.41637e+06 | 4890 | 368.254ms | 4321 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 1537.85 | 2679.6 | 1.83621 | 3.16565 | 1.54941e+06 | 640 | 381.993ms | 4321 |

----
### Semantic Scholar Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 13162.5 | 337.2 | 3.93461 | 1.17233 | 225314 | 1280 | 37.8552ms | 4654 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 3171.49 | 1399.47 | 6.42917 | 0 | 242860 | 30 | 176.068ms | 4654 |
| simdjson (reflection) DID NOT CONVERGE | -(Loss) | false | 372.437 | 11917.2 | 0.875566 | 4.41771 | 6.96797e+06 | 640 | 1215.99ms | 4654 |

----
### Semantic Scholar Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 13000.6 | 341.4 | 3.90002 | 9.28297 | 226919 | 1280 | 38.4389ms | 4654 |
| Glaze | 2(Loss) | true | 3414.15 | 1300 | 1.98293 | 1.05721 | 212642 | 320 | 134.285ms | 4654 |
| simdjson (reflection) | 3(Loss) | true | 394.932 | 11238.4 | 1.57648 | 0.528701 | 941685 | 30 | 1289.66ms | 4654 |

----
### Semantic Scholar Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3438.01 | 957 | 0.629751 | 0.188442 | 46491.3 | 1280 | 102.03ms | 3450 |
| simdjson (reflection) | 2(Loss) | true | 2670.6 | 1232 | 2.87904 | 0.522193 | 201297 | 160 | 142.981ms | 3450 |
| simdjson (ondemand) | 3(Loss) | true | 2324.88 | 1415.2 | 3.40071 | 2.01845 | 741183 | 320 | 160.167ms | 3450 |
| Glaze | 4(Loss) | true | 1555.79 | 2114.8 | 1.65716 | 0.896947 | 1.57209e+06 | 1280 | 224.158ms | 3450 |
| Jsonifier (two-stage) DID NOT CONVERGE | -(Loss) | false | 1249.88 | 2632.4 | 1.79198 | 17.6552 | 1.42413e+06 | 640 | 167.474ms | 3450 |

----
### Semantic Scholar Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) DID NOT CONVERGE | -(Win) | false | 4158.46 | 791.2 | 3.00822 | 4.90385 | 181276 | 320 | 120.494ms | 3450 |
| Jsonifier DID NOT CONVERGE | -(Loss) | false | 3685.23 | 892.8 | 4.08048 | 4.88722 | 106175 | 80 | 142.523ms | 3450 |
| simdjson (ondemand) STATISTICAL TIE | 3(Tie) | true | 2749.14 | 1196.8 | 3.19317 | 1.94208 | 1.86938e+06 | 1280 | 138.905ms | 3450 |
| simdjson (reflection) STATISTICAL TIE | 3(Tie) | true | 2651.66 | 1240.8 | 3.85051 | 0.831202 | 730448 | 320 | 128.2ms | 3450 |
| Glaze | 5(Loss) | true | 1865.85 | 1763.36 | 0.437403 | 0.677339 | 290908 | 4890 | 186.504ms | 3450 |

----
### Semantic Scholar Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 4018.36 | 1025.5 | 0.498553 | 0.815965 | 66916.7 | 2560 | 115.429ms | 4321 |
| Jsonifier | 2(Loss) | true | 3757.82 | 1096.6 | 0.813924 | 1.08776 | 101971 | 1280 | 113.469ms | 4321 |
| simdjson (reflection) | 3(Loss) | true | 3100.94 | 1328.9 | 0.601058 | 1.98432 | 311978 | 4890 | 144.287ms | 4321 |
| simdjson (ondemand) | 4(Loss) | true | 2357.18 | 1748.2 | 2.21957 | 0 | 3.85444e+06 | 2560 | 160.375ms | 4321 |
| Glaze | 5(Loss) | true | 1670.97 | 2466.13 | 3.57118 | 1.40351 | 232690 | 30 | 258.545ms | 4321 |

----
### Semantic Scholar Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier STATISTICAL TIE | 1(Tie) | true | 4141.53 | 995 | 0.40446 | 0.464459 | 20730.4 | 1280 | 112.896ms | 4321 |
| Jsonifier (two-stage) STATISTICAL TIE | 1(Tie) | true | 4127.43 | 998.4 | 1.42843 | 0 | 6101.63 | 30 | 111.191ms | 4321 |
| simdjson (ondemand) STATISTICAL TIE | 3(Tie) | true | 3256.03 | 1265.6 | 1.40389 | 1.4753 | 202041 | 640 | 130.182ms | 4321 |
| simdjson (reflection) STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 3051.56 | 1350.4 | 5.67859 | 6.20805 | 235215 | 40 | 191.253ms | 4321 |
| Glaze | 5(Loss) | true | 1909.2 | 2158.4 | 1.69774 | 1.12444 | 214844 | 160 | 264.485ms | 4321 |

----
### Twitter Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Twitter%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Twitter%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2089.78 | 1318.4 | 2.81954 | 2.36967 | 221091 | 160 | 174.456ms | 2889 |
| Jsonifier (two-stage) | 2(Loss) | true | 1452.61 | 1896.7 | 1.80492 | 0.529501 | 5.73092e+06 | 4890 | 190.586ms | 2889 |
| simdjson (ondemand) | 3(Loss) | true | 1270.83 | 2168 | 1.40045 | 0.0738552 | 147495 | 160 | 240.66ms | 2889 |
| Glaze | 4(Loss) | true | 577.07 | 4774.4 | 1.04966 | 0.810811 | 200922 | 80 | 288.892ms | 2889 |
| simdjson (reflection) DID NOT CONVERGE | -(Loss) | false | 486.933 | 5658.2 | 2.42777 | 8.30686 | 2.41535e+07 | 1280 | 409.744ms | 2889 |

----
### Twitter Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Twitter%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Twitter%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2593.34 | 1062.4 | 2.68038 | 1.19048 | 64872.3 | 80 | 174.286ms | 2889 |
| Glaze | 2(Loss) | true | 1822.8 | 1511.5 | 1.46643 | 0.0926685 | 2.40242e+06 | 4890 | 174.612ms | 2889 |
| Jsonifier (two-stage) DID NOT CONVERGE | -(Loss) | false | 1699.88 | 1620.8 | 1.72309 | 4.75698 | 249589 | 320 | 183.441ms | 2889 |
| simdjson (reflection) | 4(Loss) | true | 1345.3 | 2048 | 1.13027 | 0.156006 | 85732.6 | 160 | 251.859ms | 2889 |
| simdjson (ondemand) DID NOT CONVERGE | -(Loss) | false | 1212.43 | 2272.43 | 1.12917 | 7.70726 | 3.21965e+06 | 4890 | 278.433ms | 2889 |

----
### Twitter Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Twitter%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Twitter%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 10639.1 | 265.6 | 9.34492 | 3.10559 | 197132 | 320 | 32.8338ms | 2963 |
| simdjson (reflection) STATISTICAL TIE | 1(Tie) | true | 9027.91 | 313 | 4.15721 | 0.949367 | 216722 | 1280 | 44.4762ms | 2963 |
| Glaze | 3(Loss) | true | 2544.72 | 1110.43 | 1.26385 | 2.01495 | 963128 | 4890 | 114.954ms | 2963 |

----
### Twitter Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Twitter%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Twitter%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (reflection) DID NOT CONVERGE | -(Win) | false | 10164.5 | 278 | 6.39821 | 0.143678 | 202482 | 640 | 35.4911ms | 2963 |
| Jsonifier | 2(Loss) | true | 8445.12 | 334.6 | 3.95575 | 2.04918 | 224244 | 1280 | 40.258ms | 2963 |
| Glaze | 3(Loss) | true | 3094.32 | 913.2 | 3.49004 | 2.39419 | 1.30018e+06 | 1280 | 95.999ms | 2963 |

----
### Twitter Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2385.44 | 1522.4 | 0.931193 | 2.09227 | 257245 | 1280 | 172.266ms | 3808 |
| Jsonifier (two-stage) | 2(Loss) | true | 2033.82 | 1785.6 | 2.85117 | 0.722022 | 207351 | 80 | 229.884ms | 3808 |
| Glaze | 3(Loss) | true | 1833.12 | 1981.1 | 0.395418 | 0.607064 | 157096 | 2560 | 219.015ms | 3808 |
| simdjson (ondemand) | 4(Loss) | true | 1605.95 | 2261.33 | 3.80275 | 1.48699 | 221843 | 30 | 255.785ms | 3808 |
| simdjson (reflection) | 5(Loss) | true | 1262.06 | 2877.5 | 3.41619 | 0.625962 | 2.47375e+07 | 2560 | 310.266ms | 3808 |

----
### Twitter Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2805.17 | 1294.61 | 0.824899 | 0.598814 | 557680 | 4890 | 158.331ms | 3808 |
| Glaze | 2(Loss) | true | 2113.36 | 1718.4 | 2.09849 | 2.09125 | 208056 | 160 | 272.443ms | 3808 |
| Jsonifier (two-stage) DID NOT CONVERGE | -(Loss) | false | 1941.61 | 1870.4 | 2.05589 | 4.64927 | 236587 | 160 | 251.139ms | 3808 |
| simdjson (reflection) STATISTICAL TIE | 4(Tie) | true | 1722.98 | 2107.73 | 2.95125 | 0.816327 | 116082 | 30 | 372.263ms | 3808 |
| simdjson (ondemand) STATISTICAL TIE | 4(Tie) | true | 1702.31 | 2133.33 | 3.32182 | 0.398406 | 150657 | 30 | 304.569ms | 3808 |

----
### Twitter Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 12073.3 | 339.658 | 2.48065 | 1.23937 | 347154 | 4890 | 36.2888ms | 4300 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 2652.52 | 1546 | 0.88091 | 3.89158 | 474812 | 2560 | 155.975ms | 4300 |
| simdjson (reflection) | 3(Loss) | true | 381.059 | 10761.6 | 1.37804 | 0.0892857 | 1.75942e+06 | 80 | 1082.74ms | 4300 |

----
### Twitter Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 13542.9 | 302.8 | 6.02305 | 2.94872 | 212875 | 640 | 36.3558ms | 4300 |
| Glaze | 2(Loss) | true | 3069 | 1336.2 | 2.13128 | 0.698573 | 1.03809e+06 | 1280 | 136.881ms | 4300 |
| simdjson (reflection) | 3(Loss) | true | 385.403 | 10640.3 | 0.361424 | 0.130465 | 3.78602e+06 | 2560 | 1095.69ms | 4300 |

----
### Twitter Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Twitter%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Twitter%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) STATISTICAL TIE | 1(Tie) | true | 3931.46 | 700.8 | 1.32598 | 0.8926 | 221055 | 2560 | 77.2969ms | 2889 |
| Jsonifier STATISTICAL TIE | 1(Tie) | true | 3903.86 | 705.754 | 1.13739 | 0.951764 | 315092 | 4890 | 72.6582ms | 2889 |
| simdjson (reflection) | 3(Loss) | true | 2999.64 | 918.5 | 0.785568 | 1.15639 | 133280 | 2560 | 97.4971ms | 2889 |
| simdjson (ondemand) | 4(Loss) | true | 2868.01 | 960.654 | 1.56914 | 1.31348 | 1.11113e+06 | 4890 | 107.46ms | 2889 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 1930.47 | 1427.2 | 5.63165 | 0.446429 | 258405 | 40 | 161.632ms | 2889 |

----
### Twitter Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Twitter%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Twitter%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4122.03 | 668.4 | 1.98474 | 1.82139 | 225264 | 1280 | 72.2209ms | 2889 |
| Jsonifier (two-stage) DID NOT CONVERGE | -(Loss) | false | 3714.3 | 741.772 | 0.92159 | 9.7711 | 228520 | 4890 | 89.2288ms | 2889 |
| simdjson (reflection) STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 3108.26 | 886.4 | 1.36672 | 7.26041 | 187856 | 1280 | 108.453ms | 2889 |
| simdjson (ondemand) STATISTICAL TIE | 3(Tie) | true | 2958.73 | 931.2 | 2.76302 | 0.342466 | 105919 | 160 | 93.214ms | 2889 |
| Glaze | 5(Loss) | true | 1759.81 | 1565.6 | 1.9034 | 1.95391 | 568332 | 640 | 178.899ms | 2889 |

----
### Twitter Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Twitter%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Twitter%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4501.23 | 806.8 | 1.3871 | 1.07896 | 160309 | 1280 | 89.662ms | 3808 |
| simdjson (reflection) STATISTICAL TIE | 2(Tie) | true | 3487.99 | 1041.17 | 0.366024 | 0.528196 | 71018.5 | 4890 | 114.348ms | 3808 |
| Jsonifier (two-stage) STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 3426.03 | 1060 | 1.91822 | 3.82871 | 1.05839e+06 | 2560 | 112.8ms | 3808 |
| simdjson (ondemand) | 4(Loss) | true | 3123.14 | 1162.8 | 2.20549 | 0.518672 | 1.68369e+06 | 2560 | 121.8ms | 3808 |
| Glaze | 5(Loss) | true | 2070.94 | 1753.6 | 2.32342 | 0.544465 | 265606 | 160 | 225.074ms | 3808 |

----
### Twitter Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Twitter%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Twitter%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4651.12 | 780.8 | 4.2507 | 0.813008 | 176247 | 160 | 90.485ms | 3808 |
| Jsonifier (two-stage) DID NOT CONVERGE | -(Loss) | false | 4093.32 | 887.2 | 2.16679 | 3.39721 | 118257 | 320 | 97.6451ms | 3808 |
| simdjson (reflection) STATISTICAL TIE | 3(Tie) | true | 3614.24 | 1004.8 | 1.07456 | 0.641026 | 4663.14 | 40 | 142.561ms | 3808 |
| simdjson (ondemand) STATISTICAL TIE | 3(Tie) | true | 3606.35 | 1007 | 0.885744 | 0.690335 | 101832 | 1280 | 108.338ms | 3808 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 1857.78 | 1954.8 | 2.27043 | 7.53075 | 2.52133e+06 | 1280 | 182.015ms | 3808 |

----
### Update Center Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Update%20Center%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Update%20Center%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) STATISTICAL TIE | 1(Tie) | true | 1594 | 2726.4 | 2.70117 | 0.15625 | 216941 | 40 | 310.03ms | 4557 |
| Glaze STATISTICAL TIE | 1(Tie) | true | 1593.3 | 2727.6 | 0.707926 | 0.102549 | 238625 | 640 | 319.903ms | 4557 |
| simdjson (ondemand) | 3(Loss) | true | 1477.29 | 2941.8 | 0.290779 | 0.526244 | 93661.9 | 1280 | 317.99ms | 4557 |
| simdjson (reflection) | 4(Loss) | true | 1191.31 | 3648 | 1.98647 | 0.34965 | 6.72177e+06 | 1280 | 364.4ms | 4557 |
| Jsonifier DID NOT CONVERGE | -(Loss) | false | 814.998 | 5332.4 | 3.35686 | 13.2548 | 2.05066e+07 | 640 | 335.757ms | 4557 |

----
### Update Center Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Update%20Center%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Update%20Center%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2599.84 | 1671.6 | 0.95085 | 1.97657 | 323369 | 1280 | 213.19ms | 4557 |
| Glaze STATISTICAL TIE | 2(Tie) | true | 2036.12 | 2134.4 | 1.28449 | 0.596125 | 120263 | 160 | 284.652ms | 4557 |
| Jsonifier (two-stage) STATISTICAL TIE | 2(Tie) | true | 2034.4 | 2136.2 | 0.627811 | 0.764151 | 230225 | 1280 | 269.674ms | 4557 |
| simdjson (reflection) | 4(Loss) | true | 1737.25 | 2501.6 | 0.571267 | 0.344966 | 522822 | 2560 | 296.259ms | 4557 |
| simdjson (ondemand) | 5(Loss) | true | 1642.31 | 2646.2 | 0.615737 | 1.15443 | 339817 | 1280 | 328.896ms | 4557 |

----
### Update Center Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Update%20Center%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Update%20Center%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 12659.6 | 357.301 | 2.40028 | 2.82823 | 359668 | 4890 | 37.8209ms | 4743 |
| simdjson (reflection) STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 12026.8 | 376.1 | 2.70704 | 3.89503 | 265360 | 2560 | 38.9268ms | 4743 |
| Glaze | 3(Loss) | true | 4176.23 | 1083.1 | 0.577921 | 0.560044 | 100303 | 2560 | 112.491ms | 4743 |

----
### Update Center Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Update%20Center%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Update%20Center%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (reflection) STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 13807.3 | 327.6 | 5.4837 | 2.1197 | 413091 | 1280 | 38.465ms | 4743 |
| Jsonifier STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 13721.1 | 329.659 | 2.15215 | 3.92777 | 246141 | 4890 | 34.708ms | 4743 |
| Glaze | 3(Loss) | true | 5625.84 | 804.018 | 0.743137 | 2.24705 | 174573 | 4890 | 85.537ms | 4743 |

----
### Update Center Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Update%20Center%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Update%20Center%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1880.17 | 2694.4 | 1.69735 | 2.18447 | 334646 | 160 | 311.066ms | 5312 |
| Jsonifier (two-stage) | 2(Loss) | true | 1702.26 | 2976 | 1.91578 | 1.38081 | 130022 | 40 | 456.144ms | 5312 |
| Glaze | 3(Loss) | true | 1552.68 | 3262.7 | 1.98243 | 1.33958 | 1.071e+07 | 2560 | 324.903ms | 5312 |
| simdjson (reflection) STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 1382.62 | 3664 | 1.77347 | 3.15315 | 337790 | 80 | 420.494ms | 5312 |
| simdjson (ondemand) STATISTICAL TIE | 4(Tie) | true | 1372.73 | 3690.4 | 2.25975 | 1.72561 | 1.78036e+07 | 2560 | 520.745ms | 5312 |

----
### Update Center Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Update%20Center%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Update%20Center%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2650.28 | 1911.47 | 2.99359 | 0 | 98228.7 | 30 | 284.141ms | 5312 |
| Jsonifier (two-stage) | 2(Loss) | true | 2182.58 | 2321.07 | 3.77406 | 1.11524 | 230205 | 30 | 429.447ms | 5312 |
| Glaze | 3(Loss) | true | 1827.17 | 2772.55 | 1.3081 | 0.860273 | 6.43203e+06 | 4890 | 345.132ms | 5312 |
| simdjson (reflection) | 4(Loss) | true | 1583.2 | 3199.8 | 1.85159 | 0.464678 | 8.98619e+06 | 2560 | 375.712ms | 5312 |
| simdjson (ondemand) DID NOT CONVERGE | -(Loss) | false | 1015.3 | 4989.6 | 4.83159 | 3.98466 | 1.85978e+07 | 320 | 567.182ms | 5312 |

----
### Update Center Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Update%20Center%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Update%20Center%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 8794.5 | 636 | 2.19033 | 1.05787 | 248396 | 1280 | 69.8291ms | 5865 |
| Glaze | 2(Loss) | true | 1542.72 | 3625.6 | 1.60091 | 1.81976 | 269517 | 80 | 231.012ms | 5865 |
| simdjson (reflection) | 3(Loss) | true | 404.608 | 13824 | 1.66957 | 1.0989 | 2.13076e+06 | 40 | 2131.9ms | 5865 |

----
### Update Center Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Update%20Center%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Update%20Center%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 5566.58 | 1004.8 | 1.07456 | 0.641026 | 4663.14 | 40 | 49.5721ms | 5865 |
| Glaze | 2(Loss) | true | 3623.31 | 1543.7 | 2.04052 | 1.59932 | 2.54007e+06 | 2560 | 181.806ms | 5865 |
| simdjson (reflection) | 3(Loss) | true | 409.058 | 13673.6 | 2.21617 | 0.163551 | 7.34616e+06 | 80 | 1789.08ms | 5865 |

----
### Update Center Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Update%20Center%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Update%20Center%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) STATISTICAL TIE | 1(Tie) | true | 3889.99 | 1117.2 | 3.32992 | 1.13274 | 1.77149e+06 | 1280 | 162.155ms | 4557 |
| simdjson (ondemand) STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 3728.46 | 1165.6 | 1.28604 | 2.60695 | 143809 | 640 | 164.871ms | 4557 |
| Jsonifier | 3(Loss) | true | 3625.2 | 1198.8 | 1.34595 | 2.31421 | 166621 | 640 | 135.574ms | 4557 |
| simdjson (reflection) | 4(Loss) | true | 3268.76 | 1329.52 | 2.4239 | 1.05494 | 5.07844e+06 | 4890 | 130.031ms | 4557 |
| Glaze | 5(Loss) | true | 2456.97 | 1768.8 | 1.88156 | 0.427832 | 2.83551e+06 | 2560 | 180.162ms | 4557 |

----
### Update Center Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Update%20Center%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Update%20Center%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 5205.91 | 834.8 | 1.83443 | 0.619048 | 150089 | 640 | 113.007ms | 4557 |
| simdjson (reflection) STATISTICAL TIE | 2(Tie) | true | 4352.86 | 998.4 | 1.42843 | 0 | 6101.63 | 30 | 118.242ms | 4557 |
| Jsonifier STATISTICAL TIE | 2(Tie) | true | 4165.93 | 1043.2 | 1.678 | 0.609756 | 24513.8 | 80 | 136.235ms | 4557 |
| simdjson (ondemand) | 4(Loss) | true | 4055.76 | 1071.54 | 0.383849 | 0.89787 | 82726.3 | 4890 | 123.473ms | 4557 |
| Glaze | 5(Loss) | true | 3011.29 | 1443.2 | 1.94709 | 0.669643 | 252683 | 320 | 178.273ms | 4557 |

----
### Update Center Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Update%20Center%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Update%20Center%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 5074.04 | 998.4 | 1.42843 | 0 | 6101.63 | 30 | 113.265ms | 5312 |
| simdjson (reflection) | 2(Loss) | true | 4387.6 | 1154.6 | 0.656752 | 0.534114 | 147200 | 2560 | 123.215ms | 5312 |
| Jsonifier STATISTICAL TIE | 3(Tie) | true | 3779.41 | 1340.4 | 2.47744 | 2.10238 | 705755 | 640 | 142.542ms | 5312 |
| simdjson (ondemand) STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 3441.52 | 1472 | 6.64141 | 0.290698 | 382293 | 40 | 153.801ms | 5312 |
| Glaze | 5(Loss) | true | 2764.03 | 1832.8 | 0.700998 | 0.174902 | 211288 | 1280 | 179.077ms | 5312 |

----
### Update Center Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Update%20Center%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Update%20Center%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 5194.75 | 975.2 | 1.5934 | 1.69355 | 154532 | 640 | 118.053ms | 5312 |
| simdjson (reflection) | 2(Loss) | true | 4600.78 | 1101.1 | 0.592095 | 1.72764 | 108812 | 2560 | 123.83ms | 5312 |
| simdjson (ondemand) | 3(Loss) | true | 4249.93 | 1192 | 2.71343 | 0.404313 | 167382 | 160 | 154.862ms | 5312 |
| Jsonifier DID NOT CONVERGE | -(Loss) | false | 3963.94 | 1278 | 1.50963 | 2.50229 | 952893 | 2560 | 156.568ms | 5312 |
| Glaze | 5(Loss) | true | 2805.05 | 1806 | 0.724621 | 0.616333 | 219214 | 1280 | 195.093ms | 5312 |

----
### Minify Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Minify%20Test.json):

<p align="left"><a href="./graphs/macOS-GCC/Minify%20Test%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Minify%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 6983.17 | 63764.2 | 0.19216 | 0.48661 | 1.92171e+07 | 1280 | 7249.85ms | 466906 |
| simdjson (ondemand) | 2(Loss) | true | 6223.81 | 71544 | 0.721423 | 0.406431 | 8.52465e+07 | 320 | 7894.77ms | 466906 |
| Glaze | 3(Loss) | true | 1258.07 | 353937 | 1.02765 | 1.98925 | 1.69339e+10 | 1280 | 9765.41ms | 466906 |

----
### Minify Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Minify%20Test.json):

<p align="left"><a href="./graphs/macOS-GCC/Minify%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Minify%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 6441.78 | 69123.2 | 1.9233 | 0.639374 | 1.41394e+08 | 80 | 7751.24ms | 466906 |
| simdjson (ondemand) DID NOT CONVERGE | -(Loss) | false | 6012.55 | 74057.8 | 0.35982 | 4.10846 | 3.47233e+08 | 4890 | 7859.1ms | 466906 |
| Glaze | 3(Loss) | true | 1404.67 | 316996 | 0.70176 | 1.91775 | 1.48459e+08 | 30 | 8405.62ms | 466906 |

----
### Prettify Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Prettify%20Test.json):

<p align="left"><a href="./graphs/macOS-GCC/Prettify%20Test%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Prettify%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2482.21 | 268714 | 1.74219 | 1.93125 | 1.75332e+09 | 80 | 7544.63ms | 699405 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 1787.29 | 373194 | 2.83951 | 3.54003 | 1.7967e+10 | 160 | 9674.21ms | 699405 |
| simdjson (ondemand) DID NOT CONVERGE | -(Loss) | false | 1455.28 | 502827 | 0.751685 | 3.24952 | 9.143e+09 | 640 | 6871.42ms | 767297 |

----
### Prettify Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Prettify%20Test.json):

<p align="left"><a href="./graphs/macOS-GCC/Prettify%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Prettify%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2460.05 | 271134 | 1.26675 | 0.0939161 | 3.77484e+09 | 320 | 7697.28ms | 699405 |
| Glaze | 2(Loss) | true | 1899.36 | 351174 | 0.478915 | 1.79913 | 1.81026e+09 | 640 | 9459.86ms | 699405 |
| simdjson (ondemand) DID NOT CONVERGE | -(Loss) | false | 1524.06 | 480133 | 0.64231 | 11.5524 | 6.08685e+09 | 640 | 6625.14ms | 767297 |

----
### Validate Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Minify%20Test.json):

<p align="left"><a href="./graphs/macOS-GCC/Validate%20Test%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Validate%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 1665.07 | 361701 | 0.729741 | 3.99478 | 4.45878e+09 | 640 | 9979.38ms | 631514 |
| Glaze | 2(Loss) | true | 1567.05 | 384326 | 1.47337 | 1.73294 | 2.56517e+09 | 80 | 5090.68ms | 631514 |
