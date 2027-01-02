# Json-Performance: Jsonifier (Fused vs Two-Stage) vs Glaze vs simdjson
Just a bit of performance profiling of some JSON libraries (compiled and run on macOS 25.6.0 using the Clang 23.1.8 compiler).  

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
* **simdjson (reflection):** Not in this run, since this toolchain does not support P2996 static reflection yet.
* **Jsonifier:** We test both the fused scalar structural iteration and the two-stage indexing. On the Sparse tests that means skipping unwanted values straight from the bytes vs. walking the structural index.
* **Summary Rows:** `*(combined)` rows are the best rank across each library's variants, they don't sum with the per-test rows.

---
*Generated with BenchmarkSuite commit: [55f39cf](https://github.com/nihilai-collective/benchmarksuite/commit/55f39cf)*

----
### Bool Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/macOS-Clang/Bool%20Test%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Bool%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 1003.3 | 454092 | 0.500204 | 2.79778 | 1.65094e+09 | 320 | 6222.99ms | 477723 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 879.483 | 518023 | 1.28787 | 4.15892 | 1.78034e+09 | 40 | 7800.83ms | 477723 |
| simdjson (ondemand) | 3(Loss) | true | 294.304 | 1.54803e+06 | 1.35561 | 0.18475 | 1.40922e+11 | 320 | 9764.59ms | 477723 |

----
### Bool Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/macOS-Clang/Bool%20Test%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Bool%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1724.21 | 264232 | 0.521272 | 2.00989 | 2.42834e+09 | 1280 | 6353.94ms | 477723 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 43.2961 | 1.05227e+07 | 2.12244 | 7.11851 | 1.99519e+12 | 40 | 8369.61ms | 477723 |

----
### Bool Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/macOS-Clang/Bool%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Bool%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2537.73 | 179527 | 0.667825 | 2.05634 | 1.83991e+09 | 1280 | 6182.14ms | 477723 |
| Glaze | 2(Loss) | true | 160.04 | 2.84674e+06 | 0.465863 | 2.12884 | 5.27635e+09 | 30 | 6052.09ms | 477723 |

----
### Double Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/macOS-Clang/Double%20Test%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Double%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 648.861 | 2.09749e+06 | 0.386277 | 0.456393 | 1.96932e+09 | 30 | 7126ms | 1427089 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 496.567 | 2.74077e+06 | 0.646694 | 5.60135 | 2.51324e+10 | 80 | 8500.05ms | 1427089 |
| simdjson (ondemand) DID NOT CONVERGE | -(Loss) | false | 263.187 | 5.17115e+06 | 0.930594 | 9.39386 | 9.26306e+10 | 40 | 8297.02ms | 1427089 |

----
### Double Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/macOS-Clang/Double%20Test%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Double%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 240.128 | 5.36496e+06 | 2.91881 | 1.67675 | 7.3564e+11 | 30 | 7777.08ms | 1350860 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 92.1589 | 1.39781e+07 | 1.93714 | 15.8039 | 2.93279e+12 | 40 | 10882.5ms | 1350784 |

----
### Double Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/macOS-Clang/Double%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Double%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 762.788 | 1.68891e+06 | 2.82113 | 0.966977 | 6.81053e+10 | 30 | 5555.68ms | 1350860 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 162.052 | 7.94933e+06 | 2.57541 | 8.39475 | 1.67654e+12 | 40 | 5987.67ms | 1350784 |

----
### Int64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/macOS-Clang/Int64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Int64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 463.923 | 1.03122e+06 | 0.631201 | 1.05978 | 6.77894e+09 | 160 | 7369.27ms | 501648 |
| Glaze | 2(Loss) | true | 345.075 | 1.38639e+06 | 0.900774 | 0.733308 | 1.24765e+10 | 80 | 8732.15ms | 501648 |
| simdjson (ondemand) DID NOT CONVERGE | -(Loss) | false | 183.318 | 2.60973e+06 | 4.36997 | 4.35701 | 3.90184e+11 | 30 | 8965.28ms | 501648 |

----
### Int64 Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/macOS-Clang/Int64%20Test%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Int64%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 595.221 | 803750 | 1.13862 | 0.757191 | 3.35009e+09 | 40 | 6485.36ms | 501648 |
| Glaze | 2(Loss) | true | 43.538 | 1.09883e+07 | 1.86237 | 1.08066 | 1.67515e+12 | 40 | 7866.48ms | 501648 |

----
### Int64 Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/macOS-Clang/Int64%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Int64%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 583.531 | 819852 | 1.98718 | 1.11924 | 1.0617e+10 | 40 | 5947.27ms | 501648 |
| Glaze | 2(Loss) | true | 149.011 | 3.21055e+06 | 1.07888 | 0.232157 | 3.59935e+10 | 30 | 7302.9ms | 501648 |

----
### String Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/macOS-Clang/String%20Test%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/String%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 993.986 | 5.87861e+06 | 1.47639 | 4.28063 | 6.02617e+11 | 80 | 8807.69ms | 6127099 |
| simdjson (ondemand) STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 694.135 | 8.41805e+06 | 1.72428 | 3.17084 | 6.32064e+11 | 30 | 6513.28ms | 6127099 |
| Glaze STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 665.03 | 8.78646e+06 | 3.43741 | 8.89191 | 3.6488e+12 | 40 | 5536.4ms | 6127099 |

----
### String Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/macOS-Clang/String%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/String%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1966.83 | 2.97091e+06 | 0.819401 | 0.713662 | 2.37045e+10 | 40 | 10303.4ms | 6127099 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 1100.84 | 5.30802e+06 | 2.54956 | 6.01061 | 7.32581e+11 | 40 | 7576.14ms | 6127099 |
| simdjson (ondemand) DID NOT CONVERGE | -(Loss) | false | 764.975 | 7.6385e+06 | 1.92346 | 7.20898 | 8.63459e+11 | 40 | 5268ms | 6127099 |

----
### String Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/macOS-Clang/String%20Test%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/String%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 789.087 | 7.40509e+06 | 0.929612 | 0.211446 | 1.8955e+11 | 40 | 5967.88ms | 6127099 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 427.018 | 1.36839e+07 | 1.95933 | 7.74739 | 2.87535e+12 | 40 | 10086.3ms | 6127095 |

----
### String Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/macOS-Clang/String%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/String%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1969.73 | 2.96652e+06 | 2.45168 | 0.275111 | 1.58688e+11 | 30 | 10368.2ms | 6127099 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 1036.32 | 5.63848e+06 | 1.23543 | 5.81557 | 1.45572e+11 | 30 | 10535.6ms | 6127095 |

----
### Uint64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/macOS-Clang/Uint64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Uint64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 371.582 | 1.28833e+06 | 1.87147 | 0.301128 | 1.74398e+10 | 30 | 7648.9ms | 501973 |
| Glaze | 2(Loss) | true | 315.533 | 1.51717e+06 | 1.82307 | 0.299014 | 2.44808e+11 | 320 | 8635.7ms | 501973 |
| simdjson (ondemand) DID NOT CONVERGE | -(Loss) | false | 187.019 | 2.55973e+06 | 0.75025 | 7.73662 | 5.90095e+10 | 160 | 8304ms | 501973 |

----
### Uint64 Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/macOS-Clang/Uint64%20Test%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Uint64%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 580.358 | 824868 | 0.297427 | 1.65826 | 1.92611e+09 | 320 | 5014.62ms | 501973 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 39.4795 | 1.21258e+07 | 1.98308 | 4.3058 | 2.31292e+12 | 40 | 8811.86ms | 501973 |

----
### Uint64 Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/macOS-Clang/Uint64%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Uint64%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 629.454 | 760530 | 0.582352 | 0.731147 | 3.13851e+09 | 160 | 5218.5ms | 501973 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 142.484 | 3.35981e+06 | 0.678241 | 6.07407 | 2.0771e+10 | 40 | 6410.3ms | 501973 |

----
### Apache Builds Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1011.99 | 89198.8 | 0.247733 | 1.02798 | 2.38779e+08 | 4890 | 9354.25ms | 94653 |
| Jsonifier (two-stage) | 2(Loss) | true | 970.722 | 92990.7 | 0.565661 | 0.624481 | 1.10675e+07 | 40 | 5239.04ms | 94653 |
| Glaze | 3(Loss) | true | 850.962 | 106078 | 0.263271 | 0.207018 | 1.99662e+08 | 2560 | 5673.35ms | 94653 |
| simdjson (ondemand) | 4(Loss) | true | 764.557 | 118066 | 0.775249 | 0.0451024 | 1.07236e+09 | 1280 | 6035.29ms | 94653 |

----
### Apache Builds Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Apache%20Builds%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Apache%20Builds%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1520.9 | 59351.7 | 0.40079 | 1.66481 | 3.62143e+07 | 640 | 8582.92ms | 94653 |
| Jsonifier (two-stage) | 2(Loss) | true | 1269.12 | 71126.5 | 0.58387 | 0.166038 | 2.75941e+07 | 160 | 5689.65ms | 94653 |
| Glaze | 3(Loss) | true | 1126.43 | 80136.1 | 0.847353 | 1.77895 | 1.38327e+07 | 30 | 5831.08ms | 94653 |
| simdjson (ondemand) | 4(Loss) | true | 1045.04 | 86377.3 | 1.90713 | 0.773301 | 4.34191e+08 | 160 | 6110.22ms | 94653 |

----
### Apache Builds Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Apache%20Builds%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Apache%20Builds%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 10380.5 | 8695.97 | 0.0800986 | 0.0817138 | 1455.48 | 30 | 1090.59ms | 94653 |
| Glaze | 2(Loss) | true | 2562.34 | 35228.7 | 0.507608 | 0.0814074 | 1.56372e+08 | 4890 | 3566.05ms | 94653 |

----
### Apache Builds Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Apache%20Builds%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Apache%20Builds%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 9358.89 | 9645.17 | 0.935477 | 1.3062 | 2.08414e+07 | 2560 | 967.665ms | 94653 |
| Glaze | 2(Loss) | true | 3438.99 | 26248.4 | 0.71539 | 2.24084 | 1.05782e+06 | 30 | 3213.25ms | 94653 |

----
### Apache Builds Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (ondemand) STATISTICAL TIE | 1(Tie) | true | 977.92 | 121508 | 1.95149 | 1.08655 | 4.49812e+08 | 80 | 6460.07ms | 124597 |
| Glaze STATISTICAL TIE | 1(Tie) | true | 949.291 | 125172 | 2.84822 | 0.306474 | 3.81315e+08 | 30 | 6808.42ms | 124597 |
| Jsonifier (two-stage) | 3(Loss) | true | 914.817 | 129889 | 0.649084 | 0.750524 | 1.81965e+09 | 2560 | 6614.98ms | 124597 |
| Jsonifier | 4(Loss) | true | 758.657 | 156625 | 2.64454 | 0.204147 | 5.49002e+09 | 320 | 5999.22ms | 124597 |

----
### Apache Builds Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 1329.82 | 89354.1 | 0.906669 | 14.6184 | 1.68022e+09 | 2560 | 5634.7ms | 124597 |
| simdjson (ondemand) STATISTICAL TIE | 2(Tie) | true | 1296.74 | 91633.4 | 0.520555 | 0.188412 | 5.82479e+08 | 2560 | 5993.42ms | 124597 |
| Jsonifier (two-stage) STATISTICAL TIE | 2(Tie) | true | 1259.84 | 94317.6 | 3.96617 | 0.475893 | 5.59743e+08 | 40 | 7042.08ms | 124597 |
| Glaze | 4(Loss) | true | 1227.57 | 96796.9 | 1.59921 | 0.0385969 | 1.91701e+08 | 80 | 6407.72ms | 124597 |

----
### Apache Builds Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 9982.76 | 12995.9 | 0.958246 | 4.25348 | 1.24067e+06 | 80 | 1768.86ms | 136037 |
| Glaze | 2(Loss) | true | 1853.78 | 70004.3 | 1.42817 | 2.27326 | 4.88782e+09 | 4890 | 5698.09ms | 136076 |

----
### Apache Builds Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 9304.36 | 13943.5 | 2.14242 | 1.57405 | 2.85562e+07 | 320 | 1397.65ms | 136037 |
| Glaze | 2(Loss) | true | 2897.23 | 44791.8 | 0.428168 | 0.386829 | 1.7986e+08 | 4890 | 4830.05ms | 136076 |

----
### Apache Builds Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Apache%20Builds%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Apache%20Builds%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) STATISTICAL TIE | 1(Tie) | true | 1399.95 | 64479.6 | 1.50683 | 0.928022 | 6.04161e+08 | 640 | 6519.14ms | 94653 |
| Jsonifier STATISTICAL TIE | 1(Tie) | true | 1343.8 | 67173.6 | 3.42205 | 0.138058 | 1.58523e+08 | 30 | 6804.21ms | 94653 |
| Glaze | 3(Loss) | true | 1276.2 | 70731.8 | 0.503855 | 0.39333 | 1.62574e+08 | 1280 | 7590.13ms | 94653 |
| simdjson (ondemand) | 4(Loss) | true | 1252.54 | 72068 | 0.660724 | 1.74036 | 5.80451e+08 | 2560 | 7734.26ms | 94653 |

----
### Apache Builds Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Apache%20Builds%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Apache%20Builds%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier STATISTICAL TIE | 1(Tie) | true | 1792.29 | 50364.6 | 0.630227 | 0.378102 | 8.05999e+06 | 80 | 6538.8ms | 94653 |
| Jsonifier (two-stage) STATISTICAL TIE | 1(Tie) | true | 1707.6 | 52862.4 | 3.1407 | 2.01281 | 1.10257e+08 | 40 | 6575.62ms | 94653 |
| simdjson (ondemand) STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 1543.59 | 58479.2 | 0.536847 | 4.58883 | 2.52316e+08 | 2560 | 6796.55ms | 94653 |
| Glaze STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 1469.57 | 61425 | 2.63083 | 4.64019 | 1.04456e+08 | 40 | 7376.97ms | 94653 |

----
### Apache Builds Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Apache%20Builds%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Apache%20Builds%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (ondemand) STATISTICAL TIE | 1(Tie) | true | 1596.23 | 74441.2 | 0.382995 | 0.410288 | 3.97487e+08 | 4890 | 7953.52ms | 124597 |
| Jsonifier STATISTICAL TIE | 1(Tie) | true | 1572.4 | 75569.4 | 3.09392 | 2.15123 | 1.63995e+08 | 30 | 8068.24ms | 124597 |
| Glaze | 3(Loss) | true | 1408.49 | 84363.6 | 0.286478 | 1.76979 | 2.85629e+08 | 4890 | 8661.87ms | 124597 |
| Jsonifier (two-stage) DID NOT CONVERGE | -(Loss) | false | 1385.64 | 85754.6 | 0.723326 | 5.5473 | 1.88145e+09 | 4890 | 8688.4ms | 124597 |

----
### Apache Builds Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Apache%20Builds%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Apache%20Builds%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 1965.24 | 60463.5 | 0.422035 | 5.37683 | 1.66696e+08 | 2560 | 7535.17ms | 124597 |
| Jsonifier (two-stage) STATISTICAL TIE | 2(Tie) | true | 1864.19 | 63740.9 | 0.399125 | 0.939884 | 3.16492e+08 | 4890 | 7190.06ms | 124597 |
| simdjson (ondemand) STATISTICAL TIE | 2(Tie) | true | 1785.85 | 66536.7 | 2.57227 | 0.0840182 | 4.68679e+08 | 160 | 7457.38ms | 124597 |
| Glaze | 4(Loss) | true | 1636.33 | 72616.6 | 1.64823 | 1.3592 | 2.29206e+08 | 160 | 8408.58ms | 124597 |

----
### Canada Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Canada%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Canada%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 581.671 | 3.69065e+06 | 0.75503 | 0.34162 | 6.2119e+10 | 80 | 6243.02ms | 2251027 |
| Jsonifier (two-stage) DID NOT CONVERGE | -(Loss) | false | 461.603 | 4.65064e+06 | 2.34978 | 3.08153 | 9.55366e+11 | 80 | 7038.55ms | 2251027 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 431.603 | 4.97389e+06 | 0.909218 | 3.38027 | 8.18066e+10 | 40 | 8093.35ms | 2251027 |
| simdjson (ondemand) DID NOT CONVERGE | -(Loss) | false | 358.597 | 5.98651e+06 | 0.83281 | 2.76453 | 7.45694e+10 | 30 | 8867.97ms | 2251027 |

----
### Canada Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Canada%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Canada%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 684.443 | 3.13648e+06 | 0.900667 | 1.51238 | 6.38417e+10 | 80 | 6125.69ms | 2251027 |
| Jsonifier (two-stage) DID NOT CONVERGE | -(Loss) | false | 625.18 | 3.43381e+06 | 1.0539 | 9.30668 | 1.0477e+11 | 80 | 6902.94ms | 2251027 |
| Glaze STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 463.297 | 4.63363e+06 | 2.5868 | 9.85535 | 1.14937e+12 | 80 | 7939.3ms | 2251027 |
| simdjson (ondemand) STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 439.896 | 4.88012e+06 | 1.0023 | 5.18859 | 1.91402e+11 | 80 | 8848.01ms | 2251027 |

----
### Canada Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Canada%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Canada%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1403.33 | 1.42055e+06 | 0.814918 | 1.18074 | 1.07208e+10 | 80 | 9161.86ms | 2090326 |
| Glaze | 2(Loss) | true | 1246.19 | 1.59959e+06 | 1.09106 | 0.296712 | 1.21836e+10 | 40 | 10323ms | 2090234 |

----
### Canada Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Canada%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Canada%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1435.81 | 1.38841e+06 | 1.81096 | 2.11351 | 1.89659e+10 | 30 | 9425.98ms | 2090326 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 1209.51 | 1.64811e+06 | 1.50666 | 6.72822 | 4.93278e+10 | 80 | 10118.4ms | 2090234 |

----
### Canada Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Canada%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Canada%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 1068.4 | 4.79622e+06 | 4.19781 | 5.18819 | 1.21609e+12 | 30 | 8393.84ms | 5373214 |
| Jsonifier (two-stage) STATISTICAL TIE | 2(Tie) | true | 846.72 | 6.05194e+06 | 2.87887 | 1.40996 | 2.42842e+12 | 80 | 9407.06ms | 5373214 |
| Glaze STATISTICAL TIE | 2(Tie) | true | 808.66 | 6.33678e+06 | 3.64684 | 1.0746 | 1.60211e+12 | 30 | 9503.59ms | 5373214 |
| simdjson (ondemand) DID NOT CONVERGE | -(Loss) | false | 647.087 | 7.91902e+06 | 4.32081 | 6.59841 | 4.6831e+12 | 40 | 5938.58ms | 5373214 |

----
### Canada Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Canada%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Canada%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 1116.94 | 4.58779e+06 | 4.58193 | 4.24875 | 1.76752e+12 | 40 | 9750.88ms | 5373214 |
| Jsonifier STATISTICAL TIE | 1(Tie) | true | 1049.41 | 4.88305e+06 | 3.47821 | 0.246273 | 2.30772e+12 | 80 | 8567.77ms | 5373214 |
| Glaze | 3(Loss) | true | 966.688 | 5.30088e+06 | 0.631627 | 0.0316241 | 4.48412e+10 | 40 | 8936.1ms | 5373214 |
| simdjson (ondemand) DID NOT CONVERGE | -(Loss) | false | 660.877 | 7.75378e+06 | 5.32075 | 3.10046 | 5.10615e+12 | 30 | 5832.8ms | 5373214 |

----
### Canada Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Canada%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Canada%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 2415.08 | 2.63071e+06 | 9.71146 | 4.31855 | 1.9581e+12 | 30 | 6932.98ms | 6661989 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 1904.08 | 3.33666e+06 | 4.49082 | 4.78658 | 1.79624e+12 | 80 | 5241.63ms | 6661897 |

----
### Canada Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Canada%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Canada%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 3048.28 | 2.08424e+06 | 4.20331 | 5.72239 | 1.22801e+12 | 160 | 6789.23ms | 6661989 |
| Glaze | 2(Loss) | true | 2395.61 | 2.65205e+06 | 3.72391 | 1.18147 | 3.90142e+11 | 40 | 9757.81ms | 6661897 |

----
### Canada Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Canada%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Canada%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7913.46 | 271278 | 2.61436 | 1.52001 | 1.60957e+10 | 320 | 6970.96ms | 2251027 |
| Glaze | 2(Loss) | true | 5482.01 | 391598 | 2.78968 | 0.241802 | 1.52757e+11 | 1280 | 10045.2ms | 2251027 |
| simdjson (ondemand) STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 3237.65 | 663057 | 1.55547 | 2.76821 | 8.50973e+09 | 80 | 10194.7ms | 2251027 |
| Jsonifier (two-stage) STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 2760.37 | 777702 | 8.58788 | 1.70047 | 1.78426e+11 | 40 | 8224.96ms | 2251027 |

----
### Canada Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Canada%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Canada%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 11272.2 | 190446 | 0.502387 | 0.0729159 | 2.74625e+07 | 30 | 6820.52ms | 2251027 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 6739.59 | 318528 | 3.82147 | 6.81485 | 4.7414e+10 | 320 | 5004.47ms | 2251027 |
| Jsonifier (two-stage) DID NOT CONVERGE | -(Loss) | false | 3865.43 | 555371 | 2.1409 | 5.46736 | 4.24111e+09 | 30 | 8811.86ms | 2251027 |
| simdjson (ondemand) DID NOT CONVERGE | -(Loss) | false | 2679.06 | 801307 | 3.58028 | 4.62319 | 2.46918e+10 | 30 | 5603.64ms | 2251027 |

----
### Canada Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Canada%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Canada%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Glaze | 1(Win) | true | 8400.54 | 609996 | 1.8321 | 0.0406231 | 9.99175e+09 | 80 | 10555.1ms | 5373214 |
| Jsonifier DID NOT CONVERGE | -(Loss) | false | 5397.24 | 949429 | 8.28254 | 7.56239 | 4.947e+11 | 80 | 9903.03ms | 5373214 |
| simdjson (ondemand) | 3(Loss) | true | 4130.17 | 1.2407e+06 | 3.79035 | 1.22305 | 6.63458e+10 | 30 | 8040.01ms | 5373214 |
| Jsonifier (two-stage) DID NOT CONVERGE | -(Loss) | false | 3511.81 | 1.45916e+06 | 3.81557 | 3.69189 | 4.95958e+11 | 160 | 8850.8ms | 5373214 |

----
### Canada Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Canada%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Canada%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Glaze STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 6690.47 | 765909 | 9.72591 | 18.8993 | 8.87841e+11 | 160 | 5922.03ms | 5373214 |
| Jsonifier STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 6045.58 | 847611 | 4.38428 | 6.82242 | 2.20958e+11 | 160 | 9453.92ms | 5373214 |
| Jsonifier (two-stage) DID NOT CONVERGE | -(Loss) | false | 4417.85 | 1.15991e+06 | 1.66593 | 8.24581 | 1.19484e+11 | 320 | 8438.82ms | 5373214 |
| simdjson (ondemand) DID NOT CONVERGE | -(Loss) | false | 3529.79 | 1.45173e+06 | 3.43456 | 3.38215 | 3.9777e+11 | 160 | 8290.38ms | 5373214 |

----
### CitmCatalog Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1365.25 | 349476 | 0.777384 | 0.790729 | 9.44747e+09 | 1280 | 9539.35ms | 500299 |
| Jsonifier (two-stage) | 2(Loss) | true | 1082.59 | 440723 | 0.404745 | 1.30755 | 5.09114e+08 | 160 | 6045.04ms | 500299 |
| Glaze | 3(Loss) | true | 856.666 | 556953 | 0.779552 | 0.435034 | 1.20644e+10 | 640 | 7288.49ms | 500299 |
| simdjson (ondemand) DID NOT CONVERGE | -(Loss) | false | 699.061 | 682519 | 2.10439 | 4.50981 | 1.32027e+11 | 640 | 8493.26ms | 500299 |

----
### CitmCatalog Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/CitmCatalog%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/CitmCatalog%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1664.54 | 286639 | 0.947308 | 1.25197 | 9.43761e+09 | 1280 | 8804.54ms | 500299 |
| Jsonifier (two-stage) | 2(Loss) | true | 1243.45 | 383710 | 0.386722 | 0.356369 | 1.76154e+08 | 80 | 5555.66ms | 500299 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 1017.04 | 469130 | 1.9748 | 4.55969 | 3.43315e+09 | 40 | 7219.79ms | 500299 |
| simdjson (ondemand) | 4(Loss) | true | 919.614 | 518829 | 0.613341 | 1.21553 | 8.10105e+08 | 80 | 8569.74ms | 500299 |

----
### CitmCatalog Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/CitmCatalog%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/CitmCatalog%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7112.41 | 67083 | 0.645953 | 0.430869 | 3.00433e+07 | 160 | 8498.96ms | 500299 |
| Glaze | 2(Loss) | true | 1875.9 | 254343 | 0.783435 | 0.655454 | 1.19115e+08 | 30 | 7653.34ms | 500299 |

----
### CitmCatalog Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/CitmCatalog%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/CitmCatalog%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 5457.41 | 87426.6 | 4.0474 | 2.74708 | 2.00336e+09 | 160 | 7876.8ms | 500299 |
| Glaze | 2(Loss) | true | 1748.77 | 272833 | 1.5857 | 1.73964 | 5.61513e+08 | 30 | 7598.04ms | 500299 |

----
### CitmCatalog Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2816.16 | 390091 | 0.406253 | 1.56194 | 2.00916e+08 | 80 | 5475.82ms | 1151920 |
| Glaze | 2(Loss) | true | 1625.31 | 675904 | 0.882412 | 1.46744 | 1.4229e+09 | 40 | 5093.25ms | 1151920 |
| simdjson (ondemand) DID NOT CONVERGE | -(Loss) | false | 1547.15 | 710052 | 0.639755 | 4.17761 | 1.32065e+10 | 640 | 9603.04ms | 1151920 |
| Jsonifier (two-stage) DID NOT CONVERGE | -(Loss) | false | 1345.87 | 816243 | 2.15871 | 6.89503 | 1.98705e+11 | 640 | 8872.87ms | 1151920 |

----
### CitmCatalog Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/CitmCatalog%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/CitmCatalog%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3268.95 | 336058 | 0.246911 | 0.00457954 | 2.20323e+08 | 320 | 5764.04ms | 1151920 |
| Jsonifier (two-stage) DID NOT CONVERGE | -(Loss) | false | 2150.72 | 510785 | 2.4483 | 2.7094 | 1.25111e+10 | 80 | 8023.64ms | 1151920 |
| simdjson (ondemand) | 3(Loss) | true | 1816.4 | 604798 | 0.491554 | 2.01588 | 7.07053e+08 | 80 | 5022.45ms | 1151920 |
| Glaze | 4(Loss) | true | 1767.63 | 621487 | 0.283431 | 0.215791 | 4.96453e+08 | 160 | 9169.01ms | 1151920 |

----
### CitmCatalog Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/CitmCatalog%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/CitmCatalog%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 10037.3 | 136777 | 2.26393 | 1.94417 | 7.67075e+08 | 80 | 7021.44ms | 1439562 |
| Glaze | 2(Loss) | true | 3464.42 | 396285 | 0.321575 | 0.949947 | 1.03934e+09 | 640 | 5217.91ms | 1439584 |

----
### CitmCatalog Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/CitmCatalog%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/CitmCatalog%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 11540 | 118966 | 0.667139 | 0.857541 | 8.06288e+08 | 1280 | 6443.45ms | 1439562 |
| Glaze | 2(Loss) | true | 3861.56 | 355529 | 0.888556 | 1.90175 | 7.98377e+08 | 80 | 9636.12ms | 1439584 |

----
### CitmCatalog Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/CitmCatalog%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/CitmCatalog%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Glaze | 1(Win) | true | 4276.76 | 111562 | 0.150794 | 0.362514 | 7.24505e+07 | 2560 | 6242.05ms | 500299 |
| Jsonifier | 2(Loss) | true | 3816.59 | 125013 | 0.648365 | 0.623849 | 8.40928e+08 | 1280 | 7137.25ms | 500299 |
| Jsonifier (two-stage) DID NOT CONVERGE | -(Loss) | false | 2397.23 | 199030 | 1.33614 | 5.56846 | 2.82878e+08 | 40 | 5811.14ms | 500299 |
| simdjson (ondemand) DID NOT CONVERGE | -(Loss) | false | 2167.63 | 220112 | 0.924302 | 5.69427 | 1.32454e+09 | 320 | 5847.34ms | 500299 |

----
### CitmCatalog Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/CitmCatalog%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/CitmCatalog%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4190.91 | 113847 | 0.750269 | 2.47855 | 2.33468e+08 | 320 | 6301.67ms | 500299 |
| Glaze | 2(Loss) | true | 4065.81 | 117350 | 0.343838 | 0.123371 | 4.16786e+08 | 2560 | 6059.83ms | 500299 |
| Jsonifier (two-stage) | 3(Loss) | true | 2505.82 | 190406 | 0.965919 | 0.550643 | 2.16481e+09 | 640 | 5036.89ms | 500299 |
| simdjson (ondemand) | 4(Loss) | true | 2309.57 | 206585 | 0.715356 | 1.43711 | 2.79544e+09 | 1280 | 5647.01ms | 500299 |

----
### CitmCatalog Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/CitmCatalog%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/CitmCatalog%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7241.45 | 151704 | 0.528107 | 1.87067 | 1.02697e+08 | 160 | 7462.7ms | 1151920 |
| Glaze | 2(Loss) | true | 5821.37 | 188711 | 1.18156 | 0.558528 | 1.59094e+09 | 320 | 5205.75ms | 1151920 |
| Jsonifier (two-stage) | 3(Loss) | true | 3670.95 | 299257 | 1.59306 | 1.096 | 3.63639e+09 | 160 | 8413.65ms | 1151920 |
| simdjson (ondemand) DID NOT CONVERGE | -(Loss) | false | 2929.3 | 375023 | 1.46547 | 11.9782 | 1.93308e+10 | 640 | 8993.91ms | 1151920 |

----
### CitmCatalog Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/CitmCatalog%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/CitmCatalog%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 8300.59 | 132347 | 1.19118 | 0.374599 | 9.94133e+07 | 40 | 7664ms | 1151920 |
| Glaze | 2(Loss) | true | 4830.91 | 227402 | 1.59998 | 1.20242 | 8.47224e+09 | 640 | 5232.76ms | 1151920 |
| simdjson (ondemand) | 3(Loss) | true | 3852.21 | 285175 | 0.476783 | 2.25777 | 2.36633e+09 | 1280 | 7675.39ms | 1151920 |
| Jsonifier (two-stage) DID NOT CONVERGE | -(Loss) | false | 3447.5 | 318653 | 0.692302 | 4.32998 | 6.22926e+09 | 1280 | 8182.26ms | 1151920 |

----
### Discord Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Discord%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Discord%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1917.79 | 28031.1 | 0.462026 | 0.464254 | 2.14695e+07 | 1280 | 2864.46ms | 56369 |
| Glaze | 2(Loss) | true | 1396.14 | 38504.4 | 0.129855 | 0.175516 | 75000.1 | 30 | 4326.4ms | 56369 |
| Jsonifier (two-stage) | 3(Loss) | true | 1197.44 | 44893.7 | 4.39194 | 0.608122 | 1.55505e+08 | 40 | 4380.75ms | 56369 |
| simdjson (ondemand) | 4(Loss) | true | 1090.7 | 49287.2 | 0.856862 | 1.91187 | 2.85371e+07 | 160 | 5241.53ms | 56369 |

----
### Discord Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Discord%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Discord%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2458.79 | 21863.5 | 0.109189 | 2.09102 | 22795.8 | 40 | 2666.01ms | 56369 |
| Glaze | 2(Loss) | true | 1604.49 | 33504.4 | 0.55728 | 1.23139 | 1.11558e+07 | 320 | 3929.35ms | 56369 |
| Jsonifier (two-stage) | 3(Loss) | true | 1570.46 | 34230.5 | 0.256336 | 0.0735586 | 4.92747e+06 | 640 | 3703.87ms | 56369 |
| simdjson (ondemand) | 4(Loss) | true | 1259.97 | 42665.7 | 0.277633 | 0.829317 | 6.86134e+07 | 4890 | 4838.38ms | 56369 |

----
### Discord Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Discord%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Discord%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 8750.78 | 6143.18 | 0.776713 | 3.5584 | 1.11331e+07 | 4890 | 643.531ms | 56369 |
| Glaze | 2(Loss) | true | 2708.1 | 19850.7 | 0.545788 | 0.103102 | 7.51241e+06 | 640 | 2011.19ms | 56369 |

----
### Discord Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Discord%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Discord%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 9839.44 | 5463.49 | 1.09184 | 1.23145 | 4.55477e+06 | 1280 | 583.579ms | 56369 |
| Glaze | 2(Loss) | true | 3199.31 | 16802.9 | 0.148509 | 0.695545 | 3.04495e+06 | 4890 | 1726.08ms | 56369 |

----
### Discord Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Discord%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Discord%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2380.26 | 33638.5 | 0.31707 | 0.419922 | 1.45611e+07 | 1280 | 3640.9ms | 83958 |
| Glaze | 2(Loss) | true | 1579 | 50708.3 | 1.88003 | 0.545241 | 3.63537e+07 | 40 | 5836.38ms | 83958 |
| Jsonifier (two-stage) | 3(Loss) | true | 1446.61 | 55349.3 | 0.595703 | 2.26272 | 5.31609e+08 | 4890 | 5891.67ms | 83958 |
| simdjson (ondemand) DID NOT CONVERGE | -(Loss) | false | 1400.65 | 57165.3 | 0.586142 | 2.63032 | 2.87416e+08 | 2560 | 6541.14ms | 83958 |

----
### Discord Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Discord%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Discord%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2676.09 | 29920 | 0.243223 | 0.371648 | 1.35574e+07 | 2560 | 3456.31ms | 83958 |
| Glaze | 2(Loss) | true | 1899.59 | 42150.5 | 0.37582 | 0.711588 | 4.015e+06 | 160 | 5154.66ms | 83958 |
| Jsonifier (two-stage) | 3(Loss) | true | 1739.17 | 46038.3 | 1.30392 | 0.442482 | 1.44146e+07 | 40 | 5345.17ms | 83958 |
| simdjson (ondemand) | 4(Loss) | true | 1459.7 | 54852.9 | 0.967086 | 0.702507 | 1.37606e+09 | 4890 | 5824.32ms | 83958 |

----
### Discord Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Discord%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Discord%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 8647.29 | 10407.7 | 1.31814 | 4.04152 | 2.40904e+07 | 1280 | 1114.47ms | 94370 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 2157.86 | 41707.2 | 0.888496 | 3.19329 | 1.7577e+08 | 1280 | 4457.26ms | 94370 |

----
### Discord Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Discord%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Discord%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 9174.26 | 9809.87 | 1.44793 | 4.51153 | 2.58245e+07 | 1280 | 1114.27ms | 94370 |
| Glaze | 2(Loss) | true | 2165.41 | 41561.7 | 1.05316 | 0.834021 | 4.90472e+08 | 2560 | 4650.51ms | 94370 |

----
### Discord Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Discord%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Discord%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 1742.89 | 30844.1 | 0.659772 | 3.49961 | 2.02507e+08 | 4890 | 3130.27ms | 56369 |
| Jsonifier (two-stage) STATISTICAL TIE | 1(Tie) | true | 1643.29 | 32713.5 | 3.96753 | 0.10547 | 6.73837e+07 | 40 | 3731.82ms | 56369 |
| simdjson (ondemand) | 3(Loss) | true | 1474.01 | 36470.3 | 1.18872 | 1.11297 | 2.40576e+08 | 1280 | 3896.2ms | 56369 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 996.925 | 53923.5 | 2.25922 | 3.38089 | 2.37462e+08 | 160 | 6548.92ms | 56369 |

----
### Discord Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Discord%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Discord%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 2016.53 | 26658.5 | 0.744492 | 6.07578 | 1.00839e+08 | 2560 | 2939.21ms | 56369 |
| simdjson (ondemand) | 2(Loss) | true | 1684.44 | 31914.2 | 1.09812 | 0.894435 | 1.5721e+08 | 1280 | 3661.08ms | 56369 |
| Jsonifier (two-stage) DID NOT CONVERGE | -(Loss) | false | 1631.37 | 32952.6 | 0.884996 | 10.6497 | 4.15882e+08 | 4890 | 3680.46ms | 56369 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 1080.8 | 49738.9 | 0.737535 | 2.5493 | 1.72253e+08 | 1280 | 5397ms | 56369 |

----
### Discord Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Discord%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Discord%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (ondemand) STATISTICAL TIE | 1(Tie) | true | 2141.91 | 37381.9 | 3.25523 | 1.26643 | 1.18461e+08 | 80 | 4662.56ms | 83958 |
| Jsonifier (two-stage) STATISTICAL TIE | 1(Tie) | true | 2019.44 | 39648.8 | 0.53781 | 2.25664 | 2.22345e+08 | 4890 | 4311.15ms | 83958 |
| Jsonifier DID NOT CONVERGE | -(Loss) | false | 1995.61 | 40122.3 | 0.70183 | 3.70566 | 3.87743e+08 | 4890 | 4212.62ms | 83958 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 1159.87 | 69032.5 | 3.02614 | 5.30574 | 1.39649e+09 | 320 | 7532.82ms | 83958 |

----
### Discord Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Discord%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Discord%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2499.78 | 32030.3 | 2.193 | 0.412653 | 1.57888e+08 | 320 | 3460.91ms | 83958 |
| Jsonifier (two-stage) | 2(Loss) | true | 2163.77 | 37004.2 | 1.42228 | 0.176964 | 8.86379e+07 | 320 | 4009.64ms | 83958 |
| simdjson (ondemand) DID NOT CONVERGE | -(Loss) | false | 2003.52 | 39963.9 | 0.685294 | 7.01126 | 3.66775e+08 | 4890 | 4249.4ms | 83958 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 1228.31 | 65185.9 | 0.765993 | 4.92981 | 6.38259e+08 | 2560 | 7048.88ms | 83958 |

----
### Github Events Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Github%20Events%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Github%20Events%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier STATISTICAL TIE | 1(Tie) | true | 1210.86 | 42003.6 | 2.5729 | 0.726043 | 3.73738e+08 | 320 | 4692.62ms | 53331 |
| simdjson (ondemand) STATISTICAL TIE | 1(Tie) | true | 1182.4 | 43014.6 | 1.03011 | 1.52138 | 3.14136e+07 | 160 | 5254.55ms | 53331 |
| Jsonifier (two-stage) DID NOT CONVERGE | -(Loss) | false | 1077.29 | 47211.5 | 3.92872 | 6.02127 | 2.75225e+08 | 80 | 5695.59ms | 53331 |
| Glaze | 4(Loss) | true | 953.861 | 53320.6 | 2.13089 | 2.0072 | 8.26211e+08 | 640 | 5595.8ms | 53331 |

----
### Github Events Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Github%20Events%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Github%20Events%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1779.89 | 28575 | 1.45042 | 0.341436 | 5.15322e+06 | 30 | 4117.72ms | 53331 |
| simdjson (ondemand) STATISTICAL TIE | 2(Tie) | true | 1446.07 | 35171.5 | 1.75621 | 0.254992 | 1.22091e+08 | 320 | 5450.67ms | 53331 |
| Glaze STATISTICAL TIE | 2(Tie) | true | 1377.86 | 36912.5 | 2.24618 | 0.405857 | 2.19981e+08 | 320 | 4640.53ms | 53331 |
| Jsonifier (two-stage) | 4(Loss) | true | 1198.22 | 42446.5 | 1.11459 | 1.04189 | 1.09452e+09 | 4890 | 5154.7ms | 53331 |

----
### Github Events Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Github%20Events%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Github%20Events%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 10988 | 5084.36 | 1.21687 | 1.61409 | 306233 | 80 | 591.264ms | 58581 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 3321.77 | 16818.5 | 1.43896 | 3.75963 | 7.4969e+07 | 1280 | 1796.33ms | 58581 |

----
### Github Events Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Github%20Events%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Github%20Events%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 10404.2 | 5369.69 | 1.09462 | 2.39735 | 1.68941e+07 | 4890 | 552.934ms | 58581 |
| Glaze | 2(Loss) | true | 3563.16 | 15679.1 | 0.987083 | 0.761629 | 1.17128e+08 | 4890 | 1412.53ms | 58581 |

----
### Github Events Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1556.28 | 39894.5 | 0.548175 | 1.48176 | 1.53043e+07 | 320 | 5163.02ms | 65103 |
| Jsonifier (two-stage) | 2(Loss) | true | 1287.29 | 48230.9 | 1.09206 | 1.10981 | 3.55105e+08 | 1280 | 5292.17ms | 65103 |
| Glaze | 3(Loss) | true | 1219.38 | 50917.1 | 0.627287 | 0.978433 | 2.61156e+08 | 2560 | 5438.82ms | 65103 |
| simdjson (ondemand) DID NOT CONVERGE | -(Loss) | false | 1176.68 | 52764.4 | 0.86311 | 3.962 | 1.0142e+09 | 4890 | 5540.95ms | 65103 |

----
### Github Events Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Github%20Events%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Github%20Events%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 1831.9 | 33892.1 | 2.1798 | 3.89159 | 3.4931e+08 | 640 | 5175.55ms | 65103 |
| Jsonifier (two-stage) | 2(Loss) | true | 1431.3 | 43378.1 | 1.94069 | 2.10983 | 4.53556e+08 | 640 | 5700.14ms | 65103 |
| Glaze | 3(Loss) | true | 1366.15 | 45446.7 | 0.758357 | 0.91785 | 5.80845e+08 | 4890 | 5425.96ms | 65103 |
| simdjson (ondemand) DID NOT CONVERGE | -(Loss) | false | 1304.84 | 47582.2 | 1.04031 | 8.15077 | 1.19819e+09 | 4890 | 5629.94ms | 65103 |

----
### Github Events Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Github%20Events%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Github%20Events%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 9848.54 | 7628.39 | 0.85618 | 1.69034 | 1.36504e+06 | 320 | 853.833ms | 78778 |
| Glaze | 2(Loss) | true | 2789.8 | 26929.7 | 1.24177 | 0.113824 | 1.43138e+08 | 1280 | 2925.9ms | 78778 |

----
### Github Events Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Github%20Events%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Github%20Events%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 10107.4 | 7433 | 0.691897 | 0.0230445 | 423186 | 160 | 861.635ms | 78778 |
| Glaze | 2(Loss) | true | 3942.31 | 19057 | 1.8304 | 0.116008 | 3.65025e+06 | 30 | 2501.12ms | 78778 |

----
### Github Events Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Github%20Events%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Github%20Events%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 5471.31 | 9295.83 | 0.0693054 | 0.181053 | 1245.18 | 30 | 1162.12ms | 53331 |
| Jsonifier (two-stage) | 2(Loss) | true | 5226.94 | 9730.44 | 0.406676 | 2.08957 | 501085 | 320 | 1107.98ms | 53331 |
| simdjson (ondemand) | 3(Loss) | true | 3980.63 | 12777 | 2.9852 | 2.08164 | 5.8192e+06 | 40 | 1626.71ms | 53331 |
| Glaze | 4(Loss) | true | 3131.68 | 16240.6 | 1.02852 | 0.154018 | 7.14289e+07 | 2560 | 1619.63ms | 53331 |

----
### Github Events Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Github%20Events%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Github%20Events%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 5170.31 | 9837.01 | 0.737308 | 3.5932 | 841674 | 160 | 1032.85ms | 53331 |
| Jsonifier (two-stage) STATISTICAL TIE | 2(Tie) | true | 4315.76 | 11784.8 | 1.76161 | 1.16966 | 2.75833e+07 | 640 | 1129.79ms | 53331 |
| simdjson (ondemand) STATISTICAL TIE | 2(Tie) | true | 4232.91 | 12015.5 | 0.368652 | 0.191768 | 9.59452e+06 | 4890 | 1282.42ms | 53331 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 3425.42 | 14847.9 | 0.675459 | 2.92526 | 4.91856e+07 | 4890 | 1601.43ms | 53331 |

----
### Github Events Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Github%20Events%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Github%20Events%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 5726.76 | 10841.6 | 0.0467311 | 0.155332 | 770.047 | 30 | 1216.51ms | 65103 |
| Jsonifier (two-stage) | 2(Loss) | true | 5065.48 | 12256.9 | 0.0435446 | 0.620267 | 854.576 | 30 | 1415.12ms | 65103 |
| simdjson (ondemand) | 3(Loss) | true | 4673.96 | 13283.6 | 0.192557 | 0.849346 | 418724 | 640 | 1456.17ms | 65103 |
| Glaze | 4(Loss) | true | 4385.08 | 14158.7 | 0.281489 | 1.07465 | 508301 | 320 | 1604.09ms | 65103 |

----
### Github Events Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Github%20Events%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Github%20Events%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 5533.28 | 11220.7 | 0.513529 | 1.35937 | 4.24987e+06 | 1280 | 1228.82ms | 65103 |
| Jsonifier (two-stage) | 2(Loss) | true | 5133.82 | 12093.7 | 0.0532915 | 0.656133 | 1661.49 | 40 | 1337.37ms | 65103 |
| simdjson (ondemand) | 3(Loss) | true | 4477.89 | 13865.2 | 0.571412 | 0.962436 | 2.00865e+06 | 320 | 1584.45ms | 65103 |
| Glaze | 4(Loss) | true | 4286.8 | 14483.3 | 0.601976 | 0.205593 | 2.43246e+06 | 320 | 1522.71ms | 65103 |

----
### Google Maps Response Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1245.76 | 9042.51 | 2.50513 | 1.40085 | 3.28412e+07 | 640 | 966.101ms | 11812 |
| Jsonifier (two-stage) DID NOT CONVERGE | -(Loss) | false | 861.099 | 13081.9 | 1.07095 | 3.11801 | 9.59808e+07 | 4890 | 1278.55ms | 11812 |
| simdjson (ondemand) | 3(Loss) | true | 830.683 | 13560.9 | 1.3285 | 0.699216 | 2.59651e+06 | 80 | 1705.89ms | 11812 |
| Glaze | 4(Loss) | true | 763.017 | 14763.5 | 1.23457 | 1.19313 | 2.65766e+06 | 80 | 1586.56ms | 11812 |

----
### Google Maps Response Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1299.43 | 8669.05 | 1.36801 | 1.33317 | 1.80024e+07 | 1280 | 1040.88ms | 11812 |
| Jsonifier (two-stage) | 2(Loss) | true | 972.733 | 11580.6 | 1.05755 | 0.61498 | 3.83976e+07 | 2560 | 1315.34ms | 11812 |
| Glaze | 3(Loss) | true | 864.097 | 13036.5 | 1.65717 | 0.0605624 | 1.86687e+06 | 40 | 1462.11ms | 11812 |
| simdjson (ondemand) | 4(Loss) | true | 785.73 | 14336.7 | 1.18528 | 1.63078 | 3.69617e+07 | 1280 | 1729.79ms | 11812 |

----
### Google Maps Response Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7675.14 | 1467.7 | 0.555262 | 0.422504 | 5313.25 | 80 | 175.189ms | 11812 |
| Glaze | 2(Loss) | true | 1902.06 | 5922.43 | 1.00423 | 0.949853 | 282981 | 80 | 705.132ms | 11812 |

----
### Google Maps Response Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4307 | 2615.46 | 2.69219 | 0.0122225 | 2.42446e+07 | 4890 | 204.44ms | 11812 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 1492.8 | 7546.1 | 1.43201 | 3.36526 | 5.71016e+07 | 4890 | 763.251ms | 11812 |

----
### Google Maps Response Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2587.06 | 9358.85 | 0.318456 | 0.367342 | 568492 | 640 | 1029.53ms | 25388 |
| Jsonifier (two-stage) | 2(Loss) | true | 1889.6 | 12813.3 | 0.338887 | 0.463329 | 603365 | 320 | 1489.59ms | 25388 |
| Glaze | 3(Loss) | true | 1389.44 | 17425.6 | 0.715919 | 1.98953 | 1.99211e+07 | 1280 | 1795.26ms | 25388 |
| simdjson (ondemand) DID NOT CONVERGE | -(Loss) | false | 1214.91 | 19928.9 | 1.1496 | 2.6393 | 1.34369e+08 | 2560 | 1569.96ms | 25388 |

----
### Google Maps Response Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 2789.23 | 8680.49 | 0.0973434 | 2.70049 | 22848.2 | 320 | 986.269ms | 25388 |
| Jsonifier (two-stage) | 2(Loss) | true | 1822.16 | 13287.5 | 1.47528 | 0.346257 | 1.53707e+06 | 40 | 1534.12ms | 25388 |
| simdjson (ondemand) | 3(Loss) | true | 1762.53 | 13737 | 0.535881 | 1.49344 | 3.46817e+06 | 640 | 1560.82ms | 25388 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 1362.57 | 17769.3 | 0.822385 | 4.07126 | 6.83345e+06 | 320 | 1969.28ms | 25388 |

----
### Google Maps Response Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 9828.92 | 3030.65 | 1.01034 | 0.907016 | 2.40018e+06 | 2560 | 308.767ms | 31235 |
| Glaze | 2(Loss) | true | 3246.63 | 9175.05 | 0.337526 | 0.0463427 | 38361.2 | 40 | 1086.42ms | 31235 |

----
### Google Maps Response Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 12316.1 | 2418.62 | 0.0915823 | 1.49204 | 1570.03 | 320 | 263.362ms | 31235 |
| Glaze | 2(Loss) | true | 3594.29 | 8287.6 | 1.19435 | 0.0803768 | 391903 | 40 | 929.627ms | 31235 |

----
### Google Maps Response Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Google%20Maps%20Response%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Google%20Maps%20Response%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1608.05 | 7005.27 | 0.236468 | 0.473904 | 10976.3 | 40 | 759.984ms | 11812 |
| Jsonifier (two-stage) DID NOT CONVERGE | -(Loss) | false | 1487.8 | 7571.46 | 3.22972 | 3.31061 | 9.5677e+06 | 160 | 939.88ms | 11812 |
| simdjson (ondemand) STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 1311.34 | 8590.27 | 1.75458 | 2.85938 | 681525 | 30 | 1058.98ms | 11812 |
| Glaze STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 1284.74 | 8768.13 | 0.124019 | 2.8763 | 3547.43 | 30 | 1058.08ms | 11812 |

----
### Google Maps Response Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Google%20Maps%20Response%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Google%20Maps%20Response%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1672.86 | 6733.84 | 0.0798164 | 0.208898 | 2311 | 80 | 775.214ms | 11812 |
| Jsonifier (two-stage) | 2(Loss) | true | 1498.28 | 7518.46 | 0.892817 | 2.01225 | 2.20339e+07 | 4890 | 789.221ms | 11812 |
| simdjson (ondemand) STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 1282.15 | 8785.89 | 2.04453 | 2.52725 | 2.06509e+07 | 640 | 899.814ms | 11812 |
| Glaze STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 1233.3 | 9133.84 | 0.467621 | 2.69743 | 8.9208e+06 | 4890 | 979.024ms | 11812 |

----
### Google Maps Response Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Google%20Maps%20Response%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Google%20Maps%20Response%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 2455.36 | 9860.85 | 1.47061 | 1.50544 | 2.69173e+07 | 1280 | 1006.09ms | 25388 |
| Jsonifier STATISTICAL TIE | 2(Tie) | true | 2280.48 | 10617 | 0.983426 | 1.35368 | 2.79081e+07 | 2560 | 1083.84ms | 25388 |
| simdjson (ondemand) STATISTICAL TIE | 2(Tie) | true | 2265.3 | 10688.1 | 0.759252 | 0.412946 | 3.22022e+07 | 4890 | 1130.37ms | 25388 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 1587.4 | 15252.6 | 0.60209 | 4.20699 | 4.124e+07 | 4890 | 1548.81ms | 25388 |

----
### Google Maps Response Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Google%20Maps%20Response%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Google%20Maps%20Response%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 2905.41 | 8333.38 | 0.0739934 | 0.48726 | 1520.86 | 40 | 1105.63ms | 25388 |
| simdjson (ondemand) | 2(Loss) | true | 2484.6 | 9744.76 | 3.09282 | 0.607843 | 1.45335e+07 | 160 | 1170.17ms | 25388 |
| Jsonifier | 3(Loss) | true | 2236.84 | 10824.1 | 0.969307 | 0.372682 | 2.81805e+07 | 2560 | 1127.25ms | 25388 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 1574.69 | 15375.7 | 2.93125 | 3.20345 | 6.50014e+07 | 320 | 1762.16ms | 25388 |

----
### Instruments Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Instruments%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Instruments%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 1996.15 | 51747.3 | 1.35827 | 2.81758 | 1.48207e+07 | 30 | 6037.2ms | 108313 |
| Jsonifier (two-stage) STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 1222.11 | 84521.9 | 1.85965 | 3.15796 | 1.97648e+08 | 80 | 5406.58ms | 108313 |
| Glaze STATISTICAL TIE | 2(Tie) | true | 1198.85 | 86161.9 | 0.243914 | 0.639076 | 1.13069e+08 | 2560 | 9888.1ms | 108313 |
| simdjson (ondemand) | 4(Loss) | true | 759.701 | 135968 | 1.2625 | 0.705543 | 7.54361e+09 | 2560 | 6362.9ms | 108313 |

----
### Instruments Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Instruments%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Instruments%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2558.53 | 40372.9 | 0.622518 | 0.565469 | 5.05329e+06 | 80 | 6163.75ms | 108313 |
| Jsonifier (two-stage) | 2(Loss) | true | 1230.78 | 83926.8 | 2.41939 | 1.09067 | 1.31936e+09 | 320 | 5102.82ms | 108313 |
| Glaze STATISTICAL TIE | 3(Tie) | true | 984.445 | 104927 | 1.16982 | 0.604516 | 3.85707e+09 | 2560 | 5484.21ms | 108313 |
| simdjson (ondemand) STATISTICAL TIE | 3(Tie) | true | 967.874 | 106724 | 1.8426 | 0.255269 | 2.47495e+09 | 640 | 6035.99ms | 108313 |

----
### Instruments Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Instruments%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Instruments%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 8283.49 | 12470 | 0.577505 | 0.0746179 | 2.53604e+07 | 4890 | 1340.21ms | 108313 |
| Glaze | 2(Loss) | true | 1595.74 | 64731.9 | 0.798642 | 0.254063 | 3.42098e+08 | 1280 | 7209.6ms | 108313 |

----
### Instruments Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Instruments%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Instruments%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 8586.56 | 12029.9 | 1.06083 | 8.56361 | 2.08461e+07 | 1280 | 1310.8ms | 108313 |
| Glaze | 2(Loss) | true | 1743.47 | 59246.8 | 0.708096 | 0.0972642 | 4.50562e+08 | 2560 | 6440.15ms | 108313 |

----
### Instruments Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Instruments%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Instruments%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2367.21 | 73997.7 | 0.55652 | 1.00723 | 8.2929e+08 | 4890 | 7762.88ms | 183677 |
| Jsonifier (two-stage) DID NOT CONVERGE | -(Loss) | false | 1578.9 | 110943 | 0.710288 | 11.7898 | 7.94838e+08 | 1280 | 6237.05ms | 183677 |
| simdjson (ondemand) DID NOT CONVERGE | -(Loss) | false | 1387.1 | 126284 | 1.51778 | 8.2912 | 2.3512e+09 | 640 | 6880.59ms | 183677 |
| Glaze | 4(Loss) | true | 1224.97 | 142997 | 1.99293 | 1.08054 | 1.29946e+09 | 160 | 7744.83ms | 183677 |

----
### Instruments Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Instruments%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Instruments%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 2475.57 | 70758.8 | 0.728217 | 2.80708 | 1.29835e+09 | 4890 | 7390.33ms | 183677 |
| simdjson (ondemand) | 2(Loss) | true | 1571.22 | 111485 | 0.474709 | 1.63438 | 7.17021e+08 | 2560 | 5821.45ms | 183677 |
| Jsonifier (two-stage) STATISTICAL TIE | 3(Tie) | true | 1430.47 | 122455 | 0.979858 | 1.67607 | 3.68571e+09 | 2560 | 5645.89ms | 183677 |
| Glaze STATISTICAL TIE | 3(Tie) | true | 1376.45 | 127260 | 2.12991 | 0.652029 | 2.93879e+08 | 40 | 7146.24ms | 183677 |

----
### Instruments Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Instruments%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Instruments%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 11237.1 | 18158.6 | 0.887356 | 2.92158 | 6.64662e+07 | 2560 | 1833.46ms | 213963 |
| Glaze | 2(Loss) | true | 2177.01 | 93729.9 | 0.528749 | 1.47631 | 1.20106e+09 | 4890 | 9745.93ms | 213963 |

----
### Instruments Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Instruments%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Instruments%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 13610.7 | 14992 | 0.226418 | 4.4386 | 368713 | 320 | 1880.95ms | 213963 |
| Glaze | 2(Loss) | true | 2460.36 | 82935.5 | 0.446811 | 1.28199 | 6.71486e+08 | 4890 | 8526.83ms | 213963 |

----
### Instruments Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Instruments%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Instruments%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 2096.14 | 49278.8 | 1.77757 | 6.21184 | 3.75218e+09 | 4890 | 4414.97ms | 108313 |
| Jsonifier (two-stage) | 2(Loss) | true | 1951.08 | 52942.6 | 1.20849 | 0.5415 | 5.23973e+08 | 1280 | 5506.61ms | 108313 |
| simdjson (ondemand) DID NOT CONVERGE | -(Loss) | false | 1706.04 | 60546.9 | 2.09399 | 9.78114 | 1.02876e+09 | 640 | 6192.86ms | 108313 |
| Glaze | 4(Loss) | true | 1527.88 | 67607.1 | 2.01472 | 2.03967 | 5.93695e+08 | 320 | 6378.72ms | 108313 |

----
### Instruments Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Instruments%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Instruments%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3217.55 | 32103.7 | 1.95836 | 0.34584 | 6.32433e+07 | 160 | 3625.04ms | 108313 |
| simdjson (ondemand) | 2(Loss) | true | 2057.53 | 50203.6 | 1.02398 | 0.366889 | 6.76541e+08 | 2560 | 5512.6ms | 108313 |
| Jsonifier (two-stage) STATISTICAL TIE | 3(Tie) | true | 1842.77 | 56054.2 | 1.00324 | 0.476372 | 8.09586e+08 | 2560 | 5401.58ms | 108313 |
| Glaze STATISTICAL TIE | 3(Tie) | true | 1773.74 | 58235.9 | 1.84198 | 0.263211 | 9.20533e+07 | 80 | 5978.74ms | 108313 |

----
### Instruments Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Instruments%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Instruments%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 3216.97 | 54451.3 | 0.946132 | 3.77685 | 1.29786e+09 | 4890 | 5500.19ms | 183677 |
| simdjson (ondemand) DID NOT CONVERGE | -(Loss) | false | 3103.37 | 56444.5 | 0.712088 | 4.71069 | 7.89987e+08 | 4890 | 6162.07ms | 183677 |
| Jsonifier (two-stage) | 3(Loss) | true | 2692.55 | 65056.4 | 1.13781 | 0.74763 | 3.50673e+08 | 640 | 7334.26ms | 183677 |
| Glaze | 4(Loss) | true | 2054.05 | 85279.4 | 1.28217 | 1.00218 | 1.53036e+09 | 1280 | 8426.06ms | 183677 |

----
### Instruments Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Instruments%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Instruments%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3802.13 | 46071.1 | 0.677769 | 0.445142 | 4.76791e+08 | 4890 | 5032.22ms | 183677 |
| simdjson (ondemand) DID NOT CONVERGE | -(Loss) | false | 3557.86 | 49234.1 | 0.512099 | 14.3425 | 3.10849e+08 | 4890 | 6226.74ms | 183677 |
| Jsonifier (two-stage) | 3(Loss) | true | 2659.8 | 65857.7 | 1.22158 | 2.10914 | 8.28446e+08 | 1280 | 7057.15ms | 183677 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 2159.47 | 81116.1 | 1.41123 | 4.51078 | 1.67734e+09 | 1280 | 8192.35ms | 183677 |

----
### Marine IK Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 410.726 | 4.25886e+06 | 3.53729 | 2.42706 | 6.80847e+11 | 30 | 6431.94ms | 1834197 |
| Jsonifier (two-stage) DID NOT CONVERGE | -(Loss) | false | 374.218 | 4.67436e+06 | 1.66824 | 2.92697 | 4.86462e+11 | 80 | 7456.93ms | 1834197 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 285.448 | 6.128e+06 | 1.1938 | 4.52097 | 4.28146e+11 | 80 | 9012.25ms | 1834197 |
| simdjson (ondemand) DID NOT CONVERGE | -(Loss) | false | 238.151 | 7.34503e+06 | 4.82724 | 6.13764 | 5.02858e+12 | 40 | 5173.51ms | 1834197 |

----
### Marine IK Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Marine%20IK%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Marine%20IK%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 406.26 | 4.30568e+06 | 3.85372 | 3.06853 | 8.25972e+11 | 30 | 6250.81ms | 1834197 |
| Jsonifier (two-stage) STATISTICAL TIE | 1(Tie) | true | 394.298 | 4.43631e+06 | 2.93854 | 1.54888 | 6.79775e+11 | 40 | 7253.5ms | 1834197 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 295.456 | 5.92043e+06 | 2.07334 | 7.51115 | 1.20542e+12 | 80 | 9639.3ms | 1834197 |
| simdjson (ondemand) DID NOT CONVERGE | -(Loss) | false | 254.734 | 6.86687e+06 | 5.3141 | 6.05205 | 5.32645e+12 | 40 | 5015.38ms | 1834197 |

----
### Marine IK Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Marine%20IK%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Marine%20IK%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 879.429 | 2.08453e+06 | 5.82162 | 1.23979 | 2.35626e+12 | 160 | 6336.45ms | 1922245 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 492.502 | 3.55051e+06 | 2.65485 | 7.68171 | 1.42162e+12 | 160 | 10396.8ms | 1833577 |

----
### Marine IK Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Marine%20IK%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Marine%20IK%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 992.965 | 1.84618e+06 | 3.19514 | 1.32419 | 1.39184e+11 | 40 | 6183.44ms | 1922245 |
| Glaze | 2(Loss) | true | 517.699 | 3.37771e+06 | 4.586 | 0.535053 | 7.19837e+11 | 30 | 9763.5ms | 1833577 |

----
### Marine IK Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1690.5 | 4.14744e+06 | 2.15037 | 1.29033 | 2.38621e+11 | 30 | 7729.52ms | 7351818 |
| Jsonifier (two-stage) DID NOT CONVERGE | -(Loss) | false | 1452.32 | 4.82763e+06 | 2.44499 | 4.00855 | 5.57292e+11 | 40 | 7445.13ms | 7351818 |
| simdjson (ondemand) | 3(Loss) | true | 1289.39 | 5.43765e+06 | 0.55849 | 0.758823 | 2.76679e+10 | 30 | 9044.82ms | 7351818 |
| Glaze | 4(Loss) | true | 997.148 | 7.03129e+06 | 1.07971 | 0.762181 | 1.72906e+11 | 30 | 11011.8ms | 7351818 |

----
### Marine IK Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Marine%20IK%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Marine%20IK%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) STATISTICAL TIE | 1(Tie) | true | 1684.16 | 4.16306e+06 | 0.987355 | 0.237435 | 6.75821e+10 | 40 | 6998.91ms | 7351818 |
| Jsonifier STATISTICAL TIE | 1(Tie) | true | 1654.93 | 4.23659e+06 | 2.01423 | 1.82956 | 5.82562e+11 | 80 | 7483.43ms | 7351818 |
| simdjson (ondemand) DID NOT CONVERGE | -(Loss) | false | 1153.48 | 6.07832e+06 | 1.35437 | 11.2485 | 2.03311e+11 | 30 | 10718.5ms | 7351818 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 1049.83 | 6.67846e+06 | 3.54207 | 4.49062 | 1.67876e+12 | 30 | 10792.5ms | 7351818 |

----
### Marine IK Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Marine%20IK%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Marine%20IK%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 4761.64 | 2.00661e+06 | 2.51485 | 2.95804 | 1.01862e+11 | 40 | 6956.67ms | 10018896 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 1948.29 | 4.86077e+06 | 1.15062 | 2.64088 | 9.38416e+10 | 30 | 8160.62ms | 9930228 |

----
### Marine IK Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Marine%20IK%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Marine%20IK%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 4856.57 | 1.96739e+06 | 0.98027 | 6.46604 | 1.11582e+10 | 30 | 6302.67ms | 10018896 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 2129.74 | 4.44664e+06 | 3.21054 | 12.4879 | 6.11423e+11 | 30 | 7332.65ms | 9930228 |

----
### Marine IK Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Marine%20IK%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Marine%20IK%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Glaze | 1(Win) | true | 9581.08 | 182571 | 0.619526 | 0.877176 | 5.11731e+07 | 40 | 5287.83ms | 1834197 |
| Jsonifier | 2(Loss) | true | 9188.16 | 190378 | 1.28894 | 1.6411 | 7.7075e+09 | 1280 | 9163.51ms | 1834197 |
| Jsonifier (two-stage) | 3(Loss) | true | 2255.33 | 775597 | 1.25245 | 1.22778 | 7.5489e+09 | 80 | 10372ms | 1834197 |
| simdjson (ondemand) | 4(Loss) | true | 1569.14 | 1.11477e+06 | 2.17895 | 0.834212 | 1.77004e+10 | 30 | 7393.26ms | 1834197 |

----
### Marine IK Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Marine%20IK%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Marine%20IK%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 11273.7 | 155159 | 0.613902 | 0.395581 | 7.25844e+07 | 80 | 8847.65ms | 1834197 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 8878.68 | 197014 | 0.881122 | 5.3979 | 1.92863e+09 | 640 | 5181.2ms | 1834197 |
| Jsonifier (two-stage) | 3(Loss) | true | 2026.88 | 863013 | 1.84314 | 0.330197 | 1.01207e+10 | 40 | 5554.34ms | 1834197 |
| simdjson (ondemand) | 4(Loss) | true | 1524.24 | 1.1476e+06 | 3.26201 | 0.520118 | 4.20412e+10 | 30 | 7068ms | 1834197 |

----
### Marine IK Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Marine%20IK%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Marine%20IK%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 10757.6 | 651749 | 0.528375 | 1.88529 | 4.74356e+08 | 40 | 8976.13ms | 7351818 |
| Glaze | 2(Loss) | true | 8281.27 | 846638 | 3.63372 | 2.24308 | 7.57161e+10 | 80 | 5175.88ms | 7351818 |
| Jsonifier (two-stage) DID NOT CONVERGE | -(Loss) | false | 4654.58 | 1.50631e+06 | 1.02898 | 4.47962 | 1.92189e+10 | 80 | 9812.15ms | 7351818 |
| simdjson (ondemand) DID NOT CONVERGE | -(Loss) | false | 3882.71 | 1.80576e+06 | 2.093 | 6.06485 | 4.28526e+10 | 30 | 5852.92ms | 7351818 |

----
### Marine IK Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Marine%20IK%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Marine%20IK%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 10859 | 645662 | 0.322177 | 0.00724156 | 2.76936e+09 | 640 | 8449.6ms | 7351818 |
| Glaze | 2(Loss) | true | 9077.8 | 772350 | 0.827893 | 0.0196282 | 1.30836e+10 | 320 | 5120.76ms | 7351818 |
| Jsonifier (two-stage) | 3(Loss) | true | 5175.79 | 1.35462e+06 | 0.506403 | 2.49465 | 1.8823e+09 | 40 | 9968.8ms | 7351818 |
| simdjson (ondemand) | 4(Loss) | true | 3720.14 | 1.88467e+06 | 1.48927 | 1.39528 | 1.26049e+11 | 160 | 5918.27ms | 7351818 |

----
### Mesh Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Mesh%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Mesh%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 855.846 | 724937 | 0.985413 | 0.677463 | 1.63301e+10 | 320 | 9270.44ms | 650573 |
| Glaze STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 800.626 | 774937 | 0.909254 | 3.79284 | 1.58874e+10 | 320 | 5266.18ms | 650573 |
| Jsonifier (two-stage) STATISTICAL TIE | 2(Tie) | true | 779.03 | 796420 | 1.24523 | 0.702923 | 1.57364e+10 | 160 | 5294.81ms | 650573 |
| simdjson (ondemand) DID NOT CONVERGE | -(Loss) | false | 710.088 | 873743 | 0.589856 | 3.99733 | 2.12495e+09 | 80 | 6268.43ms | 650573 |

----
### Mesh Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Mesh%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Mesh%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 990.729 | 626241 | 1.54292 | 1.55939 | 7.46898e+09 | 80 | 8806.15ms | 650573 |
| Glaze STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 838.269 | 740138 | 1.43486 | 11.5937 | 3.60906e+10 | 320 | 5237.66ms | 650573 |
| Jsonifier (two-stage) STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 823.953 | 752998 | 1.24784 | 2.57919 | 3.53153e+09 | 40 | 5317.02ms | 650573 |
| simdjson (ondemand) DID NOT CONVERGE | -(Loss) | false | 688.086 | 901682 | 2.64621 | 13.6113 | 1.70796e+10 | 30 | 6039.34ms | 650573 |

----
### Mesh Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Mesh%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Mesh%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 1399.14 | 448349 | 0.702573 | 2.53576 | 6.35032e+09 | 640 | 6320.89ms | 657773 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 897.927 | 682593 | 0.509114 | 4.3347 | 7.72919e+09 | 640 | 9256.84ms | 642692 |

----
### Mesh Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Mesh%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Mesh%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1438.25 | 436157 | 0.718483 | 1.5415 | 3.14245e+09 | 320 | 5926.07ms | 657773 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 827.325 | 740845 | 3.7259 | 3.919 | 2.28579e+10 | 30 | 9094.93ms | 642692 |

----
### Mesh Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Mesh%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Mesh%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1228.88 | 827400 | 2.43982 | 0.0957648 | 1.22255e+10 | 30 | 9576.35ms | 1066167 |
| Jsonifier (two-stage) DID NOT CONVERGE | -(Loss) | false | 1139.12 | 892596 | 1.01759 | 4.40375 | 2.64e+10 | 320 | 5959.9ms | 1066167 |
| Glaze | 3(Loss) | true | 1067.69 | 952311 | 0.945627 | 0.164634 | 2.59506e+10 | 320 | 5734.9ms | 1066167 |
| simdjson (ondemand) | 4(Loss) | true | 1000.76 | 1.016e+06 | 1.1222 | 1.85747 | 4.15988e+10 | 320 | 6770.9ms | 1066167 |

----
### Mesh Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Mesh%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Mesh%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) STATISTICAL TIE | 1(Tie) | true | 1383.23 | 735075 | 1.15369 | 0.195384 | 2.15757e+09 | 30 | 5706.25ms | 1066167 |
| Jsonifier STATISTICAL TIE | 1(Tie) | true | 1379.65 | 736981 | 2.4968 | 1.43951 | 1.01578e+10 | 30 | 5031.17ms | 1066167 |
| Glaze STATISTICAL TIE | 1(Tie) | true | 1371.87 | 741160 | 0.249737 | 0.563552 | 1.37041e+08 | 40 | 5660.85ms | 1066167 |
| simdjson (ondemand) DID NOT CONVERGE | -(Loss) | false | 1115.78 | 911266 | 1.11065 | 5.16692 | 3.2779e+10 | 320 | 6189.6ms | 1066167 |

----
### Mesh Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Mesh%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Mesh%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2471.18 | 478940 | 0.7454 | 0.515454 | 8.15683e+09 | 640 | 6139.95ms | 1241040 |
| Glaze | 2(Loss) | true | 1368.96 | 854063 | 1.19523 | 0.278056 | 4.16811e+09 | 40 | 5562.76ms | 1225970 |

----
### Mesh Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Mesh%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Mesh%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 2469.61 | 479245 | 0.618293 | 4.6785 | 5.61932e+09 | 640 | 6785.89ms | 1241040 |
| Glaze | 2(Loss) | true | 1290.9 | 905704 | 0.880611 | 2.00071 | 1.0178e+10 | 160 | 5533.94ms | 1225970 |

----
### Mesh Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Mesh%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Mesh%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2054.64 | 301968 | 0.580218 | 0.484318 | 3.92929e+09 | 1280 | 7888.03ms | 650573 |
| Glaze | 2(Loss) | true | 1842.32 | 336768 | 0.984833 | 0.889818 | 7.0399e+09 | 640 | 9171.3ms | 650573 |
| Jsonifier (two-stage) DID NOT CONVERGE | -(Loss) | false | 1419.19 | 437177 | 1.30641 | 5.94048 | 5.21904e+09 | 160 | 5696.56ms | 650573 |
| simdjson (ondemand) | 4(Loss) | true | 1344.07 | 461609 | 0.540916 | 0.225675 | 1.99507e+09 | 320 | 6639.01ms | 650573 |

----
### Mesh Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Mesh%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Mesh%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2069.62 | 299782 | 1.58655 | 0.196168 | 1.80971e+09 | 80 | 7840.77ms | 650573 |
| Glaze STATISTICAL TIE | 2(Tie) | true | 1494.36 | 415186 | 4.95665 | 1.4555 | 3.38806e+10 | 80 | 8973.59ms | 650573 |
| Jsonifier (two-stage) STATISTICAL TIE | 2(Tie) | true | 1478.03 | 419772 | 1.21872 | 0.66521 | 7.85153e+08 | 30 | 5437.43ms | 650573 |
| simdjson (ondemand) | 4(Loss) | true | 1299.5 | 477440 | 0.684109 | 0.812201 | 6.8276e+09 | 640 | 6606.31ms | 650573 |

----
### Mesh Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Mesh%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Mesh%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2794.77 | 363814 | 0.70062 | 1.78282 | 8.31635e+09 | 1280 | 9042.87ms | 1066167 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 2713.26 | 374743 | 0.849655 | 3.09439 | 1.62208e+09 | 160 | 5168.87ms | 1066167 |
| Jsonifier (two-stage) | 3(Loss) | true | 2338.08 | 434877 | 0.623825 | 0.69538 | 4.71019e+09 | 640 | 6021.65ms | 1066167 |
| simdjson (ondemand) | 4(Loss) | true | 2043.27 | 497621 | 1.19333 | 0.153426 | 1.41052e+09 | 40 | 6855.68ms | 1066167 |

----
### Mesh Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Mesh%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Mesh%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier STATISTICAL TIE | 1(Tie) | true | 2556.77 | 397680 | 3.28816 | 1.35505 | 2.73585e+10 | 160 | 9167.81ms | 1066167 |
| Glaze STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 2551.43 | 398512 | 1.35091 | 4.63839 | 9.27441e+09 | 320 | 5242.23ms | 1066167 |
| Jsonifier (two-stage) | 3(Loss) | true | 2198.29 | 462530 | 1.44307 | 2.47024 | 7.12808e+09 | 160 | 6121.27ms | 1066167 |
| simdjson (ondemand) | 4(Loss) | true | 1868.38 | 544201 | 3.03665 | 0.431384 | 4.36948e+10 | 160 | 6690.58ms | 1066167 |

----
### Semantic Scholar Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Semantic%20Scholar%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Semantic%20Scholar%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Glaze STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 885.073 | 9.25402e+06 | 1.72465 | 31.4206 | 1.01888e+12 | 40 | 7069.6ms | 8588350 |
| Jsonifier STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 857.217 | 9.55474e+06 | 1.31947 | 7.4133 | 6.35762e+11 | 40 | 6105.06ms | 8588350 |
| Jsonifier (two-stage) DID NOT CONVERGE | -(Loss) | false | 796.185 | 1.02872e+07 | 1.57502 | 10.4731 | 7.87562e+11 | 30 | 7053.39ms | 8588350 |
| simdjson (ondemand) DID NOT CONVERGE | -(Loss) | false | 581.275 | 1.40906e+07 | 3.25104 | 2.72449 | 6.2954e+12 | 30 | 9349.95ms | 8588350 |

----
### Semantic Scholar Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Semantic%20Scholar%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Semantic%20Scholar%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 1271.43 | 6.44197e+06 | 3.44566 | 5.10984 | 1.9708e+12 | 40 | 6366.74ms | 8588350 |
| Jsonifier (two-stage) STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 1270.47 | 6.44682e+06 | 0.471785 | 5.96997 | 2.77524e+10 | 30 | 6577.78ms | 8588350 |
| Glaze STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 1191.56 | 6.87377e+06 | 1.44555 | 12.1963 | 2.96196e+11 | 30 | 6731.27ms | 8588350 |
| simdjson (ondemand) DID NOT CONVERGE | -(Loss) | false | 726.917 | 1.12674e+07 | 3.31495 | 5.77706 | 5.58037e+12 | 40 | 9740.46ms | 8588350 |

----
### Semantic Scholar Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Semantic%20Scholar%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Semantic%20Scholar%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 5346.1 | 1.53209e+06 | 2.01727 | 0.390719 | 2.86561e+10 | 30 | 5011.64ms | 8588566 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 2107.44 | 3.88656e+06 | 4.80544 | 8.7792 | 1.04645e+12 | 30 | 6283.68ms | 8588562 |

----
### Semantic Scholar Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Semantic%20Scholar%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Semantic%20Scholar%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 5256.88 | 1.55809e+06 | 1.30087 | 18.2931 | 3.28658e+10 | 80 | 5924.22ms | 8588566 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 2898.21 | 2.82612e+06 | 1.07854 | 6.30056 | 2.78727e+10 | 30 | 9089.2ms | 8588562 |

----
### Semantic Scholar Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Semantic%20Scholar%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Semantic%20Scholar%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1151.99 | 8.59136e+06 | 1.38758 | 2.11033 | 5.68456e+11 | 40 | 6196.48ms | 10377903 |
| Jsonifier (two-stage) | 2(Loss) | true | 1018.49 | 9.71746e+06 | 0.992651 | 0.0432577 | 2.79139e+11 | 30 | 7015.7ms | 10377903 |
| simdjson (ondemand) DID NOT CONVERGE | -(Loss) | false | 937.101 | 1.05614e+07 | 0.567546 | 4.15656 | 1.07788e+11 | 30 | 7705.26ms | 10377903 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 873.277 | 1.13333e+07 | 2.98793 | 12.9521 | 4.58688e+12 | 40 | 7593.27ms | 10377903 |

----
### Semantic Scholar Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Semantic%20Scholar%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Semantic%20Scholar%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 1601.33 | 6.18056e+06 | 1.61883 | 15.848 | 4.00424e+11 | 40 | 6206.53ms | 10377903 |
| Jsonifier (two-stage) | 2(Loss) | true | 1368.67 | 7.23122e+06 | 0.590758 | 0.582104 | 7.29965e+10 | 40 | 6617.15ms | 10377903 |
| Glaze STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 1072.76 | 9.22588e+06 | 2.85734 | 4.20903 | 2.08478e+12 | 30 | 8227.94ms | 10377903 |
| simdjson (ondemand) STATISTICAL TIE | 3(Tie) | true | 1069.65 | 9.25269e+06 | 0.535332 | 2.29894 | 9.81391e+10 | 40 | 8142.44ms | 10377903 |

----
### Semantic Scholar Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Semantic%20Scholar%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Semantic%20Scholar%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 2800.05 | 3.77326e+06 | 1.54225 | 7.89053 | 1.01593e+11 | 30 | 5687.73ms | 11078530 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 2599.34 | 4.06461e+06 | 1.76633 | 6.40328 | 4.12357e+11 | 80 | 6466.02ms | 11078526 |

----
### Semantic Scholar Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Semantic%20Scholar%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Semantic%20Scholar%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 5929.87 | 1.78171e+06 | 0.758971 | 5.93262 | 2.9258e+10 | 160 | 5904.29ms | 11078530 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 3236.11 | 3.26482e+06 | 0.982841 | 3.90108 | 8.23709e+10 | 80 | 5026.86ms | 11078526 |

----
### Semantic Scholar Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Semantic%20Scholar%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Semantic%20Scholar%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3107.09 | 2.63607e+06 | 0.585586 | 0.517478 | 3.81253e+10 | 160 | 8297.19ms | 8588350 |
| Jsonifier (two-stage) DID NOT CONVERGE | -(Loss) | false | 2775.57 | 2.95092e+06 | 1.03629 | 6.7712 | 1.49622e+11 | 160 | 8675.67ms | 8588350 |
| simdjson (ondemand) STATISTICAL TIE | 3(Tie) | true | 2148.71 | 3.81183e+06 | 0.40073 | 1.34527 | 1.86664e+10 | 80 | 5791.12ms | 8588350 |
| Glaze STATISTICAL TIE | 3(Tie) | true | 2144.74 | 3.81887e+06 | 1.00317 | 1.04504 | 1.1741e+11 | 80 | 5955.18ms | 8588350 |

----
### Semantic Scholar Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Semantic%20Scholar%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Semantic%20Scholar%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier STATISTICAL TIE | 1(Tie) | true | 3382.9 | 2.42114e+06 | 0.57299 | 0.190338 | 3.07933e+10 | 160 | 8098.46ms | 8588350 |
| Jsonifier (two-stage) STATISTICAL TIE | 1(Tie) | true | 3364.24 | 2.43457e+06 | 0.51365 | 0.511722 | 2.50207e+10 | 160 | 8749.46ms | 8588350 |
| simdjson (ondemand) | 3(Loss) | true | 2293.67 | 3.57091e+06 | 1.06337 | 0.984374 | 4.3256e+10 | 30 | 5573.19ms | 8588350 |
| Glaze | 4(Loss) | true | 2190.9 | 3.73842e+06 | 0.562345 | 0.49586 | 3.53566e+10 | 80 | 5932.14ms | 8588350 |

----
### Semantic Scholar Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Semantic%20Scholar%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Semantic%20Scholar%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 3255.96 | 3.0397e+06 | 0.847469 | 2.62692 | 1.06177e+11 | 160 | 9499.09ms | 10377903 |
| Jsonifier (two-stage) DID NOT CONVERGE | -(Loss) | false | 3171.14 | 3.12101e+06 | 0.48944 | 2.79029 | 9.33358e+09 | 40 | 10009.3ms | 10377903 |
| simdjson (ondemand) | 3(Loss) | true | 2291.07 | 4.31988e+06 | 0.996051 | 1.38504 | 7.40572e+10 | 40 | 6383.14ms | 10377903 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 2147.75 | 4.60815e+06 | 1.78322 | 5.12356 | 2.02574e+11 | 30 | 6745.51ms | 10377903 |

----
### Semantic Scholar Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Semantic%20Scholar%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Semantic%20Scholar%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 3905.79 | 2.53397e+06 | 0.744664 | 3.43799 | 1.06818e+10 | 30 | 9255.98ms | 10377903 |
| Jsonifier (two-stage) DID NOT CONVERGE | -(Loss) | false | 3426.32 | 2.88857e+06 | 1.30364 | 4.39022 | 4.25403e+10 | 30 | 10681.4ms | 10377903 |
| simdjson (ondemand) | 3(Loss) | true | 2458.15 | 4.02625e+06 | 0.82486 | 0.274036 | 8.82373e+10 | 80 | 6484.04ms | 10377903 |
| Glaze | 4(Loss) | true | 2346.18 | 4.21841e+06 | 0.705311 | 0.665476 | 7.0819e+10 | 80 | 6827.35ms | 10377903 |

----
### Twitter Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Twitter%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Twitter%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1803.52 | 246893 | 0.661597 | 0.268665 | 4.269e+08 | 160 | 6746.53ms | 466906 |
| Jsonifier (two-stage) | 2(Loss) | true | 1540.71 | 289007 | 0.344048 | 1.20658 | 7.9094e+07 | 80 | 8519.43ms | 466906 |
| Glaze | 3(Loss) | true | 1368.74 | 325319 | 0.447382 | 0.590652 | 2.71134e+09 | 1280 | 8879.95ms | 466906 |
| simdjson (ondemand) | 4(Loss) | true | 1265.01 | 351994 | 0.8564 | 0.921339 | 2.90787e+09 | 320 | 9566.52ms | 466906 |

----
### Twitter Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Twitter%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Twitter%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 2339.95 | 190293 | 0.306296 | 2.81274 | 2.17426e+08 | 640 | 6023.53ms | 466906 |
| Glaze | 2(Loss) | true | 1709.46 | 260477 | 0.351022 | 0.559026 | 5.35041e+08 | 640 | 7663.09ms | 466906 |
| Jsonifier (two-stage) | 3(Loss) | true | 1550.53 | 287177 | 0.630571 | 1.85256 | 4.19736e+09 | 1280 | 8955.73ms | 466906 |
| simdjson (ondemand) DID NOT CONVERGE | -(Loss) | false | 1427.52 | 311924 | 0.875694 | 2.7092 | 9.55017e+09 | 1280 | 9625.06ms | 466906 |

----
### Twitter Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Twitter%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Twitter%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 12511.5 | 36279 | 0.457494 | 1.05847 | 1.34707e+08 | 4890 | 3788.17ms | 475954 |
| Glaze | 2(Loss) | true | 4021.15 | 112879 | 0.384944 | 0.473056 | 6.04192e+07 | 320 | 6410.3ms | 475954 |

----
### Twitter Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Twitter%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Twitter%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 12991.9 | 34937.5 | 0.874984 | 3.30972 | 7.47607e+06 | 80 | 3803.45ms | 475954 |
| Glaze | 2(Loss) | true | 4337.35 | 104650 | 0.30202 | 0.19365 | 2.55737e+08 | 2560 | 5852.54ms | 475954 |

----
### Twitter Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Twitter%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Twitter%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1883.34 | 319782 | 2.0631 | 1.06747 | 6.96419e+09 | 160 | 8003.15ms | 631514 |
| Jsonifier (two-stage) | 2(Loss) | true | 1736.08 | 346907 | 1.30064 | 0.221857 | 6.10745e+08 | 30 | 5118.4ms | 631514 |
| simdjson (ondemand) STATISTICAL TIE | 3(Tie) | true | 1504.94 | 400188 | 0.991855 | 1.9354 | 2.52084e+09 | 160 | 5138.73ms | 631514 |
| Glaze STATISTICAL TIE | 3(Tie) | true | 1475.35 | 408214 | 0.888027 | 0.903053 | 8.41025e+09 | 640 | 5110.73ms | 631514 |

----
### Twitter Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Twitter%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Twitter%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 2930.58 | 205508 | 0.835139 | 4.36038 | 1.17825e+08 | 40 | 7249.5ms | 631514 |
| Jsonifier (two-stage) | 2(Loss) | true | 2068.06 | 291219 | 0.86364 | 0.967888 | 5.06051e+08 | 80 | 8952.7ms | 631514 |
| Glaze STATISTICAL TIE | 3(Tie) | true | 1870.26 | 322019 | 0.229255 | 0.177291 | 6.97607e+08 | 1280 | 9484.67ms | 631514 |
| simdjson (ondemand) STATISTICAL TIE | 3(Tie) | true | 1852.11 | 325174 | 0.470475 | 0.786306 | 1.4979e+09 | 640 | 9620.53ms | 631514 |

----
### Twitter Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Twitter%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Twitter%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7503.69 | 91045.7 | 0.338939 | 0.0969674 | 1.21891e+08 | 1280 | 9704.03ms | 716365 |
| Glaze | 2(Loss) | true | 3501.07 | 195134 | 0.552767 | 0.994291 | 1.86153e+08 | 160 | 5370.35ms | 716365 |

----
### Twitter Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Twitter%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Twitter%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 7268.67 | 93989.6 | 2.24756 | 5.97668 | 1.78501e+08 | 40 | 5224.44ms | 716365 |
| Glaze | 2(Loss) | true | 3960.64 | 172492 | 0.922021 | 0.230199 | 8.09411e+08 | 320 | 9213.98ms | 716365 |

----
### Twitter Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Twitter%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Twitter%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 4656.2 | 95630.9 | 0.158326 | 2.35793 | 5.86868e+07 | 2560 | 5040.91ms | 466906 |
| Jsonifier | 2(Loss) | true | 4498.77 | 98977.3 | 0.739123 | 0.220216 | 6.85038e+08 | 1280 | 9629.16ms | 466906 |
| simdjson (ondemand) | 3(Loss) | true | 3531.9 | 126073 | 0.262217 | 0.873947 | 6.99429e+07 | 640 | 6803.42ms | 466906 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 1757.06 | 253421 | 0.760067 | 5.65643 | 1.18724e+09 | 320 | 6664.78ms | 466906 |

----
### Twitter Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Twitter%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Twitter%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 5307.04 | 83903 | 0.670553 | 0.323891 | 2.02582e+08 | 640 | 8896.25ms | 466906 |
| Jsonifier (two-stage) | 2(Loss) | true | 4792.02 | 92920.3 | 0.20321 | 0.0377651 | 4.56376e+07 | 1280 | 9745.32ms | 466906 |
| simdjson (ondemand) | 3(Loss) | true | 3553.39 | 125310 | 0.198973 | 1.18348 | 1.59148e+08 | 2560 | 6529.97ms | 466906 |
| Glaze | 4(Loss) | true | 1741.59 | 255673 | 0.978543 | 0.0611882 | 2.00299e+09 | 320 | 6581.1ms | 466906 |

----
### Twitter Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Twitter%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Twitter%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 6098.66 | 98752.5 | 0.170396 | 0.0207475 | 7.24864e+07 | 2560 | 5086.7ms | 631514 |
| Jsonifier (two-stage) | 2(Loss) | true | 4873.28 | 123584 | 0.26485 | 0.310012 | 6.85652e+07 | 640 | 6700.01ms | 631514 |
| simdjson (ondemand) DID NOT CONVERGE | -(Loss) | false | 3767.14 | 159871 | 0.188994 | 4.04942 | 2.33709e+08 | 2560 | 7993.98ms | 631514 |
| Glaze | 4(Loss) | true | 2344.98 | 256829 | 0.205622 | 1.63001 | 3.56973e+08 | 1280 | 6570.62ms | 631514 |

----
### Twitter Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Twitter%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Twitter%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 6017.17 | 100090 | 0.44247 | 0.565114 | 6.27623e+07 | 320 | 5197.88ms | 631514 |
| Jsonifier (two-stage) | 2(Loss) | true | 5008.56 | 120246 | 0.393079 | 0.0565759 | 8.93635e+06 | 40 | 6239.18ms | 631514 |
| simdjson (ondemand) | 3(Loss) | true | 3882.08 | 155138 | 1.06706 | 0.0666987 | 4.38465e+08 | 160 | 8314.93ms | 631514 |
| Glaze | 4(Loss) | true | 2423 | 248559 | 0.407102 | 0.385144 | 1.63827e+08 | 160 | 6544.97ms | 631514 |

----
### Update Center Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Update%20Center%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Update%20Center%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier STATISTICAL TIE | 1(Tie) | true | 825.595 | 615640 | 0.872718 | 0.551715 | 4.61872e+09 | 160 | 7280.76ms | 532959 |
| Jsonifier (two-stage) STATISTICAL TIE | 1(Tie) | true | 818.801 | 620749 | 0.573527 | 0.0615604 | 3.80242e+08 | 30 | 7936.09ms | 532959 |
| simdjson (ondemand) | 3(Loss) | true | 749.868 | 677811 | 0.4026 | 0.716528 | 5.95737e+08 | 80 | 9246.92ms | 532959 |
| Glaze | 4(Loss) | true | 676.363 | 751474 | 1.00525 | 1.90053 | 2.28262e+09 | 40 | 9235.25ms | 532959 |

----
### Update Center Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Update%20Center%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Update%20Center%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1377.65 | 368939 | 0.17303 | 0.804684 | 1.30408e+08 | 320 | 6345.45ms | 532959 |
| Glaze | 2(Loss) | true | 1092.45 | 465258 | 0.317376 | 1.90659 | 6.5412e+07 | 30 | 8521.38ms | 532959 |
| Jsonifier (two-stage) | 3(Loss) | true | 1066.45 | 476600 | 0.13839 | 0.488943 | 2.78418e+08 | 640 | 8106.86ms | 532959 |
| simdjson (ondemand) | 4(Loss) | true | 855.497 | 594122 | 0.501968 | 2.15895 | 2.84612e+09 | 320 | 8931.02ms | 532959 |

----
### Update Center Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Update%20Center%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Update%20Center%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 9566.03 | 56401.6 | 0.309717 | 1.28393 | 2.44119e+06 | 80 | 6082.54ms | 565748 |
| Glaze | 2(Loss) | true | 2340.77 | 230497 | 0.158996 | 0.537511 | 8.59567e+07 | 640 | 5953.92ms | 565748 |

----
### Update Center Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Update%20Center%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Update%20Center%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 8583.8 | 62855.5 | 0.221934 | 0.231412 | 4.98169e+07 | 2560 | 6034.65ms | 565748 |
| Glaze | 2(Loss) | true | 2757.55 | 195659 | 0.213982 | 0.270377 | 1.12185e+08 | 640 | 5130.66ms | 565748 |

----
### Update Center Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Update%20Center%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Update%20Center%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1219.23 | 551281 | 0.134206 | 0.0691158 | 3.50321e+08 | 640 | 7112.17ms | 704785 |
| Jsonifier (two-stage) STATISTICAL TIE | 2(Tie) | true | 979.573 | 686151 | 0.215574 | 0.0766107 | 7.00136e+08 | 320 | 8823.74ms | 704785 |
| Glaze STATISTICAL TIE | 2(Tie) | true | 978.703 | 686761 | 0.180875 | 0.0900376 | 1.23441e+08 | 80 | 8814.03ms | 704785 |
| simdjson (ondemand) | 4(Loss) | true | 893.158 | 752538 | 0.69649 | 0.690787 | 8.24152e+08 | 30 | 9443.69ms | 704785 |

----
### Update Center Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Update%20Center%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Update%20Center%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1637.99 | 410341 | 0.214622 | 0.752724 | 3.10239e+07 | 40 | 6950.89ms | 704785 |
| Glaze | 2(Loss) | true | 1228.38 | 547171 | 0.376223 | 0.130657 | 1.69511e+08 | 40 | 8781.71ms | 704785 |
| Jsonifier (two-stage) DID NOT CONVERGE | -(Loss) | false | 1187.53 | 565996 | 0.950222 | 2.81316 | 8.67757e+08 | 30 | 8896.53ms | 704785 |
| simdjson (ondemand) | 4(Loss) | true | 1161.27 | 578792 | 0.174164 | 0.21274 | 6.50343e+08 | 640 | 9073.15ms | 704785 |

----
### Update Center Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Update%20Center%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Update%20Center%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3219.35 | 244286 | 0.233804 | 0.353521 | 9.78639e+06 | 30 | 6294.19ms | 824646 |
| Glaze | 2(Loss) | true | 2644.76 | 297360 | 0.147875 | 0.103476 | 1.23747e+08 | 640 | 7627.35ms | 824646 |

----
### Update Center Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Update%20Center%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Update%20Center%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3114.61 | 252501 | 0.844827 | 0.284612 | 1.36516e+08 | 30 | 6391.07ms | 824646 |
| Glaze | 2(Loss) | true | 2916.12 | 269688 | 0.263344 | 0.290775 | 4.03515e+07 | 80 | 7044.76ms | 824646 |

----
### Update Center Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Update%20Center%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Update%20Center%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) STATISTICAL TIE | 1(Tie) | true | 2390.13 | 212653 | 0.628996 | 0.591588 | 2.86259e+08 | 160 | 5022.29ms | 532959 |
| simdjson (ondemand) STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 2375.4 | 213972 | 0.20257 | 3.24629 | 1.50298e+07 | 80 | 5933.87ms | 532959 |
| Jsonifier | 3(Loss) | true | 1935.02 | 262669 | 0.163487 | 0.0730145 | 1.18022e+08 | 640 | 6684.71ms | 532959 |
| Glaze | 4(Loss) | true | 1775.36 | 286291 | 0.221905 | 0.313595 | 1.29151e+08 | 320 | 7423.19ms | 532959 |

----
### Update Center Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Update%20Center%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Update%20Center%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 3005.42 | 169118 | 0.528355 | 0.0160144 | 6.38734e+07 | 80 | 9413.75ms | 532959 |
| simdjson (ondemand) | 2(Loss) | true | 2422 | 209856 | 0.32135 | 2.19349 | 1.36433e+07 | 30 | 5655.24ms | 532959 |
| Jsonifier | 3(Loss) | true | 2084.19 | 243869 | 0.324674 | 0.0565686 | 1.00306e+08 | 160 | 6495.25ms | 532959 |
| Glaze | 4(Loss) | true | 1888.22 | 269179 | 0.141018 | 0.0943832 | 1.84435e+08 | 1280 | 7307.83ms | 532959 |

----
### Update Center Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Update%20Center%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Update%20Center%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 2951 | 227765 | 0.16021 | 0.536487 | 8.5218e+07 | 640 | 5890.16ms | 704785 |
| simdjson (ondemand) | 2(Loss) | true | 2596.13 | 258899 | 0.291877 | 0.365357 | 3.6546e+08 | 640 | 6684.54ms | 704785 |
| Jsonifier | 3(Loss) | true | 2301.34 | 292062 | 0.149407 | 1.7132 | 2.43727e+08 | 1280 | 7632.45ms | 704785 |
| Glaze | 4(Loss) | true | 2056.02 | 326910 | 0.149773 | 0.22826 | 1.91784e+07 | 80 | 8510.74ms | 704785 |

----
### Update Center Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Update%20Center%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Update%20Center%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 3223.02 | 208542 | 0.354901 | 1.64523 | 8.76439e+07 | 160 | 5654.48ms | 704785 |
| simdjson (ondemand) | 2(Loss) | true | 2709.87 | 248032 | 0.373865 | 0.662459 | 6.87919e+07 | 80 | 6595.34ms | 704785 |
| Jsonifier | 3(Loss) | true | 2516.38 | 267104 | 0.325537 | 0.604218 | 3.02427e+07 | 40 | 7153.8ms | 704785 |
| Glaze | 4(Loss) | true | 2141.47 | 313867 | 0.346481 | 0.102788 | 9.46105e+07 | 80 | 8452.84ms | 704785 |

----
### Apache Builds Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1312.67 | 1912.19 | 0.186217 | 0.251547 | 62002.5 | 4890 | 198.485ms | 2632 |
| Jsonifier (two-stage) | 2(Loss) | true | 1181.99 | 2123.6 | 0.200786 | 0.00313922 | 545.421 | 30 | 226.612ms | 2632 |
| Glaze | 3(Loss) | true | 1009.06 | 2487.53 | 0.387347 | 0.279502 | 2785.22 | 30 | 274.017ms | 2632 |
| simdjson (ondemand) | 4(Loss) | true | 936.376 | 2680.62 | 0.906115 | 0.662808 | 755175 | 1280 | 270.188ms | 2632 |

----
### Apache Builds Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1820.08 | 1379.1 | 0.165619 | 0.0943533 | 156.507 | 30 | 175.541ms | 2632 |
| Jsonifier (two-stage) | 2(Loss) | true | 1498.1 | 1675.5 | 0.292306 | 1.03721 | 1918.91 | 80 | 205.299ms | 2632 |
| simdjson (ondemand) STATISTICAL TIE | 3(Tie) | true | 1451.17 | 1729.69 | 0.318006 | 0.20929 | 2420.45 | 80 | 206.054ms | 2632 |
| Glaze STATISTICAL TIE | 3(Tie) | true | 1446.33 | 1735.47 | 0.338699 | 0.208349 | 1382.05 | 40 | 207.745ms | 2632 |

----
### Apache Builds Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7109.36 | 353.066 | 0.249958 | 0.427441 | 498.453 | 640 | 39.62ms | 2632 |
| Glaze | 2(Loss) | true | 2631.77 | 953.756 | 0.191027 | 0.261493 | 1062.22 | 320 | 99.7156ms | 2632 |

----
### Apache Builds Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 8356.85 | 300.361 | 0.0837903 | 0.29907 | 309.73 | 4890 | 33.9675ms | 2632 |
| Glaze | 2(Loss) | true | 3484.7 | 720.312 | 0.0841272 | 0.339839 | 470.029 | 1280 | 78.1767ms | 2632 |

----
### Apache Builds Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1588.87 | 2022.74 | 0.235171 | 0.492943 | 110652 | 4890 | 206.326ms | 3370 |
| Jsonifier (two-stage) | 2(Loss) | true | 1362.91 | 2358.1 | 0.113255 | 0.0316627 | 2282.37 | 320 | 251.372ms | 3370 |
| simdjson (ondemand) | 3(Loss) | true | 1272.96 | 2524.73 | 0.101167 | 0.0923598 | 4175.34 | 640 | 262.654ms | 3370 |
| Glaze | 4(Loss) | true | 1142.07 | 2814.08 | 0.244681 | 0.521352 | 231838 | 4890 | 285.414ms | 3370 |

----
### Apache Builds Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2062.91 | 1557.94 | 0.171108 | 0.105247 | 9095.94 | 1280 | 188.263ms | 3370 |
| simdjson (ondemand) | 2(Loss) | true | 1770.6 | 1815.13 | 0.177342 | 0.176898 | 50669.7 | 4890 | 212.608ms | 3370 |
| Jsonifier (two-stage) | 3(Loss) | true | 1694.8 | 1896.33 | 0.23421 | 0.196047 | 1578.07 | 80 | 223.799ms | 3370 |
| Glaze | 4(Loss) | true | 1647.25 | 1951.06 | 0.0987394 | 0.175051 | 1187.6 | 320 | 232.319ms | 3370 |

----
### Apache Builds Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 8159.76 | 425.777 | 0.164325 | 0.149583 | 313.291 | 640 | 46.5108ms | 3643 |
| Glaze | 2(Loss) | true | 2791.78 | 1257.78 | 0.301158 | 0.622 | 1147.85 | 80 | 130.749ms | 3682 |

----
### Apache Builds Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 9333.49 | 372.233 | 0.516464 | 0.00895576 | 110.875 | 30 | 42.6395ms | 3643 |
| Glaze | 2(Loss) | true | 3003.96 | 1168.93 | 0.462928 | 0.986353 | 18740.7 | 640 | 117.675ms | 3682 |

----
### Apache Builds Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Apache%20Builds%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Apache%20Builds%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 2205.82 | 1137.93 | 0.765861 | 0.400461 | 371401 | 4890 | 114.915ms | 2632 |
| Jsonifier | 2(Loss) | true | 2104.73 | 1192.58 | 0.381908 | 0.0979055 | 26552.5 | 1280 | 124.265ms | 2632 |
| simdjson (ondemand) | 3(Loss) | true | 1948.82 | 1287.99 | 0.135691 | 0.204841 | 488.711 | 160 | 134.696ms | 2632 |
| Glaze | 4(Loss) | true | 1619.26 | 1550.13 | 0.171232 | 0.210024 | 2254.53 | 320 | 160.937ms | 2632 |

----
### Apache Builds Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Apache%20Builds%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Apache%20Builds%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 2689.17 | 933.4 | 0.458973 | 0.0107147 | 550.593 | 30 | 102.582ms | 2632 |
| simdjson (ondemand) | 2(Loss) | true | 2343.99 | 1070.86 | 0.36655 | 1.2914 | 39442.8 | 2560 | 113.224ms | 2632 |
| Jsonifier | 3(Loss) | true | 2318.09 | 1082.82 | 0.0931844 | 0.0732504 | 325.798 | 320 | 117.457ms | 2632 |
| Glaze | 4(Loss) | true | 1888.08 | 1329.43 | 0.230324 | 0.00705239 | 1500.13 | 160 | 140.41ms | 2632 |

----
### Apache Builds Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Apache%20Builds%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Apache%20Builds%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 2571.37 | 1249.87 | 0.111973 | 0.323732 | 626.77 | 320 | 130.426ms | 3370 |
| Jsonifier | 2(Loss) | true | 2434.23 | 1320.29 | 0.183055 | 0.121984 | 467.296 | 80 | 143.289ms | 3370 |
| simdjson (ondemand) | 3(Loss) | true | 2350.27 | 1367.45 | 0.114333 | 0.285527 | 782.205 | 320 | 144.735ms | 3370 |
| Glaze | 4(Loss) | true | 1751.37 | 1835.07 | 0.106964 | 0.524631 | 1232.91 | 320 | 188.919ms | 3370 |

----
### Apache Builds Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Apache%20Builds%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Apache%20Builds%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (ondemand) | 1(Win) | true | 2972.72 | 1081.12 | 0.13648 | 0.185419 | 87.0865 | 40 | 114.266ms | 3370 |
| Jsonifier (two-stage) | 2(Loss) | true | 2805.42 | 1145.6 | 0.19122 | 0.00300071 | 1535.61 | 320 | 123.631ms | 3370 |
| Jsonifier | 3(Loss) | true | 2605 | 1233.74 | 0.250249 | 0.118402 | 3050.28 | 320 | 134.76ms | 3370 |
| Glaze | 4(Loss) | true | 2066.57 | 1555.17 | 0.50193 | 0.693335 | 2437.28 | 40 | 163.931ms | 3370 |

----
### Canada Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Canada%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Canada%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 642.056 | 7356.91 | 0.123388 | 0.153734 | 402944 | 4890 | 762.147ms | 4953 |
| Jsonifier (two-stage) | 2(Loss) | true | 591.861 | 7980.84 | 0.147003 | 0.116596 | 176180 | 1280 | 802.368ms | 4953 |
| Glaze | 3(Loss) | true | 421.878 | 11196.5 | 0.213292 | 0.150742 | 729996 | 1280 | 1154.44ms | 4953 |
| simdjson (ondemand) | 4(Loss) | true | 394.032 | 11987.7 | 0.415405 | 0.754753 | 396769 | 160 | 1261.74ms | 4953 |

----
### Canada Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Canada%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Canada%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 765.373 | 6171.56 | 0.194138 | 0.0152739 | 701971 | 4890 | 770.579ms | 4953 |
| Jsonifier (two-stage) | 2(Loss) | true | 707.613 | 6675.32 | 0.13755 | 0.0651229 | 13489.1 | 160 | 805.059ms | 4953 |
| Glaze | 3(Loss) | true | 470.814 | 10032.7 | 0.130641 | 0.992634 | 840056 | 4890 | 1130.91ms | 4953 |
| simdjson (ondemand) | 4(Loss) | true | 440.999 | 10711 | 0.29608 | 0.117032 | 643665 | 640 | 1197.97ms | 4953 |

----
### Canada Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Canada%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Canada%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1586.49 | 2783.2 | 0.213071 | 0.149244 | 171968 | 4890 | 282.306ms | 4630 |
| Glaze | 2(Loss) | true | 1378.16 | 3203.93 | 0.0440084 | 0.149981 | 318.095 | 160 | 342.096ms | 4630 |

----
### Canada Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Canada%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Canada%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1636.51 | 2698.13 | 0.0973516 | 0.976074 | 4415.61 | 640 | 276.305ms | 4630 |
| Glaze | 2(Loss) | true | 1510.13 | 2923.94 | 0.365454 | 0.388795 | 9134.67 | 80 | 310.514ms | 4630 |

----
### Canada Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Canada%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Canada%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1407.01 | 8067.19 | 0.0738627 | 0.226894 | 2840.43 | 80 | 820.165ms | 11902 |
| Jsonifier (two-stage) | 2(Loss) | true | 1275.89 | 8896.28 | 0.0799102 | 0.554992 | 247132 | 4890 | 897.057ms | 11902 |
| simdjson (ondemand) | 3(Loss) | true | 931.65 | 12183.4 | 0.0534062 | 0.126288 | 1270.1 | 30 | 1316.5ms | 11902 |
| Glaze | 4(Loss) | true | 863.985 | 13137.5 | 1.02357 | 0.519832 | 2.89322e+06 | 160 | 1350.52ms | 11902 |

----
### Canada Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Canada%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Canada%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1668.82 | 6801.59 | 0.13837 | 0.0708056 | 7085.89 | 80 | 852.353ms | 11902 |
| Jsonifier (two-stage) | 2(Loss) | true | 1563.24 | 7260.98 | 0.0537606 | 0.0223849 | 1219.01 | 80 | 890.206ms | 11902 |
| simdjson (ondemand) | 3(Loss) | true | 997.209 | 11382.4 | 0.177813 | 0.00410007 | 16385.3 | 40 | 1294.72ms | 11902 |
| Glaze | 4(Loss) | true | 980.681 | 11574.2 | 0.15862 | 0.266554 | 1.64819e+06 | 4890 | 1279.09ms | 11902 |

----
### Canada Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Canada%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Canada%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4640.12 | 3040.78 | 0.209226 | 0.0265987 | 51809.7 | 1280 | 313.595ms | 14795 |
| Glaze | 2(Loss) | true | 2680.62 | 5263.57 | 0.332448 | 0.0190394 | 783875 | 2560 | 529.772ms | 14795 |

----
### Canada Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Canada%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Canada%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4690.16 | 3008.34 | 0.334624 | 0.967174 | 129711 | 1280 | 314.82ms | 14795 |
| Glaze | 2(Loss) | true | 2955.74 | 4773.62 | 0.429201 | 0.424718 | 268657 | 640 | 485.793ms | 14795 |

----
### Canada Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Canada%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Canada%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 9277.66 | 509.131 | 0.196523 | 0.0478528 | 320.359 | 320 | 55.2217ms | 4953 |
| Glaze | 2(Loss) | true | 7925.67 | 595.981 | 0.281882 | 0.0366907 | 451.566 | 160 | 63.625ms | 4953 |
| Jsonifier (two-stage) | 3(Loss) | true | 4672.5 | 1010.92 | 0.216805 | 0.15309 | 384.298 | 80 | 110.725ms | 4953 |
| simdjson (ondemand) | 4(Loss) | true | 4122.37 | 1145.83 | 0.379701 | 0.359103 | 567.868 | 30 | 140.757ms | 4953 |

----
### Canada Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Canada%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Canada%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 9435.52 | 500.613 | 0.0900223 | 0.210932 | 993.149 | 4890 | 54.3973ms | 4953 |
| Glaze | 2(Loss) | true | 8214.69 | 575.013 | 0.325538 | 0.00217382 | 280.316 | 80 | 64.2757ms | 4953 |
| Jsonifier (two-stage) | 3(Loss) | true | 4743.23 | 995.85 | 0.200206 | 1.09743 | 159.003 | 40 | 105.064ms | 4953 |
| simdjson (ondemand) | 4(Loss) | true | 4236.35 | 1115 | 0.102222 | 0.264711 | 415.708 | 320 | 129.141ms | 4953 |

----
### Canada Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Canada%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Canada%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 10267.1 | 1105.53 | 0.349594 | 0.501005 | 448.12 | 30 | 125.936ms | 11902 |
| Glaze | 2(Loss) | true | 8933.55 | 1270.56 | 0.205517 | 0.0609594 | 1090.95 | 160 | 132.058ms | 11902 |
| Jsonifier (two-stage) STATISTICAL TIE | 3(Tie) | true | 5611.31 | 2022.81 | 4.02959 | 0.202047 | 4.25221e+06 | 640 | 194.549ms | 11902 |
| simdjson (ondemand) STATISTICAL TIE | 3(Tie) | true | 5435.86 | 2088.1 | 0.535294 | 0.226645 | 319836 | 2560 | 212.545ms | 11902 |

----
### Canada Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Canada%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Canada%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 10383.9 | 1093.1 | 0.396621 | 0.0915667 | 563.886 | 30 | 121.346ms | 11902 |
| Glaze | 2(Loss) | true | 9475.24 | 1197.92 | 0.272479 | 0.0522008 | 426.174 | 40 | 130.131ms | 11902 |
| Jsonifier (two-stage) | 3(Loss) | true | 6486.08 | 1750 | 0.115071 | 0 | 121.655 | 30 | 185.249ms | 11902 |
| simdjson (ondemand) | 4(Loss) | true | 5827.15 | 1947.89 | 0.110881 | 0.0494369 | 373.19 | 80 | 207.171ms | 11902 |

----
### CitmCatalog Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 910.513 | 3375.78 | 0.835259 | 0.100062 | 127207 | 160 | 343.279ms | 3223 |
| Jsonifier (two-stage) | 2(Loss) | true | 719.498 | 4271.99 | 0.353116 | 0.489607 | 291276 | 1280 | 427.695ms | 3223 |
| Glaze | 3(Loss) | true | 691.055 | 4447.83 | 0.640291 | 1.3678 | 2.0763e+06 | 2560 | 448.469ms | 3223 |
| simdjson (ondemand) DID NOT CONVERGE | -(Loss) | false | 559.402 | 5494.6 | 2.80425 | 4.10843 | 712240 | 30 | 493.795ms | 3223 |

----
### CitmCatalog Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1325.73 | 2318.49 | 0.332054 | 2.36358 | 151729 | 2560 | 294.005ms | 3223 |
| Jsonifier (two-stage) | 2(Loss) | true | 1162.94 | 2643.03 | 0.20995 | 0.104787 | 923.757 | 30 | 372.125ms | 3223 |
| Glaze | 3(Loss) | true | 1022.68 | 3005.53 | 0.143306 | 0.46351 | 556.533 | 30 | 395.819ms | 3223 |
| simdjson (ondemand) | 4(Loss) | true | 755.408 | 4068.92 | 0.311404 | 1.2976 | 205502 | 1280 | 451.678ms | 3223 |

----
### CitmCatalog Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 5893.41 | 521.548 | 0.326694 | 2.89618 | 3716.04 | 1280 | 56.2483ms | 3223 |
| Glaze | 2(Loss) | true | 1413.45 | 2174.6 | 1.29993 | 0.588578 | 63927.2 | 80 | 225.895ms | 3223 |

----
### CitmCatalog Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 6666.32 | 461.078 | 0.481444 | 0.359945 | 1576.85 | 320 | 48.5998ms | 3223 |
| Glaze | 2(Loss) | true | 1792.06 | 1715.17 | 0.251781 | 0.160957 | 23871.1 | 1280 | 177.582ms | 3223 |

----
### CitmCatalog Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1453.25 | 3831.75 | 0.563361 | 0.400458 | 149114 | 320 | 389.552ms | 5839 |
| Jsonifier (two-stage) | 2(Loss) | true | 1347.51 | 4132.45 | 0.201654 | 0.672407 | 5555.47 | 80 | 474.754ms | 5839 |
| simdjson (ondemand) | 3(Loss) | true | 978.535 | 5690.65 | 0.380666 | 1.34132 | 1.2013e+06 | 2560 | 533.797ms | 5839 |
| Glaze | 4(Loss) | true | 913.802 | 6093.77 | 0.222345 | 2.25039 | 897712 | 4890 | 601.266ms | 5839 |

----
### CitmCatalog Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 1975.9 | 2818.22 | 0.481659 | 2.80012 | 117926 | 640 | 341.254ms | 5839 |
| Jsonifier (two-stage) | 2(Loss) | true | 1517.71 | 3669.02 | 0.264976 | 1.53168 | 462192 | 4890 | 432.798ms | 5839 |
| Glaze | 3(Loss) | true | 1391.81 | 4000.91 | 0.0493344 | 0.25748 | 1246.72 | 320 | 509.255ms | 5839 |
| simdjson (ondemand) | 4(Loss) | true | 1327.05 | 4196.15 | 0.183858 | 0.362644 | 291057 | 4890 | 494.253ms | 5839 |

----
### CitmCatalog Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 10253.1 | 645.325 | 0.189631 | 0.245633 | 479.211 | 320 | 71.242ms | 6938 |
| Glaze | 2(Loss) | true | 2079.74 | 3191.55 | 0.52133 | 0.561505 | 88588.5 | 320 | 311.608ms | 6960 |

----
### CitmCatalog Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 11263.7 | 587.425 | 0.341607 | 0.454597 | 161.071 | 40 | 69.1914ms | 6938 |
| Glaze | 2(Loss) | true | 2503.75 | 2651.06 | 0.804731 | 0.473982 | 72821.5 | 160 | 273.856ms | 6960 |

----
### CitmCatalog Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/CitmCatalog%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/CitmCatalog%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4081.32 | 753.112 | 0.163309 | 0.137952 | 121.013 | 80 | 81.7005ms | 3223 |
| Jsonifier (two-stage) DID NOT CONVERGE | -(Loss) | false | 3174.61 | 968.212 | 0.867041 | 2.93289 | 5637.82 | 80 | 109.909ms | 3223 |
| simdjson (ondemand) | 3(Loss) | true | 2660.13 | 1155.47 | 0.295338 | 0.244611 | 349.361 | 30 | 120.17ms | 3223 |
| Glaze | 4(Loss) | true | 2543.86 | 1208.28 | 0.369996 | 1.34542 | 12791.1 | 640 | 138.046ms | 3223 |

----
### CitmCatalog Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/CitmCatalog%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/CitmCatalog%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4113.29 | 747.259 | 0.112676 | 0.329701 | 226.857 | 320 | 80.2838ms | 3223 |
| Jsonifier (two-stage) | 2(Loss) | true | 3368.31 | 912.531 | 0.281223 | 0.235477 | 1053.7 | 160 | 96.2522ms | 3223 |
| simdjson (ondemand) | 3(Loss) | true | 2984.48 | 1029.89 | 0.144031 | 0.0807774 | 352.058 | 160 | 110.423ms | 3223 |
| Glaze | 4(Loss) | true | 2780.2 | 1105.57 | 0.34899 | 0.256937 | 446.599 | 30 | 116.6ms | 3223 |

----
### CitmCatalog Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/CitmCatalog%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/CitmCatalog%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 5639.38 | 987.433 | 0.37286 | 0.351413 | 8675.33 | 640 | 104.817ms | 5839 |
| Jsonifier (two-stage) | 2(Loss) | true | 4283.46 | 1300 | 0.204857 | 0.107576 | 283.692 | 40 | 138.713ms | 5839 |
| simdjson (ondemand) | 3(Loss) | true | 3840.08 | 1450.1 | 0.644376 | 0.336342 | 426956 | 4890 | 151.745ms | 5839 |
| Glaze | 4(Loss) | true | 3708.15 | 1501.7 | 0.109176 | 0.517244 | 1720.28 | 640 | 155.802ms | 5839 |

----
### CitmCatalog Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/CitmCatalog%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/CitmCatalog%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 5957.53 | 934.7 | 0.408895 | 0.2897 | 438.217 | 30 | 100.275ms | 5839 |
| simdjson (ondemand) STATISTICAL TIE | 2(Tie) | true | 4372.81 | 1273.44 | 0.191839 | 0.124818 | 477.439 | 80 | 133.943ms | 5839 |
| Jsonifier (two-stage) STATISTICAL TIE | 2(Tie) | true | 4345.05 | 1281.58 | 0.515685 | 0.556106 | 6988.4 | 160 | 134.676ms | 5839 |
| Glaze | 4(Loss) | true | 3913.35 | 1422.95 | 0.16814 | 0.0456589 | 228.972 | 40 | 150.239ms | 5839 |

----
### Discord Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Discord%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Discord%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1820.57 | 2544.26 | 0.399944 | 0.0211304 | 16566.9 | 160 | 264.327ms | 4857 |
| Jsonifier (two-stage) | 2(Loss) | true | 1433.26 | 3231.79 | 0.214701 | 0.289132 | 123252 | 2560 | 329.447ms | 4857 |
| Glaze | 3(Loss) | true | 1185.68 | 3906.61 | 0.319744 | 0.53471 | 762981 | 4890 | 396.935ms | 4857 |
| simdjson (ondemand) | 4(Loss) | true | 1084.81 | 4269.88 | 0.0775043 | 0.0222439 | 876.136 | 80 | 439.437ms | 4857 |

----
### Discord Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Discord%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Discord%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2208.21 | 2097.62 | 0.191532 | 0.565649 | 10330.4 | 640 | 239.862ms | 4857 |
| Glaze | 2(Loss) | true | 1660.09 | 2790.2 | 0.2976 | 0.0695998 | 22064.2 | 320 | 309.456ms | 4857 |
| Jsonifier (two-stage) | 3(Loss) | true | 1641.03 | 2822.62 | 0.183922 | 0.358753 | 131790 | 4890 | 296.699ms | 4857 |
| simdjson (ondemand) | 4(Loss) | true | 1407.23 | 3291.57 | 0.143634 | 0.0357099 | 894.097 | 40 | 346.91ms | 4857 |

----
### Discord Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Discord%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Discord%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 9337.11 | 496.084 | 0.14705 | 0.368605 | 170.291 | 320 | 54.0998ms | 4857 |
| Glaze | 2(Loss) | true | 2576.84 | 1797.55 | 0.22096 | 0.486718 | 77143.7 | 4890 | 181.955ms | 4857 |

----
### Discord Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Discord%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Discord%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 10438.6 | 443.738 | 0.556432 | 0.019715 | 487.715 | 80 | 56.6402ms | 4857 |
| Glaze | 2(Loss) | true | 3481.78 | 1330.35 | 0.284671 | 0.331108 | 36716.4 | 2560 | 141.079ms | 4857 |

----
### Discord Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Discord%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Discord%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2218.61 | 2880.44 | 0.170556 | 0.0641851 | 3861.62 | 160 | 292.155ms | 6701 |
| Jsonifier (two-stage) | 2(Loss) | true | 1765.47 | 3619.77 | 0.310274 | 0.0699371 | 3784.19 | 30 | 370.583ms | 6701 |
| simdjson (ondemand) | 3(Loss) | true | 1430.89 | 4466.15 | 0.228148 | 0.153612 | 8305.93 | 80 | 455.205ms | 6701 |
| Glaze | 4(Loss) | true | 1391.58 | 4592.31 | 0.317288 | 1.13097 | 271756 | 1280 | 476.11ms | 6701 |

----
### Discord Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Discord%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Discord%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2598.25 | 2459.56 | 0.372373 | 0.0131519 | 107370 | 1280 | 269.415ms | 6701 |
| Jsonifier (two-stage) | 2(Loss) | true | 1977.07 | 3232.34 | 0.238915 | 0.195552 | 291627 | 4890 | 339.269ms | 6701 |
| Glaze | 3(Loss) | true | 1882.7 | 3394.36 | 0.173984 | 0.717725 | 170546 | 4890 | 356.327ms | 6701 |
| simdjson (ondemand) | 4(Loss) | true | 1856.41 | 3442.44 | 0.177633 | 0.14309 | 5982.74 | 160 | 363.3ms | 6701 |

----
### Discord Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Discord%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Discord%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 10478.6 | 671.3 | 0.397153 | 0.227688 | 568.643 | 80 | 71.7091ms | 7376 |
| Glaze | 2(Loss) | true | 2587.4 | 2718.68 | 0.247696 | 0.0791452 | 3627.79 | 80 | 279.451ms | 7376 |

----
### Discord Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Discord%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Discord%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 11115.8 | 632.822 | 0.237598 | 0.0429439 | 723.432 | 320 | 67.828ms | 7376 |
| Glaze | 2(Loss) | true | 2972.71 | 2366.3 | 0.305689 | 0.13328 | 255863 | 4890 | 240.091ms | 7376 |

----
### Discord Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Discord%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Discord%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3074.92 | 1506.38 | 0.159912 | 0.0427166 | 1856.86 | 320 | 155.603ms | 4857 |
| Jsonifier (two-stage) | 2(Loss) | true | 2927.94 | 1582 | 0.198643 | 0.0142245 | 1580.09 | 160 | 162.983ms | 4857 |
| simdjson (ondemand) | 3(Loss) | true | 2674.87 | 1731.67 | 0.440802 | 0.387685 | 37290.6 | 640 | 183.784ms | 4857 |
| Glaze | 4(Loss) | true | 1625.14 | 2850.21 | 0.551759 | 1.60439 | 158282 | 640 | 288.322ms | 4857 |

----
### Discord Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Discord%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Discord%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier STATISTICAL TIE | 1(Tie) | true | 3269.08 | 1416.91 | 0.212812 | 0.12543 | 1454.78 | 160 | 146.763ms | 4857 |
| Jsonifier (two-stage) STATISTICAL TIE | 1(Tie) | true | 3261.25 | 1420.31 | 0.106421 | 0.184277 | 182.775 | 80 | 151.6ms | 4857 |
| simdjson (ondemand) | 3(Loss) | true | 2993.22 | 1547.5 | 0.308743 | 0.177391 | 29218.9 | 1280 | 158.101ms | 4857 |
| Glaze | 4(Loss) | true | 1909.1 | 2426.27 | 0.185434 | 0.251553 | 3238.73 | 160 | 251.184ms | 4857 |

----
### Discord Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Discord%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Discord%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3593.39 | 1778.42 | 0.159867 | 0.0270531 | 2586.66 | 320 | 184.452ms | 6701 |
| Jsonifier (two-stage) | 2(Loss) | true | 3319.4 | 1925.22 | 0.276225 | 0.418231 | 138291 | 4890 | 196.205ms | 6701 |
| simdjson (ondemand) | 3(Loss) | true | 3280.32 | 1948.16 | 0.181667 | 0.0790835 | 32065.7 | 2560 | 199.888ms | 6701 |
| Glaze | 4(Loss) | true | 1943.29 | 3288.53 | 0.105232 | 0.0301645 | 479.025 | 40 | 336.442ms | 6701 |

----
### Discord Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Discord%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Discord%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier STATISTICAL TIE | 1(Tie) | true | 3724.92 | 1715.62 | 0.28911 | 0.0597807 | 1968.16 | 80 | 174.78ms | 6701 |
| simdjson (ondemand) STATISTICAL TIE | 1(Tie) | true | 3718.63 | 1718.53 | 0.250275 | 0.375026 | 90460.4 | 4890 | 175.901ms | 6701 |
| Jsonifier (two-stage) | 3(Loss) | true | 3516.74 | 1817.19 | 0.289788 | 0.0282109 | 2218.46 | 80 | 186.501ms | 6701 |
| Glaze | 4(Loss) | true | 2108.95 | 3030.21 | 0.168364 | 0.397119 | 127279 | 4890 | 306.982ms | 6701 |

----
### Github Events Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1412.31 | 1141.86 | 0.118073 | 0.588841 | 1163.34 | 640 | 119.504ms | 1691 |
| Glaze STATISTICAL TIE | 2(Tie) | true | 1196.13 | 1348.24 | 0.408899 | 1.97187 | 19451.2 | 640 | 140.454ms | 1691 |
| Jsonifier (two-stage) STATISTICAL TIE | 2(Tie) | true | 1191.87 | 1353.05 | 0.113308 | 0.072574 | 1504.28 | 640 | 139.809ms | 1691 |
| simdjson (ondemand) STATISTICAL TIE | 2(Tie) | true | 1186.51 | 1359.16 | 0.381446 | 0.0891873 | 68809.5 | 2560 | 139.813ms | 1691 |

----
### Github Events Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1925.57 | 837.5 | 0.297772 | 0.00398026 | 248.769 | 40 | 115.224ms | 1691 |
| Glaze | 2(Loss) | true | 1591.25 | 1013.45 | 0.310328 | 0.233724 | 48368.1 | 4890 | 119.187ms | 1691 |
| simdjson (ondemand) | 3(Loss) | true | 1556.65 | 1035.98 | 0.209701 | 0.021196 | 23079 | 4890 | 125.446ms | 1691 |
| Jsonifier (two-stage) | 4(Loss) | true | 1548.69 | 1041.31 | 0.0446854 | 0.0399296 | 138.571 | 640 | 128.883ms | 1691 |

----
### Github Events Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 8489.63 | 224.219 | 0.512181 | 1.37457 | 422.027 | 320 | 28.1875ms | 1996 |
| Glaze | 2(Loss) | true | 2958 | 643.521 | 0.144759 | 0.432318 | 2221.55 | 2560 | 68.5553ms | 1996 |

----
### Github Events Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 10910.3 | 174.472 | 0.532478 | 1.47355 | 276.187 | 320 | 20.91ms | 1996 |
| Glaze | 2(Loss) | true | 4128.67 | 461.053 | 0.195138 | 0.016942 | 259.022 | 320 | 49.4305ms | 1996 |

----
### Github Events Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1687.19 | 1219.8 | 0.244223 | 0.212696 | 354.985 | 40 | 127.565ms | 2158 |
| simdjson (ondemand) | 2(Loss) | true | 1468.36 | 1401.58 | 0.246488 | 0.0717424 | 1909.63 | 160 | 145.293ms | 2158 |
| Glaze | 3(Loss) | true | 1407.19 | 1462.51 | 0.281498 | 0.537689 | 2711.86 | 160 | 151.393ms | 2158 |
| Jsonifier (two-stage) | 4(Loss) | true | 1387.68 | 1483.07 | 0.227004 | 0.325977 | 1813.46 | 160 | 150.961ms | 2158 |

----
### Github Events Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2277.97 | 903.448 | 0.0861245 | 0.122077 | 387.472 | 640 | 114.644ms | 2158 |
| simdjson (ondemand) | 2(Loss) | true | 1874.04 | 1098.18 | 1.15604 | 1.41613 | 103150 | 640 | 131.706ms | 2158 |
| Jsonifier (two-stage) | 3(Loss) | true | 1764.01 | 1166.67 | 0.251645 | 0.0139304 | 1379.1 | 160 | 138.245ms | 2158 |
| Glaze | 4(Loss) | true | 1738.49 | 1183.8 | 0.482508 | 0.432109 | 5220.19 | 160 | 137.493ms | 2158 |

----
### Github Events Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 9370.81 | 291.675 | 0.0180668 | 0.36129 | 0.222152 | 80 | 34.2843ms | 2866 |
| Glaze | 2(Loss) | true | 2480.82 | 1101.74 | 0.479889 | 0.550845 | 136695 | 4890 | 115.355ms | 2866 |

----
### Github Events Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 11632.7 | 234.96 | 0.242209 | 0.0275901 | 414.551 | 1280 | 27.4695ms | 2866 |
| Glaze | 2(Loss) | true | 3687.85 | 741.144 | 0.207812 | 0.000843298 | 759.095 | 320 | 78.787ms | 2866 |

----
### Github Events Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Github%20Events%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Github%20Events%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 3870.43 | 416.663 | 0.0127683 | 0.248384 | 0.226424 | 80 | 46.8745ms | 1691 |
| Jsonifier | 2(Loss) | true | 3521.03 | 458.009 | 0.146886 | 0.313216 | 1158.64 | 2560 | 49.0327ms | 1691 |
| simdjson (ondemand) | 3(Loss) | true | 3211.84 | 502.1 | 0.291927 | 0.1326 | 85.9385 | 40 | 55.3049ms | 1691 |
| Glaze | 4(Loss) | true | 2629.58 | 613.278 | 0.175724 | 0.0422753 | 743.284 | 640 | 65.2662ms | 1691 |

----
### Github Events Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Github%20Events%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Github%20Events%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 3883.77 | 415.231 | 0.149184 | 0.0331031 | 122.793 | 320 | 45.4858ms | 1691 |
| Jsonifier | 2(Loss) | true | 3683.88 | 437.762 | 0.272924 | 0.473179 | 456.784 | 320 | 50.2298ms | 1691 |
| simdjson (ondemand) | 3(Loss) | true | 3559.18 | 453.1 | 0.999295 | 0.824456 | 820.041 | 40 | 53.6298ms | 1691 |
| Glaze | 4(Loss) | true | 2860.48 | 563.774 | 0.435154 | 0.00932096 | 29431 | 4890 | 59.6299ms | 1691 |

----
### Github Events Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Github%20Events%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Github%20Events%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier STATISTICAL TIE | 1(Tie) | true | 3685.07 | 558.478 | 0.281118 | 0.942831 | 788.752 | 320 | 62.823ms | 2158 |
| Jsonifier (two-stage) STATISTICAL TIE | 1(Tie) | true | 3679.14 | 559.378 | 0.204691 | 1.71638 | 3356.19 | 2560 | 68.0032ms | 2158 |
| simdjson (ondemand) | 3(Loss) | true | 3593.74 | 572.671 | 0.513217 | 0.607989 | 42239.7 | 4890 | 62.3669ms | 2158 |
| Glaze | 4(Loss) | true | 2902.72 | 709 | 0 | 1.64617 | 0 | 30 | 77.7338ms | 2158 |

----
### Github Events Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Github%20Events%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Github%20Events%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 4094.87 | 502.587 | 0.224354 | 0.106832 | 101.714 | 80 | 57.5965ms | 2158 |
| Jsonifier | 2(Loss) | true | 3961.81 | 519.467 | 0.183231 | 0.213715 | 579.821 | 640 | 57.1386ms | 2158 |
| simdjson (ondemand) DID NOT CONVERGE | -(Loss) | false | 3300.97 | 623.462 | 1.00536 | 3.46636 | 3143.09 | 80 | 59.4014ms | 2158 |
| Glaze | 4(Loss) | true | 3099.91 | 663.9 | 0.516271 | 0.641738 | 352.438 | 30 | 72.7299ms | 2158 |

----
### Google Maps Response Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1423.19 | 2941.73 | 0.731487 | 1.163 | 592693 | 1280 | 292.893ms | 4390 |
| Jsonifier (two-stage) | 2(Loss) | true | 1097.8 | 3813.64 | 0.609809 | 0.303904 | 692273 | 1280 | 389.76ms | 4390 |
| simdjson (ondemand) | 3(Loss) | true | 894.343 | 4681.24 | 0.0614399 | 0.244925 | 661.778 | 80 | 496.758ms | 4390 |
| Glaze | 4(Loss) | true | 884.915 | 4731.11 | 0.114609 | 2.18969 | 9408.43 | 320 | 498.301ms | 4390 |

----
### Google Maps Response Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1647.37 | 2541.4 | 0.0435104 | 0.0311002 | 391.275 | 320 | 287.632ms | 4390 |
| Jsonifier (two-stage) | 2(Loss) | true | 1209.65 | 3461.03 | 0.0990816 | 0.0837199 | 352.792 | 30 | 397.716ms | 4390 |
| simdjson (ondemand) | 3(Loss) | true | 982.918 | 4259.39 | 0.184897 | 0.245032 | 4961.86 | 80 | 447.747ms | 4390 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 880.707 | 4753.71 | 1.35779 | 2.57139 | 333291 | 80 | 460.348ms | 4390 |

----
### Google Maps Response Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7421.52 | 564.12 | 0.151134 | 0.0551494 | 465.208 | 640 | 62.686ms | 4390 |
| Glaze | 2(Loss) | true | 1928.11 | 2171.37 | 0.110271 | 0.265224 | 917.303 | 160 | 226.238ms | 4390 |

----
### Google Maps Response Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 8002.45 | 523.169 | 0.313733 | 0.0465694 | 431.047 | 160 | 58.1183ms | 4390 |
| Glaze | 2(Loss) | true | 2218.08 | 1887.5 | 0.187868 | 0.878744 | 377.224 | 30 | 209.486ms | 4390 |

----
### Google Maps Response Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2471.36 | 3618.89 | 0.346029 | 0.617673 | 401435 | 2560 | 366.941ms | 9378 |
| Jsonifier (two-stage) | 2(Loss) | true | 1914.71 | 4670.97 | 0.21561 | 0.00428195 | 3042.79 | 30 | 478.469ms | 9378 |
| simdjson (ondemand) | 3(Loss) | true | 1709.55 | 5231.54 | 0.262491 | 0.288013 | 482755 | 2560 | 522.515ms | 9378 |
| Glaze | 4(Loss) | true | 1236.66 | 7232.03 | 0.776511 | 0.974641 | 8.07338e+06 | 2560 | 709.243ms | 9378 |

----
### Google Maps Response Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2716.17 | 3292.71 | 0.200245 | 0.00113887 | 3477.93 | 80 | 350.751ms | 9378 |
| Jsonifier (two-stage) | 2(Loss) | true | 2015.99 | 4436.3 | 0.16221 | 0.45361 | 253224 | 4890 | 469.943ms | 9378 |
| simdjson (ondemand) | 3(Loss) | true | 1908.59 | 4685.96 | 0.182379 | 0.0344231 | 5843 | 80 | 528.321ms | 9378 |
| Glaze | 4(Loss) | true | 1494.54 | 5984.14 | 0.307939 | 0.868807 | 1.66052e+06 | 4890 | 627.961ms | 9378 |

----
### Google Maps Response Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 11716.1 | 937.793 | 0.420073 | 0.294455 | 19864.3 | 1280 | 112.572ms | 11521 |
| Glaze | 2(Loss) | true | 3084.24 | 3562.4 | 0.283501 | 0.0739749 | 4079.94 | 40 | 368.968ms | 11521 |

----
### Google Maps Response Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 11403.7 | 963.483 | 0.278124 | 1.36974 | 18382.5 | 2560 | 103.207ms | 11521 |
| Glaze | 2(Loss) | true | 3675.2 | 2989.57 | 0.129488 | 0.346393 | 599.43 | 40 | 323.914ms | 11521 |

----
### Google Maps Response Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 1757.86 | 2381.66 | 0.22564 | 0.0354144 | 9241.52 | 320 | 287.883ms | 4390 |
| Jsonifier STATISTICAL TIE | 2(Tie) | true | 1496.34 | 2797.91 | 2.75645 | 0.170817 | 951674 | 160 | 326.583ms | 4390 |
| simdjson (ondemand) STATISTICAL TIE | 2(Tie) | true | 1449.41 | 2888.5 | 0.148787 | 1.77091 | 1477.62 | 80 | 451.272ms | 4390 |
| Glaze | 4(Loss) | true | 1224.08 | 3420.22 | 0.523178 | 0.966048 | 409843 | 1280 | 372.754ms | 4390 |

----
### Google Maps Response Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 1850.46 | 2262.47 | 0.210681 | 0.11985 | 908.82 | 40 | 291.634ms | 4390 |
| Jsonifier | 2(Loss) | true | 1602.88 | 2611.94 | 1.10675 | 0.260143 | 66851.7 | 80 | 354.37ms | 4390 |
| simdjson (ondemand) | 3(Loss) | true | 1448.36 | 2890.6 | 1.74025 | 1.2256 | 101218 | 40 | 351.924ms | 4390 |
| Glaze | 4(Loss) | true | 1342.4 | 3118.76 | 0.0754888 | 0.00120241 | 443.424 | 80 | 399.75ms | 4390 |

----
### Google Maps Response Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) DID NOT CONVERGE | -(Win) | false | 2353.31 | 3800.41 | 1.46 | 7.54017 | 7.88149e+06 | 2560 | 420.742ms | 9378 |
| Jsonifier | 2(Loss) | true | 2197.69 | 4069.53 | 2.36322 | 1.813 | 277471 | 30 | 554.64ms | 9378 |
| Glaze | 3(Loss) | true | 1925.62 | 4644.5 | 0.141013 | 0.711166 | 1286.81 | 30 | 664.691ms | 9378 |
| simdjson (ondemand) | 4(Loss) | true | 1785.32 | 5009.5 | 1.88758 | 0.0626229 | 2.28897e+07 | 2560 | 479.997ms | 9378 |

----
### Google Maps Response Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) DID NOT CONVERGE | -(Win) | false | 2589.21 | 3454.17 | 2.02042 | 3.6675 | 146114 | 30 | 387.471ms | 9378 |
| simdjson (ondemand) DID NOT CONVERGE | -(Loss) | false | 2246.3 | 3981.46 | 1.72497 | 4.75763 | 2.30651e+07 | 4890 | 423.03ms | 9378 |
| Jsonifier | 3(Loss) | true | 2089.16 | 4280.93 | 1.06901 | 1.58356 | 1.0241e+07 | 4890 | 435.862ms | 9378 |
| Glaze | 4(Loss) | true | 1836.73 | 4869.29 | 1.17625 | 0.873972 | 262435 | 80 | 588.068ms | 9378 |

----
### Instruments Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Instruments%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Instruments%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2261.69 | 1968.75 | 0.506031 | 2.30821 | 3970.04 | 40 | 257.877ms | 4669 |
| Jsonifier (two-stage) | 2(Loss) | true | 1441.69 | 3088.54 | 0.393159 | 0.644538 | 94367.5 | 640 | 367.723ms | 4669 |
| simdjson (ondemand) DID NOT CONVERGE | -(Loss) | false | 873.249 | 5099.01 | 2.36819 | 4.7771 | 9.33218e+06 | 640 | 509.395ms | 4669 |
| Glaze | 4(Loss) | true | 471.218 | 9449.35 | 1.31373 | 1.55169 | 4.93139e+06 | 320 | 614.519ms | 4669 |

----
### Instruments Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Instruments%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Instruments%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2395.38 | 1858.88 | 0.897007 | 2.12266 | 44484.9 | 160 | 237.079ms | 4669 |
| Jsonifier (two-stage) | 2(Loss) | true | 1652.52 | 2694.5 | 0.238878 | 0.662374 | 1242.88 | 30 | 372.923ms | 4669 |
| Glaze STATISTICAL TIE | 3(Tie) | true | 1243.27 | 3581.45 | 1.80604 | 1.40388 | 167352 | 40 | 483.727ms | 4669 |
| simdjson (ondemand) STATISTICAL TIE | 3(Tie) | true | 1220.88 | 3647.13 | 0.195052 | 0.193385 | 1518.19 | 30 | 514.648ms | 4669 |

----
### Instruments Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Instruments%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Instruments%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 8734.79 | 509.767 | 1.0126 | 0.804307 | 799.357 | 30 | 66.9687ms | 4669 |
| Glaze | 2(Loss) | true | 1850.89 | 2405.71 | 0.135137 | 0.00363731 | 1691.05 | 160 | 280.643ms | 4669 |

----
### Instruments Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Instruments%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Instruments%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 9923.43 | 448.706 | 0.22689 | 0.0556847 | 331.669 | 320 | 52.4358ms | 4669 |
| Glaze | 2(Loss) | true | 2207.99 | 2016.63 | 0.428185 | 0.0660731 | 2236.86 | 30 | 227.678ms | 4669 |

----
### Instruments Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3135.65 | 2412.43 | 0.127302 | 0.400473 | 282.944 | 30 | 281.285ms | 7932 |
| Jsonifier (two-stage) | 2(Loss) | true | 2212.81 | 3418.52 | 0.0774359 | 0.190326 | 1121.19 | 160 | 357.861ms | 7932 |
| simdjson (ondemand) | 3(Loss) | true | 1590.24 | 4756.87 | 1.93584 | 2.31103 | 254392 | 30 | 518.973ms | 7932 |
| Glaze | 4(Loss) | true | 1481.59 | 5105.7 | 0.121581 | 0.402497 | 1156.01 | 30 | 581.821ms | 7932 |

----
### Instruments Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 3494.78 | 2164.53 | 1.34879 | 3.74042 | 34093.6 | 40 | 313.187ms | 7932 |
| Jsonifier (two-stage) | 2(Loss) | true | 2396.19 | 3156.9 | 0.121221 | 0.220108 | 439.334 | 30 | 415.583ms | 7932 |
| simdjson (ondemand) | 3(Loss) | true | 1927.82 | 3923.88 | 0.255253 | 1.32092 | 64202.6 | 640 | 464.055ms | 7932 |
| Glaze | 4(Loss) | true | 1516.55 | 4987.99 | 0.893314 | 0.354468 | 317673 | 160 | 529.311ms | 7932 |

----
### Instruments Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 11388.1 | 774.538 | 0.889514 | 2.41279 | 7594.69 | 160 | 87.8607ms | 9249 |
| Glaze | 2(Loss) | true | 2725.64 | 3236.13 | 0.11254 | 0.0845343 | 397.913 | 30 | 369.769ms | 9249 |

----
### Instruments Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 12198.1 | 723.109 | 0.48626 | 1.86478 | 7912.71 | 640 | 96.6086ms | 9249 |
| Glaze | 2(Loss) | true | 2941.79 | 2998.35 | 0.53989 | 0.60375 | 167709 | 640 | 314.513ms | 9249 |

----
### Instruments Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Instruments%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Instruments%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4261.88 | 1044.78 | 0.1706 | 0 | 254.151 | 80 | 120.031ms | 4669 |
| Jsonifier (two-stage) | 2(Loss) | true | 3042.24 | 1463.62 | 0.146776 | 0.00341629 | 369.199 | 80 | 161.006ms | 4669 |
| simdjson (ondemand) | 3(Loss) | true | 2617.84 | 1700.91 | 0.339518 | 0.221815 | 10671.8 | 320 | 180.937ms | 4669 |
| Glaze | 4(Loss) | true | 2060.01 | 2161.5 | 1.26633 | 1.74553 | 59936.6 | 80 | 243.44ms | 4669 |

----
### Instruments Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Instruments%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Instruments%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4134.05 | 1077.08 | 0.572198 | 0.05109 | 12154.6 | 320 | 119.205ms | 4669 |
| Jsonifier (two-stage) | 2(Loss) | true | 3111.09 | 1431.24 | 0.119017 | 1.06896 | 464.258 | 160 | 151.291ms | 4669 |
| simdjson (ondemand) | 3(Loss) | true | 2865.49 | 1553.91 | 0.105297 | 0.0503018 | 428.35 | 160 | 177.094ms | 4669 |
| Glaze | 4(Loss) | true | 2406.87 | 1850 | 0.255752 | 0.225734 | 671.586 | 30 | 199.232ms | 4669 |

----
### Instruments Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Instruments%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Instruments%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 5347.29 | 1414.65 | 0.147163 | 0.0388638 | 173.362 | 40 | 160.334ms | 7932 |
| Jsonifier (two-stage) | 2(Loss) | true | 3955.26 | 1912.53 | 0.415926 | 1.32086 | 161989 | 2560 | 208.891ms | 7932 |
| simdjson (ondemand) | 3(Loss) | true | 3854.84 | 1962.35 | 0.148666 | 0.99415 | 340.438 | 40 | 240.57ms | 7932 |
| Glaze | 4(Loss) | true | 2615.22 | 2892.51 | 1.41949 | 1.24383 | 4.31576e+06 | 2560 | 303.991ms | 7932 |

----
### Instruments Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Instruments%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Instruments%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 5457.43 | 1386.1 | 0.32021 | 0.00240477 | 590.99 | 30 | 146.866ms | 7932 |
| Jsonifier (two-stage) | 2(Loss) | true | 4188.04 | 1806.22 | 0.194356 | 0.267847 | 492.948 | 40 | 190.783ms | 7932 |
| simdjson (ondemand) | 3(Loss) | true | 4110.82 | 1840.16 | 0.147401 | 0.587175 | 1177.15 | 160 | 190.392ms | 7932 |
| Glaze | 4(Loss) | true | 3284.47 | 2303.12 | 0.0768215 | 0.182149 | 500.865 | 160 | 241.763ms | 7932 |

----
### Marine IK Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 584.165 | 7516.23 | 0.745972 | 0.290757 | 8.04794e+06 | 2560 | 791.752ms | 4604 |
| Jsonifier (two-stage) | 2(Loss) | true | 440.239 | 9973.49 | 0.800945 | 0.343369 | 3.12038e+07 | 4890 | 959.565ms | 4604 |
| Glaze | 3(Loss) | true | 322.532 | 13613.3 | 0.45162 | 0.000298421 | 1.20955e+06 | 320 | 1499.42ms | 4604 |
| simdjson (ondemand) | 4(Loss) | true | 302.947 | 14493.3 | 0.256224 | 0.68344 | 6.74346e+06 | 4890 | 1495.99ms | 4604 |

----
### Marine IK Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier STATISTICAL TIE | 1(Tie) | true | 625.172 | 7023.22 | 1.86877 | 0.331579 | 4.40985e+07 | 2560 | 820.843ms | 4604 |
| Jsonifier (two-stage) STATISTICAL TIE | 1(Tie) | true | 617.788 | 7107.16 | 0.415633 | 0.751598 | 558460 | 640 | 989.297ms | 4604 |
| Glaze | 3(Loss) | true | 384.871 | 11408.3 | 0.203755 | 0.760159 | 16209.7 | 30 | 1404.11ms | 4604 |
| simdjson (ondemand) | 4(Loss) | true | 371.571 | 11816.6 | 0.0749089 | 0.0121283 | 2350.59 | 30 | 1463.7ms | 4604 |

----
### Marine IK Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 1900.98 | 2467.24 | 0.969828 | 6.32461 | 1.46573e+06 | 2560 | 283.34ms | 4918 |
| Glaze | 2(Loss) | true | 778.282 | 5641.55 | 0.820412 | 0.201202 | 1.37101e+06 | 640 | 581.845ms | 4604 |

----
### Marine IK Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 2048.53 | 2289.53 | 0.645273 | 3.14902 | 8730.46 | 40 | 335.588ms | 4918 |
| Glaze | 2(Loss) | true | 958.97 | 4578.57 | 0.093018 | 0.0600263 | 1451.06 | 80 | 483.344ms | 4604 |

----
### Marine IK Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1858.75 | 9361 | 0.151827 | 0.13513 | 6059.86 | 30 | 1287.82ms | 18245 |
| Jsonifier (two-stage) | 2(Loss) | true | 1399.08 | 12436.6 | 1.70708 | 0.361785 | 5.76923e+07 | 1280 | 1374.46ms | 18245 |
| simdjson (ondemand) STATISTICAL TIE | 3(Tie) | true | 686.745 | 25336.6 | 1.80472 | 1.08401 | 5.35252e+08 | 2560 | 2400.48ms | 18245 |
| Glaze STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 648.137 | 26845.8 | 8.67119 | 0.0854616 | 4.33512e+08 | 80 | 2116.58ms | 18245 |

----
### Marine IK Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1966.14 | 8849.73 | 4.72791 | 0.936931 | 2.80103e+07 | 160 | 1337.38ms | 18245 |
| Jsonifier (two-stage) | 2(Loss) | true | 1607.39 | 10824.9 | 1.796 | 0.780141 | 1.84829e+08 | 4890 | 1401.25ms | 18245 |
| Glaze | 3(Loss) | true | 960.319 | 18118.8 | 1.5237 | 1.23735 | 9.7559e+07 | 1280 | 2154.81ms | 18245 |
| simdjson (ondemand) | 4(Loss) | true | 808.498 | 21521.1 | 0.839488 | 1.03688 | 1.59613e+08 | 4890 | 2283.99ms | 18245 |

----
### Marine IK Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 6752.9 | 3515.5 | 0.0540428 | 0.262564 | 1155.05 | 320 | 458.13ms | 24893 |
| Glaze | 2(Loss) | true | 2685.6 | 8728.15 | 1.31435 | 1.50001 | 526415 | 40 | 1155.88ms | 24579 |

----
### Marine IK Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 6948.37 | 3416.6 | 0.350251 | 0.204463 | 4296.04 | 30 | 447.49ms | 24893 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 2760.96 | 8489.94 | 0.94713 | 4.76407 | 1.65527e+07 | 2560 | 944.049ms | 24579 |

----
### Marine IK Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Marine%20IK%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Marine%20IK%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 6214.25 | 706.556 | 0.236097 | 0.981869 | 445.242 | 160 | 78.022ms | 4604 |
| Glaze | 2(Loss) | true | 4534.81 | 968.225 | 0.145291 | 0.833451 | 316.628 | 160 | 128.545ms | 4604 |
| Jsonifier (two-stage) | 3(Loss) | true | 2374.26 | 1849.3 | 0.183221 | 0.351618 | 29390.4 | 2560 | 204.966ms | 4604 |
| simdjson (ondemand) DID NOT CONVERGE | -(Loss) | false | 2084.2 | 2106.66 | 0.554296 | 6.22177 | 666780 | 4890 | 237.429ms | 4604 |

----
### Marine IK Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Marine%20IK%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Marine%20IK%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 5957.99 | 736.946 | 1.19307 | 0.338828 | 197898 | 2560 | 76.3737ms | 4604 |
| Glaze | 2(Loss) | true | 4581.54 | 958.35 | 0.713832 | 0.144554 | 1871.98 | 40 | 121.82ms | 4604 |
| simdjson (ondemand) | 3(Loss) | true | 2229.17 | 1969.67 | 0.199894 | 0.500034 | 465.057 | 30 | 223.066ms | 4604 |
| Jsonifier (two-stage) DID NOT CONVERGE | -(Loss) | false | 2162.67 | 2030.23 | 0.9621 | 5.63805 | 61045.2 | 160 | 251.379ms | 4604 |

----
### Marine IK Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Marine%20IK%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Marine%20IK%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 9289.67 | 1873.03 | 0.224784 | 0.543825 | 709.051 | 40 | 206.768ms | 18245 |
| Glaze | 2(Loss) | true | 7588.11 | 2293.03 | 0.0602211 | 0 | 57.2057 | 30 | 262.267ms | 18245 |
| Jsonifier (two-stage) | 3(Loss) | true | 5554.36 | 3132.63 | 0.446776 | 0.416068 | 957875 | 4890 | 323.73ms | 18245 |
| simdjson (ondemand) | 4(Loss) | true | 5383.35 | 3232.15 | 0.189072 | 0.102767 | 2987.62 | 80 | 371.337ms | 18245 |

----
### Marine IK Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Marine%20IK%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Marine%20IK%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 9431.8 | 1844.8 | 0.322458 | 0.041541 | 1061.61 | 30 | 211.956ms | 18245 |
| Glaze | 2(Loss) | true | 7218.59 | 2410.41 | 0.758857 | 0.668684 | 1.63611e+06 | 4890 | 255.82ms | 18245 |
| Jsonifier (two-stage) | 3(Loss) | true | 5754.72 | 3023.57 | 0.215748 | 0.137617 | 1276.6 | 30 | 336.768ms | 18245 |
| simdjson (ondemand) | 4(Loss) | true | 5491.08 | 3168.74 | 0.0988709 | 0.00039448 | 785.234 | 80 | 340.803ms | 18245 |

----
### Mesh Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Mesh%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Mesh%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 712.318 | 1632.04 | 0.158982 | 1.39863 | 1077.14 | 160 | 179.804ms | 1219 |
| Jsonifier (two-stage) DID NOT CONVERGE | -(Loss) | false | 556.354 | 2089.55 | 1.8619 | 2.56085 | 60545.2 | 40 | 238.528ms | 1219 |
| Glaze | 3(Loss) | true | 474.519 | 2449.91 | 0.259167 | 0.00051022 | 3225.14 | 80 | 265.033ms | 1219 |
| simdjson (ondemand) | 4(Loss) | true | 367.601 | 3162.47 | 1.80845 | 0.177655 | 130836 | 40 | 409.683ms | 1219 |

----
### Mesh Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Mesh%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Mesh%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 911.835 | 1274.93 | 0.296569 | 0.0130709 | 428.892 | 30 | 160.312ms | 1219 |
| Jsonifier (two-stage) | 2(Loss) | true | 755.451 | 1538.85 | 0.180977 | 0.636366 | 19855.5 | 2560 | 220.347ms | 1219 |
| Glaze | 3(Loss) | true | 683.843 | 1699.99 | 0.962368 | 1.39682 | 42824.9 | 160 | 208.214ms | 1219 |
| simdjson (ondemand) | 4(Loss) | true | 594.509 | 1955.44 | 0.125738 | 0.399517 | 1934.52 | 320 | 268.918ms | 1219 |

----
### Mesh Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Mesh%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Mesh%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1295.38 | 921.001 | 3.38668 | 0.902911 | 1.24531e+06 | 1280 | 98.9218ms | 1251 |
| Glaze | 2(Loss) | true | 867.795 | 1297.88 | 0.335341 | 0.157556 | 757.702 | 40 | 157.232ms | 1181 |

----
### Mesh Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Mesh%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Mesh%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 1318.76 | 904.673 | 2.0717 | 5.8684 | 899244 | 2560 | 95.0644ms | 1251 |
| Glaze | 2(Loss) | true | 896.507 | 1256.31 | 0.512768 | 1.77469 | 26559.1 | 640 | 140.633ms | 1181 |

----
### Mesh Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Mesh%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Mesh%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) STATISTICAL TIE | 1(Tie) | true | 922.831 | 2229.09 | 2.94188 | 0.744753 | 5.50449e+06 | 1280 | 229.801ms | 2157 |
| Jsonifier STATISTICAL TIE | 1(Tie) | true | 901.844 | 2280.96 | 2.21336 | 1.69907 | 6.52498e+06 | 2560 | 225.377ms | 2157 |
| simdjson (ondemand) | 3(Loss) | true | 714.473 | 2879.15 | 0.124813 | 0.193138 | 516.541 | 40 | 340.853ms | 2157 |
| Glaze | 4(Loss) | true | 481.286 | 4274.13 | 2.75538 | 2.09422 | 8.87639e+06 | 640 | 437.181ms | 2157 |

----
### Mesh Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Mesh%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Mesh%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1385.42 | 1484.8 | 0.314993 | 0.55367 | 656.234 | 30 | 196.396ms | 2157 |
| simdjson (ondemand) | 2(Loss) | true | 1036.11 | 1985.38 | 0.192125 | 0.175561 | 581.984 | 40 | 232.408ms | 2157 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 688.325 | 2988.53 | 1.69817 | 2.5481 | 103024 | 40 | 295.753ms | 2157 |
| Jsonifier (two-stage) | 4(Loss) | true | 448.763 | 4583.88 | 0.467908 | 1.15527 | 36802.4 | 80 | 230.238ms | 2157 |

----
### Mesh Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Mesh%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Mesh%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2680.67 | 912.878 | 0.874985 | 0.160975 | 20416.3 | 320 | 100.54ms | 2566 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 1178.7 | 2028.39 | 1.09225 | 2.55837 | 2.40023e+06 | 4890 | 213.387ms | 2507 |

----
### Mesh Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Mesh%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Mesh%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3087.08 | 792.7 | 0.230373 | 0.222371 | 133.395 | 40 | 91.2322ms | 2566 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 1442.36 | 1657.61 | 0.685887 | 3.47743 | 20681.8 | 160 | 176.008ms | 2507 |

----
### Mesh Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Mesh%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Mesh%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2043.99 | 568.755 | 0.48868 | 0.657457 | 4944 | 640 | 61.287ms | 1219 |
| Jsonifier (two-stage) | 2(Loss) | true | 1852.44 | 627.566 | 0.148217 | 1.386 | 1107.46 | 1280 | 77.5532ms | 1219 |
| Glaze | 3(Loss) | true | 1772.49 | 655.873 | 0.381397 | 0.683196 | 16018.9 | 2560 | 81.4229ms | 1219 |
| simdjson (ondemand) | 4(Loss) | true | 1345.57 | 863.967 | 0.609908 | 0.0115759 | 832.999 | 30 | 106.168ms | 1219 |

----
### Mesh Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Mesh%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Mesh%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Glaze | 1(Win) | true | 2504.64 | 464.15 | 0.382652 | 0.102442 | 252.357 | 80 | 56.4588ms | 1219 |
| Jsonifier | 2(Loss) | true | 2405.4 | 483.3 | 0.80523 | 0.281981 | 605.805 | 40 | 60.1015ms | 1219 |
| Jsonifier (two-stage) | 3(Loss) | true | 2021.79 | 575 | 0.531897 | 0 | 374.154 | 40 | 67.4785ms | 1219 |
| simdjson (ondemand) | 4(Loss) | true | 1776.89 | 654.25 | 0.653667 | 0.442659 | 731.577 | 40 | 76.0657ms | 1219 |

----
### Mesh Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Mesh%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Mesh%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3286.51 | 625.916 | 0.133298 | 0.0194677 | 222.755 | 320 | 72.4567ms | 2157 |
| Jsonifier (two-stage) | 2(Loss) | true | 2974.05 | 691.675 | 0.518996 | 0.411547 | 515.456 | 40 | 79.098ms | 2157 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 2484.84 | 827.849 | 0.143754 | 2.75533 | 6925.46 | 4890 | 91.1912ms | 2157 |
| simdjson (ondemand) | 4(Loss) | true | 2213.97 | 929.133 | 0.48761 | 0.595474 | 615.775 | 30 | 105.146ms | 2157 |

----
### Mesh Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Mesh%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Mesh%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3530.02 | 582.737 | 0.201934 | 0.263147 | 110.778 | 80 | 77.5618ms | 2157 |
| Glaze | 2(Loss) | true | 3451.81 | 595.941 | 0.23047 | 0.233895 | 603.649 | 320 | 74.5331ms | 2157 |
| Jsonifier (two-stage) | 3(Loss) | true | 3050.11 | 674.428 | 0.234471 | 0.105823 | 6401.61 | 2560 | 73.603ms | 2157 |
| simdjson (ondemand) | 4(Loss) | true | 2934.28 | 701.05 | 0.418933 | 0.433177 | 345.023 | 40 | 79.2823ms | 2157 |

----
### Semantic Scholar Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1521.08 | 2163.06 | 0.335455 | 0.113354 | 67392.8 | 1280 | 226.563ms | 3450 |
| Jsonifier (two-stage) | 2(Loss) | true | 1126.26 | 2921.34 | 1.81471 | 1.66577 | 3.5974e+06 | 1280 | 300.973ms | 3450 |
| Glaze STATISTICAL TIE | 3(Tie) | true | 1051.9 | 3127.83 | 0.886967 | 0.610834 | 1.97034e+06 | 2560 | 313.604ms | 3450 |
| simdjson (ondemand) STATISTICAL TIE | 3(Tie) | true | 1030.19 | 3193.75 | 0.858362 | 0.222242 | 1.9239e+06 | 2560 | 327.037ms | 3450 |

----
### Semantic Scholar Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2094.55 | 1570.83 | 0.318417 | 1.30942 | 1000.71 | 40 | 221.255ms | 3450 |
| Jsonifier (two-stage) | 2(Loss) | true | 1550.94 | 2121.41 | 0.405706 | 1.48532 | 47407.9 | 640 | 268.813ms | 3450 |
| Glaze | 3(Loss) | true | 1510.69 | 2177.93 | 0.152459 | 0.412389 | 1764.06 | 160 | 285.267ms | 3450 |
| simdjson (ondemand) | 4(Loss) | true | 1469.57 | 2238.87 | 0.19908 | 1.06077 | 595.982 | 30 | 288.573ms | 3450 |

----
### Semantic Scholar Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 9188.72 | 358.067 | 0.344976 | 2.16979 | 3906.12 | 2560 | 43.66ms | 3450 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 3169.92 | 1037.94 | 1.03523 | 3.94915 | 18472.9 | 160 | 108.942ms | 3450 |

----
### Semantic Scholar Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 11441.4 | 287.569 | 0.179668 | 0.515681 | 170.847 | 640 | 33.8204ms | 3450 |
| Glaze | 2(Loss) | true | 4954.71 | 664.05 | 0.259171 | 1.9979 | 473.909 | 160 | 76.9878ms | 3450 |

----
### Semantic Scholar Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1817.22 | 2267.65 | 0.159434 | 0.266086 | 522.849 | 40 | 250.331ms | 4321 |
| Jsonifier (two-stage) | 2(Loss) | true | 1463.16 | 2816.39 | 0.547496 | 1.46721 | 38042.2 | 160 | 300.206ms | 4321 |
| Glaze STATISTICAL TIE | 3(Tie) | true | 1149.67 | 3584.35 | 1.15687 | 0.377301 | 137557 | 80 | 372.31ms | 4321 |
| simdjson (ondemand) STATISTICAL TIE | 3(Tie) | true | 1143.35 | 3604.17 | 1.64013 | 1.25841 | 104830 | 30 | 336.121ms | 4321 |

----
### Semantic Scholar Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2249.58 | 1831.82 | 0.319023 | 0.499678 | 167001 | 4890 | 237.929ms | 4321 |
| Jsonifier (two-stage) STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 1683.78 | 2447.36 | 0.791605 | 2.69855 | 1.83537e+06 | 4890 | 294.693ms | 4321 |
| simdjson (ondemand) STATISTICAL TIE | 2(Tie) | true | 1652.77 | 2493.29 | 1.15845 | 0.306384 | 66740.9 | 80 | 295.794ms | 4321 |
| Glaze | 4(Loss) | true | 1361.37 | 3026.97 | 0.908522 | 0.736715 | 242011 | 320 | 372.489ms | 4321 |

----
### Semantic Scholar Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 9325.96 | 475.919 | 0.282115 | 0.530728 | 576.859 | 320 | 53.9042ms | 4654 |
| Glaze | 2(Loss) | true | 3405.97 | 1303.12 | 0.204924 | 0.478054 | 570.491 | 80 | 144.418ms | 4654 |

----
### Semantic Scholar Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 11176.3 | 397.125 | 0.314189 | 0.522904 | 498.179 | 320 | 45.7719ms | 4654 |
| Glaze | 2(Loss) | true | 4089.1 | 1085.42 | 0.573434 | 0.140014 | 12396.9 | 320 | 117.47ms | 4654 |

----
### Semantic Scholar Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 3622.15 | 908.35 | 0.719617 | 0.622184 | 1709.11 | 40 | 117.685ms | 3450 |
| Jsonifier | 2(Loss) | true | 3016.75 | 1090.64 | 0.853865 | 0.625079 | 13875.9 | 160 | 117.613ms | 3450 |
| simdjson (ondemand) | 3(Loss) | true | 2693.88 | 1221.35 | 0.215354 | 0.0921961 | 553.446 | 80 | 126.268ms | 3450 |
| Glaze | 4(Loss) | true | 1818.07 | 1809.71 | 0.306322 | 1.21221 | 78670.9 | 2560 | 188.56ms | 3450 |

----
### Semantic Scholar Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3455.75 | 952.087 | 0.175506 | 0.990453 | 223.372 | 80 | 120.85ms | 3450 |
| Jsonifier (two-stage) | 2(Loss) | true | 3240.6 | 1015.3 | 0.501421 | 0.544662 | 777.528 | 30 | 112.827ms | 3450 |
| simdjson (ondemand) | 3(Loss) | true | 3033.52 | 1084.61 | 1.96412 | 0.244163 | 580888 | 1280 | 143.853ms | 3450 |
| Glaze | 4(Loss) | true | 1745.27 | 1885.2 | 2.67669 | 1.3966 | 6.51855e+06 | 2560 | 210.148ms | 3450 |

----
### Semantic Scholar Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 3727.46 | 1105.53 | 1.00078 | 0.629195 | 3672.33 | 30 | 143.491ms | 4321 |
| simdjson (ondemand) | 2(Loss) | true | 3434.12 | 1199.97 | 0.586549 | 0.343272 | 1486.17 | 30 | 151.876ms | 4321 |
| Jsonifier | 3(Loss) | true | 3335.97 | 1235.27 | 0.255465 | 0.507185 | 48696.3 | 4890 | 140.845ms | 4321 |
| Glaze | 4(Loss) | true | 2108.73 | 1954.17 | 0.128008 | 0.850274 | 250.302 | 40 | 205.595ms | 4321 |

----
### Semantic Scholar Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 4293.87 | 959.7 | 0.145068 | 0.72069 | 58.1483 | 30 | 114.276ms | 4321 |
| Jsonifier | 2(Loss) | true | 3759.96 | 1095.97 | 0.309739 | 0.102543 | 460.948 | 40 | 124.058ms | 4321 |
| simdjson (ondemand) DID NOT CONVERGE | -(Loss) | false | 3623.53 | 1137.24 | 0.608729 | 2.88917 | 15335.7 | 320 | 164.674ms | 4321 |
| Glaze | 4(Loss) | true | 2210.03 | 1864.6 | 0.108701 | 0.223408 | 328.648 | 80 | 207.777ms | 4321 |

----
### Twitter Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Twitter%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Twitter%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1956.83 | 1407.97 | 0.230787 | 0.52028 | 3378.8 | 320 | 165.179ms | 2889 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 1524.75 | 1806.97 | 0.722068 | 2.60249 | 5107.14 | 30 | 224.508ms | 2889 |
| simdjson (ondemand) | 3(Loss) | true | 1447.38 | 1903.55 | 0.132039 | 2.12278 | 30891.7 | 4890 | 200.026ms | 2889 |
| Jsonifier (two-stage) DID NOT CONVERGE | -(Loss) | false | 1354.72 | 2033.75 | 1.17967 | 4.21549 | 2.81465e+06 | 4890 | 209.783ms | 2889 |

----
### Twitter Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Twitter%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Twitter%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 2358.43 | 1168.22 | 0.726114 | 5.55746 | 11512.7 | 160 | 152.567ms | 2889 |
| Glaze | 2(Loss) | true | 1776.95 | 1550.5 | 0.323135 | 1.74218 | 2008.18 | 80 | 199.85ms | 2889 |
| simdjson (ondemand) | 3(Loss) | true | 1653.11 | 1666.66 | 0.0912847 | 0.282513 | 740.696 | 320 | 207.589ms | 2889 |
| Jsonifier (two-stage) DID NOT CONVERGE | -(Loss) | false | 1471.48 | 1872.37 | 2.30495 | 2.95483 | 2.38406e+06 | 1280 | 199.889ms | 2889 |

----
### Twitter Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Twitter%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Twitter%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 8570.96 | 329.688 | 0.284684 | 0.317472 | 140.946 | 160 | 36.9796ms | 2963 |
| Glaze | 2(Loss) | true | 3272.23 | 863.55 | 0.913908 | 0.363448 | 2491.38 | 40 | 124.98ms | 2963 |

----
### Twitter Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Twitter%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Twitter%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 10658.9 | 265.105 | 0.369126 | 0.124207 | 1225.73 | 1280 | 30.9864ms | 2963 |
| Glaze | 2(Loss) | true | 3877.77 | 728.702 | 0.42606 | 2.29713 | 6169.09 | 640 | 85.0198ms | 2963 |

----
### Twitter Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2418.46 | 1501.61 | 0.62359 | 1.80596 | 7014.62 | 80 | 160.822ms | 3808 |
| Jsonifier (two-stage) | 2(Loss) | true | 1930.2 | 1881.45 | 0.0445877 | 0.00390338 | 450.399 | 640 | 201.678ms | 3808 |
| Glaze STATISTICAL TIE | 3(Tie) | true | 1657.05 | 2191.6 | 0.371509 | 0.251843 | 2651.68 | 40 | 217.589ms | 3808 |
| simdjson (ondemand) STATISTICAL TIE | 3(Tie) | true | 1631.92 | 2225.35 | 2.66895 | 0.447074 | 2.25766e+06 | 640 | 242.24ms | 3808 |

----
### Twitter Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2834.14 | 1281.38 | 0.676715 | 0.840088 | 3007.62 | 40 | 150.504ms | 3808 |
| Jsonifier (two-stage) | 2(Loss) | true | 2200.96 | 1650 | 0.402103 | 1.16604 | 1760.77 | 40 | 241.882ms | 3808 |
| simdjson (ondemand) | 3(Loss) | true | 2053.95 | 1768.1 | 0.434068 | 0.38312 | 1767.06 | 30 | 222.087ms | 3808 |
| Glaze | 4(Loss) | true | 1886.67 | 1924.87 | 1.88178 | 0.360625 | 39360.7 | 30 | 212.112ms | 3808 |

----
### Twitter Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 10421.5 | 393.494 | 0.427456 | 0.0682518 | 452.667 | 160 | 45.3067ms | 4300 |
| Glaze | 2(Loss) | true | 2782.51 | 1473.78 | 0.22741 | 0.00508871 | 898.607 | 80 | 180.476ms | 4300 |

----
### Twitter Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 11795.3 | 347.663 | 0.46365 | 0.0682667 | 415.734 | 160 | 41.5147ms | 4300 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 3452.82 | 1187.67 | 0.344642 | 3.83953 | 81928.1 | 4890 | 121.856ms | 4300 |

----
### Twitter Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Twitter%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Twitter%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3516.11 | 783.584 | 0.70822 | 1.39959 | 9855.03 | 320 | 80.2479ms | 2889 |
| simdjson (ondemand) DID NOT CONVERGE | -(Loss) | false | 2857.8 | 964.087 | 0.846696 | 4.99326 | 10661.3 | 160 | 112.181ms | 2889 |
| Glaze | 3(Loss) | true | 2047.03 | 1345.93 | 0.301346 | 0.30306 | 493.513 | 30 | 142.775ms | 2889 |
| Jsonifier (two-stage) | 4(Loss) | true | 1226.44 | 2246.48 | 0.976155 | 1.81195 | 76941.9 | 160 | 120.729ms | 2889 |

----
### Twitter Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Twitter%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Twitter%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4132.95 | 666.633 | 0.0134235 | 0.0099995 | 0.24023 | 30 | 82.0221ms | 2889 |
| Jsonifier (two-stage) DID NOT CONVERGE | -(Loss) | false | 3485.93 | 790.367 | 2.02853 | 3.81349 | 7711.55 | 30 | 99.3564ms | 2889 |
| simdjson (ondemand) | 3(Loss) | true | 3039.03 | 906.592 | 3.04703 | 0.847096 | 488381 | 640 | 101.869ms | 2889 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 1705.32 | 1615.63 | 1.51269 | 8.48152 | 2.92074e+06 | 4890 | 168.797ms | 2889 |

----
### Twitter Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Twitter%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Twitter%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4315.23 | 841.575 | 0.619684 | 0.654826 | 1087.89 | 40 | 102.195ms | 3808 |
| simdjson (ondemand) STATISTICAL TIE | 2(Tie) | true | 3689.24 | 984.375 | 0.494403 | 1.22802 | 947.42 | 40 | 120.803ms | 3808 |
| Jsonifier (two-stage) STATISTICAL TIE | 2(Tie) | true | 3611.19 | 1005.65 | 1.25678 | 1.95154 | 12779.1 | 80 | 107.424ms | 3808 |
| Glaze | 4(Loss) | true | 2378.16 | 1527.06 | 0.242849 | 0.139779 | 1100.21 | 80 | 170.507ms | 3808 |

----
### Twitter Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Twitter%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Twitter%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4495.94 | 807.75 | 0.597796 | 0.582137 | 1865.3 | 80 | 106.301ms | 3808 |
| Jsonifier (two-stage) | 2(Loss) | true | 4156.24 | 873.769 | 0.167942 | 0.287477 | 5512.52 | 2560 | 97.7814ms | 3808 |
| simdjson (ondemand) | 3(Loss) | true | 3980.04 | 912.45 | 0.606795 | 0.155019 | 1226.2 | 40 | 119.056ms | 3808 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 2422.64 | 1499.03 | 0.141766 | 3.63611 | 11561.2 | 2560 | 169.412ms | 3808 |

----
### Update Center Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Update%20Center%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Update%20Center%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1602.51 | 2711.93 | 1.10664 | 0.704825 | 72053.7 | 80 | 275.956ms | 4557 |
| Jsonifier (two-stage) | 2(Loss) | true | 1492.37 | 2912.08 | 0.320633 | 1.14361 | 111593 | 1280 | 319.399ms | 4557 |
| simdjson (ondemand) | 3(Loss) | true | 1464.9 | 2966.68 | 0.557093 | 2.48218 | 87406.8 | 320 | 393.519ms | 4557 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 1386.56 | 3134.3 | 1.11318 | 2.9358 | 97387.6 | 80 | 335.786ms | 4557 |

----
### Update Center Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Update%20Center%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Update%20Center%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2696.84 | 1611.47 | 0.446872 | 0.365907 | 2074.31 | 40 | 241.563ms | 4557 |
| Jsonifier (two-stage) | 2(Loss) | true | 2039.22 | 2131.15 | 0.994515 | 0.951336 | 17968.4 | 40 | 292.334ms | 4557 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 1671.51 | 2599.97 | 1.36597 | 7.45771 | 50452.6 | 40 | 307.626ms | 4557 |
| simdjson (ondemand) | 4(Loss) | true | 1556.43 | 2792.22 | 2.82366 | 1.86074 | 7.95672e+06 | 1280 | 319.361ms | 4557 |

----
### Update Center Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Update%20Center%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Update%20Center%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 11905 | 379.947 | 0.209905 | 0.06996 | 203.536 | 320 | 48.3765ms | 4743 |
| Glaze | 2(Loss) | true | 3822.19 | 1183.42 | 0.517191 | 0.837168 | 1498.46 | 40 | 152.393ms | 4743 |

----
### Update Center Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Update%20Center%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Update%20Center%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 14237.6 | 317.7 | 1.01665 | 0.771833 | 417.292 | 40 | 40.1091ms | 4743 |
| Glaze | 2(Loss) | true | 6099.34 | 741.602 | 0.117605 | 0.024645 | 486.822 | 640 | 82.5607ms | 4743 |

----
### Update Center Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Update%20Center%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Update%20Center%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1987.78 | 2548.53 | 1.34474 | 0.224461 | 35235.4 | 30 | 292.579ms | 5312 |
| Jsonifier (two-stage) DID NOT CONVERGE | -(Loss) | false | 1613.92 | 3138.9 | 1.50535 | 2.63545 | 66981.3 | 30 | 369.892ms | 5312 |
| simdjson (ondemand) STATISTICAL TIE | 3(Tie) | true | 1476.1 | 3431.97 | 1.23786 | 0.131279 | 8.82553e+06 | 4890 | 355.225ms | 5312 |
| Glaze STATISTICAL TIE | 3(Tie) | true | 1433.16 | 3534.8 | 2.04319 | 0.474688 | 156483 | 30 | 426.388ms | 5312 |

----
### Update Center Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Update%20Center%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Update%20Center%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2398.47 | 2112.15 | 2.54795 | 0.591108 | 3.70716e+06 | 1280 | 258.97ms | 5312 |
| simdjson (ondemand) | 2(Loss) | true | 2040.41 | 2482.8 | 0.748983 | 1.34553 | 55328.4 | 160 | 334.623ms | 5312 |
| Glaze | 3(Loss) | true | 1930.07 | 2624.73 | 0.583087 | 0.0495534 | 74952.5 | 320 | 352.373ms | 5312 |
| Jsonifier (two-stage) | 4(Loss) | true | 1811.64 | 2796.32 | 1.28116 | 2.47265 | 6.27611e+06 | 4890 | 330.332ms | 5312 |

----
### Update Center Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Update%20Center%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Update%20Center%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 12168.2 | 459.667 | 0.303088 | 0.303644 | 58.2299 | 30 | 54.3523ms | 5865 |
| Glaze | 2(Loss) | true | 3715.33 | 1505.47 | 0.287759 | 0.646254 | 563.016 | 30 | 179.327ms | 5865 |

----
### Update Center Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Update%20Center%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Update%20Center%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 12558.9 | 445.367 | 0.726166 | 1.31324 | 6694.03 | 640 | 49.628ms | 5865 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 4768.5 | 1172.97 | 0.320859 | 2.532 | 18130.6 | 1280 | 133.145ms | 5865 |

----
### Update Center Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Update%20Center%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Update%20Center%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 4539.21 | 957.413 | 0.440483 | 0.056966 | 86969.4 | 4890 | 120.753ms | 4557 |
| simdjson (ondemand) | 2(Loss) | true | 4071.55 | 1067.38 | 0.0803593 | 0.115779 | 470.859 | 640 | 115.366ms | 4557 |
| Glaze | 3(Loss) | true | 3217.96 | 1350.51 | 0.187249 | 0.877998 | 511.595 | 80 | 161.308ms | 4557 |
| Jsonifier | 4(Loss) | true | 1694.22 | 2565.13 | 0.394785 | 1.42341 | 3076.53 | 30 | 171.724ms | 4557 |

----
### Update Center Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Update%20Center%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Update%20Center%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 5190.51 | 837.278 | 0.482823 | 0.452221 | 79914.1 | 4890 | 94.8115ms | 4557 |
| simdjson (ondemand) STATISTICAL TIE | 2(Tie) | true | 3673.1 | 1183.17 | 1.7824 | 1.51494 | 13342.1 | 30 | 119.453ms | 4557 |
| Jsonifier STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 3592.37 | 1209.76 | 5.27472 | 1.67568 | 1.303e+06 | 320 | 139.091ms | 4557 |
| Glaze | 4(Loss) | true | 3274.67 | 1327.12 | 0.398246 | 0.0407984 | 1117.34 | 40 | 173.219ms | 4557 |

----
### Update Center Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Update%20Center%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Update%20Center%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 4566.36 | 1109.4 | 0.417929 | 0.0751721 | 859.887 | 40 | 133.382ms | 5312 |
| simdjson (ondemand) | 2(Loss) | true | 4513.74 | 1122.33 | 0.351848 | 0.239993 | 467.816 | 30 | 125.651ms | 5312 |
| Jsonifier | 3(Loss) | true | 3913.52 | 1294.47 | 0.214629 | 0.741233 | 231.568 | 30 | 160.519ms | 5312 |
| Glaze | 4(Loss) | true | 2601.64 | 1947.2 | 2.2044 | 0.70541 | 55274.2 | 30 | 196.87ms | 5312 |

----
### Update Center Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Update%20Center%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Update%20Center%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 5039.59 | 1005.23 | 0.220223 | 0.166352 | 196.025 | 40 | 114.342ms | 5312 |
| simdjson (ondemand) | 2(Loss) | true | 4430.28 | 1143.47 | 0.931015 | 0.0273364 | 18133.7 | 160 | 125.553ms | 5312 |
| Jsonifier | 3(Loss) | true | 4140.06 | 1223.63 | 0.346137 | 0.344422 | 538.171 | 30 | 141.384ms | 5312 |
| Glaze | 4(Loss) | true | 3082.94 | 1643.21 | 1.19844 | 1.38437 | 31024.8 | 80 | 175.355ms | 5312 |

----
### Minify Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Minify%20Test.json):

<p align="left"><a href="./graphs/macOS-Clang/Minify%20Test%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Minify%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 6968.9 | 63894.8 | 0.68596 | 0.318271 | 1.22944e+08 | 640 | 6490.09ms | 466906 |
| simdjson (ondemand) | 2(Loss) | true | 6066.5 | 73399.2 | 0.611209 | 0.0451641 | 2.57615e+08 | 1280 | 7646.68ms | 466906 |
| Glaze | 3(Loss) | true | 1387.17 | 320996 | 0.397109 | 0.675735 | 1.03992e+09 | 640 | 8543.18ms | 466906 |

----
### Minify Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Minify%20Test.json):

<p align="left"><a href="./graphs/macOS-Clang/Minify%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Minify%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7332.16 | 60729.2 | 1.08354 | 0.550394 | 1.29899e+07 | 30 | 6705.49ms | 466906 |
| simdjson (ondemand) | 2(Loss) | true | 6329.76 | 70346.5 | 0.853935 | 0.0430939 | 1.15474e+08 | 320 | 7565.89ms | 466906 |
| Glaze | 3(Loss) | true | 1428.06 | 311805 | 0.376713 | 0.428029 | 4.41505e+08 | 320 | 8371.96ms | 466906 |

----
### Prettify Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Prettify%20Test.json):

<p align="left"><a href="./graphs/macOS-Clang/Prettify%20Test%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Prettify%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2762.36 | 241461 | 0.814586 | 0.475585 | 1.54749e+08 | 40 | 7484.78ms | 699405 |
| Glaze | 2(Loss) | true | 2075.12 | 321429 | 0.268557 | 0.65196 | 2.38447e+08 | 320 | 8653.35ms | 699405 |
| simdjson (ondemand) | 3(Loss) | true | 1503.35 | 486746 | 1.16538 | 0.13763 | 9.65297e+08 | 30 | 6594.8ms | 767297 |

----
### Prettify Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Prettify%20Test.json):

<p align="left"><a href="./graphs/macOS-Clang/Prettify%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Prettify%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2723.49 | 244908 | 0.268192 | 0.128207 | 5.52213e+08 | 1280 | 6541.58ms | 699405 |
| Glaze | 2(Loss) | true | 2010.56 | 331751 | 0.276193 | 1.86052 | 1.07463e+09 | 1280 | 8500.42ms | 699405 |
| simdjson (ondemand) | 3(Loss) | true | 1472.26 | 497026 | 0.552316 | 0.156347 | 4.82295e+09 | 640 | 6731.07ms | 767297 |

----
### Validate Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Minify%20Test.json):

<p align="left"><a href="./graphs/macOS-Clang/Validate%20Test%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Validate%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 2054.85 | 293091 | 0.414457 | 3.2025 | 4.72187e+08 | 320 | 8527.45ms | 631514 |
| Glaze | 2(Loss) | true | 1426.58 | 422168 | 1.44494 | 2.05577 | 2.97688e+09 | 80 | 5048.92ms | 631514 |
