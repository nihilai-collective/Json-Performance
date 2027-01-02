# Json-Performance: Jsonifier (Fused vs Two-Stage) vs Glaze vs simdjson (AVX512, AMD)
Just a bit of performance profiling of some JSON libraries (compiled and run on Windows 10.0.26100 using the MSVC 19.52.37032.0 compiler).  

Latest results: (Jan 01, 2027)
#### Here are the commits we used:
----
| Jsonifier: [951e1d3](https://github.com/nihilai-collective/Jsonifier/commit/951e1d3)  
| Glaze: [5f35c55c](https://github.com/stephenberry/glaze/commit/5f35c55c)  
| simdjson: [e14847559](https://github.com/simdjson/simdjson/commit/e14847559)  

#### How We Benchmarked & What We Tested

| Library | Active Implementation / Backends |
| :--- | :--- |
| **Jsonifier** | `AVX512` |
| **simdjson (ondemand)** | `icelake` |
| **Glaze** | utf8: `AVX512BW`, escape: `AVX2`, float: `SSE4.1`, struct-skip: `AVX512BW` |

> **How the sampling/convergence works (AMD EPYC 9V45 96-Core Processor-AVX512):**  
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

<p align="left"><a href="./graphs/Windows-MSVC/Bool%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Bool%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1767.7 | 257732 | 0.404922 | 0.977895 | 3.48521e+08 | 1.4003 | 320 | 6785.12ms | 477723 |
| Glaze | 2(Loss) | true | 1025.58 | 444230 | 0.65435 | 0.503767 | 2.53488e+08 | 2.41377 | 30 | 5888.29ms | 477723 |
| simdjson (ondemand) | 3(Loss) | true | 180.232 | 2.52781e+06 | 3.48006 | 2.16869 | 3.09544e+11 | 13.7355 | 40 | 6185.08ms | 477723 |

----
### Bool Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Bool%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Bool%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 427.875 | 1.06478e+06 | 0.97983 | 0.938378 | 3.48313e+10 | 5.78539 | 320 | 6609.14ms | 477723 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 22.5994 | 2.01595e+07 | 1.56784 | 37.3185 | 2.99697e+12 | 109.546 | 30 | 8406.8ms | 477723 |

----
### Bool Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Bool%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Bool%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1821.18 | 250163 | 0.23018 | 0.0098676 | 1.06103e+08 | 1.35923 | 320 | 7569.49ms | 477723 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 165.384 | 2.75475e+06 | 3.00274 | 6.47591 | 1.09477e+12 | 14.9683 | 160 | 7430.97ms | 477723 |

----
### Double Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Double%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Double%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 255.88 | 5.31881e+06 | 1.83145 | 8.68819 | 2.84668e+11 | 9.67521 | 30 | 6075.74ms | 1427089 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 234.861 | 5.79483e+06 | 1.30181 | 11.8192 | 4.55265e+11 | 10.5412 | 80 | 8028.62ms | 1427089 |
| simdjson (ondemand) | 3(Loss) | true | 130.383 | 1.04383e+07 | 1.10056 | 1.85457 | 3.9592e+11 | 18.9882 | 30 | 7287.37ms | 1427089 |

----
### Double Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Double%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Double%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 238.802 | 5.39476e+06 | 0.542084 | 1.47354 | 6.84173e+10 | 10.3658 | 80 | 8383.49ms | 1350860 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 46.8566 | 2.74925e+07 | 0.296443 | 3.17917 | 1.99265e+11 | 52.8364 | 30 | 8492.44ms | 1350784 |

----
### Double Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Double%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Double%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 692.768 | 1.85961e+06 | 0.135928 | 0.692692 | 5.11154e+08 | 3.57368 | 80 | 6959.52ms | 1350860 |
| Glaze | 2(Loss) | true | 101.186 | 1.27311e+07 | 1.32295 | 0.0590965 | 1.13468e+12 | 24.4669 | 40 | 9330.35ms | 1350784 |

----
### Int64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Int64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Int64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 597.333 | 800908 | 0.691603 | 6.01883 | 4.90906e+09 | 4.1445 | 160 | 5239.39ms | 501648 |
| Glaze | 2(Loss) | true | 280.893 | 1.70317e+06 | 0.771683 | 0.369166 | 6.90963e+09 | 8.81358 | 40 | 6975.56ms | 501648 |
| simdjson (ondemand) DID NOT CONVERGE | -(Loss) | false | 69.7098 | 6.86286e+06 | 7.05157 | 7.17709 | 9.3679e+12 | 35.5127 | 40 | 8979.13ms | 501648 |

----
### Int64 Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Int64%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Int64%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 262.711 | 1.82105e+06 | 0.906671 | 0.35711 | 4.36175e+10 | 9.42318 | 160 | 5558.56ms | 501648 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 23.4738 | 2.03805e+07 | 1.8856 | 7.41139 | 4.43048e+12 | 105.466 | 30 | 6389.78ms | 501648 |

----
### Int64 Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Int64%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Int64%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 577.129 | 828947 | 0.274233 | 0.324755 | 1.55029e+08 | 4.28969 | 30 | 5806.02ms | 501648 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 131.135 | 3.64823e+06 | 3.77196 | 14.1746 | 1.51491e+12 | 18.8781 | 80 | 5524.17ms | 501648 |

----
### String Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/String%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/String%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 296.534 | 1.97052e+07 | 1.60875 | 1.17586 | 3.01479e+12 | 8.34871 | 30 | 6115.98ms | 6127099 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 270.322 | 2.16159e+07 | 2.87003 | 5.0245 | 1.15462e+13 | 9.15823 | 30 | 6067.42ms | 6127099 |
| simdjson (ondemand) DID NOT CONVERGE | -(Loss) | false | 245.192 | 2.38313e+07 | 1.33416 | 3.24518 | 3.03273e+12 | 10.0971 | 30 | 7389.06ms | 6127099 |

----
### String Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/String%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/String%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 725.628 | 8.05269e+06 | 0.574592 | 4.54566 | 8.5637e+10 | 3.41178 | 40 | 5841.98ms | 6127099 |
| Glaze | 2(Loss) | true | 506.941 | 1.15265e+07 | 1.15943 | 0.097737 | 5.35799e+11 | 4.88346 | 30 | 8230.13ms | 6127099 |
| simdjson (ondemand) | 3(Loss) | true | 279.08 | 2.09376e+07 | 0.610085 | 1.23878 | 4.89504e+11 | 8.87122 | 30 | 6323.86ms | 6127099 |

----
### String Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/String%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/String%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 290.904 | 2.00865e+07 | 1.93596 | 1.0134 | 4.53651e+12 | 8.51029 | 30 | 6050.44ms | 6127099 |
| Glaze | 2(Loss) | true | 206.343 | 2.83182e+07 | 1.25203 | 0.774872 | 3.77121e+12 | 11.998 | 30 | 8503.4ms | 6127095 |

----
### String Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/String%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/String%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1467.35 | 3.98218e+06 | 0.566477 | 0.323063 | 1.52661e+10 | 1.68708 | 30 | 6519.58ms | 6127099 |
| Glaze | 2(Loss) | true | 618.339 | 9.44992e+06 | 2.07181 | 1.02152 | 1.14995e+12 | 4.00365 | 30 | 6813.6ms | 6127095 |

----
### Uint64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Uint64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Uint64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 609.945 | 784855 | 0.532624 | 0.535013 | 6.99005e+08 | 4.05872 | 40 | 5033.59ms | 501973 |
| Glaze | 2(Loss) | true | 284.408 | 1.68321e+06 | 1.11293 | 0.690401 | 2.8074e+10 | 8.70473 | 80 | 6352.23ms | 501973 |
| simdjson (ondemand) DID NOT CONVERGE | -(Loss) | false | 83.2088 | 5.75322e+06 | 1.97215 | 3.65439 | 1.0299e+12 | 29.7527 | 80 | 5251.53ms | 501973 |

----
### Uint64 Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Uint64%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Uint64%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 299.409 | 1.59888e+06 | 0.768247 | 0.538047 | 4.5264e+09 | 8.2679 | 30 | 5076.71ms | 501973 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 22.4814 | 2.1294e+07 | 1.81337 | 4.52358 | 4.47311e+12 | 110.122 | 30 | 6532.86ms | 501973 |

----
### Uint64 Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Uint64%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Uint64%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 640.162 | 747809 | 0.212024 | 0.512697 | 2.01113e+08 | 3.86728 | 80 | 5258.45ms | 501973 |
| Glaze | 2(Loss) | true | 140.949 | 3.3964e+06 | 2.71335 | 1.09814 | 6.79421e+11 | 17.5635 | 80 | 5568.86ms | 501973 |

----
### Apache Builds Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 878.68 | 102732 | 0.157303 | 0.581169 | 3.34267e+07 | 2.81688 | 1280 | 5301.34ms | 94653 |
| Jsonifier (two-stage) | 2(Loss) | true | 819.781 | 110112 | 0.572698 | 0.14324 | 3.18138e+07 | 3.0193 | 80 | 5748.71ms | 94653 |
| simdjson (ondemand) STATISTICAL TIE | 3(Tie) | true | 737.058 | 122471 | 0.192175 | 0.162227 | 7.0904e+07 | 3.35814 | 1280 | 6291.8ms | 94653 |
| Glaze STATISTICAL TIE | 3(Tie) | true | 736.602 | 122547 | 0.191764 | 0.321671 | 3.5344e+07 | 3.3602 | 640 | 6342.36ms | 94653 |

----
### Apache Builds Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1350.88 | 66822 | 0.0956935 | 0.316754 | 1.99946e+07 | 1.83195 | 4890 | 8744.58ms | 94653 |
| Jsonifier (two-stage) | 2(Loss) | true | 1176.94 | 76697 | 0.203193 | 0.291151 | 1.55436e+07 | 2.1028 | 640 | 9712.28ms | 94653 |
| simdjson (ondemand) | 3(Loss) | true | 1083.98 | 83275 | 0.586018 | 0.0859862 | 9.52603e+06 | 2.28315 | 40 | 5218.24ms | 94653 |
| Glaze | 4(Loss) | true | 1061.98 | 84999.6 | 0.145323 | 0.143636 | 1.95305e+07 | 2.33055 | 1280 | 5416.24ms | 94653 |

----
### Apache Builds Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 10316.3 | 8750.08 | 0.307421 | 0.170244 | 926192 | 0.23908 | 1280 | 911.25ms | 94653 |
| Glaze | 2(Loss) | true | 4500.31 | 20058.2 | 0.192881 | 0.0467473 | 7.31931e+06 | 0.549159 | 4890 | 2050.6ms | 94653 |

----
### Apache Builds Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 10441.1 | 8645.44 | 0.165506 | 0.412502 | 1.00117e+06 | 0.236354 | 4890 | 888.716ms | 94653 |
| Glaze | 2(Loss) | true | 5110 | 17665 | 0.0335509 | 0.310384 | 2810.13 | 0.483938 | 80 | 1814.43ms | 94653 |

----
### Apache Builds Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1071.3 | 110917 | 0.156547 | 0.00972108 | 3.85917e+07 | 2.31044 | 1280 | 5767.39ms | 124597 |
| Jsonifier (two-stage) | 2(Loss) | true | 994.461 | 119487 | 0.140276 | 0.00356354 | 7.19193e+07 | 2.48896 | 2560 | 6195.54ms | 124597 |
| simdjson (ondemand) | 3(Loss) | true | 970.494 | 122438 | 0.288014 | 0.0131427 | 7.9586e+07 | 2.5504 | 640 | 6362.32ms | 124597 |
| Glaze | 4(Loss) | true | 915.022 | 129860 | 0.137648 | 0.322322 | 4.08977e+07 | 2.70514 | 1280 | 6813.54ms | 124597 |

----
### Apache Builds Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1562.95 | 76026.2 | 0.390871 | 0.0394756 | 1.41291e+07 | 1.58353 | 160 | 9720.41ms | 124597 |
| simdjson (ondemand) | 2(Loss) | true | 1393.24 | 85286.6 | 0.171216 | 0.775135 | 5.45868e+07 | 1.77641 | 2560 | 5296.55ms | 124597 |
| Jsonifier (two-stage) | 3(Loss) | true | 1369.73 | 86750.9 | 0.127954 | 0.0697525 | 1.57714e+07 | 1.80691 | 1280 | 5491.45ms | 124597 |
| Glaze | 4(Loss) | true | 1284.67 | 92494.6 | 0.116878 | 0.227325 | 2.99186e+07 | 1.92657 | 2560 | 5818.61ms | 124597 |

----
### Apache Builds Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 9228.06 | 14058.8 | 0.0575611 | 0.491422 | 5238.92 | 0.267763 | 80 | 1443.78ms | 136037 |
| Glaze | 2(Loss) | true | 3810.82 | 34053.6 | 0.209053 | 0.0555499 | 6.4871e+06 | 0.64909 | 1280 | 3454.38ms | 136076 |

----
### Apache Builds Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 10088.6 | 12859.5 | 0.454408 | 0.279891 | 2.18536e+06 | 0.24485 | 640 | 1320.69ms | 136037 |
| Glaze | 2(Loss) | true | 4140.27 | 31343.9 | 0.160607 | 0.187583 | 3.24372e+06 | 0.597432 | 1280 | 3200.64ms | 136076 |

----
### Apache Builds Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1395.07 | 64705.1 | 0.102745 | 0.157258 | 1.13145e+07 | 1.77376 | 2560 | 6561.91ms | 94653 |
| Jsonifier (two-stage) | 2(Loss) | true | 1276.66 | 70706.7 | 0.225695 | 0.0417833 | 3.25968e+07 | 1.93837 | 1280 | 7204.69ms | 94653 |
| simdjson (ondemand) | 3(Loss) | true | 1259.45 | 71672.5 | 0.393292 | 0.633589 | 1.27132e+07 | 1.96495 | 160 | 7430.9ms | 94653 |
| Glaze | 4(Loss) | true | 1194.59 | 75564 | 0.190579 | 0.135772 | 2.65454e+07 | 2.07154 | 1280 | 7671.19ms | 94653 |

----
### Apache Builds Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1952.15 | 46240.4 | 0.170872 | 0.351813 | 7.99085e+06 | 1.26743 | 1280 | 5521.51ms | 94653 |
| Jsonifier (two-stage) | 2(Loss) | true | 1734.51 | 52042.6 | 0.197382 | 0.119501 | 1.35065e+07 | 1.42651 | 1280 | 6110.42ms | 94653 |
| simdjson (ondemand) | 3(Loss) | true | 1705.58 | 52925.3 | 0.164592 | 0.169468 | 9.71298e+06 | 1.45083 | 1280 | 6272.61ms | 94653 |
| Glaze | 4(Loss) | true | 1659.54 | 54393.6 | 0.219052 | 0.382595 | 9.08595e+06 | 1.49109 | 640 | 6416.4ms | 94653 |

----
### Apache Builds Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier STATISTICAL TIE | 1(Tie) | true | 1615.66 | 73545.8 | 0.184993 | 0.0172116 | 1.1847e+07 | 1.53166 | 640 | 7568.25ms | 124597 |
| Jsonifier (two-stage) STATISTICAL TIE | 1(Tie) | true | 1606.81 | 73950.6 | 0.250101 | 0.34364 | 2.18925e+07 | 1.54006 | 640 | 7472.24ms | 124597 |
| simdjson (ondemand) | 3(Loss) | true | 1577.36 | 75331.7 | 0.154527 | 0.778139 | 6.62633e+07 | 1.56889 | 4890 | 7621.09ms | 124597 |
| Glaze | 4(Loss) | true | 1505.5 | 78927.5 | 0.339635 | 0.124958 | 1.14975e+07 | 1.64382 | 160 | 8240.7ms | 124597 |

----
### Apache Builds Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (ondemand) STATISTICAL TIE | 1(Tie) | true | 2165.04 | 54883.4 | 0.223347 | 0.135899 | 9.61666e+06 | 1.14299 | 640 | 6395.39ms | 124597 |
| Jsonifier (two-stage) STATISTICAL TIE | 1(Tie) | true | 2163.55 | 54921.3 | 0.162605 | 0.14288 | 1.02085e+07 | 1.14371 | 1280 | 6450.25ms | 124597 |
| Jsonifier | 3(Loss) | true | 2133.59 | 55692.6 | 0.119218 | 0.283888 | 1.12855e+07 | 1.15981 | 2560 | 6520.43ms | 124597 |
| Glaze | 4(Loss) | true | 1944.91 | 61095.4 | 0.102325 | 0.188913 | 1.91111e+07 | 1.27237 | 4890 | 7112.94ms | 124597 |

----
### Canada Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 222.847 | 9.63327e+06 | 1.13765 | 2.51996 | 4.80423e+11 | 11.1097 | 40 | 6851.9ms | 2251027 |
| Jsonifier STATISTICAL TIE | 1(Tie) | true | 221.297 | 9.70076e+06 | 0.608373 | 0.786512 | 1.39319e+11 | 11.1875 | 40 | 6907.45ms | 2251027 |
| simdjson (ondemand) DID NOT CONVERGE | -(Loss) | false | 187.678 | 1.14384e+07 | 1.49462 | 2.94151 | 8.76831e+11 | 13.1916 | 30 | 8101.34ms | 2251027 |
| Glaze | 4(Loss) | true | 177.048 | 1.21252e+07 | 1.11636 | 0.407562 | 5.49679e+11 | 13.9837 | 30 | 8529.14ms | 2251027 |

----
### Canada Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) STATISTICAL TIE | 1(Tie) | true | 245.242 | 8.75359e+06 | 1.15908 | 1.29778 | 3.08832e+11 | 10.0951 | 30 | 6829.57ms | 2251027 |
| Jsonifier STATISTICAL TIE | 1(Tie) | true | 243.094 | 8.83095e+06 | 0.735474 | 0.706216 | 1.68737e+11 | 10.1845 | 40 | 6835.8ms | 2251027 |
| simdjson (ondemand) | 3(Loss) | true | 199.392 | 1.07665e+07 | 0.999198 | 1.31844 | 4.62923e+11 | 12.4165 | 40 | 8243.69ms | 2251027 |
| Glaze | 4(Loss) | true | 190.307 | 1.12804e+07 | 0.968676 | 0.569463 | 4.77605e+11 | 13.0092 | 40 | 8490.45ms | 2251027 |

----
### Canada Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1002.61 | 1.98829e+06 | 0.322254 | 0.701401 | 3.28433e+09 | 2.46917 | 80 | 6442.05ms | 2090326 |
| Glaze | 2(Loss) | true | 655.125 | 3.04278e+06 | 0.586343 | 0.21371 | 1.27322e+10 | 3.77883 | 40 | 9709.25ms | 2090234 |

----
### Canada Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1236.88 | 1.61171e+06 | 0.442852 | 0.285897 | 1.63019e+10 | 2.00158 | 320 | 10042.2ms | 2090326 |
| Glaze | 2(Loss) | true | 859.422 | 2.31947e+06 | 1.03754 | 0.84243 | 1.73743e+10 | 2.8806 | 30 | 7279.14ms | 2090234 |

----
### Canada Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) STATISTICAL TIE | 1(Tie) | true | 502.392 | 1.01998e+07 | 0.981354 | 0.322517 | 4.0077e+11 | 4.92793 | 40 | 7038.96ms | 5373214 |
| Jsonifier STATISTICAL TIE | 1(Tie) | true | 494.258 | 1.03676e+07 | 0.335522 | 0.263267 | 3.63014e+10 | 5.00905 | 30 | 7206.65ms | 5373214 |
| simdjson (ondemand) | 3(Loss) | true | 436.629 | 1.17361e+07 | 0.714126 | 2.04942 | 2.10725e+11 | 5.67018 | 30 | 8427.65ms | 5373214 |
| Glaze | 4(Loss) | true | 389.119 | 1.3169e+07 | 1.17981 | 0.548536 | 9.65578e+11 | 6.36248 | 40 | 8961.26ms | 5373214 |

----
### Canada Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) STATISTICAL TIE | 1(Tie) | true | 571.708 | 8.96314e+06 | 1.11064 | 0.185194 | 3.96393e+11 | 4.33043 | 40 | 7072.65ms | 5373214 |
| Jsonifier STATISTICAL TIE | 1(Tie) | true | 561.065 | 9.13316e+06 | 0.264525 | 1.56776 | 1.75104e+10 | 4.41256 | 30 | 7029.1ms | 5373214 |
| simdjson (ondemand) | 3(Loss) | true | 466.607 | 1.0982e+07 | 0.399051 | 0.137169 | 5.76161e+10 | 5.30584 | 30 | 8667.93ms | 5373214 |
| Glaze | 4(Loss) | true | 420.783 | 1.2178e+07 | 1.36698 | 0.38923 | 8.31374e+11 | 5.88373 | 30 | 9084.44ms | 5373214 |

----
### Canada Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2156.91 | 2.94559e+06 | 0.653619 | 0.716393 | 5.9308e+10 | 1.14778 | 160 | 9159.04ms | 6661989 |
| Glaze | 2(Loss) | true | 937.417 | 6.77743e+06 | 1.26023 | 1.06814 | 5.8361e+11 | 2.64066 | 80 | 10129.5ms | 6661897 |

----
### Canada Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3666.21 | 1.73295e+06 | 0.128242 | 0.463521 | 3.95118e+08 | 0.675286 | 80 | 5556.51ms | 6661989 |
| Glaze | 2(Loss) | true | 2328.49 | 2.7285e+06 | 1.0804 | 1.74711 | 6.95199e+10 | 1.06323 | 80 | 8560.55ms | 6661897 |

----
### Canada Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 47945.8 | 44774.5 | 0.267504 | 0.131215 | 1.83624e+07 | 0.0515935 | 1280 | 4609.29ms | 2251027 |
| Glaze | 2(Loss) | true | 21285.6 | 100854 | 0.472173 | 0.538934 | 3.62838e+07 | 0.11627 | 160 | 5154.69ms | 2251027 |
| Jsonifier (two-stage) | 3(Loss) | true | 13123.8 | 163577 | 0.335047 | 0.411143 | 9.61183e+07 | 0.188582 | 320 | 8419.03ms | 2251027 |
| simdjson (ondemand) | 4(Loss) | true | 7109.29 | 301963 | 0.382169 | 0.77625 | 4.26157e+08 | 0.348203 | 320 | 7843.82ms | 2251027 |

----
### Canada Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 46979.3 | 45695.6 | 0.206516 | 0.0205974 | 2.27979e+07 | 0.0526592 | 2560 | 4663.36ms | 2251027 |
| Glaze | 2(Loss) | true | 21835.4 | 98315 | 0.424672 | 0.240988 | 1.39456e+07 | 0.113354 | 80 | 5203.76ms | 2251027 |
| Jsonifier (two-stage) | 3(Loss) | true | 13574.3 | 158148 | 0.0965354 | 0.275802 | 5.96681e+07 | 0.182332 | 2560 | 8261.91ms | 2251027 |
| simdjson (ondemand) | 4(Loss) | true | 7083.39 | 303068 | 0.473021 | 0.297018 | 8.22053e+07 | 0.349474 | 40 | 7845.76ms | 2251027 |

----
### Canada Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 45204.3 | 113359 | 0.31006 | 0.191296 | 1.58128e+08 | 0.0547523 | 1280 | 5825.7ms | 5373214 |
| Glaze | 2(Loss) | true | 23187.9 | 220990 | 0.557747 | 0.190416 | 6.07686e+07 | 0.106753 | 40 | 5877.73ms | 5373214 |
| Jsonifier (two-stage) | 3(Loss) | true | 17217 | 297630 | 0.306759 | 0.153951 | 1.33373e+08 | 0.14377 | 160 | 7719.51ms | 5373214 |
| simdjson (ondemand) | 4(Loss) | true | 10134.3 | 505640 | 0.120899 | 0.308915 | 1.19585e+08 | 0.244275 | 320 | 6462.64ms | 5373214 |

----
### Canada Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 46544.2 | 110095 | 0.433581 | 0.265388 | 1.45833e+08 | 0.0531788 | 640 | 5897.21ms | 5373214 |
| Glaze | 2(Loss) | true | 22668.4 | 226054 | 0.291661 | 0.0495148 | 6.95507e+07 | 0.109204 | 160 | 5840.17ms | 5373214 |
| Jsonifier (two-stage) | 3(Loss) | true | 17237.3 | 297280 | 0.708011 | 0.0841666 | 1.77203e+08 | 0.143606 | 40 | 7704.26ms | 5373214 |
| simdjson (ondemand) | 4(Loss) | true | 10371.2 | 494087 | 0.298194 | 0.122979 | 6.94632e+08 | 0.238697 | 320 | 6410.4ms | 5373214 |

----
### CitmCatalog Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1228.19 | 388475 | 0.276198 | 0.313065 | 7.36797e+08 | 2.01555 | 640 | 10045ms | 500299 |
| Jsonifier (two-stage) | 2(Loss) | true | 972.592 | 490568 | 0.224349 | 0.701012 | 7.75222e+08 | 2.5453 | 640 | 6289.04ms | 500299 |
| Glaze | 3(Loss) | true | 678.118 | 703598 | 0.37098 | 0.463426 | 2.72527e+08 | 3.65076 | 40 | 9176.27ms | 500299 |
| simdjson (ondemand) | 4(Loss) | true | 597.245 | 798872 | 0.319756 | 0.0203453 | 2.61007e+08 | 4.14512 | 40 | 5204.7ms | 500299 |

----
### CitmCatalog Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1447.39 | 329642 | 0.246759 | 1.13013 | 2.11729e+08 | 1.71034 | 320 | 9750.78ms | 500299 |
| Jsonifier (two-stage) | 2(Loss) | true | 1138.67 | 419017 | 0.306702 | 0.340041 | 4.9547e+07 | 2.17397 | 30 | 6173.15ms | 500299 |
| Glaze | 3(Loss) | true | 743.579 | 641657 | 0.32208 | 0.337047 | 1.28131e+08 | 3.32943 | 30 | 8935.77ms | 500299 |
| simdjson (ondemand) | 4(Loss) | true | 585.158 | 815373 | 0.55273 | 0.286462 | 6.49964e+09 | 4.23081 | 320 | 5529.87ms | 500299 |

----
### CitmCatalog Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7765.39 | 61442.1 | 0.121299 | 0.374835 | 2.71617e+07 | 0.318655 | 4890 | 6214.47ms | 500299 |
| Glaze | 2(Loss) | true | 2939.91 | 162291 | 0.235743 | 0.275651 | 1.8736e+08 | 0.841818 | 1280 | 8456.88ms | 500299 |

----
### CitmCatalog Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 8119.86 | 58759.9 | 0.139358 | 0.455782 | 1.71658e+07 | 0.304694 | 2560 | 5889.86ms | 500299 |
| Glaze | 2(Loss) | true | 3240.2 | 147251 | 0.189579 | 0.609589 | 9.97488e+07 | 0.763932 | 1280 | 7705.96ms | 500299 |

----
### CitmCatalog Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2222.15 | 494366 | 0.301399 | 0.127021 | 1.77612e+08 | 1.11404 | 80 | 6419.67ms | 1151920 |
| Jsonifier (two-stage) | 2(Loss) | true | 2056.19 | 534267 | 0.390714 | 0.885494 | 6.97196e+08 | 1.20397 | 160 | 6817.83ms | 1151920 |
| Glaze | 3(Loss) | true | 1309.62 | 838834 | 0.460218 | 1.201 | 2.38451e+09 | 1.89035 | 160 | 5369.04ms | 1151920 |
| simdjson (ondemand) | 4(Loss) | true | 1283.9 | 855640 | 0.226162 | 0.184317 | 5.99158e+08 | 1.92825 | 160 | 5513.47ms | 1151920 |

----
### CitmCatalog Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2529.49 | 434300 | 0.343786 | 0.0721988 | 6.68772e+07 | 0.978699 | 30 | 6345.17ms | 1151920 |
| Jsonifier (two-stage) | 2(Loss) | true | 2383.94 | 460815 | 0.307029 | 0.616811 | 1.60141e+08 | 1.03846 | 80 | 6653.94ms | 1151920 |
| Glaze | 3(Loss) | true | 1408.85 | 779753 | 0.281534 | 0.0855703 | 1.44576e+08 | 1.75725 | 30 | 5307.1ms | 1151920 |
| simdjson (ondemand) | 4(Loss) | true | 1326.28 | 828301 | 0.148287 | 1.31723 | 4.82763e+08 | 1.86665 | 320 | 5628.4ms | 1151920 |

----
### CitmCatalog Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3109.58 | 441498 | 0.514726 | 0.462565 | 1.65257e+09 | 0.795957 | 320 | 5501.15ms | 1439562 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 1836.54 | 747545 | 0.330709 | 2.50156 | 3.91153e+09 | 1.34779 | 640 | 9580.97ms | 1439584 |

----
### CitmCatalog Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 11134.3 | 123301 | 0.155281 | 0.144037 | 4.69224e+07 | 0.222308 | 1280 | 6427.32ms | 1439562 |
| Glaze | 2(Loss) | true | 5801.49 | 236645 | 0.55285 | 0.354099 | 6.84651e+07 | 0.426681 | 40 | 6226.98ms | 1439584 |

----
### CitmCatalog Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7567.98 | 63044.8 | 0.200177 | 0.0022306 | 1.01931e+07 | 0.326995 | 640 | 6487.02ms | 500299 |
| Jsonifier (two-stage) | 2(Loss) | true | 6179.04 | 77216.2 | 0.153019 | 0.0309505 | 1.78697e+07 | 0.400448 | 1280 | 7896.59ms | 500299 |
| Glaze | 3(Loss) | true | 5925.01 | 80526.8 | 0.10639 | 0.379121 | 1.87898e+07 | 0.417718 | 2560 | 8210.83ms | 500299 |
| simdjson (ondemand) | 4(Loss) | true | 4732.09 | 100827 | 0.177292 | 0.124129 | 2.04509e+07 | 0.522982 | 640 | 5289.39ms | 500299 |

----
### CitmCatalog Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 8039.58 | 59346.7 | 1.10732 | 0.973358 | 1.29557e+07 | 0.307798 | 30 | 6168.85ms | 500299 |
| Jsonifier (two-stage) | 2(Loss) | true | 6376.38 | 74826.6 | 0.130281 | 0.00501134 | 2.43286e+07 | 0.387997 | 2560 | 7597.25ms | 500299 |
| Glaze | 3(Loss) | true | 6132.57 | 77801.4 | 0.180603 | 0.0158682 | 1.26359e+07 | 0.403578 | 640 | 8072.24ms | 500299 |
| simdjson (ondemand) | 4(Loss) | true | 4872.45 | 97922.5 | 0.651177 | 0.18672 | 1.62638e+07 | 0.507948 | 40 | 5116.63ms | 500299 |

----
### CitmCatalog Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 17638.6 | 62281.2 | 0.661552 | 0.63217 | 1.3581e+07 | 0.140295 | 80 | 6349.83ms | 1151920 |
| Glaze STATISTICAL TIE | 2(Tie) | true | 10360.3 | 106035 | 0.32754 | 0.695808 | 7.71977e+07 | 0.238904 | 640 | 5399.17ms | 1151920 |
| Jsonifier (two-stage) STATISTICAL TIE | 2(Tie) | true | 10293.1 | 106728 | 0.109009 | 0.604834 | 3.46509e+07 | 0.240439 | 2560 | 5599.58ms | 1151920 |
| simdjson (ondemand) | 4(Loss) | true | 7739.72 | 141938 | 0.502865 | 0.297374 | 2.03778e+07 | 0.319797 | 40 | 7550.98ms | 1151920 |

----
### CitmCatalog Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 18205.5 | 60341.9 | 0.586122 | 0.464958 | 2.0014e+07 | 0.135925 | 160 | 6169.11ms | 1151920 |
| Glaze | 2(Loss) | true | 11018.6 | 99700 | 0.451351 | 0.565986 | 1.61997e+07 | 0.224623 | 80 | 5224.76ms | 1151920 |
| Jsonifier (two-stage) | 3(Loss) | true | 10554.7 | 104082 | 0.189296 | 0.232596 | 2.48437e+07 | 0.234485 | 640 | 5434.71ms | 1151920 |
| simdjson (ondemand) | 4(Loss) | true | 7760.63 | 141555 | 0.522061 | 0.621979 | 4.36901e+07 | 0.318927 | 80 | 7380.85ms | 1151920 |

----
### Discord Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1237.05 | 43456.2 | 0.388946 | 0.886646 | 4.5709e+06 | 1.99998 | 160 | 4530.24ms | 56369 |
| Jsonifier (two-stage) | 2(Loss) | true | 1006.68 | 53401.2 | 0.157381 | 0.253297 | 9.04099e+06 | 2.45806 | 1280 | 5502.23ms | 56369 |
| Glaze | 3(Loss) | true | 910.4 | 59048.4 | 0.105881 | 0.335023 | 1.91143e+07 | 2.71811 | 4890 | 5969.59ms | 56369 |
| simdjson (ondemand) | 4(Loss) | true | 753.334 | 71359.7 | 0.204779 | 0.26751 | 5.46657e+07 | 3.28511 | 2560 | 7182.95ms | 56369 |

----
### Discord Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1738.97 | 30913.4 | 0.287601 | 0.399718 | 2.52944e+06 | 1.42247 | 320 | 3675.71ms | 56369 |
| Jsonifier (two-stage) | 2(Loss) | true | 1298.53 | 41398.8 | 0.558665 | 0.960249 | 8.55849e+06 | 1.90537 | 160 | 4708.53ms | 56369 |
| Glaze | 3(Loss) | true | 1227.68 | 43787.9 | 0.168446 | 0.248706 | 1.39273e+07 | 2.01533 | 2560 | 4979.73ms | 56369 |
| simdjson (ondemand) | 4(Loss) | true | 1025.32 | 52430 | 0.0892031 | 0.152352 | 65620.7 | 2.41407 | 30 | 5935.94ms | 56369 |

----
### Discord Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 10068.7 | 5339.06 | 0.564485 | 1.07695 | 581320 | 0.244422 | 640 | 551.878ms | 56369 |
| Glaze | 2(Loss) | true | 2853.92 | 18836.5 | 0.128196 | 0.132779 | 2.8514e+06 | 0.866007 | 4890 | 1903.88ms | 56369 |

----
### Discord Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 10954.2 | 4907.5 | 0.112736 | 0.563525 | 1224.36 | 0.224061 | 40 | 519.831ms | 56369 |
| Glaze | 2(Loss) | true | 3082.55 | 17439.4 | 0.29398 | 0.578535 | 1.6822e+06 | 0.801811 | 640 | 1799.57ms | 56369 |

----
### Discord Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1492.88 | 53633.8 | 0.644619 | 0.301557 | 9.56252e+06 | 1.65782 | 80 | 5482.24ms | 83958 |
| Jsonifier (two-stage) | 2(Loss) | true | 1400.66 | 57165 | 0.310377 | 0.176336 | 1.00737e+07 | 1.76677 | 320 | 5840.97ms | 83958 |
| Glaze | 3(Loss) | true | 1254.58 | 63821.2 | 0.587917 | 0.201329 | 1.1263e+07 | 1.9725 | 80 | 6601.9ms | 83958 |
| simdjson (ondemand) | 4(Loss) | true | 1120.92 | 71431.2 | 0.11687 | 0.807206 | 1.78412e+07 | 2.20784 | 2560 | 7300.74ms | 83958 |

----
### Discord Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1971.97 | 40603.3 | 0.148347 | 0.0701645 | 1.77414e+07 | 1.25462 | 4890 | 4670.25ms | 83958 |
| Jsonifier (two-stage) | 2(Loss) | true | 1826.24 | 43843.3 | 0.364293 | 0.0228137 | 765299 | 1.35435 | 30 | 4981.01ms | 83958 |
| Glaze | 3(Loss) | true | 1727.6 | 46346.7 | 0.0714739 | 0.3726 | 32919.5 | 1.43187 | 30 | 5329.1ms | 83958 |
| simdjson (ondemand) | 4(Loss) | true | 1439.4 | 55626.5 | 0.113914 | 0.427015 | 1.02791e+07 | 1.71919 | 2560 | 6186.96ms | 83958 |

----
### Discord Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 10295.6 | 8741.41 | 0.573631 | 0.177273 | 1.60919e+06 | 0.239582 | 640 | 920.904ms | 94370 |
| Glaze | 2(Loss) | true | 3020.33 | 29797.5 | 0.589051 | 0.0713656 | 4.9293e+06 | 0.818864 | 160 | 3056.15ms | 94370 |

----
### Discord Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 10446.7 | 8615 | 0.420887 | 0.327806 | 52589.7 | 0.236236 | 40 | 894.309ms | 94370 |
| Glaze | 2(Loss) | true | 3333.58 | 26997.5 | 0.0682574 | 0.194085 | 13583.3 | 0.741993 | 40 | 2805.36ms | 94370 |

----
### Discord Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1694.01 | 31733.9 | 0.160402 | 0.242095 | 6.63294e+06 | 1.45957 | 2560 | 3230.47ms | 56369 |
| Jsonifier (two-stage) | 2(Loss) | true | 1649.16 | 32597 | 0.249176 | 0.000479336 | 8.44459e+06 | 1.49921 | 1280 | 3361.47ms | 56369 |
| simdjson (ondemand) | 3(Loss) | true | 1427.05 | 37670.5 | 0.230337 | 0.236899 | 9.63697e+06 | 1.73287 | 1280 | 3843.01ms | 56369 |
| Glaze | 4(Loss) | true | 978.418 | 54943.4 | 0.277287 | 0.275093 | 7.42748e+06 | 2.52887 | 320 | 5615.99ms | 56369 |

----
### Discord Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2231.3 | 24092.5 | 0.0671047 | 0.511055 | 10455.1 | 1.10775 | 40 | 2979ms | 56369 |
| Jsonifier (two-stage) | 2(Loss) | true | 2072.49 | 25938.7 | 0.158466 | 0.479445 | 4.32522e+06 | 1.19325 | 2560 | 3119.23ms | 56369 |
| simdjson (ondemand) | 3(Loss) | true | 2021.72 | 26590 | 0.409283 | 0.567322 | 473744 | 1.22386 | 40 | 3289.09ms | 56369 |
| Glaze | 4(Loss) | true | 1200.42 | 44782.5 | 0.399943 | 0.341698 | 2.56627e+06 | 2.06112 | 80 | 5069.71ms | 56369 |

----
### Discord Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2290.75 | 34953 | 0.228599 | 0.197197 | 8.17198e+06 | 1.07946 | 1280 | 3577.92ms | 83958 |
| Jsonifier (two-stage) | 2(Loss) | true | 2248.62 | 35607.8 | 0.183262 | 0.0802375 | 5.45059e+06 | 1.09973 | 1280 | 3652.75ms | 83958 |
| simdjson (ondemand) | 3(Loss) | true | 2016.32 | 39710.4 | 0.150209 | 0.0189815 | 9.10838e+06 | 1.22653 | 2560 | 4085.11ms | 83958 |
| Glaze | 4(Loss) | true | 1347.79 | 59407.5 | 0.705835 | 0.00841715 | 1.40663e+07 | 1.83527 | 80 | 6120.19ms | 83958 |

----
### Discord Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2859.74 | 27998.6 | 0.256501 | 0.115653 | 3.30089e+06 | 0.864937 | 640 | 3317.9ms | 83958 |
| Jsonifier (two-stage) | 2(Loss) | true | 2782.02 | 28780.7 | 0.194238 | 0.270444 | 4.0002e+06 | 0.888964 | 1280 | 3457.16ms | 83958 |
| simdjson (ondemand) | 3(Loss) | true | 2709.93 | 29546.3 | 0.175145 | 0.856308 | 6.85557e+06 | 0.912769 | 2560 | 3441.02ms | 83958 |
| Glaze | 4(Loss) | true | 1608.66 | 49773.5 | 0.194198 | 0.470386 | 1.1959e+07 | 1.53794 | 1280 | 5516.24ms | 83958 |

----
### Github Events Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1103.84 | 46075.8 | 0.135502 | 0.779047 | 1.90611e+07 | 2.24122 | 4890 | 4682.88ms | 53331 |
| Glaze STATISTICAL TIE | 2(Tie) | true | 956.845 | 53154.3 | 0.153936 | 0.946315 | 1.71394e+07 | 2.5858 | 2560 | 5434.55ms | 53331 |
| Jsonifier (two-stage) STATISTICAL TIE | 2(Tie) | true | 955.583 | 53224.5 | 0.211462 | 0.80648 | 3.24286e+07 | 2.5892 | 2560 | 5371.73ms | 53331 |
| simdjson (ondemand) | 4(Loss) | true | 613.568 | 82892.8 | 0.165891 | 0.085316 | 2.4204e+07 | 4.03332 | 1280 | 8326.52ms | 53331 |

----
### Github Events Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1707.57 | 29785.3 | 0.121481 | 0.104586 | 6.40227e+06 | 1.44839 | 4890 | 3711.44ms | 53331 |
| Jsonifier (two-stage) | 2(Loss) | true | 1371.82 | 37075.2 | 0.137235 | 0.198044 | 1.26592e+07 | 1.80313 | 4890 | 4516.01ms | 53331 |
| Glaze | 3(Loss) | true | 1356.08 | 37505.5 | 0.133024 | 0.711463 | 6.37219e+06 | 1.82436 | 2560 | 4633.5ms | 53331 |
| simdjson (ondemand) | 4(Loss) | true | 772.021 | 65879.6 | 0.0961917 | 0.00385461 | 1.96375e+07 | 3.20539 | 4890 | 7407.79ms | 53331 |

----
### Github Events Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 10371.4 | 5386.67 | 0.263042 | 0.372671 | 6022.99 | 0.237108 | 30 | 569.789ms | 58581 |
| Glaze | 2(Loss) | true | 4544.75 | 12292.7 | 0.197638 | 0.578812 | 1.51104e+06 | 0.543259 | 2560 | 1254.85ms | 58581 |

----
### Github Events Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 11153.9 | 5008.75 | 0.113395 | 0.0249626 | 2580.7 | 0.220726 | 80 | 561.869ms | 58581 |
| Glaze | 2(Loss) | true | 5262.44 | 10616.2 | 0.276763 | 0.0584701 | 2.21001e+06 | 0.469081 | 2560 | 1092.41ms | 58581 |

----
### Github Events Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1171.21 | 53011.2 | 0.269429 | 1.0587 | 5.22233e+07 | 2.11224 | 2560 | 5233.94ms | 65103 |
| Jsonifier (two-stage) | 2(Loss) | true | 1103.77 | 56250.1 | 0.222008 | 0.0904984 | 1.99615e+07 | 2.24175 | 1280 | 5687.67ms | 65103 |
| Glaze | 3(Loss) | true | 1051.79 | 59030 | 0.47856 | 0.416478 | 2.55369e+07 | 2.35266 | 320 | 5825.81ms | 65103 |
| simdjson (ondemand) | 4(Loss) | true | 769.829 | 80650.4 | 0.20394 | 0.03251 | 6.9256e+07 | 3.21461 | 2560 | 8096.46ms | 65103 |

----
### Github Events Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1757.65 | 35324 | 0.202353 | 0.364696 | 6.53984e+06 | 1.40732 | 1280 | 4412.86ms | 65103 |
| Jsonifier (two-stage) | 2(Loss) | true | 1556.91 | 39878.4 | 0.314724 | 1.14552 | 2.01625e+07 | 1.5886 | 1280 | 4827.04ms | 65103 |
| Glaze | 3(Loss) | true | 1485.83 | 41786.1 | 0.202907 | 0.567377 | 9.2017e+06 | 1.66516 | 1280 | 5035.02ms | 65103 |
| simdjson (ondemand) | 4(Loss) | true | 973.402 | 63783.6 | 0.168894 | 0.694287 | 1.48545e+07 | 2.5423 | 1280 | 7287.44ms | 65103 |

----
### Github Events Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 9005.06 | 8342.93 | 0.219578 | 0.290665 | 859122 | 0.273678 | 2560 | 862.924ms | 78778 |
| Glaze | 2(Loss) | true | 4285.71 | 17530 | 0.506824 | 0.0142592 | 631494 | 0.576384 | 80 | 1819.1ms | 78778 |

----
### Github Events Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 9761.18 | 7696.67 | 0.201698 | 0.302245 | 7229.89 | 0.252777 | 30 | 799.047ms | 78778 |
| Glaze | 2(Loss) | true | 4837.92 | 15529.1 | 0.164205 | 0.106801 | 3.17962e+06 | 0.510749 | 4890 | 1562.65ms | 78778 |

----
### Github Events Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 8649.73 | 5880 | 0.163396 | 0.226244 | 3692.31 | 0.285004 | 40 | 631.276ms | 53331 |
| Jsonifier (two-stage) | 2(Loss) | true | 7828.69 | 6496.67 | 0.156266 | 0 | 3091.95 | 0.314776 | 30 | 671.626ms | 53331 |
| simdjson (ondemand) | 3(Loss) | true | 4742.62 | 10724.1 | 0.17592 | 0.13942 | 1.74046e+06 | 0.520608 | 4890 | 1092.83ms | 53331 |
| Glaze | 4(Loss) | true | 3087.13 | 16475 | 0.138909 | 0.0303398 | 41898.7 | 0.800046 | 80 | 1125.95ms | 53331 |

----
### Github Events Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 9082.22 | 5600 | 0.121083 | 0 | 1379.31 | 0.271093 | 30 | 621.7ms | 53331 |
| Jsonifier (two-stage) | 2(Loss) | true | 8034.82 | 6330 | 0.341186 | 0.126047 | 597035 | 0.306677 | 1280 | 672.551ms | 53331 |
| simdjson (ondemand) | 3(Loss) | true | 5546.77 | 9169.38 | 0.405607 | 0.218594 | 885258 | 0.444917 | 640 | 983.782ms | 53331 |
| Glaze | 4(Loss) | true | 5406.85 | 9406.67 | 0.0708717 | 0.106421 | 1333.33 | 0.456481 | 30 | 1012.75ms | 53331 |

----
### Github Events Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 8537.19 | 7272.54 | 0.240305 | 0.00913193 | 781876 | 0.288859 | 2560 | 734.472ms | 65103 |
| Jsonifier (two-stage) | 2(Loss) | true | 8090.84 | 7673.75 | 0.0759848 | 0.0488918 | 2719.94 | 0.304807 | 80 | 788.572ms | 65103 |
| simdjson (ondemand) | 3(Loss) | true | 5546.81 | 11193.3 | 0.265477 | 0.00698012 | 1.13026e+06 | 0.445209 | 1280 | 1148.04ms | 65103 |
| Glaze | 4(Loss) | true | 5259.39 | 11805 | 0.0890232 | 0.253485 | 8835.44 | 0.469813 | 80 | 1221.79ms | 65103 |

----
### Github Events Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 8837.03 | 7025.78 | 0.341677 | 0.00889502 | 737615 | 0.279105 | 1280 | 758.643ms | 65103 |
| Jsonifier (two-stage) | 2(Loss) | true | 8707.89 | 7129.98 | 0.198183 | 0.126429 | 976377 | 0.283205 | 4890 | 782.375ms | 65103 |
| simdjson (ondemand) | 3(Loss) | true | 6350.4 | 9776.88 | 0.0490242 | 0.0575006 | 3675.71 | 0.388722 | 160 | 1046.71ms | 65103 |
| Glaze | 4(Loss) | true | 5877.68 | 10563.2 | 0.150487 | 0.136023 | 1.23566e+06 | 0.420088 | 4890 | 1101.63ms | 65103 |

----
### Google Maps Response Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1285.94 | 8760 | 0.76156 | 0 | 133517 | 1.91618 | 30 | 873.287ms | 11812 |
| Jsonifier (two-stage) | 2(Loss) | true | 1085.39 | 10378.6 | 0.174287 | 0.124509 | 1.6e+06 | 2.27442 | 4890 | 1048.83ms | 11812 |
| Glaze | 3(Loss) | true | 737.386 | 15276.7 | 0.176662 | 0.0873553 | 21850.6 | 3.35008 | 30 | 1541.87ms | 11812 |
| simdjson (ondemand) | 4(Loss) | true | 634.561 | 17752.1 | 0.216688 | 0.147651 | 3.78801e+06 | 3.89489 | 2560 | 1836.85ms | 11812 |

----
### Google Maps Response Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1393.97 | 8081.09 | 0.389765 | 0.086933 | 634932 | 1.77001 | 640 | 920.903ms | 11812 |
| Jsonifier (two-stage) | 2(Loss) | true | 1246.75 | 9035.31 | 0.314242 | 0.901426 | 1.03187e+06 | 1.9788 | 1280 | 1039.07ms | 11812 |
| Glaze | 3(Loss) | true | 847.827 | 13286.7 | 0.123609 | 0.605755 | 8091.95 | 2.91029 | 30 | 1444.97ms | 11812 |
| simdjson (ondemand) | 4(Loss) | true | 717.656 | 15696.7 | 0.187011 | 0.106293 | 25850.6 | 3.44678 | 30 | 1719.35ms | 11812 |

----
### Google Maps Response Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 8652.75 | 1301.88 | 0.486735 | 0.52531 | 12849.1 | 0.280206 | 320 | 154.941ms | 11812 |
| Glaze | 2(Loss) | true | 2654.1 | 4244.3 | 0.319012 | 0.218565 | 469315 | 0.926265 | 2560 | 428.612ms | 11812 |

----
### Google Maps Response Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 9753.07 | 1155 | 0.48461 | 0 | 2506.33 | 0.24801 | 80 | 125.721ms | 11812 |
| Glaze | 2(Loss) | true | 3055.35 | 3686.91 | 0.359328 | 0.530099 | 449313 | 0.803065 | 2560 | 386.652ms | 11812 |

----
### Google Maps Response Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2332.02 | 10382.4 | 0.201937 | 0.368941 | 1.1253e+06 | 1.05871 | 2560 | 1101.04ms | 25388 |
| Jsonifier (two-stage) | 2(Loss) | true | 2049.4 | 11814.1 | 0.442055 | 1.01005 | 3.49113e+06 | 1.20489 | 1280 | 1209.65ms | 25388 |
| Glaze | 3(Loss) | true | 1360.84 | 17791.9 | 0.195117 | 0.43484 | 3.08514e+06 | 1.81616 | 2560 | 1782.29ms | 25388 |
| simdjson (ondemand) | 4(Loss) | true | 1322.87 | 18302.5 | 0.229718 | 0.23618 | 2.26267e+06 | 1.86859 | 1280 | 1906.78ms | 25388 |

----
### Google Maps Response Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2605.18 | 9293.75 | 0.242377 | 0.202156 | 40593.4 | 0.94819 | 80 | 1085.81ms | 25388 |
| Jsonifier (two-stage) | 2(Loss) | true | 2313.92 | 10463.6 | 0.266435 | 0.184824 | 994842 | 1.06698 | 1280 | 1180.27ms | 25388 |
| Glaze | 3(Loss) | true | 1530.13 | 15823.4 | 0.359035 | 0.156262 | 2.06565e+06 | 1.6152 | 640 | 1699.19ms | 25388 |
| simdjson (ondemand) | 4(Loss) | true | 1442.41 | 16785.7 | 0.198908 | 0.0280143 | 5.4512e+06 | 1.71356 | 4890 | 1808.76ms | 25388 |

----
### Google Maps Response Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 10686.3 | 2787.5 | 0.229331 | 0.149701 | 1634.62 | 0.228782 | 40 | 284.846ms | 31235 |
| Glaze | 2(Loss) | true | 3806.78 | 7825 | 0.262185 | 0.465079 | 1.07751e+06 | 0.647583 | 2560 | 796.36ms | 31235 |

----
### Google Maps Response Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 11635.9 | 2560 | 0.159472 | 0.194932 | 2666.67 | 0.210751 | 160 | 265.239ms | 31235 |
| Glaze | 2(Loss) | true | 4276.82 | 6965 | 0.131569 | 0.215827 | 3358.97 | 0.577456 | 40 | 726.741ms | 31235 |

----
### Google Maps Response Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 2235.08 | 5040 | 0.1805 | 0.1321 | 2482.76 | 1.10109 | 30 | 522.031ms | 11812 |
| Jsonifier | 2(Loss) | true | 2009.92 | 5604.61 | 0.394791 | 0.486891 | 626664 | 1.22537 | 1280 | 582.241ms | 11812 |
| Glaze | 3(Loss) | true | 1311.1 | 8591.88 | 0.056497 | 0.585768 | 3770.05 | 1.88082 | 160 | 880.321ms | 11812 |
| simdjson (ondemand) | 4(Loss) | true | 1182.45 | 9526.67 | 0.150425 | 0.105079 | 6160.92 | 2.08867 | 30 | 989.837ms | 11812 |

----
### Google Maps Response Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 2405.72 | 4682.5 | 0.24847 | 0.106895 | 10829.1 | 1.02078 | 80 | 509.945ms | 11812 |
| Jsonifier | 2(Loss) | true | 2145.68 | 5250 | 0.215672 | 0.316456 | 5128.21 | 1.14922 | 40 | 576.495ms | 11812 |
| Glaze | 3(Loss) | true | 1434.4 | 7853.33 | 0.158422 | 0.0848176 | 4643.68 | 1.72121 | 30 | 841.557ms | 11812 |
| simdjson (ondemand) | 4(Loss) | true | 1229.78 | 9160 | 0.206739 | 0.218818 | 10758.6 | 2.00633 | 30 | 986.001ms | 11812 |

----
### Google Maps Response Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 4062.4 | 5960 | 0.144684 | 0.111982 | 2974.36 | 0.605937 | 40 | 608.804ms | 25388 |
| Jsonifier | 2(Loss) | true | 3413.43 | 7093.12 | 0.0532133 | 0.342466 | 2279.48 | 0.72196 | 160 | 730.881ms | 25388 |
| Glaze | 3(Loss) | true | 2274.08 | 10646.9 | 0.289701 | 0.244484 | 1.21774e+06 | 1.08577 | 1280 | 1091.4ms | 25388 |
| simdjson (ondemand) | 4(Loss) | true | 2184.94 | 11081.2 | 0.335494 | 0.328864 | 884562 | 1.13036 | 640 | 1093.65ms | 25388 |

----
### Google Maps Response Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 4264.86 | 5677.07 | 0.400292 | 0.326522 | 1.32203e+06 | 0.577511 | 2560 | 610.802ms | 25388 |
| Jsonifier | 2(Loss) | true | 3496.42 | 6924.77 | 0.327572 | 0.019183 | 1.31724e+06 | 0.705044 | 2560 | 724.42ms | 25388 |
| simdjson (ondemand) | 3(Loss) | true | 2442.56 | 9912.5 | 0.114033 | 0.025227 | 10221.5 | 1.01075 | 80 | 1071.09ms | 25388 |
| Glaze | 4(Loss) | true | 2426.04 | 9980 | 0.074427 | 0.332889 | 1655.17 | 1.01717 | 30 | 1079.23ms | 25388 |

----
### Instruments Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1553.1 | 66509.1 | 0.239184 | 0.347964 | 1.61959e+07 | 1.5933 | 640 | 6862.15ms | 108313 |
| Jsonifier (two-stage) | 2(Loss) | true | 1170.68 | 88235 | 0.405148 | 0.750823 | 2.04469e+07 | 2.11418 | 160 | 9496.09ms | 108313 |
| Glaze | 3(Loss) | true | 944.31 | 109387 | 0.178724 | 0.135919 | 9.78447e+07 | 2.62081 | 2560 | 5655.66ms | 108313 |
| simdjson (ondemand) | 4(Loss) | true | 785.151 | 131561 | 0.208017 | 0.160949 | 4.79326e+07 | 3.1526 | 640 | 6777.29ms | 108313 |

----
### Instruments Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1830.4 | 56433.1 | 0.353798 | 0.573637 | 1.27565e+07 | 1.35192 | 320 | 6083.12ms | 108313 |
| Jsonifier (two-stage) | 2(Loss) | true | 1287.8 | 80210.6 | 0.249036 | 0.441408 | 5.10738e+07 | 1.92181 | 1280 | 8712.75ms | 108313 |
| Glaze | 3(Loss) | true | 1078.12 | 95810.8 | 0.182997 | 0.172348 | 1.96742e+07 | 2.29579 | 640 | 5142.81ms | 108313 |
| simdjson (ondemand) | 4(Loss) | true | 889.125 | 116176 | 0.0921555 | 0.439533 | 2.93439e+07 | 2.78389 | 2560 | 6223.77ms | 108313 |

----
### Instruments Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 14367.9 | 7189.3 | 0.218637 | 0.0728609 | 632500 | 0.171545 | 2560 | 733.618ms | 108313 |
| Glaze | 2(Loss) | true | 2917.93 | 35400.2 | 0.278251 | 0.54274 | 6.20962e+06 | 0.8476 | 640 | 3634.33ms | 108313 |

----
### Instruments Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 15190.5 | 6800 | 0.122126 | 0.195695 | 2068.97 | 0.162213 | 30 | 712.642ms | 108313 |
| Glaze | 2(Loss) | true | 3059.78 | 33759.1 | 0.1977 | 0.00370285 | 2.85084e+06 | 0.808083 | 640 | 3428.38ms | 108313 |

----
### Instruments Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2004.94 | 87368.3 | 0.0956452 | 0.286068 | 3.41462e+07 | 1.23441 | 4890 | 8918.27ms | 183677 |
| Jsonifier (two-stage) | 2(Loss) | true | 1905.1 | 91946.9 | 0.275358 | 0.135452 | 2.05126e+07 | 1.29917 | 320 | 9721.14ms | 183677 |
| Glaze | 3(Loss) | true | 1367.91 | 128055 | 0.36401 | 0.35212 | 3.47648e+07 | 1.80948 | 160 | 6714.75ms | 183677 |
| simdjson (ondemand) | 4(Loss) | true | 1314.16 | 133293 | 0.586956 | 0.985378 | 9.79369e+07 | 1.88352 | 160 | 6861.95ms | 183677 |

----
### Instruments Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2281.95 | 76762.3 | 0.276405 | 0.417179 | 5.76233e+07 | 1.08455 | 1280 | 8093.35ms | 183677 |
| Jsonifier (two-stage) | 2(Loss) | true | 2155 | 81284.4 | 0.396648 | 0.193368 | 1.6632e+07 | 1.1485 | 160 | 8827.36ms | 183677 |
| Glaze | 3(Loss) | true | 1477.56 | 118552 | 0.165515 | 0.101251 | 4.92839e+07 | 1.67523 | 1280 | 6278.69ms | 183677 |
| simdjson (ondemand) | 4(Loss) | true | 1454.11 | 120464 | 0.216287 | 0.050676 | 8.68933e+07 | 1.70222 | 1280 | 6407.2ms | 183677 |

----
### Instruments Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 12860.2 | 15866.9 | 0.233122 | 0.163203 | 1.7513e+06 | 0.192109 | 1280 | 1653.09ms | 213963 |
| Glaze | 2(Loss) | true | 3358.29 | 60760.5 | 0.231155 | 0.14457 | 1.2625e+07 | 0.736807 | 640 | 5980.9ms | 213963 |

----
### Instruments Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 12746.7 | 16008.2 | 0.323327 | 0.256874 | 3.42909e+06 | 0.193894 | 1280 | 1625.07ms | 213963 |
| Glaze | 2(Loss) | true | 3778.66 | 54000.9 | 0.28679 | 0.196563 | 7.67501e+06 | 0.654863 | 320 | 5485.2ms | 213963 |

----
### Instruments Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 5371.29 | 19231 | 0.727574 | 0.0896996 | 2.50593e+07 | 0.460209 | 1280 | 2046.59ms | 108313 |
| Jsonifier (two-stage) | 2(Loss) | true | 4666.71 | 22134.5 | 0.222249 | 1.23578 | 6.19527e+06 | 0.529714 | 2560 | 2241.34ms | 108313 |
| simdjson (ondemand) | 3(Loss) | true | 3433.49 | 30084.7 | 0.45606 | 0.23317 | 6.024e+06 | 0.720406 | 320 | 3088.65ms | 108313 |
| Glaze | 4(Loss) | true | 3113.19 | 33179.9 | 0.206274 | 0.170054 | 5.99584e+06 | 0.79463 | 1280 | 3424.47ms | 108313 |

----
### Instruments Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 5858.91 | 17630.5 | 0.293678 | 0.946336 | 3.43147e+06 | 0.42189 | 1280 | 1858.35ms | 108313 |
| Jsonifier (two-stage) | 2(Loss) | true | 5179.92 | 19941.5 | 0.13201 | 0.307436 | 3.38873e+06 | 0.477262 | 4890 | 2102.93ms | 108313 |
| simdjson (ondemand) | 3(Loss) | true | 3889.04 | 26560.6 | 0.354324 | 0.916298 | 2.83418e+06 | 0.635985 | 320 | 2730.22ms | 108313 |
| Glaze | 4(Loss) | true | 3438.25 | 30043 | 0.127197 | 0.185339 | 7.14085e+06 | 0.719408 | 4890 | 3183.73ms | 108313 |

----
### Instruments Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7095.86 | 24685.9 | 0.279338 | 0.0411249 | 6.08651e+06 | 0.348514 | 1280 | 2537.07ms | 183677 |
| Jsonifier (two-stage) | 2(Loss) | true | 6975.79 | 25110.9 | 0.201265 | 0.220718 | 3.2694e+06 | 0.354526 | 1280 | 2623.07ms | 183677 |
| simdjson (ondemand) | 3(Loss) | true | 5213.46 | 33599.2 | 0.266944 | 0.504798 | 5.14847e+06 | 0.474478 | 640 | 3505.64ms | 183677 |
| Glaze | 4(Loss) | true | 4044.4 | 43311.2 | 0.733944 | 0.414421 | 1.61677e+07 | 0.611766 | 160 | 4465.16ms | 183677 |

----
### Instruments Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) STATISTICAL TIE | 1(Tie) | true | 7648.69 | 22901.7 | 0.231474 | 0.0886156 | 3.59707e+06 | 0.323286 | 1280 | 2436.57ms | 183677 |
| Jsonifier STATISTICAL TIE | 1(Tie) | true | 7621.85 | 22982.3 | 0.31437 | 0.551041 | 3.3408e+06 | 0.324438 | 640 | 2385.48ms | 183677 |
| simdjson (ondemand) | 3(Loss) | true | 5795.76 | 30223.5 | 0.116294 | 0.155174 | 6.04108e+06 | 0.426781 | 4890 | 3148.13ms | 183677 |
| Glaze | 4(Loss) | true | 4391.84 | 39884.8 | 0.330064 | 0.377502 | 2.21831e+07 | 0.563319 | 1280 | 4049.06ms | 183677 |

----
### Marine IK Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 624.033 | 2.8031e+06 | 0.136308 | 0.106732 | 1.16792e+09 | 3.96735 | 80 | 8815.99ms | 1834197 |
| Jsonifier (two-stage) | 2(Loss) | true | 553.04 | 3.16293e+06 | 0.679302 | 1.95941 | 3.69313e+10 | 4.47641 | 80 | 9758.29ms | 1834197 |
| simdjson (ondemand) | 3(Loss) | true | 204.636 | 8.54797e+06 | 0.359085 | 0.287795 | 3.76861e+10 | 12.0982 | 40 | 5982.41ms | 1834197 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 182.562 | 9.58156e+06 | 0.369858 | 3.51823 | 5.02346e+10 | 13.561 | 40 | 6693.06ms | 1834197 |

----
### Marine IK Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 702.666 | 2.48941e+06 | 0.318985 | 0.412737 | 5.04459e+09 | 3.52332 | 80 | 8825.63ms | 1834197 |
| Jsonifier (two-stage) | 2(Loss) | true | 644.331 | 2.71479e+06 | 0.378341 | 0.0965378 | 3.16491e+09 | 3.84232 | 30 | 9672.3ms | 1834197 |
| simdjson (ondemand) | 3(Loss) | true | 221.977 | 7.88021e+06 | 1.54036 | 2.20932 | 5.89356e+11 | 11.1531 | 40 | 6007.69ms | 1834197 |
| Glaze | 4(Loss) | true | 197.955 | 8.83649e+06 | 0.242792 | 2.32815 | 1.38085e+10 | 12.5066 | 30 | 6518.84ms | 1834197 |

----
### Marine IK Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 1121.41 | 1.63473e+06 | 0.878787 | 5.48727 | 6.19129e+09 | 2.20754 | 30 | 5196.4ms | 1922245 |
| Glaze | 2(Loss) | true | 442.704 | 3.9499e+06 | 0.447033 | 0.39624 | 1.24713e+10 | 5.59199 | 40 | 6097.11ms | 1833577 |

----
### Marine IK Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1588.3 | 1.15418e+06 | 0.160048 | 0.348643 | 2.72987e+08 | 1.55873 | 80 | 7320.03ms | 1922245 |
| Glaze | 2(Loss) | true | 543.379 | 3.21807e+06 | 0.296542 | 1.11668 | 7.28542e+09 | 4.55609 | 80 | 10063.6ms | 1833577 |

----
### Marine IK Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 1962.53 | 3.57256e+06 | 0.418999 | 1.43775 | 1.79256e+10 | 1.26147 | 80 | 5705.18ms | 7351818 |
| Jsonifier | 2(Loss) | true | 1655.29 | 4.23565e+06 | 0.256937 | 1.30287 | 3.55315e+09 | 1.49561 | 30 | 6802.93ms | 7351818 |
| simdjson (ondemand) | 3(Loss) | true | 784.511 | 8.93708e+06 | 0.370088 | 1.38308 | 4.37584e+10 | 3.15575 | 40 | 6411.55ms | 7351818 |
| Glaze | 4(Loss) | true | 640.456 | 1.09473e+07 | 0.250125 | 1.64917 | 2.99906e+10 | 3.86562 | 40 | 7700.23ms | 7351818 |

----
### Marine IK Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 2319.88 | 3.02225e+06 | 0.166515 | 2.27616 | 7.59776e+08 | 1.06719 | 30 | 5493.68ms | 7351818 |
| Jsonifier | 2(Loss) | true | 1862.16 | 3.7651e+06 | 0.280938 | 1.29648 | 4.47543e+09 | 1.32948 | 40 | 6643.27ms | 7351818 |
| simdjson (ondemand) | 3(Loss) | true | 850.896 | 8.23984e+06 | 0.351125 | 0.920468 | 2.51121e+10 | 2.90946 | 30 | 6305.35ms | 7351818 |
| Glaze | 4(Loss) | true | 684.885 | 1.02371e+07 | 1.11176 | 1.32301 | 5.18127e+11 | 3.61482 | 40 | 7804.44ms | 7351818 |

----
### Marine IK Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2103.55 | 4.54221e+06 | 0.604748 | 0.210398 | 2.26362e+10 | 1.17681 | 30 | 6819.04ms | 10018896 |
| Glaze | 2(Loss) | true | 970.785 | 9.7552e+06 | 0.36716 | 2.24679 | 5.13147e+10 | 2.55 | 40 | 6889.92ms | 9930228 |

----
### Marine IK Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 4891.68 | 1.95327e+06 | 1.03192 | 3.06849 | 1.62507e+10 | 0.506057 | 40 | 5505.29ms | 10018896 |
| Glaze | 2(Loss) | true | 2346.38 | 4.0361e+06 | 0.379466 | 0.198418 | 1.87655e+10 | 1.05511 | 80 | 6188.77ms | 9930228 |

----
### Marine IK Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 36535.7 | 47877.2 | 0.405724 | 0.910923 | 1.20745e+07 | 0.0677212 | 320 | 4846.03ms | 1834197 |
| Glaze | 2(Loss) | true | 19481 | 89791.5 | 0.0766445 | 0.181095 | 2.31601e+07 | 0.127041 | 4890 | 9106.73ms | 1834197 |
| Jsonifier (two-stage) | 3(Loss) | true | 6685.43 | 261648 | 0.110066 | 0.23102 | 1.06158e+08 | 0.370271 | 1280 | 6868.62ms | 1834197 |
| simdjson (ondemand) | 4(Loss) | true | 4788.15 | 365324 | 0.245569 | 0.03164 | 2.57544e+08 | 0.517004 | 320 | 9524.72ms | 1834197 |

----
### Marine IK Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 36829.7 | 47495 | 1.03623 | 0.348616 | 9.68869e+06 | 0.0671937 | 40 | 4866.87ms | 1834197 |
| Glaze | 2(Loss) | true | 19111.8 | 91525.9 | 0.323651 | 0.247862 | 1.12319e+08 | 0.129499 | 1280 | 9092.99ms | 1834197 |
| Jsonifier (two-stage) | 3(Loss) | true | 6699.34 | 261104 | 0.297365 | 0.16904 | 9.64556e+07 | 0.369502 | 160 | 6831.72ms | 1834197 |
| simdjson (ondemand) | 4(Loss) | true | 4787.22 | 365395 | 0.186373 | 0.85035 | 2.96805e+08 | 0.517113 | 640 | 9518.51ms | 1834197 |

----
### Marine IK Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 33819.7 | 207312 | 0.309693 | 0.280556 | 6.59527e+07 | 0.0731953 | 160 | 5350.97ms | 7351818 |
| Glaze | 2(Loss) | true | 20578.2 | 340712 | 0.347661 | 0.284892 | 8.97982e+08 | 0.120303 | 640 | 8704.01ms | 7351818 |
| Jsonifier (two-stage) | 3(Loss) | true | 13994.6 | 500995 | 0.162449 | 0.126961 | 2.11959e+08 | 0.176898 | 320 | 6431.84ms | 7351818 |
| simdjson (ondemand) | 4(Loss) | true | 9942.49 | 705179 | 0.146758 | 0.559125 | 3.4273e+08 | 0.249 | 320 | 9238.04ms | 7351818 |

----
### Marine IK Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 33593.8 | 208706 | 0.324682 | 0.349192 | 7.34695e+07 | 0.073686 | 160 | 5359.48ms | 7351818 |
| Glaze | 2(Loss) | true | 20739.1 | 338068 | 0.135379 | 0.0187612 | 1.34058e+08 | 0.119368 | 640 | 8750.89ms | 7351818 |
| Jsonifier (two-stage) | 3(Loss) | true | 14044.3 | 499223 | 0.152111 | 0.0547739 | 3.69053e+08 | 0.176271 | 640 | 6481.55ms | 7351818 |
| simdjson (ondemand) | 4(Loss) | true | 9972.58 | 703052 | 0.132386 | 0.164192 | 2.7721e+08 | 0.24825 | 320 | 9153.22ms | 7351818 |

----
### Mesh Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1102.1 | 562958 | 0.22648 | 0.191808 | 2.60094e+08 | 2.24631 | 160 | 7281.48ms | 650573 |
| Jsonifier (two-stage) | 2(Loss) | true | 1022.84 | 606579 | 0.257587 | 0.885885 | 1.56244e+09 | 2.42033 | 640 | 7709.53ms | 650573 |
| simdjson (ondemand) | 3(Loss) | true | 559.852 | 1.10821e+06 | 0.273329 | 1.05393 | 3.67009e+08 | 4.42209 | 40 | 7170.55ms | 650573 |
| Glaze | 4(Loss) | true | 439.815 | 1.41067e+06 | 0.317559 | 0.309942 | 3.21086e+09 | 5.62901 | 160 | 8977.96ms | 650573 |

----
### Mesh Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1184.13 | 523960 | 0.19797 | 0.212707 | 3.44306e+08 | 2.09069 | 320 | 7230.54ms | 650573 |
| Jsonifier (two-stage) | 2(Loss) | true | 1117.06 | 555417 | 0.225182 | 0.588248 | 5.00562e+08 | 2.21618 | 320 | 7723.19ms | 650573 |
| simdjson (ondemand) | 3(Loss) | true | 618.238 | 1.00355e+06 | 0.191374 | 0.296827 | 2.95076e+08 | 4.00446 | 80 | 6636.21ms | 650573 |
| Glaze | 4(Loss) | true | 474.154 | 1.30851e+06 | 0.174271 | 0.111961 | 2.07999e+08 | 5.22135 | 40 | 8606.08ms | 650573 |

----
### Mesh Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1118.84 | 560670 | 0.426105 | 0.0273557 | 1.71226e+08 | 2.21255 | 30 | 7372.96ms | 657773 |
| Glaze | 2(Loss) | true | 715.609 | 856500 | 0.314819 | 1.09243 | 2.90828e+08 | 3.45926 | 40 | 5569.48ms | 642692 |

----
### Mesh Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1457.08 | 430521 | 0.233245 | 0.119329 | 1.61337e+08 | 1.69904 | 160 | 5543.76ms | 657773 |
| Glaze | 2(Loss) | true | 860.557 | 712235 | 0.083095 | 0.138005 | 2.24169e+08 | 2.87686 | 640 | 9159.65ms | 642692 |

----
### Mesh Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 1620.13 | 627588 | 0.242752 | 0.196002 | 1.85679e+08 | 1.52806 | 80 | 8087.2ms | 1066167 |
| Jsonifier | 2(Loss) | true | 1311.94 | 775015 | 0.101263 | 0.390443 | 3.94189e+08 | 1.88704 | 640 | 9929.23ms | 1066167 |
| simdjson (ondemand) | 3(Loss) | true | 867.465 | 1.17212e+06 | 0.192115 | 0.0444903 | 4.05657e+08 | 2.85397 | 80 | 7416.87ms | 1066167 |
| Glaze | 4(Loss) | true | 685.784 | 1.48265e+06 | 0.315158 | 0.112285 | 6.55016e+08 | 3.6101 | 30 | 9502.33ms | 1066167 |

----
### Mesh Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 1741.12 | 583978 | 0.310762 | 0.76342 | 1.31737e+08 | 1.42186 | 40 | 8131.26ms | 1066167 |
| Jsonifier | 2(Loss) | true | 1375.32 | 739301 | 0.262512 | 0.385193 | 3.01323e+08 | 1.80007 | 80 | 9962.23ms | 1066167 |
| simdjson (ondemand) | 3(Loss) | true | 968.474 | 1.04987e+06 | 0.175697 | 0.0463531 | 5.44406e+08 | 2.55632 | 160 | 6943.79ms | 1066167 |
| Glaze | 4(Loss) | true | 734.206 | 1.38486e+06 | 0.200862 | 0.00451328 | 6.19013e+08 | 3.37205 | 80 | 9101.81ms | 1066167 |

----
### Mesh Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1547.68 | 764725 | 0.304734 | 0.244153 | 2.17227e+08 | 1.59945 | 40 | 9866.9ms | 1241040 |
| Glaze | 2(Loss) | true | 1096.65 | 1.06614e+06 | 0.286277 | 1.4823 | 1.49045e+09 | 2.25733 | 160 | 6680.16ms | 1225970 |

----
### Mesh Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2300.36 | 514506 | 0.199227 | 1.02422 | 8.40558e+07 | 1.07621 | 80 | 6551.94ms | 1241040 |
| Glaze | 2(Loss) | true | 1464.6 | 798288 | 0.112356 | 0.0441766 | 2.57432e+08 | 1.69037 | 320 | 10031.5ms | 1225970 |

----
### Mesh Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3350.59 | 185172 | 0.160552 | 0.0264043 | 5.65667e+07 | 0.738796 | 640 | 9677.74ms | 650573 |
| Jsonifier (two-stage) | 2(Loss) | true | 2657.35 | 233479 | 0.2096 | 0.378873 | 7.66352e+07 | 0.931471 | 320 | 6037.28ms | 650573 |
| simdjson (ondemand) | 3(Loss) | true | 1989.7 | 311823 | 0.127536 | 0.274939 | 1.01219e+08 | 1.24411 | 640 | 8217.76ms | 650573 |
| Glaze | 4(Loss) | true | 1809.68 | 342842 | 0.210423 | 0.110779 | 8.3271e+07 | 1.36789 | 160 | 9011.25ms | 650573 |

----
### Mesh Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3311.05 | 187383 | 0.115824 | 0.00170943 | 6.02926e+07 | 0.747617 | 1280 | 9693.88ms | 650573 |
| Jsonifier (two-stage) | 2(Loss) | true | 2661.82 | 233086 | 0.223937 | 0.387079 | 4.35916e+07 | 0.929964 | 160 | 6106.64ms | 650573 |
| simdjson (ondemand) | 3(Loss) | true | 2077.3 | 298673 | 0.10635 | 0.225145 | 1.29145e+08 | 1.19168 | 1280 | 7791.92ms | 650573 |
| Glaze | 4(Loss) | true | 1893.21 | 327715 | 0.180759 | 0.0274553 | 1.1229e+08 | 1.30762 | 320 | 8463.76ms | 650573 |

----
### Mesh Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 4037.19 | 251852 | 0.370418 | 0.164055 | 6.96251e+07 | 0.613148 | 80 | 6600.03ms | 1066167 |
| Jsonifier | 2(Loss) | true | 3548.2 | 286561 | 0.242755 | 0.0943096 | 7.74267e+07 | 0.697691 | 160 | 7399.49ms | 1066167 |
| simdjson (ondemand) | 3(Loss) | true | 2941.63 | 345650 | 0.279773 | 0.373258 | 7.48124e+07 | 0.841504 | 80 | 9121.08ms | 1066167 |
| Glaze | 4(Loss) | true | 2545.64 | 399419 | 0.269972 | 0.233224 | 1.86044e+08 | 0.972477 | 160 | 5147.85ms | 1066167 |

----
### Mesh Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 3986.55 | 255052 | 0.156805 | 0.100369 | 1.02366e+08 | 0.620937 | 640 | 6606.76ms | 1066167 |
| Jsonifier | 2(Loss) | true | 3552.01 | 286254 | 0.0980628 | 0.219139 | 1.0086e+08 | 0.69694 | 1280 | 7413.31ms | 1066167 |
| simdjson (ondemand) | 3(Loss) | true | 2967.91 | 342590 | 0.594029 | 0.379927 | 1.65662e+08 | 0.83408 | 40 | 8647.56ms | 1066167 |
| Glaze | 4(Loss) | true | 2625.01 | 387341 | 0.254511 | 0.242414 | 7.77483e+07 | 0.943094 | 80 | 5045.57ms | 1066167 |

----
### Semantic Scholar Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 416.45 | 1.96674e+07 | 1.6032 | 3.30483 | 2.98255e+12 | 5.94472 | 30 | 5788.08ms | 8588350 |
| simdjson (ondemand) STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 411.918 | 1.98838e+07 | 0.749747 | 4.9505 | 6.66728e+11 | 6.01015 | 30 | 6215.74ms | 8588350 |
| Jsonifier STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 400.167 | 2.04677e+07 | 2.30427 | 3.01495 | 6.67305e+12 | 6.18654 | 30 | 6091.17ms | 8588350 |
| Glaze | 4(Loss) | true | 394.907 | 2.07403e+07 | 1.7679 | 1.94808 | 4.03338e+12 | 6.26896 | 30 | 6080.7ms | 8588350 |

----
### Semantic Scholar Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 903.655 | 9.06373e+06 | 2.45204 | 10.5988 | 1.97574e+12 | 2.73959 | 40 | 11409.8ms | 8588350 |
| Jsonifier (two-stage) STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 885.697 | 9.2475e+06 | 0.952371 | 16.6051 | 2.32692e+11 | 2.79512 | 30 | 5311.5ms | 8588350 |
| Glaze STATISTICAL TIE | 3(Tie) | true | 804.94 | 1.01753e+07 | 1.78513 | 0.328041 | 9.89813e+11 | 3.0756 | 30 | 5290.65ms | 8588350 |
| simdjson (ondemand) STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 784.578 | 1.04394e+07 | 0.988163 | 4.6686 | 3.19246e+11 | 3.15543 | 30 | 5051.06ms | 8588350 |

----
### Semantic Scholar Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 2341.9 | 3.49746e+06 | 2.28438 | 11.7345 | 2.5533e+11 | 1.05705 | 40 | 5960.25ms | 8588566 |
| Glaze | 2(Loss) | true | 882.712 | 9.27901e+06 | 1.78088 | 0.628053 | 1.09228e+12 | 2.80453 | 40 | 6541.51ms | 8588562 |

----
### Semantic Scholar Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 3017.46 | 2.71443e+06 | 4.23674 | 9.68944 | 3.96773e+11 | 0.820441 | 30 | 6659.03ms | 8588566 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 1718.04 | 4.76747e+06 | 1.65983 | 8.12775 | 5.00947e+11 | 1.44094 | 80 | 7251.87ms | 8588562 |

----
### Semantic Scholar Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 600.645 | 1.64775e+07 | 2.50197 | 8.05995 | 5.09883e+12 | 4.1217 | 30 | 5443.53ms | 10377903 |
| Jsonifier (two-stage) STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 545.605 | 1.81398e+07 | 1.66963 | 4.87372 | 2.75186e+12 | 4.53752 | 30 | 5916.52ms | 10377903 |
| Glaze STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 537.581 | 1.84105e+07 | 1.58839 | 6.10505 | 2.56547e+12 | 4.60527 | 30 | 5413.54ms | 10377903 |
| simdjson (ondemand) STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 490.135 | 2.01927e+07 | 5.41504 | 21.0901 | 3.58685e+13 | 5.05107 | 30 | 5199.76ms | 10377903 |

----
### Semantic Scholar Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) DID NOT CONVERGE | -(Win) | false | 1062.61 | 9.31403e+06 | 1.77789 | 4.0355 | 8.2263e+11 | 2.32984 | 30 | 10377.1ms | 10377903 |
| simdjson (ondemand) STATISTICAL TIE | 2(Tie) | true | 996.242 | 9.93447e+06 | 1.25351 | 1.06479 | 4.6523e+11 | 2.48505 | 30 | 10806.3ms | 10377903 |
| Jsonifier STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 967.996 | 1.02244e+07 | 5.00593 | 3.78965 | 1.04786e+13 | 2.55757 | 40 | 11165.1ms | 10377903 |
| Glaze STATISTICAL TIE | 2(Tie) | true | 960.249 | 1.03068e+07 | 2.25924 | 2.27833 | 1.62666e+12 | 2.57816 | 30 | 10620.3ms | 10377903 |

----
### Semantic Scholar Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 1373.04 | 7.69484e+06 | 3.23999 | 5.9506 | 2.48626e+12 | 1.80292 | 40 | 6077.78ms | 11078530 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 973.144 | 1.08569e+07 | 1.02576 | 5.25635 | 4.96095e+11 | 2.54389 | 40 | 7430.47ms | 11078526 |

----
### Semantic Scholar Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3451.26 | 3.06129e+06 | 3.99754 | 0.611963 | 4.49278e+11 | 0.717272 | 30 | 9058.8ms | 11078530 |
| Glaze | 2(Loss) | true | 1527.9 | 6.91491e+06 | 1.47334 | 2.00541 | 3.11385e+11 | 1.6203 | 30 | 10226.7ms | 11078526 |

----
### Semantic Scholar Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 5280.12 | 1.55119e+06 | 0.126144 | 0.42708 | 1.14864e+08 | 0.468877 | 30 | 9777.73ms | 8588350 |
| Jsonifier (two-stage) | 2(Loss) | true | 4784.03 | 1.71205e+06 | 0.301581 | 0.54101 | 4.26538e+09 | 0.517482 | 160 | 5290.74ms | 8588350 |
| simdjson (ondemand) | 3(Loss) | true | 3703.42 | 2.2116e+06 | 0.555051 | 0.897254 | 4.52064e+09 | 0.668505 | 30 | 6768.66ms | 8588350 |
| Glaze | 4(Loss) | true | 3108.03 | 2.63526e+06 | 0.116286 | 0.267071 | 1.50253e+09 | 0.796563 | 160 | 8343.94ms | 8588350 |

----
### Semantic Scholar Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 6040.84 | 1.35585e+06 | 0.294589 | 0.962262 | 6.38142e+08 | 0.409831 | 40 | 9265.83ms | 8588350 |
| Jsonifier (two-stage) | 2(Loss) | true | 5720.18 | 1.43186e+06 | 0.119367 | 0.349628 | 4.67399e+08 | 0.432807 | 160 | 10107.1ms | 8588350 |
| simdjson (ondemand) | 3(Loss) | true | 4246.97 | 1.92855e+06 | 0.17252 | 0.301904 | 3.32094e+08 | 0.582947 | 30 | 6437.04ms | 8588350 |
| Glaze | 4(Loss) | true | 3365.4 | 2.43374e+06 | 0.280664 | 0.00986041 | 1.39972e+09 | 0.735661 | 30 | 8111.78ms | 8588350 |

----
### Semantic Scholar Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 6119.73 | 1.61725e+06 | 0.155236 | 1.24893 | 5.0423e+08 | 0.404539 | 80 | 5231.2ms | 10377903 |
| Jsonifier | 2(Loss) | true | 5634.48 | 1.75653e+06 | 0.211277 | 1.3053 | 2.20361e+09 | 0.439384 | 160 | 5388.03ms | 10377903 |
| simdjson (ondemand) | 3(Loss) | true | 4102.9 | 2.41223e+06 | 1.05183 | 0.34906 | 2.57507e+10 | 0.603356 | 40 | 7478.55ms | 10377903 |
| Glaze | 4(Loss) | true | 3340.14 | 2.96309e+06 | 0.473022 | 0.35494 | 7.85799e+09 | 0.741206 | 40 | 9489.24ms | 10377903 |

----
### Semantic Scholar Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 6718.83 | 1.47304e+06 | 0.172568 | 2.30166 | 2.58472e+08 | 0.368475 | 40 | 10073.3ms | 10377903 |
| Jsonifier (two-stage) | 2(Loss) | true | 6411.31 | 1.5437e+06 | 0.316751 | 0.0471087 | 3.82544e+09 | 0.386141 | 160 | 5290.13ms | 10377903 |
| simdjson (ondemand) | 3(Loss) | true | 4660.17 | 2.12377e+06 | 0.842255 | 1.136 | 2.55973e+10 | 0.531263 | 80 | 7005.85ms | 10377903 |
| Glaze | 4(Loss) | true | 3470.29 | 2.85196e+06 | 0.202292 | 0.187121 | 9.98544e+08 | 0.713418 | 30 | 9262.54ms | 10377903 |

----
### Twitter Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1279.94 | 347889 | 0.212791 | 0.302519 | 8.7682e+07 | 1.93404 | 160 | 8941.14ms | 466906 |
| Jsonifier (two-stage) | 2(Loss) | true | 1094.9 | 406683 | 0.411742 | 0.498353 | 8.41173e+07 | 2.26096 | 30 | 5281.93ms | 466906 |
| simdjson (ondemand) | 3(Loss) | true | 1060.06 | 420046 | 0.229985 | 0.125441 | 1.49318e+08 | 2.33521 | 160 | 5461.41ms | 466906 |
| Glaze | 4(Loss) | true | 1037.96 | 428990 | 0.517434 | 0.568102 | 1.47817e+08 | 2.38495 | 30 | 5477.66ms | 466906 |

----
### Twitter Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1758.67 | 253190 | 0.193607 | 0.120441 | 7.68924e+07 | 1.40753 | 320 | 7538.74ms | 466906 |
| simdjson (ondemand) STATISTICAL TIE | 2(Tie) | true | 1432.32 | 310878 | 0.109371 | 0.907789 | 1.47976e+08 | 1.72828 | 1280 | 8991.61ms | 466906 |
| Jsonifier (two-stage) STATISTICAL TIE | 2(Tie) | true | 1428.99 | 311603 | 0.107926 | 0.137981 | 1.44765e+08 | 1.73229 | 1280 | 9036.08ms | 466906 |
| Glaze | 4(Loss) | true | 1365.04 | 326200 | 0.179406 | 0.404711 | 2.19189e+08 | 1.81351 | 640 | 9532.87ms | 466906 |

----
### Twitter Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 11955.4 | 37966.6 | 0.292845 | 0.0542946 | 7.91149e+06 | 0.206918 | 640 | 3790.61ms | 475954 |
| Glaze | 2(Loss) | true | 4659.57 | 97413.5 | 0.145955 | 0.343752 | 2.58753e+07 | 0.531015 | 1280 | 5044.5ms | 475954 |

----
### Twitter Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 12392.1 | 36628.5 | 0.209824 | 0.688732 | 7.56063e+06 | 0.199632 | 1280 | 3748.42ms | 475954 |
| Glaze | 2(Loss) | true | 5342.22 | 84965.6 | 0.252501 | 0.173902 | 1.47286e+07 | 0.463255 | 320 | 8599.9ms | 475954 |

----
### Twitter Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1461.82 | 411994 | 0.473807 | 0.264964 | 3.04842e+08 | 1.69342 | 80 | 5153.24ms | 631514 |
| Jsonifier (two-stage) | 2(Loss) | true | 1406.92 | 428070 | 0.101923 | 0.0617614 | 1.2183e+08 | 1.75952 | 640 | 5467.23ms | 631514 |
| simdjson (ondemand) | 3(Loss) | true | 1368.53 | 440077 | 0.204582 | 0.227707 | 1.29692e+08 | 1.80887 | 160 | 5586.34ms | 631514 |
| Glaze | 4(Loss) | true | 1219.37 | 493912 | 0.218854 | 0.209176 | 3.73903e+08 | 2.03016 | 320 | 6288.51ms | 631514 |

----
### Twitter Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1938.13 | 310742 | 0.328483 | 1.24799 | 1.33363e+09 | 1.27724 | 1280 | 8840.79ms | 631514 |
| Jsonifier (two-stage) | 2(Loss) | true | 1853.21 | 324981 | 0.317197 | 0.47583 | 8.50091e+07 | 1.33578 | 80 | 9567.45ms | 631514 |
| simdjson (ondemand) | 3(Loss) | true | 1832.18 | 328712 | 0.361559 | 0.218416 | 9.04004e+08 | 1.35114 | 640 | 9350.99ms | 631514 |
| Glaze | 4(Loss) | true | 1537.29 | 391767 | 0.505641 | 0.231967 | 1.17723e+08 | 1.61042 | 30 | 5458.25ms | 631514 |

----
### Twitter Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 5335.84 | 128036 | 0.185427 | 0.344347 | 3.60738e+07 | 0.463829 | 640 | 6596.36ms | 716365 |
| Glaze | 2(Loss) | true | 2558.08 | 267068 | 0.492524 | 2.22322 | 1.38416e+08 | 0.967382 | 80 | 7119.99ms | 716365 |

----
### Twitter Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 5413.35 | 126202 | 0.616171 | 0.349201 | 2.41879e+07 | 0.457229 | 40 | 6474.87ms | 716365 |
| Glaze | 2(Loss) | true | 5048.5 | 135323 | 0.253197 | 0.132378 | 3.75674e+07 | 0.49028 | 320 | 7163.99ms | 716365 |

----
### Twitter Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 9558.41 | 46584.8 | 0.158292 | 0.437604 | 1.39201e+07 | 0.258828 | 2560 | 4691.71ms | 466906 |
| Jsonifier (two-stage) | 2(Loss) | true | 8749.63 | 50890.9 | 0.119914 | 0.0742017 | 1.82109e+07 | 0.282752 | 4890 | 5108.58ms | 466906 |
| simdjson (ondemand) | 3(Loss) | true | 5561.78 | 80060.1 | 0.13989 | 0.562097 | 3.21104e+07 | 0.444962 | 2560 | 8056.57ms | 466906 |
| Glaze | 4(Loss) | true | 2743.3 | 162314 | 0.206221 | 0.554457 | 7.17067e+07 | 0.902301 | 640 | 8511.9ms | 466906 |

----
### Twitter Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 10065.4 | 44238.1 | 0.386447 | 1.41852 | 9.3524e+06 | 0.245812 | 320 | 4632.58ms | 466906 |
| Jsonifier (two-stage) | 2(Loss) | true | 9537.76 | 46685.6 | 0.329664 | 0.162251 | 3.78992e+06 | 0.259374 | 160 | 4993.55ms | 466906 |
| simdjson (ondemand) | 3(Loss) | true | 5998.87 | 74226.7 | 0.805645 | 0.57597 | 1.07282e+07 | 0.412585 | 30 | 7661.66ms | 466906 |
| Glaze | 4(Loss) | true | 2824.52 | 157647 | 0.216531 | 0.00317154 | 3.72871e+07 | 0.876399 | 320 | 8293.2ms | 466906 |

----
### Twitter Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 11022.8 | 54637.4 | 0.110773 | 0.553589 | 1.79124e+07 | 0.224469 | 4890 | 5475.97ms | 631514 |
| Jsonifier (two-stage) | 2(Loss) | true | 9706.14 | 62049.2 | 0.208418 | 0.475175 | 2.1407e+07 | 0.254901 | 1280 | 6331.45ms | 631514 |
| simdjson (ondemand) | 3(Loss) | true | 6692.48 | 89990.3 | 0.0871133 | 0.381038 | 3.00517e+07 | 0.369774 | 4890 | 9098.87ms | 631514 |
| Glaze | 4(Loss) | true | 3294.29 | 182819 | 0.312359 | 0.148591 | 5.21757e+07 | 0.751361 | 160 | 9372.89ms | 631514 |

----
### Twitter Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 11498.9 | 52375.1 | 0.107212 | 0.0915475 | 1.54187e+07 | 0.215191 | 4890 | 5518.17ms | 631514 |
| Jsonifier (two-stage) | 2(Loss) | true | 10138.5 | 59403.4 | 0.1598 | 0.379948 | 2.30682e+07 | 0.244062 | 2560 | 6182.96ms | 631514 |
| simdjson (ondemand) | 3(Loss) | true | 7014.34 | 85861.1 | 0.157738 | 0.329556 | 4.69575e+07 | 0.352818 | 2560 | 8842.67ms | 631514 |
| Glaze | 4(Loss) | true | 3404.81 | 176885 | 0.330071 | 0.267774 | 4.3632e+08 | 0.72701 | 1280 | 9054.67ms | 631514 |

----
### Update Center Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Glaze STATISTICAL TIE | 1(Tie) | true | 679.103 | 748442 | 0.305598 | 0.232913 | 2.09256e+08 | 3.64547 | 40 | 9608.43ms | 532959 |
| Jsonifier STATISTICAL TIE | 1(Tie) | true | 673.895 | 754227 | 0.34659 | 0.0141405 | 2.05001e+08 | 3.67365 | 30 | 9747.65ms | 532959 |
| Jsonifier (two-stage) | 3(Loss) | true | 623.134 | 815667 | 0.405639 | 0.193332 | 3.28417e+08 | 3.97301 | 30 | 5257.44ms | 532959 |
| simdjson (ondemand) | 4(Loss) | true | 580.701 | 875269 | 0.122015 | 0.0310715 | 3.64974e+08 | 4.26324 | 320 | 5602.81ms | 532959 |

----
### Update Center Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Glaze STATISTICAL TIE | 1(Tie) | true | 870.052 | 584182 | 0.911033 | 0.398576 | 1.13299e+09 | 2.84534 | 40 | 9283.17ms | 532959 |
| Jsonifier STATISTICAL TIE | 1(Tie) | true | 854.794 | 594610 | 0.364909 | 1.03308 | 1.41239e+08 | 2.89611 | 30 | 9563.05ms | 532959 |
| Jsonifier (two-stage) STATISTICAL TIE | 3(Tie) | true | 754.548 | 673608 | 0.968305 | 1.60861 | 1.70176e+09 | 3.28092 | 40 | 5083.2ms | 532959 |
| simdjson (ondemand) STATISTICAL TIE | 3(Tie) | true | 749.759 | 677910 | 0.39775 | 0.552559 | 2.18115e+08 | 3.30194 | 30 | 5232.42ms | 532959 |

----
### Update Center Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2906.16 | 185654 | 0.20907 | 0.228431 | 3.85683e+08 | 0.851199 | 2560 | 9427.33ms | 565748 |
| Glaze | 2(Loss) | true | 1995.42 | 270389 | 0.418182 | 0.553068 | 1.02282e+08 | 1.24008 | 80 | 7087.89ms | 565748 |

----
### Update Center Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 9259.53 | 58268.5 | 0.141832 | 0.197349 | 1.74846e+07 | 0.267153 | 2560 | 5842.07ms | 565748 |
| Glaze | 2(Loss) | true | 3590.71 | 150260 | 0.521787 | 0.265498 | 4.91771e+07 | 0.689223 | 80 | 7739.67ms | 565748 |

----
### Update Center Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Glaze | 1(Win) | true | 834.831 | 805115 | 0.315611 | 0.17201 | 5.16547e+08 | 2.96544 | 80 | 5139.55ms | 704785 |
| Jsonifier (two-stage) STATISTICAL TIE | 2(Tie) | true | 788.644 | 852267 | 0.336516 | 0.0863615 | 2.46764e+08 | 3.1391 | 30 | 5397.98ms | 704785 |
| Jsonifier STATISTICAL TIE | 2(Tie) | true | 788.574 | 852342 | 0.213821 | 0.202499 | 2.65717e+08 | 3.13938 | 80 | 5502.67ms | 704785 |
| simdjson (ondemand) | 4(Loss) | true | 755.832 | 889265 | 0.416081 | 0.106381 | 5.47619e+08 | 3.27542 | 40 | 5649.72ms | 704785 |

----
### Update Center Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Glaze | 1(Win) | true | 1057.58 | 635543 | 0.411997 | 0.0576602 | 2.05683e+08 | 2.34083 | 30 | 5008.9ms | 704785 |
| simdjson (ondemand) | 2(Loss) | true | 981.554 | 684767 | 0.322494 | 0.113778 | 1.46302e+08 | 2.52209 | 30 | 5245.78ms | 704785 |
| Jsonifier STATISTICAL TIE | 3(Tie) | true | 965.356 | 696257 | 0.373426 | 0.181595 | 2.028e+08 | 2.56444 | 30 | 5429.02ms | 704785 |
| Jsonifier (two-stage) STATISTICAL TIE | 3(Tie) | true | 959.64 | 700403 | 0.533453 | 0.238814 | 4.18803e+08 | 2.57967 | 30 | 5322.92ms | 704785 |

----
### Update Center Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4300.66 | 182866 | 0.116793 | 0.197692 | 1.16771e+08 | 0.575514 | 2560 | 9379.53ms | 824646 |
| Glaze | 2(Loss) | true | 2142.53 | 367063 | 0.386906 | 1.3745 | 3.2271e+08 | 1.15514 | 160 | 9580.98ms | 824646 |

----
### Update Center Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4206.24 | 186971 | 0.252845 | 0.605848 | 7.15165e+07 | 0.588477 | 320 | 9392.82ms | 824646 |
| Glaze | 2(Loss) | true | 3932.53 | 199984 | 0.248436 | 0.0297769 | 3.15957e+08 | 0.629417 | 1280 | 5140.35ms | 824646 |

----
### Update Center Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 3473.21 | 146340 | 0.876565 | 0.0978496 | 4.93646e+07 | 0.712637 | 30 | 7600.15ms | 532959 |
| Jsonifier | 2(Loss) | true | 3080.83 | 164978 | 0.150199 | 0.580128 | 3.92975e+07 | 0.80348 | 640 | 8405.41ms | 532959 |
| simdjson (ondemand) | 3(Loss) | true | 3008.16 | 168963 | 0.242424 | 0.00980338 | 5.36893e+07 | 0.822843 | 320 | 8719.76ms | 532959 |
| Glaze | 4(Loss) | true | 2351.73 | 216125 | 0.122633 | 0.113556 | 8.99165e+07 | 1.05263 | 1280 | 5562.84ms | 532959 |

----
### Update Center Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 4102.3 | 123899 | 0.305006 | 0.237532 | 2.28492e+07 | 0.603362 | 160 | 7060.28ms | 532959 |
| Jsonifier | 2(Loss) | true | 3622.38 | 140314 | 0.306753 | 0.029407 | 1.48207e+07 | 0.68331 | 80 | 7945.18ms | 532959 |
| simdjson (ondemand) | 3(Loss) | true | 3445.13 | 147533 | 0.120802 | 0.283578 | 4.06567e+07 | 0.718485 | 1280 | 8378.98ms | 532959 |
| Glaze | 4(Loss) | true | 2583.05 | 196771 | 0.158335 | 0.568994 | 6.21234e+07 | 0.958333 | 640 | 5457.17ms | 532959 |

----
### Update Center Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 4112.55 | 163435 | 0.748892 | 0.312001 | 5.99223e+07 | 0.601843 | 40 | 8469.77ms | 704785 |
| Jsonifier | 2(Loss) | true | 3797.61 | 176989 | 0.134442 | 0.20231 | 3.6236e+07 | 0.651831 | 640 | 9119.43ms | 704785 |
| simdjson (ondemand) | 3(Loss) | true | 3637.11 | 184799 | 0.181551 | 0.195943 | 7.20401e+07 | 0.680575 | 640 | 9587.01ms | 704785 |
| Glaze | 4(Loss) | true | 2671.3 | 251613 | 0.557044 | 0.652803 | 5.89343e+07 | 0.926765 | 30 | 6548.57ms | 704785 |

----
### Update Center Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 4848.91 | 138616 | 0.381397 | 0.168797 | 4.47197e+07 | 0.510417 | 160 | 8073.05ms | 704785 |
| Jsonifier | 2(Loss) | true | 4274.13 | 157257 | 0.189096 | 1.06267 | 2.82963e+07 | 0.579112 | 320 | 8896.74ms | 704785 |
| simdjson (ondemand) | 3(Loss) | true | 4088.75 | 164387 | 0.929349 | 0.321374 | 7.00184e+07 | 0.605353 | 30 | 9246.26ms | 704785 |
| Glaze | 4(Loss) | true | 2909.84 | 230987 | 0.19803 | 0.134297 | 6.69555e+07 | 0.85069 | 320 | 6408.79ms | 704785 |

----
### Apache Builds Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1188.55 | 2111.88 | 0.219655 | 0.206734 | 3443 | 2.0555 | 160 | 226.176ms | 2632 |
| Jsonifier (two-stage) | 2(Loss) | true | 1079.02 | 2326.25 | 0.262657 | 0.269397 | 5973.27 | 2.26907 | 160 | 239.393ms | 2632 |
| Glaze | 3(Loss) | true | 884.412 | 2838.12 | 0.300072 | 0.049524 | 92837.8 | 2.77046 | 1280 | 288.393ms | 2632 |
| simdjson (ondemand) | 4(Loss) | true | 807.421 | 3108.75 | 0.0827478 | 0.282258 | 2117.55 | 3.03755 | 320 | 320.766ms | 2632 |

----
### Apache Builds Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1725.13 | 1455 | 0.54751 | 0.114679 | 2538.46 | 1.40298 | 40 | 180.099ms | 2632 |
| Glaze | 2(Loss) | true | 1459.34 | 1720 | 0.372391 | 0.193424 | 1641.03 | 1.66595 | 40 | 206.617ms | 2632 |
| Jsonifier (two-stage) | 3(Loss) | true | 1319.35 | 1902.5 | 0.329382 | 0 | 6283.02 | 1.84977 | 160 | 222.307ms | 2632 |
| simdjson (ondemand) | 4(Loss) | true | 1232.88 | 2035.94 | 0.274003 | 0.695518 | 9958.37 | 1.98098 | 320 | 232.439ms | 2632 |

----
### Apache Builds Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 9035.13 | 277.812 | 0.867183 | 0.112613 | 1857.27 | 0.246562 | 320 | 31.8354ms | 2632 |
| Glaze | 2(Loss) | true | 3234.89 | 775.938 | 0.535009 | 0.14076 | 44117.9 | 0.737076 | 2560 | 81.4092ms | 2632 |

----
### Apache Builds Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 9898 | 253.594 | 0.391792 | 0.337734 | 2527.13 | 0.222295 | 2560 | 29.0238ms | 2632 |
| Glaze | 2(Loss) | true | 3937.37 | 637.5 | 0.60225 | 0.584795 | 2358.49 | 0.602149 | 160 | 71.4109ms | 2632 |

----
### Apache Builds Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1399.81 | 2295.94 | 0.0845554 | 0.0681013 | 1206.01 | 1.74735 | 320 | 237.713ms | 3370 |
| Jsonifier (two-stage) | 2(Loss) | true | 1240.83 | 2590.1 | 0.321654 | 0.36117 | 339407 | 1.97176 | 4890 | 270.49ms | 3370 |
| Glaze | 3(Loss) | true | 1087.61 | 2955 | 0.189416 | 0.337268 | 2506.33 | 2.25127 | 80 | 305.21ms | 3370 |
| simdjson (ondemand) | 4(Loss) | true | 986.232 | 3258.75 | 0.369006 | 0.423729 | 11568 | 2.4809 | 80 | 331.991ms | 3370 |

----
### Apache Builds Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier STATISTICAL TIE | 1(Tie) | true | 1735.84 | 1851.48 | 0.645721 | 0.0379907 | 182953 | 1.40457 | 1280 | 217.102ms | 3370 |
| Glaze STATISTICAL TIE | 1(Tie) | true | 1720.95 | 1867.5 | 0.36615 | 0.664894 | 3740.51 | 1.41812 | 80 | 221.267ms | 3370 |
| simdjson (ondemand) | 3(Loss) | true | 1569.66 | 2047.5 | 0.274403 | 0.364964 | 2525.32 | 1.55497 | 80 | 241.236ms | 3370 |
| Jsonifier (two-stage) | 4(Loss) | true | 1511.23 | 2126.67 | 0.593645 | 0.156986 | 4781.61 | 1.61293 | 30 | 249.9ms | 3370 |

----
### Apache Builds Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 8483.44 | 409.531 | 0.200494 | 0.0381388 | 862.954 | 0.272142 | 1280 | 45.6396ms | 3643 |
| Glaze | 2(Loss) | true | 3251.32 | 1080 | 0.365313 | 0.699301 | 2490.57 | 0.739985 | 160 | 111.081ms | 3682 |

----
### Apache Builds Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 10275 | 338.125 | 0.401652 | 0.0461894 | 2360.83 | 0.220314 | 1280 | 37.2092ms | 3643 |
| Glaze | 2(Loss) | true | 3696.54 | 949.922 | 0.148096 | 0.107031 | 2533.22 | 0.649354 | 1280 | 112.384ms | 3682 |

----
### Apache Builds Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2160.51 | 1161.8 | 0.11886 | 0.181232 | 2440.87 | 1.11727 | 1280 | 122.885ms | 2632 |
| Jsonifier (two-stage) | 2(Loss) | true | 2121.84 | 1182.97 | 0.149806 | 0.0660851 | 2009.95 | 1.13643 | 640 | 122.179ms | 2632 |
| Glaze | 3(Loss) | true | 1479.63 | 1696.42 | 0.251258 | 1.12088 | 88841.8 | 1.64518 | 4890 | 182.526ms | 2632 |
| simdjson (ondemand) | 4(Loss) | true | 1398.7 | 1794.57 | 0.6081 | 1.10858 | 304867 | 1.74036 | 2560 | 191.111ms | 2632 |

----
### Apache Builds Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2494.48 | 1006.25 | 0.274256 | 0.124069 | 1218.55 | 0.962324 | 160 | 114.659ms | 2632 |
| Jsonifier (two-stage) | 2(Loss) | true | 2454.84 | 1022.5 | 0.653953 | 0.245098 | 1788.46 | 0.979673 | 40 | 124.924ms | 2632 |
| Glaze | 3(Loss) | true | 2209.99 | 1135.78 | 0.21198 | 0.0137552 | 3709.87 | 1.09184 | 640 | 137.139ms | 2632 |
| simdjson (ondemand) | 4(Loss) | true | 2114.79 | 1186.91 | 0.566171 | 0.446281 | 115604 | 1.14239 | 2560 | 128.525ms | 2632 |

----
### Apache Builds Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 2574 | 1248.59 | 0.677002 | 0.212288 | 91460.1 | 0.939032 | 1280 | 129.466ms | 3370 |
| Jsonifier | 2(Loss) | true | 2511.65 | 1279.59 | 0.319682 | 0.136122 | 81825.2 | 0.963138 | 4890 | 131.72ms | 3370 |
| Glaze | 3(Loss) | true | 1835.52 | 1750.94 | 0.159856 | 0.232558 | 2506.96 | 1.3271 | 320 | 184.614ms | 3370 |
| simdjson (ondemand) | 4(Loss) | true | 1772.64 | 1813.05 | 0.306475 | 1.02298 | 79040.3 | 1.37458 | 2560 | 183.815ms | 3370 |

----
### Apache Builds Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 2962.1 | 1085 | 0.307943 | 0.115075 | 1786.16 | 0.814755 | 160 | 120.165ms | 3370 |
| Jsonifier | 2(Loss) | true | 2767.79 | 1161.17 | 0.308492 | 0 | 32849 | 0.869248 | 2560 | 142.694ms | 3370 |
| simdjson (ondemand) STATISTICAL TIE | 3(Tie) | true | 2722.19 | 1180.62 | 0.379217 | 0.369198 | 3207.15 | 0.886499 | 160 | 128.304ms | 3370 |
| Glaze STATISTICAL TIE | 3(Tie) | true | 2697.91 | 1191.25 | 0.29197 | 0.313808 | 1935.53 | 0.896343 | 160 | 133.347ms | 3370 |

----
### Canada Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 242.529 | 19476.2 | 0.566481 | 0.0513182 | 1.94761e+06 | 10.1905 | 160 | 2028.4ms | 4953 |
| Jsonifier | 2(Loss) | true | 238.925 | 19770 | 0.072896 | 0.134703 | 8307.69 | 10.3462 | 40 | 2018.1ms | 4953 |
| simdjson (ondemand) | 3(Loss) | true | 183.793 | 25700.3 | 0.176925 | 0.0103365 | 2.64647e+06 | 13.4553 | 1280 | 2642.76ms | 4953 |
| Glaze | 4(Loss) | true | 179.739 | 26280 | 0.185416 | 0.27827 | 94974.4 | 13.755 | 40 | 2726.9ms | 4953 |

----
### Canada Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 264.685 | 17845.9 | 0.375254 | 0.0367866 | 1.43509e+06 | 9.33881 | 320 | 1972.1ms | 4953 |
| Jsonifier | 2(Loss) | true | 259.62 | 18194.1 | 0.277031 | 0.253559 | 1.62591e+06 | 9.52185 | 640 | 2010.74ms | 4953 |
| Glaze | 3(Loss) | true | 187.745 | 25159.4 | 0.106564 | 0.00127763 | 3.51506e+06 | 13.1727 | 4890 | 2694.91ms | 4953 |
| simdjson (ondemand) | 4(Loss) | true | 181.129 | 26078.4 | 0.309304 | 0.267939 | 2.08201e+06 | 13.654 | 320 | 2720.57ms | 4953 |

----
### Canada Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1382.73 | 3193.33 | 0.145054 | 0.630252 | 643.678 | 1.77019 | 30 | 335.294ms | 4630 |
| Glaze | 2(Loss) | true | 876.528 | 5037.5 | 0.124226 | 0.0991572 | 3132.91 | 2.80356 | 80 | 521.331ms | 4630 |

----
### Canada Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1470.15 | 3003.44 | 0.063064 | 0.155828 | 1148.02 | 1.66763 | 320 | 320.094ms | 4630 |
| Glaze | 2(Loss) | true | 939.471 | 4700 | 0 | 0.0708717 | 0 | 2.61554 | 30 | 476.85ms | 4630 |

----
### Canada Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 559.149 | 20299.8 | 0.249306 | 0.591467 | 1.6392e+06 | 4.42117 | 640 | 2057.92ms | 11902 |
| Jsonifier | 2(Loss) | true | 543.417 | 20887.5 | 0.167246 | 0.456712 | 48814.1 | 4.5501 | 40 | 2132.47ms | 11902 |
| simdjson (ondemand) STATISTICAL TIE | 3(Tie) | true | 403.735 | 28114.1 | 0.257798 | 0.455576 | 3.3619e+06 | 6.12551 | 640 | 2753.59ms | 11902 |
| Glaze STATISTICAL TIE | 3(Tie) | true | 403.13 | 28156.2 | 0.562938 | 1.35325 | 2.00983e+06 | 6.13638 | 80 | 2963.77ms | 11902 |

----
### Canada Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 619.463 | 18323.3 | 0.062381 | 0.181587 | 3919.54 | 3.99028 | 30 | 2038.2ms | 11902 |
| Jsonifier | 2(Loss) | true | 578.505 | 19620.6 | 0.139345 | 0.29572 | 3.65524e+06 | 4.27317 | 4890 | 2113.5ms | 11902 |
| simdjson (ondemand) | 3(Loss) | true | 453.764 | 25014.4 | 0.263833 | 0.127589 | 2.78752e+06 | 5.45003 | 640 | 2770.92ms | 11902 |
| Glaze | 4(Loss) | true | 425.597 | 26669.9 | 0.117553 | 0.0254787 | 2.51623e+06 | 5.81141 | 2560 | 2894.01ms | 11902 |

----
### Canada Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3854.43 | 3660.62 | 0.105848 | 0.0852951 | 2402.12 | 0.637255 | 160 | 382.798ms | 14795 |
| Glaze | 2(Loss) | true | 2387.06 | 5910.88 | 0.180938 | 0.551211 | 559338 | 1.03223 | 4890 | 609.063ms | 14795 |

----
### Canada Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3954.35 | 3568.12 | 0.233977 | 0.349101 | 22303.7 | 0.621179 | 320 | 372.161ms | 14795 |
| Glaze | 2(Loss) | true | 2562.62 | 5505.94 | 0.648936 | 0.381723 | 408523 | 0.96026 | 320 | 550.716ms | 14795 |

----
### Canada Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 19109.2 | 247.188 | 0.798923 | 0.503145 | 2495.99 | 0.113994 | 640 | 28.9683ms | 4953 |
| Glaze | 2(Loss) | true | 11649.6 | 405.469 | 0.156797 | 0.307338 | 517.372 | 0.198501 | 1280 | 45.0762ms | 4953 |
| Jsonifier (two-stage) | 3(Loss) | true | 9565.92 | 493.789 | 0.866285 | 0.0553447 | 46843 | 0.243949 | 2560 | 52.6069ms | 4953 |
| simdjson (ondemand) | 4(Loss) | true | 5631.65 | 838.75 | 0.460636 | 0 | 2388.36 | 0.424432 | 160 | 87.8791ms | 4953 |

----
### Canada Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 22971.7 | 205.625 | 0.888618 | 0.304878 | 534.198 | 0.0925739 | 160 | 25.037ms | 4953 |
| Glaze | 2(Loss) | true | 12344.1 | 382.656 | 0.391426 | 0.285016 | 1435.81 | 0.18618 | 640 | 42.0532ms | 4953 |
| Jsonifier (two-stage) | 3(Loss) | true | 10043.5 | 470.307 | 0.894204 | 0.8194 | 86485.7 | 0.231914 | 4890 | 50.0398ms | 4953 |
| simdjson (ondemand) | 4(Loss) | true | 5963.84 | 792.031 | 0.192325 | 0.3365 | 2970.07 | 0.400904 | 1280 | 87.0285ms | 4953 |

----
### Canada Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 28244.2 | 401.875 | 0.267671 | 0.155763 | 185.142 | 0.081543 | 160 | 45.1999ms | 11902 |
| Glaze | 2(Loss) | true | 16722.8 | 678.75 | 0.678081 | 0.183824 | 1694.62 | 0.141362 | 80 | 84.3121ms | 11902 |
| Jsonifier (two-stage) | 3(Loss) | true | 15223 | 745.625 | 0.760003 | 0.913621 | 5137.97 | 0.156889 | 160 | 82.1031ms | 11902 |
| simdjson (ondemand) | 4(Loss) | true | 9434.29 | 1203.12 | 0.141744 | 0.0519751 | 930.643 | 0.25666 | 320 | 125.446ms | 11902 |

----
### Canada Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 31420.4 | 361.25 | 0.755067 | 0.8726 | 2380.88 | 0.0739387 | 320 | 55.7974ms | 11902 |
| Glaze | 2(Loss) | true | 17042.2 | 666.033 | 0.525199 | 0.243622 | 59833.9 | 0.138371 | 4890 | 69.1724ms | 11902 |
| Jsonifier (two-stage) | 3(Loss) | true | 15936 | 712.266 | 0.365535 | 0.0767207 | 8676.65 | 0.149407 | 1280 | 75.1981ms | 11902 |
| simdjson (ondemand) | 4(Loss) | true | 9629.38 | 1178.75 | 0.418604 | 0.105932 | 1947.78 | 0.251868 | 80 | 138.654ms | 11902 |

----
### CitmCatalog Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 627.985 | 4894.53 | 0.363974 | 0.813755 | 203116 | 3.90015 | 640 | 502.56ms | 3223 |
| Jsonifier (two-stage) | 2(Loss) | true | 539.244 | 5700 | 0.22649 | 0.34965 | 6666.67 | 4.54032 | 40 | 593.009ms | 3223 |
| Glaze | 3(Loss) | true | 461.515 | 6660 | 0.22036 | 0.0500751 | 8615.38 | 5.32039 | 40 | 671.803ms | 3223 |
| simdjson (ondemand) | 4(Loss) | true | 425.968 | 7215.78 | 0.484551 | 0.0411255 | 782395 | 5.77372 | 640 | 742.586ms | 3223 |

----
### CitmCatalog Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 812.944 | 3780.94 | 0.0737502 | 0.406639 | 2488.15 | 3.02015 | 320 | 462.524ms | 3223 |
| Jsonifier (two-stage) | 2(Loss) | true | 664.582 | 4625 | 0.168728 | 0.25289 | 2435.9 | 3.69711 | 40 | 555.677ms | 3223 |
| Glaze | 3(Loss) | true | 564.887 | 5441.25 | 0.0883363 | 0.507966 | 3696.54 | 4.3541 | 160 | 620.721ms | 3223 |
| simdjson (ondemand) | 4(Loss) | true | 495.071 | 6208.59 | 0.246219 | 0.0892621 | 598230 | 4.97822 | 2560 | 699.437ms | 3223 |

----
### CitmCatalog Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7081.22 | 434.062 | 0.431918 | 0.215517 | 2249.51 | 0.326625 | 640 | 46.9687ms | 3223 |
| Glaze | 2(Loss) | true | 2513.63 | 1222.81 | 0.248619 | 0.0767263 | 2957.58 | 0.962244 | 320 | 133.827ms | 3223 |

----
### CitmCatalog Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7881.26 | 390 | 1.42843 | 0 | 931.034 | 0.285831 | 30 | 41.6305ms | 3223 |
| Glaze | 2(Loss) | true | 2920.37 | 1052.5 | 0.759752 | 0.238095 | 2557.69 | 0.83171 | 40 | 110.958ms | 3223 |

----
### CitmCatalog Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 991.719 | 5615 | 0.228679 | 0 | 13189.9 | 2.47343 | 80 | 572.381ms | 5839 |
| Jsonifier (two-stage) | 2(Loss) | true | 923.62 | 6029 | 0.220366 | 1.17957 | 863152 | 2.65734 | 4890 | 596.917ms | 5839 |
| Glaze | 3(Loss) | true | 771.617 | 7216.67 | 0.305062 | 0.65086 | 14540.2 | 3.18628 | 30 | 761.197ms | 5839 |
| simdjson (ondemand) | 4(Loss) | true | 761.29 | 7314.56 | 0.152904 | 0.341743 | 611680 | 3.23107 | 4890 | 770.532ms | 5839 |

----
### CitmCatalog Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1245.4 | 4471.25 | 0.149891 | 0.0837989 | 3593.35 | 1.97637 | 80 | 530.439ms | 5839 |
| Jsonifier (two-stage) | 2(Loss) | true | 1149.73 | 4843.33 | 0.18999 | 0.137457 | 2540.23 | 2.13511 | 30 | 567.441ms | 5839 |
| simdjson (ondemand) | 3(Loss) | true | 921.938 | 6040 | 0.165563 | 0.548847 | 4000 | 2.67568 | 40 | 721.29ms | 5839 |
| Glaze | 4(Loss) | true | 909.503 | 6122.58 | 0.376027 | 0.134161 | 678450 | 2.70977 | 1280 | 694.025ms | 5839 |

----
### CitmCatalog Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7181.58 | 921.328 | 0.124319 | 0.468564 | 1679.24 | 0.334339 | 1280 | 98.3734ms | 6938 |
| Glaze | 2(Loss) | true | 3595.16 | 1846.25 | 0.156801 | 0.168976 | 2681.82 | 0.677197 | 320 | 193.088ms | 6960 |

----
### CitmCatalog Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7713.33 | 857.812 | 0.357585 | 0.25436 | 3010.87 | 0.310686 | 320 | 93.3072ms | 6938 |
| Glaze | 2(Loss) | true | 4215.59 | 1574.53 | 0.12061 | 0.247476 | 2308.07 | 0.575275 | 640 | 163.541ms | 6960 |

----
### CitmCatalog Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 6026.85 | 510 | 0.466501 | 0.244499 | 905.66 | 0.392152 | 160 | 56.2541ms | 3223 |
| Jsonifier (two-stage) | 2(Loss) | true | 5715.4 | 537.791 | 0.525409 | 0.690851 | 39042 | 0.410408 | 4890 | 58.2771ms | 3223 |
| simdjson (ondemand) | 3(Loss) | true | 3892.29 | 789.688 | 0.273441 | 0.118859 | 1492.07 | 0.614559 | 320 | 97.7342ms | 3223 |
| Glaze | 4(Loss) | true | 3392.25 | 906.094 | 0.116763 | 0.326573 | 1432.74 | 0.708267 | 1280 | 107.176ms | 3223 |

----
### CitmCatalog Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) STATISTICAL TIE | 1(Tie) | true | 6178.28 | 497.5 | 0.502513 | 0.167785 | 250 | 0.374108 | 40 | 53.7388ms | 3223 |
| Jsonifier STATISTICAL TIE | 1(Tie) | true | 6120.61 | 502.188 | 0.223389 | 0.689223 | 402.723 | 0.381111 | 320 | 58.7894ms | 3223 |
| simdjson (ondemand) | 3(Loss) | true | 4648.31 | 661.25 | 0.828914 | 0.188679 | 2403.48 | 0.510611 | 80 | 71.4377ms | 3223 |
| Glaze | 4(Loss) | true | 3794.68 | 810 | 0.687761 | 0.816327 | 931.034 | 0.63081 | 30 | 89.0712ms | 3223 |

----
### CitmCatalog Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 9518.64 | 585.01 | 0.341807 | 0.337647 | 19552.3 | 0.247208 | 4890 | 62.4641ms | 5839 |
| Jsonifier (two-stage) | 2(Loss) | true | 8136.63 | 684.375 | 0.42075 | 0.0914077 | 1326.65 | 0.290816 | 160 | 72.672ms | 5839 |
| simdjson (ondemand) | 3(Loss) | true | 5742.34 | 969.727 | 0.452761 | 0.133107 | 49348.9 | 0.418289 | 2560 | 99.8229ms | 5839 |
| Glaze | 4(Loss) | true | 5020.46 | 1109.16 | 0.381467 | 0.234876 | 87541.3 | 0.479528 | 4890 | 113.024ms | 5839 |

----
### CitmCatalog Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 10197 | 546.094 | 0.320035 | 0.228376 | 3909.67 | 0.23006 | 1280 | 59.1468ms | 5839 |
| Jsonifier (two-stage) | 2(Loss) | true | 8758.52 | 635.781 | 0.210822 | 0.295785 | 2299.62 | 0.270188 | 1280 | 68.1546ms | 5839 |
| simdjson (ondemand) | 3(Loss) | true | 6602.33 | 843.415 | 0.465501 | 0.449871 | 75375.9 | 0.362369 | 4890 | 88.7631ms | 5839 |
| Glaze | 4(Loss) | true | 5660.49 | 983.75 | 0.421911 | 0.382653 | 1378.16 | 0.417777 | 80 | 102.592ms | 5839 |

----
### Discord Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1128.98 | 4102.81 | 0.345129 | 1.13891 | 513294 | 2.17752 | 2560 | 435.063ms | 4857 |
| Jsonifier (two-stage) | 2(Loss) | true | 927.34 | 4994.93 | 0.203428 | 0.0928457 | 504883 | 2.65415 | 4890 | 515.516ms | 4857 |
| Glaze | 3(Loss) | true | 827.881 | 5595 | 0.30658 | 0.689862 | 11769.2 | 2.97217 | 40 | 586.86ms | 4857 |
| simdjson (ondemand) | 4(Loss) | true | 669.681 | 6916.72 | 0.345244 | 0.790073 | 729900 | 3.68089 | 1280 | 687.321ms | 4857 |

----
### Discord Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1613.94 | 2870 | 0.153851 | 0.262009 | 3119.5 | 1.5202 | 160 | 333.7ms | 4857 |
| Glaze | 2(Loss) | true | 1343.74 | 3447.1 | 0.202758 | 0.0154825 | 238876 | 1.82657 | 4890 | 392.065ms | 4857 |
| Jsonifier (two-stage) | 3(Loss) | true | 1257.56 | 3683.33 | 0.26304 | 0 | 2816.09 | 1.95618 | 30 | 432.522ms | 4857 |
| simdjson (ondemand) | 4(Loss) | true | 947.14 | 4890.51 | 0.291204 | 0.475908 | 519210 | 2.59861 | 2560 | 540.535ms | 4857 |

----
### Discord Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7562.44 | 612.5 | 0.222567 | 0.307062 | 1189.36 | 0.312314 | 640 | 66.3338ms | 4857 |
| Glaze | 2(Loss) | true | 2821.03 | 1641.95 | 0.466802 | 0.402805 | 150392 | 0.861573 | 2560 | 173.263ms | 4857 |

----
### Discord Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 8799.28 | 526.406 | 0.234163 | 0.443262 | 1944.85 | 0.2668 | 1280 | 56.2036ms | 4857 |
| Glaze | 2(Loss) | true | 3456.71 | 1340 | 0.678894 | 1.00503 | 2482.76 | 0.69965 | 30 | 142.227ms | 4857 |

----
### Discord Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1317.64 | 4850 | 0.183394 | 0.308325 | 6329.11 | 1.86852 | 80 | 504.599ms | 6701 |
| Jsonifier (two-stage) | 2(Loss) | true | 1207.92 | 5290.55 | 0.338315 | 0.769298 | 820129 | 2.03781 | 2560 | 551.585ms | 6701 |
| Glaze | 3(Loss) | true | 1023.23 | 6245.47 | 0.458284 | 0.293572 | 524299 | 2.40618 | 640 | 628.587ms | 6701 |
| simdjson (ondemand) | 4(Loss) | true | 900.675 | 7095.32 | 0.263844 | 0.108637 | 1.71375e+06 | 2.73752 | 4890 | 713.35ms | 6701 |

----
### Discord Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1766.57 | 3617.5 | 0.195155 | 0.0230415 | 1993.59 | 1.39184 | 40 | 424.601ms | 6701 |
| Glaze | 2(Loss) | true | 1652.73 | 3866.67 | 0.286364 | 0.343643 | 3678.16 | 1.49147 | 30 | 435.846ms | 6701 |
| Jsonifier (two-stage) | 3(Loss) | true | 1546.36 | 4132.66 | 0.604141 | 0.0113439 | 398948 | 1.58878 | 640 | 469.353ms | 6701 |
| simdjson (ondemand) | 4(Loss) | true | 1275.26 | 5011.21 | 0.218031 | 0.0927624 | 583757 | 1.9304 | 4890 | 547.326ms | 6701 |

----
### Discord Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4119.65 | 1707.5 | 0.486727 | 0.244618 | 2762.82 | 0.5839 | 40 | 110.914ms | 7376 |
| Glaze | 2(Loss) | true | 2878.53 | 2443.71 | 0.374181 | 0.386726 | 214044 | 0.84939 | 2560 | 258.119ms | 7376 |

----
### Discord Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7299.25 | 963.701 | 0.360372 | 0.633331 | 58978.7 | 0.329468 | 4890 | 100.814ms | 7376 |
| Glaze | 2(Loss) | true | 3305.25 | 2128.22 | 0.232922 | 0.135003 | 120161 | 0.738746 | 4890 | 218.919ms | 7376 |

----
### Discord Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3334.62 | 1389.06 | 0.154757 | 0.913955 | 1478.74 | 0.727328 | 320 | 148.37ms | 4857 |
| Jsonifier (two-stage) | 2(Loss) | true | 3161.43 | 1465.16 | 0.455227 | 0.117446 | 28471 | 0.765141 | 640 | 150.662ms | 4857 |
| simdjson (ondemand) | 3(Loss) | true | 2327.64 | 1990 | 0.301078 | 0.33389 | 1435.9 | 1.04625 | 40 | 225.406ms | 4857 |
| Glaze | 4(Loss) | true | 1721.93 | 2690 | 0.649365 | 1.00125 | 12205.1 | 1.42512 | 40 | 274.213ms | 4857 |

----
### Discord Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier STATISTICAL TIE | 1(Tie) | true | 3701.09 | 1251.52 | 0.35357 | 0.00312129 | 50126.6 | 0.653391 | 2560 | 143.632ms | 4857 |
| Jsonifier (two-stage) STATISTICAL TIE | 1(Tie) | true | 3672.54 | 1261.25 | 0.337055 | 1.17532 | 2891.51 | 0.656048 | 160 | 144.421ms | 4857 |
| simdjson (ondemand) | 3(Loss) | true | 3063.74 | 1511.88 | 0.328481 | 0.206271 | 3946.15 | 0.792782 | 160 | 181.378ms | 4857 |
| Glaze | 4(Loss) | true | 2181.47 | 2123.33 | 0.369892 | 0.312989 | 1850.57 | 1.12843 | 30 | 238.54ms | 4857 |

----
### Discord Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 3871.24 | 1650.78 | 0.16997 | 0.123199 | 5038.51 | 0.628619 | 640 | 178.317ms | 6701 |
| simdjson (ondemand) | 2(Loss) | true | 2856.12 | 2237.5 | 0.443693 | 0.555556 | 3942.31 | 0.854473 | 40 | 228.406ms | 6701 |
| Glaze STATISTICAL TIE | 3(Tie) | true | 2130.69 | 2999.3 | 0.357238 | 0.026041 | 293896 | 1.1502 | 2560 | 317.996ms | 6701 |
| Jsonifier STATISTICAL TIE | 3(Tie) | true | 2127.53 | 3003.75 | 0.226519 | 0.670297 | 7407.23 | 1.14772 | 160 | 187.345ms | 6701 |

----
### Discord Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier STATISTICAL TIE | 1(Tie) | true | 4310.67 | 1482.5 | 0.339245 | 0.336134 | 8094.04 | 0.562657 | 320 | 179.024ms | 6701 |
| Jsonifier (two-stage) STATISTICAL TIE | 1(Tie) | true | 4268.7 | 1497.08 | 0.460085 | 0.33809 | 231992 | 0.568964 | 4890 | 166.19ms | 6701 |
| simdjson (ondemand) | 3(Loss) | true | 3755.36 | 1701.72 | 0.504274 | 0.151272 | 188516 | 0.648209 | 2560 | 186.556ms | 6701 |
| Glaze | 4(Loss) | true | 2581.68 | 2475.36 | 0.250661 | 0.154156 | 188259 | 0.947734 | 4890 | 269.172ms | 6701 |

----
### Github Events Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1162.28 | 1387.5 | 0.632988 | 0.179856 | 6170.89 | 2.08925 | 80 | 158.186ms | 1691 |
| Glaze STATISTICAL TIE | 2(Tie) | true | 1025.16 | 1573.09 | 0.38582 | 0.136761 | 94300.8 | 2.37016 | 2560 | 162.262ms | 1691 |
| Jsonifier (two-stage) STATISTICAL TIE | 2(Tie) | true | 1017.05 | 1585.62 | 0.128876 | 0.0197122 | 2672.54 | 2.39362 | 640 | 167.496ms | 1691 |
| simdjson (ondemand) | 4(Loss) | true | 630.014 | 2559.73 | 0.36396 | 0.841772 | 222195 | 3.88442 | 2560 | 258.75ms | 1691 |

----
### Github Events Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1588.83 | 1015 | 0.317378 | 0.123305 | 1660.38 | 1.51369 | 160 | 127.632ms | 1691 |
| Jsonifier (two-stage) STATISTICAL TIE | 2(Tie) | true | 1340.4 | 1203.12 | 0.27987 | 0.259067 | 1814.07 | 1.80811 | 160 | 150.493ms | 1691 |
| Glaze STATISTICAL TIE | 2(Tie) | true | 1331.4 | 1211.25 | 0.293503 | 0.9375 | 1011.08 | 1.8162 | 80 | 147.737ms | 1691 |
| simdjson (ondemand) | 4(Loss) | true | 458.577 | 3516.67 | 0.362863 | 0.189934 | 4885.06 | 5.35575 | 30 | 242.471ms | 1691 |

----
### Github Events Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 9169.82 | 207.587 | 0.992335 | 0.31467 | 20750.4 | 0.233081 | 4890 | 24.7331ms | 1996 |
| Glaze | 2(Loss) | true | 3258.75 | 584.131 | 0.490688 | 0.553631 | 40173.6 | 0.706331 | 4890 | 62.4835ms | 1996 |

----
### Github Events Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 10272 | 185.312 | 0.909591 | 1.36752 | 1818.37 | 0.201108 | 640 | 21.3734ms | 1996 |
| Glaze | 2(Loss) | true | 4190.65 | 454.233 | 0.658752 | 0.211378 | 43783.5 | 0.54906 | 4890 | 49.1395ms | 1996 |

----
### Github Events Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1266.97 | 1624.38 | 0.216604 | 0.192012 | 1980.74 | 1.91781 | 160 | 174.498ms | 2158 |
| Glaze | 2(Loss) | true | 1202.21 | 1711.88 | 0.233776 | 1.61638 | 2562.5 | 2.02693 | 160 | 194.052ms | 2158 |
| Jsonifier (two-stage) | 3(Loss) | true | 1166.02 | 1765 | 0.524682 | 0.141443 | 6860.76 | 2.0861 | 80 | 180.005ms | 2158 |
| simdjson (ondemand) | 4(Loss) | true | 797.3 | 2581.25 | 0.274477 | 0.361372 | 245459 | 3.06876 | 4890 | 260.616ms | 2158 |

----
### Github Events Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1606.66 | 1280.94 | 0.188275 | 0.219085 | 1861.19 | 1.50614 | 320 | 156.832ms | 2158 |
| Glaze | 2(Loss) | true | 1498.79 | 1373.12 | 0.446072 | 0.0455373 | 6002.75 | 1.61633 | 160 | 171.294ms | 2158 |
| Jsonifier (two-stage) | 3(Loss) | true | 1473.47 | 1396.72 | 0.37044 | 0.710874 | 34266 | 1.64393 | 1280 | 163.328ms | 2158 |
| simdjson (ondemand) | 4(Loss) | true | 957.988 | 2148.28 | 0.29338 | 0.213241 | 194246 | 2.5504 | 4890 | 240.547ms | 2158 |

----
### Github Events Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 8212.52 | 332.812 | 0.789894 | 0.652985 | 2211.5 | 0.274799 | 320 | 37.3661ms | 2866 |
| Glaze | 2(Loss) | true | 3223.86 | 847.812 | 0.244477 | 0.147656 | 2749.51 | 0.740733 | 640 | 90.2942ms | 2866 |

----
### Github Events Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 8711.49 | 313.75 | 0.998643 | 0 | 1570.75 | 0.251171 | 160 | 32.109ms | 2866 |
| Glaze | 2(Loss) | true | 4047.83 | 675.234 | 0.249456 | 0.383275 | 3631.69 | 0.580762 | 1280 | 79.3831ms | 2866 |

----
### Github Events Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier STATISTICAL TIE | 1(Tie) | true | 4014.41 | 401.719 | 0.236171 | 0.11655 | 576.071 | 0.57552 | 640 | 45.788ms | 1691 |
| Jsonifier (two-stage) STATISTICAL TIE | 1(Tie) | true | 3979.57 | 405.235 | 0.592851 | 0.0864832 | 28223.8 | 0.576199 | 4890 | 44.4159ms | 1691 |
| simdjson (ondemand) | 3(Loss) | true | 2937.12 | 549.062 | 0.388355 | 0.113701 | 2909.92 | 0.803047 | 640 | 60.311ms | 1691 |
| Glaze | 4(Loss) | true | 2639.65 | 610.938 | 0.286032 | 0.559512 | 977.175 | 0.891732 | 320 | 66.3321ms | 1691 |

----
### Github Events Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 4678.62 | 344.688 | 0.289158 | 1.40198 | 2543.08 | 0.481293 | 2560 | 40.1263ms | 1691 |
| Jsonifier | 2(Loss) | true | 4277.27 | 377.031 | 0.441341 | 0.124481 | 1772.08 | 0.534359 | 640 | 43.4516ms | 1691 |
| simdjson (ondemand) | 3(Loss) | true | 3440.35 | 468.75 | 0.553637 | 0.26738 | 2155.17 | 0.675621 | 320 | 52.6565ms | 1691 |
| Glaze | 4(Loss) | true | 2940.1 | 548.507 | 0.44656 | 0.52823 | 29338.1 | 0.794174 | 4890 | 60.3525ms | 1691 |

----
### Github Events Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 4640.26 | 443.516 | 0.331842 | 0.406792 | 2772.62 | 0.497222 | 1280 | 47.6893ms | 2158 |
| Jsonifier | 2(Loss) | true | 4498.37 | 457.505 | 0.475012 | 0.0951276 | 23094.6 | 0.516813 | 4890 | 49.6403ms | 2158 |
| simdjson (ondemand) | 3(Loss) | true | 3544.03 | 580.703 | 0.197499 | 0.202211 | 1683.63 | 0.662587 | 1280 | 74.6466ms | 2158 |
| Glaze | 4(Loss) | true | 1917.42 | 1073.33 | 0.765071 | 0.311526 | 2022.99 | 1.25655 | 30 | 79.429ms | 2158 |

----
### Github Events Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4506.63 | 456.667 | 2.50298 | 0.735294 | 3919.54 | 0.522057 | 30 | 49.3321ms | 2158 |
| simdjson (ondemand) | 2(Loss) | true | 4128.31 | 498.516 | 0.236061 | 1.1252 | 1772.62 | 0.565856 | 1280 | 55.752ms | 2158 |
| Glaze | 3(Loss) | true | 3514.24 | 585.625 | 0.475101 | 0.319149 | 1238.6 | 0.668947 | 160 | 64.1564ms | 2158 |
| Jsonifier (two-stage) | 4(Loss) | true | 3154.07 | 652.5 | 0.665011 | 0.578035 | 3012.58 | 0.748682 | 160 | 47.9763ms | 2158 |

----
### Google Maps Response Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1266.28 | 3306.25 | 0.0891822 | 0.0378215 | 2782.13 | 1.93427 | 320 | 340.775ms | 4390 |
| Jsonifier (two-stage) | 2(Loss) | true | 1047.17 | 3998.06 | 0.240613 | 0.83174 | 452528 | 2.3464 | 4890 | 416.277ms | 4390 |
| Glaze | 3(Loss) | true | 756.62 | 5533.33 | 0.20011 | 0.0602773 | 3678.16 | 3.25602 | 30 | 573.296ms | 4390 |
| simdjson (ondemand) | 4(Loss) | true | 619.854 | 6754.22 | 0.422229 | 0.914592 | 1.04101e+06 | 3.97624 | 1280 | 702.443ms | 4390 |

----
### Google Maps Response Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1360.68 | 3076.88 | 0.150351 | 0.716039 | 3424.14 | 1.80356 | 160 | 365.943ms | 4390 |
| Jsonifier (two-stage) | 2(Loss) | true | 1195.46 | 3502.11 | 0.372557 | 0.0980589 | 435799 | 2.05526 | 2560 | 404.3ms | 4390 |
| Glaze | 3(Loss) | true | 912.632 | 4587.42 | 0.308585 | 1.50959 | 513011 | 2.6956 | 2560 | 517.909ms | 4390 |
| simdjson (ondemand) | 4(Loss) | true | 692.22 | 6048.12 | 0.116335 | 0.298784 | 7920.99 | 3.5601 | 160 | 679.207ms | 4390 |

----
### Google Maps Response Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 8452.5 | 495.312 | 0.311477 | 0.189633 | 761.658 | 0.275979 | 320 | 54.7705ms | 4390 |
| Glaze | 2(Loss) | true | 2620.23 | 1597.81 | 0.136906 | 0.215602 | 1531.25 | 0.925065 | 320 | 176.549ms | 4390 |

----
### Google Maps Response Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 8613.5 | 486.055 | 1.11204 | 0.0401671 | 74791.8 | 0.26964 | 2560 | 50.7387ms | 4390 |
| Glaze | 2(Loss) | true | 2899.67 | 1443.83 | 0.748868 | 0.339733 | 149641 | 0.835172 | 1280 | 160.48ms | 4390 |

----
### Google Maps Response Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2107.63 | 4243.42 | 0.317065 | 0.413059 | 885190 | 1.16685 | 4890 | 441.692ms | 9378 |
| Jsonifier (two-stage) | 2(Loss) | true | 1908.98 | 4685 | 0.912487 | 1.1879 | 73102.6 | 1.28766 | 40 | 467.037ms | 9378 |
| Glaze | 3(Loss) | true | 1352.16 | 6614.26 | 0.242544 | 0.201794 | 658847 | 1.82276 | 2560 | 684.268ms | 9378 |
| simdjson (ondemand) | 4(Loss) | true | 1272.65 | 7027.5 | 0.131089 | 0.410788 | 13578.6 | 1.93795 | 160 | 727.843ms | 9378 |

----
### Google Maps Response Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2446.1 | 3656.25 | 0.17094 | 0.550017 | 6250 | 1.00374 | 160 | 425.387ms | 9378 |
| Jsonifier (two-stage) | 2(Loss) | true | 2298.38 | 3891.25 | 0.220167 | 0.22537 | 5871.84 | 1.06839 | 80 | 460.798ms | 9378 |
| Glaze | 3(Loss) | true | 1505.17 | 5941.88 | 0.704311 | 0.358915 | 560435 | 1.63629 | 320 | 633.766ms | 9378 |
| simdjson (ondemand) | 4(Loss) | true | 1401.81 | 6380 | 0.275098 | 0.578035 | 9241.38 | 1.75773 | 30 | 724.98ms | 9378 |

----
### Google Maps Response Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 10609.3 | 1035.62 | 0.36672 | 0.300842 | 2307.78 | 0.226989 | 160 | 121.173ms | 11521 |
| Glaze | 2(Loss) | true | 3592.08 | 3058.75 | 0.264565 | 0.0408497 | 5238.92 | 0.683223 | 80 | 316.238ms | 11521 |

----
### Google Maps Response Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 12149 | 904.375 | 0.152385 | 0 | 607.759 | 0.197486 | 320 | 96.3027ms | 11521 |
| Glaze | 2(Loss) | true | 4246.29 | 2587.5 | 0.269578 | 0.384986 | 3892.41 | 0.575102 | 80 | 277.557ms | 11521 |

----
### Google Maps Response Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 2139.45 | 1956.88 | 0.425719 | 0.3025 | 88834.6 | 1.13929 | 1280 | 205.92ms | 4390 |
| Jsonifier | 2(Loss) | true | 1936.01 | 2162.5 | 0.264969 | 0.23175 | 2626.58 | 1.26207 | 80 | 232.773ms | 4390 |
| Glaze | 3(Loss) | true | 1274.47 | 3285 | 0.2325 | 0.152439 | 2333.33 | 1.93281 | 40 | 348.981ms | 4390 |
| simdjson (ondemand) | 4(Loss) | true | 1116.39 | 3750.16 | 0.801283 | 0.0917469 | 1.15579e+06 | 2.2003 | 1280 | 382.392ms | 4390 |

----
### Google Maps Response Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 2313.06 | 1810 | 0.288222 | 0.137931 | 2177.22 | 1.05308 | 80 | 214.101ms | 4390 |
| Jsonifier | 2(Loss) | true | 1916.08 | 2185 | 0.326677 | 0.568828 | 4075.95 | 1.27341 | 80 | 284.178ms | 4390 |
| Glaze | 3(Loss) | true | 1374.17 | 3046.67 | 0.304074 | 0.10929 | 2574.71 | 1.78562 | 30 | 329.97ms | 4390 |
| simdjson (ondemand) | 4(Loss) | true | 1211.05 | 3457.03 | 0.376756 | 0.425302 | 434276 | 2.02578 | 2560 | 370.919ms | 4390 |

----
### Google Maps Response Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 3836.45 | 2331.21 | 0.35324 | 0.497045 | 331597 | 0.637217 | 4890 | 248.32ms | 9378 |
| Jsonifier | 2(Loss) | true | 3337.15 | 2680 | 0.277157 | 0.740741 | 1655.17 | 0.736724 | 30 | 299.839ms | 9378 |
| simdjson (ondemand) | 3(Loss) | true | 2237.83 | 3996.52 | 0.289634 | 0.285564 | 343009 | 1.09873 | 2560 | 420.793ms | 9378 |
| Glaze | 4(Loss) | true | 2203.53 | 4058.75 | 0.143327 | 0.0308071 | 2707.28 | 1.11761 | 80 | 416.118ms | 9378 |

----
### Google Maps Response Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 4192.53 | 2133.21 | 0.262231 | 0.0508946 | 153018 | 0.583033 | 4890 | 241.642ms | 9378 |
| Jsonifier | 2(Loss) | true | 3426.65 | 2610 | 0.28161 | 0.381679 | 1620.69 | 0.716585 | 30 | 296.684ms | 9378 |
| simdjson (ondemand) | 3(Loss) | true | 2383.26 | 3752.66 | 0.668011 | 0.263004 | 402184 | 1.03077 | 640 | 386.445ms | 9378 |
| Glaze | 4(Loss) | true | 2321.73 | 3852.11 | 0.318011 | 0.1923 | 384169 | 1.05864 | 2560 | 414.57ms | 9378 |

----
### Instruments Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1457.22 | 3055.62 | 0.18294 | 0.225502 | 4999.61 | 1.68298 | 160 | 303.917ms | 4669 |
| Jsonifier (two-stage) | 2(Loss) | true | 1085.69 | 4101.25 | 0.44882 | 1.26543 | 54212.3 | 2.26953 | 160 | 423.004ms | 4669 |
| Glaze | 3(Loss) | true | 857.114 | 5195 | 0.102156 | 0.0481 | 2253.16 | 2.87084 | 80 | 522.291ms | 4669 |
| simdjson (ondemand) | 4(Loss) | true | 756.454 | 5886.29 | 0.253337 | 0.163646 | 569273 | 3.25634 | 2560 | 601.354ms | 4669 |

----
### Instruments Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1633.27 | 2726.25 | 0.192948 | 0.410959 | 2213.61 | 1.50297 | 80 | 297.172ms | 4669 |
| Jsonifier (two-stage) | 2(Loss) | true | 1131.38 | 3935.62 | 0.942149 | 0.253445 | 3.51971e+06 | 2.17252 | 2560 | 411.538ms | 4669 |
| Glaze | 3(Loss) | true | 1013.13 | 4395 | 0.161917 | 0.189251 | 2025.64 | 2.42694 | 40 | 480.314ms | 4669 |
| simdjson (ondemand) | 4(Loss) | true | 838.156 | 5312.5 | 0.0662366 | 0.140977 | 1981.13 | 2.93915 | 160 | 553.286ms | 4669 |

----
### Instruments Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 12665.5 | 351.562 | 0.398726 | 0.310146 | 2515.15 | 0.17981 | 1280 | 40.1505ms | 4669 |
| Glaze | 2(Loss) | true | 2722.26 | 1635.66 | 0.219227 | 0.0453547 | 32916.7 | 0.893409 | 2560 | 168.242ms | 4669 |

----
### Instruments Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 13914.7 | 320 | 0.699866 | 0.967118 | 1605.02 | 0.162922 | 320 | 36.0587ms | 4669 |
| Glaze | 2(Loss) | true | 3130.2 | 1422.5 | 0.232804 | 0.350263 | 1754.72 | 0.777035 | 160 | 148.11ms | 4669 |

----
### Instruments Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1847.16 | 4095.23 | 0.348615 | 0.351684 | 521783 | 1.33089 | 2560 | 416.053ms | 7932 |
| Jsonifier (two-stage) | 2(Loss) | true | 1775.71 | 4260 | 0.266342 | 0.235294 | 3862.07 | 1.38424 | 30 | 432.958ms | 7932 |
| simdjson (ondemand) | 3(Loss) | true | 1284.85 | 5887.5 | 0.0820553 | 0.127226 | 1867.09 | 1.91468 | 80 | 625.526ms | 7932 |
| Glaze | 4(Loss) | true | 1209 | 6256.88 | 0.073117 | 0.512048 | 3348.66 | 2.03692 | 160 | 655.422ms | 7932 |

----
### Instruments Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1996.25 | 3789.38 | 0.0586305 | 0.148662 | 1579.55 | 1.23178 | 320 | 388.809ms | 7932 |
| Jsonifier (two-stage) | 2(Loss) | true | 1976.8 | 3826.67 | 0.214593 | 0 | 2022.99 | 1.24655 | 30 | 436.455ms | 7932 |
| simdjson (ondemand) | 3(Loss) | true | 1422.8 | 5316.67 | 0.158353 | 0.374766 | 2126.44 | 1.73102 | 30 | 580.498ms | 7932 |
| Glaze | 4(Loss) | true | 1325.37 | 5707.5 | 0.131406 | 0.0437828 | 2250 | 1.85904 | 40 | 605.318ms | 7932 |

----
### Instruments Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 9653.11 | 913.75 | 0.424024 | 0.136986 | 1200.95 | 0.248077 | 80 | 96.5344ms | 9249 |
| Glaze | 2(Loss) | true | 3150.19 | 2800 | 1.05558 | 2.06561 | 26206.9 | 0.776149 | 30 | 269.512ms | 9249 |

----
### Instruments Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 10927.9 | 807.157 | 0.387029 | 1.59898 | 47721.3 | 0.218731 | 4890 | 86.669ms | 9249 |
| Glaze | 2(Loss) | true | 3722.35 | 2369.61 | 0.261978 | 0.0743243 | 188448 | 0.656609 | 4890 | 242.743ms | 9249 |

----
### Instruments Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 5654.23 | 787.5 | 0.523715 | 0.318471 | 1360.76 | 0.415062 | 80 | 82.9643ms | 4669 |
| Jsonifier (two-stage) | 2(Loss) | true | 5083.36 | 875.938 | 0.273231 | 0.899928 | 1832.97 | 0.472137 | 320 | 107.924ms | 4669 |
| simdjson (ondemand) | 3(Loss) | true | 3379.66 | 1317.5 | 0.46181 | 0.0632911 | 1480.77 | 0.713622 | 40 | 137.832ms | 4669 |
| Glaze | 4(Loss) | true | 3180.5 | 1400 | 0.127066 | 0 | 253.165 | 0.764144 | 80 | 162.46ms | 4669 |

----
### Instruments Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 6536.08 | 681.25 | 0.454367 | 0 | 1533.02 | 0.36335 | 160 | 73.1895ms | 4669 |
| Jsonifier (two-stage) | 2(Loss) | true | 5666.6 | 785.781 | 0.175823 | 0.179283 | 1221.61 | 0.422227 | 640 | 87.711ms | 4669 |
| simdjson (ondemand) | 3(Loss) | true | 3949.18 | 1127.5 | 0.314066 | 0.669643 | 2006.29 | 0.61347 | 160 | 122.748ms | 4669 |
| Glaze | 4(Loss) | true | 3506.07 | 1270 | 0.577795 | 0.263158 | 2153.85 | 0.687578 | 40 | 132.533ms | 4669 |

----
### Instruments Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7583.5 | 997.5 | 0.197763 | 0.125471 | 622.642 | 0.316367 | 160 | 106.593ms | 7932 |
| Jsonifier (two-stage) | 2(Loss) | true | 7238.8 | 1045 | 0.535621 | 0.238663 | 2506.33 | 0.331062 | 80 | 110.655ms | 7932 |
| simdjson (ondemand) | 3(Loss) | true | 4893.18 | 1545.94 | 0.39344 | 0.1413 | 23676.7 | 0.496682 | 640 | 156.982ms | 7932 |
| Glaze | 4(Loss) | true | 4023.69 | 1880 | 0.23938 | 0.265252 | 1620.25 | 0.604145 | 80 | 206.576ms | 7932 |

----
### Instruments Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 8593.02 | 880.312 | 0.252903 | 0.247875 | 1586.11 | 0.27876 | 320 | 96.0673ms | 7932 |
| Jsonifier (two-stage) | 2(Loss) | true | 7775.95 | 972.812 | 0.264034 | 0.352113 | 2111.19 | 0.309286 | 320 | 118.375ms | 7932 |
| simdjson (ondemand) | 3(Loss) | true | 5687.63 | 1330 | 0.639822 | 0 | 2172.41 | 0.425576 | 30 | 139.902ms | 7932 |
| Glaze | 4(Loss) | true | 2764.15 | 2736.67 | 0.410257 | 0.965018 | 3781.61 | 0.885447 | 30 | 172.399ms | 7932 |

----
### Marine IK Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 230.56 | 19043.7 | 0.125028 | 0.408924 | 2.7722e+06 | 10.7218 | 4890 | 1927.79ms | 4604 |
| Jsonifier (two-stage) | 2(Loss) | true | 221.879 | 19788.8 | 0.678425 | 0.201727 | 2.88377e+06 | 11.1425 | 160 | 2034.09ms | 4604 |
| simdjson (ondemand) | 3(Loss) | true | 183.286 | 23955.5 | 0.251289 | 0.15515 | 4.63841e+06 | 13.49 | 1280 | 2435.74ms | 4604 |
| Glaze | 4(Loss) | true | 158.281 | 27740 | 0.0940361 | 0.0240269 | 20413.8 | 15.635 | 30 | 2842.05ms | 4604 |

----
### Marine IK Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 258.428 | 16990.1 | 0.214656 | 0.0418268 | 1.70251e+06 | 9.5635 | 1280 | 1893.9ms | 4604 |
| Jsonifier (two-stage) | 2(Loss) | true | 245.291 | 17900 | 0.080357 | 0.130524 | 6206.9 | 10.0741 | 30 | 1989.42ms | 4604 |
| simdjson (ondemand) | 3(Loss) | true | 201.029 | 21841.2 | 0.166575 | 0.0193119 | 3.38852e+06 | 12.2994 | 2560 | 2303.3ms | 4604 |
| Glaze | 4(Loss) | true | 168.894 | 25997 | 0.157923 | 1.23442 | 2.15748e+06 | 14.6419 | 1280 | 2780.3ms | 4604 |

----
### Marine IK Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2113.88 | 2218.75 | 0.145121 | 0.336889 | 1658.81 | 1.15536 | 160 | 229.222ms | 4918 |
| Glaze | 2(Loss) | true | 734.643 | 5976.67 | 0.17361 | 0.333519 | 3229.89 | 3.3605 | 30 | 616.991ms | 4604 |

----
### Marine IK Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2236.97 | 2096.67 | 0.278513 | 0 | 1022.99 | 1.09417 | 30 | 210.965ms | 4918 |
| Glaze | 2(Loss) | true | 757.51 | 5796.25 | 0.0549153 | 0.237786 | 1621.07 | 3.25222 | 160 | 591.498ms | 4604 |

----
### Marine IK Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 839.692 | 20721.6 | 0.208376 | 0.108841 | 2.38647e+06 | 2.94481 | 1280 | 2100.53ms | 18245 |
| Jsonifier | 2(Loss) | true | 791.619 | 21980 | 0.0488292 | 0.308043 | 9215.19 | 3.12381 | 80 | 2275ms | 18245 |
| simdjson (ondemand) | 3(Loss) | true | 721.459 | 24117.5 | 0.0960866 | 0.175911 | 21480.8 | 3.42703 | 40 | 2491.21ms | 18245 |
| Glaze | 4(Loss) | true | 561.393 | 30993.9 | 0.17348 | 0.493741 | 7.40107e+06 | 4.40579 | 2560 | 3177.09ms | 18245 |

----
### Marine IK Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 922.009 | 18871.6 | 0.161728 | 0.0320939 | 2.38466e+06 | 2.68105 | 2560 | 2041.74ms | 18245 |
| Jsonifier | 2(Loss) | true | 841.656 | 20673.3 | 0.239627 | 0.448441 | 3.14124e+06 | 2.93721 | 1280 | 2225.31ms | 18245 |
| simdjson (ondemand) | 3(Loss) | true | 784.314 | 22184.7 | 0.143299 | 0.602933 | 2.58723e+06 | 3.15257 | 2560 | 2394.42ms | 18245 |
| Glaze | 4(Loss) | true | 612.237 | 28420 | 0.0517244 | 0.432092 | 6482.76 | 4.04095 | 30 | 3086.17ms | 18245 |

----
### Marine IK Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 6756.26 | 3513.75 | 0.085526 | 0.283789 | 1444.97 | 0.362916 | 160 | 364.544ms | 24893 |
| Glaze | 2(Loss) | true | 2830.96 | 8280 | 1.0553 | 0.242131 | 1.22161e+06 | 0.871306 | 160 | 884.278ms | 24579 |

----
### Marine IK Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7147.86 | 3321.25 | 0.148568 | 0.337584 | 1947.78 | 0.343329 | 80 | 353.755ms | 24893 |
| Glaze | 2(Loss) | true | 3160.14 | 7417.5 | 0.0820269 | 0.257732 | 1480.77 | 0.780032 | 40 | 771.126ms | 24579 |

----
### Marine IK Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 9219.35 | 476.25 | 0.353481 | 0.196464 | 1813.77 | 0.251904 | 640 | 52.6034ms | 4604 |
| Glaze | 2(Loss) | true | 5780.82 | 759.531 | 0.257297 | 0.470925 | 2444.22 | 0.412343 | 640 | 82.8666ms | 4604 |
| Jsonifier (two-stage) | 3(Loss) | true | 4909.26 | 894.375 | 0.301463 | 0.209205 | 1163.13 | 0.488658 | 160 | 109.669ms | 4604 |
| simdjson (ondemand) | 4(Loss) | true | 3723.9 | 1179.06 | 0.277109 | 0.185185 | 3416.05 | 0.648884 | 320 | 123.405ms | 4604 |

----
### Marine IK Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 10807.9 | 406.25 | 0.670376 | 0.306748 | 593.354 | 0.211756 | 80 | 46.5382ms | 4604 |
| Glaze | 2(Loss) | true | 6184.11 | 710 | 0.244651 | 0.438212 | 965.517 | 0.385534 | 320 | 77.6604ms | 4604 |
| Jsonifier (two-stage) | 3(Loss) | true | 5372.96 | 817.188 | 0.258486 | 0.342988 | 1427.8 | 0.446838 | 320 | 88.4106ms | 4604 |
| simdjson (ondemand) | 4(Loss) | true | 3724.89 | 1178.75 | 1.17573 | 0.106157 | 15365.5 | 0.64539 | 80 | 117.371ms | 4604 |

----
### Marine IK Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 18925.7 | 919.375 | 0.240695 | 0.136147 | 1567.01 | 0.126589 | 320 | 98.6056ms | 18245 |
| Glaze | 2(Loss) | true | 12591.4 | 1381.88 | 0.230202 | 0.225632 | 1619.1 | 0.192052 | 160 | 156.054ms | 18245 |
| Jsonifier (two-stage) | 3(Loss) | true | 11972.3 | 1453.33 | 0.637439 | 0.228833 | 2574.71 | 0.202876 | 30 | 152.192ms | 18245 |
| simdjson (ondemand) | 4(Loss) | true | 8233.34 | 2113.33 | 0.298695 | 0.314465 | 1195.4 | 0.297311 | 30 | 223.29ms | 18245 |

----
### Marine IK Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 21082.7 | 825.312 | 0.29497 | 0.878533 | 1896.45 | 0.113295 | 320 | 94.1518ms | 18245 |
| Glaze | 2(Loss) | true | 13091.4 | 1329.1 | 0.477791 | 0.156011 | 103236 | 0.185044 | 2560 | 150.094ms | 18245 |
| Jsonifier (two-stage) | 3(Loss) | true | 12680.3 | 1372.19 | 0.185652 | 0.295186 | 2076.7 | 0.191161 | 320 | 160.962ms | 18245 |
| simdjson (ondemand) | 4(Loss) | true | 8813.9 | 1974.13 | 0.257482 | 0.580644 | 126344 | 0.276785 | 4890 | 218.931ms | 18245 |

----
### Mesh Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 276.354 | 4206.67 | 0.195208 | 0.0791766 | 2022.99 | 8.89628 | 30 | 429.447ms | 1219 |
| Jsonifier (two-stage) | 2(Loss) | true | 269.855 | 4307.98 | 0.207621 | 0.147427 | 391198 | 9.11158 | 4890 | 444.616ms | 1219 |
| simdjson (ondemand) | 3(Loss) | true | 183.654 | 6330 | 0.197574 | 0.314961 | 6256.41 | 13.4175 | 40 | 649.059ms | 1219 |
| Glaze | 4(Loss) | true | 173.858 | 6686.67 | 0.245616 | 0.450676 | 8091.95 | 14.1667 | 30 | 687.063ms | 1219 |

----
### Mesh Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 355.888 | 3266.56 | 0.686312 | 0.0191296 | 321666 | 6.88814 | 640 | 347.612ms | 1219 |
| Jsonifier (two-stage) | 2(Loss) | true | 342.237 | 3396.85 | 0.258954 | 0.0788501 | 378362 | 7.16736 | 4890 | 369.357ms | 1219 |
| simdjson (ondemand) | 3(Loss) | true | 306.938 | 3787.5 | 0.098241 | 0.198413 | 1107.59 | 8.00631 | 80 | 414.793ms | 1219 |
| Glaze | 4(Loss) | true | 261.389 | 4447.5 | 0.0890455 | 0.419815 | 2509.43 | 9.4036 | 160 | 489.216ms | 1219 |

----
### Mesh Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1437.41 | 830 | 0.309126 | 0 | 2106.58 | 1.66519 | 320 | 96.292ms | 1251 |
| Glaze | 2(Loss) | true | 687.286 | 1638.75 | 1.25609 | 0.39886 | 271172 | 3.52834 | 640 | 167.276ms | 1181 |

----
### Mesh Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1495.1 | 797.969 | 0.147606 | 0.17654 | 887.886 | 1.59944 | 640 | 83.1585ms | 1251 |
| Glaze | 2(Loss) | true | 748.054 | 1505.62 | 0.104879 | 0.0623053 | 1595.85 | 3.24556 | 640 | 155.504ms | 1181 |

----
### Mesh Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 480.485 | 4281.25 | 0.0723008 | 0 | 1533.02 | 5.11529 | 160 | 452.323ms | 2157 |
| Jsonifier | 2(Loss) | true | 436.758 | 4709.88 | 0.218369 | 0.0432258 | 517262 | 5.63344 | 4890 | 483.099ms | 2157 |
| simdjson (ondemand) | 3(Loss) | true | 329.836 | 6236.67 | 0.19575 | 0.267953 | 4471.26 | 7.46081 | 30 | 660.99ms | 2157 |
| Glaze | 4(Loss) | true | 296.409 | 6940 | 0.202603 | 0.0480538 | 5931.03 | 8.30865 | 30 | 716.926ms | 2157 |

----
### Mesh Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 605.245 | 3398.75 | 0.082654 | 0.329912 | 631.329 | 4.05787 | 80 | 378.219ms | 2157 |
| Jsonifier | 2(Loss) | true | 556.436 | 3696.88 | 0.105698 | 0.0507442 | 2443 | 4.41151 | 160 | 401.71ms | 2157 |
| simdjson (ondemand) | 3(Loss) | true | 543.72 | 3783.33 | 0.222531 | 0.0881834 | 2126.44 | 4.53176 | 30 | 418.223ms | 2157 |
| Glaze | 4(Loss) | true | 428.26 | 4803.33 | 0.0693963 | 0.1386 | 333.333 | 5.74758 | 30 | 512.872ms | 2157 |

----
### Mesh Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1523.11 | 1606.67 | 0.840538 | 0.618557 | 5471.26 | 1.58706 | 30 | 106.025ms | 2566 |
| Glaze | 2(Loss) | true | 1298.83 | 1840.78 | 0.124432 | 0.0934579 | 3357.76 | 1.87725 | 640 | 190.304ms | 2507 |

----
### Mesh Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2589.55 | 945 | 0.592301 | 0 | 2506.33 | 0.926588 | 80 | 100.979ms | 2566 |
| Glaze | 2(Loss) | true | 1411.06 | 1694.38 | 0.130791 | 0.0369004 | 785.77 | 1.72469 | 160 | 177.181ms | 2507 |

----
### Mesh Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1878.83 | 618.75 | 0.500263 | 0.609756 | 1533.02 | 1.25226 | 160 | 75.9973ms | 1219 |
| Jsonifier (two-stage) | 2(Loss) | true | 1733.5 | 670.625 | 0.380271 | 0.186047 | 2081.11 | 1.36746 | 320 | 71.4848ms | 1219 |
| simdjson (ondemand) | 3(Loss) | true | 1048.5 | 1108.75 | 0.110242 | 0.224972 | 956.182 | 2.29826 | 640 | 115.912ms | 1219 |
| Glaze | 4(Loss) | true | 983.631 | 1181.88 | 0.423534 | 0.585106 | 4009.04 | 2.4353 | 160 | 123.802ms | 1219 |

----
### Mesh Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3189.79 | 364.453 | 0.367236 | 0.236356 | 2292.9 | 0.71716 | 1280 | 40.0233ms | 1219 |
| Jsonifier (two-stage) | 2(Loss) | true | 2874.6 | 404.414 | 0.216027 | 0.260116 | 1953.94 | 0.799863 | 2560 | 44.1381ms | 1219 |
| simdjson (ondemand) | 3(Loss) | true | 2485.45 | 467.734 | 0.279473 | 0.554249 | 2187.2 | 0.932409 | 1280 | 50.8193ms | 1219 |
| Glaze | 4(Loss) | true | 2309.18 | 503.438 | 0.268285 | 0.93985 | 583.758 | 1.01043 | 320 | 54.1583ms | 1219 |

----
### Mesh Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 3058.85 | 672.5 | 0.526556 | 1.70132 | 2006.29 | 0.776988 | 160 | 82.6904ms | 2157 |
| Jsonifier | 2(Loss) | true | 2727.43 | 754.219 | 0.184708 | 0.453702 | 2484.14 | 0.873065 | 1280 | 82.3472ms | 2157 |
| simdjson (ondemand) | 3(Loss) | true | 1723.81 | 1193.33 | 0.388161 | 0.280112 | 643.678 | 1.40023 | 30 | 122.229ms | 2157 |
| Glaze | 4(Loss) | true | 1116.65 | 1842.19 | 0.152009 | 0.152439 | 2509.31 | 2.17699 | 320 | 136.379ms | 2157 |

----
### Mesh Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 4962.41 | 414.531 | 0.168059 | 0.893706 | 1242.45 | 0.464745 | 2560 | 45.1834ms | 2157 |
| Jsonifier | 2(Loss) | true | 4226.87 | 486.667 | 1.29707 | 0 | 1195.4 | 0.555231 | 30 | 53.0208ms | 2157 |
| simdjson (ondemand) | 3(Loss) | true | 3944.06 | 521.562 | 0.311928 | 0.239091 | 1693.96 | 0.594531 | 640 | 70.6639ms | 2157 |
| Glaze | 4(Loss) | true | 3543.82 | 580.469 | 0.270178 | 0.296976 | 1574.11 | 0.663437 | 640 | 61.8498ms | 2157 |

----
### Semantic Scholar Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1508.39 | 2181.25 | 0.279232 | 0.114482 | 5935.53 | 1.61693 | 160 | 235.924ms | 3450 |
| Jsonifier (two-stage) | 2(Loss) | true | 1317.67 | 2496.97 | 0.282583 | 0.316253 | 243460 | 1.85513 | 4890 | 256.935ms | 3450 |
| Glaze | 3(Loss) | true | 1070.74 | 3072.81 | 0.265048 | 0.192854 | 42452.2 | 2.2898 | 640 | 329.242ms | 3450 |
| simdjson (ondemand) | 4(Loss) | true | 1024.98 | 3210 | 0.48053 | 0.41365 | 7137.93 | 2.39902 | 30 | 348.458ms | 3450 |

----
### Semantic Scholar Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1840.66 | 1787.5 | 0.304717 | 0.27894 | 2373.42 | 1.32241 | 80 | 221.186ms | 3450 |
| Jsonifier (two-stage) | 2(Loss) | true | 1615.52 | 2036.61 | 0.25561 | 0.303855 | 132519 | 1.51004 | 4890 | 256.849ms | 3450 |
| Glaze | 3(Loss) | true | 1341.56 | 2452.5 | 0.412619 | 0.169607 | 4096.15 | 1.8215 | 40 | 300.616ms | 3450 |
| simdjson (ondemand) | 4(Loss) | true | 1129.55 | 2912.81 | 1.10992 | 0.204257 | 668944 | 2.17004 | 640 | 335.364ms | 3450 |

----
### Semantic Scholar Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 11869.9 | 277.188 | 0.8476 | 0.795455 | 1766.36 | 0.184031 | 320 | 31.0579ms | 3450 |
| Glaze | 2(Loss) | true | 3916.88 | 840 | 0.933886 | 0.398406 | 2461.54 | 0.588203 | 40 | 85.9517ms | 3450 |

----
### Semantic Scholar Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 14005.4 | 234.922 | 0.401151 | 0.66072 | 2273.54 | 0.155076 | 2560 | 26.9977ms | 3450 |
| Glaze | 2(Loss) | true | 5181.38 | 635 | 0.420554 | 0.0985222 | 2282.13 | 0.455351 | 320 | 80.4343ms | 3450 |

----
### Semantic Scholar Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1581.89 | 2605 | 0.305807 | 0.192308 | 2538.46 | 1.5491 | 40 | 265.206ms | 4321 |
| Jsonifier (two-stage) | 2(Loss) | true | 1555.03 | 2650 | 0.394327 | 0 | 3275.86 | 1.57548 | 30 | 272.249ms | 4321 |
| simdjson (ondemand) | 3(Loss) | true | 1222.8 | 3370 | 0.52363 | 0.369549 | 24911.4 | 2.01053 | 80 | 336.832ms | 4321 |
| Glaze | 4(Loss) | true | 1201.52 | 3429.69 | 0.503295 | 0.00455602 | 381385 | 2.04306 | 1280 | 365.344ms | 4321 |

----
### Semantic Scholar Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1951.84 | 2111.25 | 0.173094 | 0 | 2136.79 | 1.25248 | 160 | 252.687ms | 4321 |
| Jsonifier (two-stage) | 2(Loss) | true | 1860.42 | 2215 | 0.344814 | 0.226244 | 2333.33 | 1.31216 | 40 | 268.928ms | 4321 |
| Glaze | 3(Loss) | true | 1507.91 | 2732.81 | 0.0988859 | 0.216796 | 2336.89 | 1.62542 | 320 | 317.737ms | 4321 |
| simdjson (ondemand) | 4(Loss) | true | 1432.09 | 2877.5 | 0.231109 | 0.611888 | 3537.97 | 1.70907 | 80 | 353.304ms | 4321 |

----
### Semantic Scholar Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7140.71 | 621.562 | 0.261744 | 0.201511 | 1693.96 | 0.330852 | 640 | 68.9103ms | 4654 |
| Glaze | 2(Loss) | true | 4182.24 | 1061.25 | 0.516485 | 0.117647 | 2403.48 | 0.578212 | 80 | 123.84ms | 4654 |

----
### Semantic Scholar Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 10821 | 410.164 | 0.764393 | 0.0399022 | 48068.1 | 0.213064 | 4890 | 44.2654ms | 4654 |
| Glaze | 2(Loss) | true | 4941.85 | 898.125 | 0.251151 | 0.069541 | 814.072 | 0.47692 | 160 | 95.6716ms | 4654 |

----
### Semantic Scholar Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 5238.09 | 628.125 | 0.412974 | 0.199402 | 2153.21 | 0.452132 | 320 | 67.7764ms | 3450 |
| Jsonifier | 2(Loss) | true | 4723.45 | 696.562 | 0.319697 | 0.756901 | 1586.89 | 0.501832 | 320 | 74.2827ms | 3450 |
| simdjson (ondemand) | 3(Loss) | true | 3337.1 | 985.938 | 0.171807 | 0.381801 | 1836.37 | 0.720357 | 640 | 102.54ms | 3450 |
| Glaze | 4(Loss) | true | 2341.76 | 1405 | 0.355872 | 0.118483 | 1000 | 1.03114 | 40 | 147.332ms | 3450 |

----
### Semantic Scholar Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 5992.35 | 549.062 | 0.360182 | 0.861079 | 2503.03 | 0.392151 | 640 | 64.3231ms | 3450 |
| Jsonifier | 2(Loss) | true | 5591.38 | 588.438 | 0.270278 | 0.106326 | 1618.84 | 0.419587 | 640 | 69.3792ms | 3450 |
| simdjson (ondemand) | 3(Loss) | true | 3988.09 | 825 | 0.840455 | 0.202429 | 1923.08 | 0.594594 | 40 | 95.4985ms | 3450 |
| Glaze | 4(Loss) | true | 2596.44 | 1267.19 | 0.210377 | 0.0246548 | 2274.2 | 0.932927 | 320 | 140.243ms | 3450 |

----
### Semantic Scholar Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 6019.24 | 684.609 | 0.150016 | 0.170882 | 1350.12 | 0.393272 | 1280 | 73.7237ms | 4321 |
| Jsonifier | 2(Loss) | true | 5083.52 | 810.625 | 0.166808 | 0.115785 | 1170.19 | 0.468094 | 640 | 85.5447ms | 4321 |
| simdjson (ondemand) | 3(Loss) | true | 3994.74 | 1031.56 | 0.128685 | 0.166894 | 2255.57 | 0.601681 | 1280 | 108.833ms | 4321 |
| Glaze | 4(Loss) | true | 2577.53 | 1598.75 | 0.235874 | 0.389408 | 1137.66 | 0.943694 | 80 | 170.727ms | 4321 |

----
### Semantic Scholar Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 6694.58 | 615.547 | 0.170376 | 0.600102 | 1407.83 | 0.352582 | 1280 | 71.9286ms | 4321 |
| Jsonifier | 2(Loss) | true | 5657.08 | 728.438 | 0.346738 | 0.384615 | 2041.44 | 0.420147 | 320 | 97.5227ms | 4321 |
| simdjson (ondemand) | 3(Loss) | true | 4588.26 | 898.125 | 0.449248 | 0.964852 | 10419 | 0.523266 | 640 | 104.822ms | 4321 |
| Glaze | 4(Loss) | true | 2880.44 | 1430.62 | 0.255514 | 0.131234 | 2137.97 | 0.842576 | 160 | 154.687ms | 4321 |

----
### Twitter Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1556.56 | 1770.04 | 0.342546 | 0.716477 | 94111.8 | 1.5658 | 2560 | 183.494ms | 2889 |
| simdjson (ondemand) | 2(Loss) | true | 1452.48 | 1896.88 | 0.118627 | 0.797077 | 1620.3 | 1.67755 | 320 | 195.29ms | 2889 |
| Glaze | 3(Loss) | true | 1309.64 | 2103.75 | 0.245714 | 0.178571 | 2137.66 | 1.86754 | 80 | 226.223ms | 2889 |
| Jsonifier (two-stage) | 4(Loss) | true | 1272.96 | 2164.38 | 0.133627 | 0.144175 | 2676.72 | 1.92016 | 320 | 228.613ms | 2889 |

----
### Twitter Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1856.89 | 1483.75 | 0.206035 | 0.168209 | 1495.28 | 1.30947 | 160 | 172.786ms | 2889 |
| simdjson (ondemand) | 2(Loss) | true | 1676.78 | 1643.12 | 0.262267 | 0.882579 | 2971.31 | 1.45369 | 160 | 185.444ms | 2889 |
| Glaze | 3(Loss) | true | 1511.23 | 1823.12 | 0.183408 | 0.03427 | 1788.92 | 1.61121 | 160 | 203.546ms | 2889 |
| Jsonifier (two-stage) | 4(Loss) | true | 1433.52 | 1921.96 | 0.364293 | 0.464764 | 239718 | 1.70211 | 4890 | 210.001ms | 2889 |

----
### Twitter Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7005.51 | 403.359 | 0.206477 | 0.682527 | 887.846 | 0.327629 | 1280 | 44.3428ms | 2963 |
| Glaze | 2(Loss) | true | 3967.69 | 712.188 | 0.138372 | 0.65388 | 1243.06 | 0.596876 | 1280 | 76.13ms | 2963 |

----
### Twitter Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 9024.31 | 313.125 | 0.855226 | 0.2 | 1147.41 | 0.249665 | 160 | 35.0148ms | 2963 |
| Glaze | 2(Loss) | true | 4564.54 | 619.062 | 0.256037 | 0.101061 | 1607.88 | 0.517609 | 640 | 65.8183ms | 2963 |

----
### Twitter Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (ondemand) | 1(Win) | true | 1839.98 | 1973.71 | 0.479226 | 0.0257354 | 229027 | 1.32636 | 2560 | 203.464ms | 3808 |
| Jsonifier | 2(Loss) | true | 1720.88 | 2110.31 | 0.11256 | 0.044405 | 1805.54 | 1.41956 | 320 | 229.308ms | 3808 |
| Jsonifier (two-stage) | 3(Loss) | true | 1555.57 | 2334.57 | 0.31298 | 0.597543 | 136675 | 1.57171 | 2560 | 250.297ms | 3808 |
| Glaze | 4(Loss) | true | 1438.98 | 2523.72 | 0.281728 | 0.0676244 | 247202 | 1.70076 | 4890 | 266.359ms | 3808 |

----
### Twitter Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (ondemand) | 1(Win) | true | 2077.42 | 1748.12 | 0.320225 | 0.107373 | 10027.8 | 1.16874 | 320 | 191.902ms | 3808 |
| Jsonifier | 2(Loss) | true | 1925.35 | 1886.2 | 0.355107 | 0.174431 | 219382 | 1.26594 | 4890 | 217.01ms | 3808 |
| Jsonifier (two-stage) | 3(Loss) | true | 1786.76 | 2032.5 | 0.202511 | 0.184843 | 2710.69 | 1.36463 | 160 | 236.246ms | 3808 |
| Glaze | 4(Loss) | true | 1599.66 | 2270.23 | 0.293289 | 0.533972 | 113494 | 1.52949 | 2560 | 245.833ms | 3808 |

----
### Twitter Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 6445.26 | 636.25 | 0.599194 | 0.592885 | 2325.47 | 0.366586 | 160 | 76.4464ms | 4300 |
| Glaze | 2(Loss) | true | 3430.29 | 1195.47 | 0.897716 | 0.0783597 | 147423 | 0.703915 | 1280 | 124.392ms | 4300 |

----
### Twitter Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 6996.83 | 586.094 | 0.267634 | 0.0800427 | 1574.7 | 0.337594 | 640 | 63.2704ms | 4300 |
| Glaze | 2(Loss) | true | 4415 | 928.834 | 0.33662 | 0.638672 | 47804.1 | 0.543267 | 4890 | 97.2031ms | 4300 |

----
### Twitter Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier STATISTICAL TIE | 1(Tie) | true | 6040.27 | 456.133 | 0.215397 | 0.663793 | 2471.17 | 0.383133 | 2560 | 49.7869ms | 2889 |
| Jsonifier (two-stage) STATISTICAL TIE | 1(Tie) | true | 6036.65 | 456.406 | 0.43253 | 0.375171 | 2494.11 | 0.382686 | 640 | 49.7603ms | 2889 |
| simdjson (ondemand) | 3(Loss) | true | 4444.93 | 619.844 | 0.254535 | 0.583164 | 1593.09 | 0.532061 | 640 | 66.1771ms | 2889 |
| Glaze | 4(Loss) | true | 2800.68 | 983.75 | 0.421911 | 0.126904 | 1378.16 | 0.862349 | 80 | 106.116ms | 2889 |

----
### Twitter Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) STATISTICAL TIE | 1(Tie) | true | 6616.53 | 416.406 | 0.248679 | 0.448263 | 1372.53 | 0.347523 | 1280 | 47.2393ms | 2889 |
| Jsonifier STATISTICAL TIE | 1(Tie) | true | 6591.8 | 417.969 | 0.401339 | 0.0747105 | 3601.81 | 0.349065 | 1280 | 46.535ms | 2889 |
| simdjson (ondemand) | 3(Loss) | true | 4887.21 | 563.75 | 0.959387 | 0.660793 | 2340.19 | 0.484489 | 80 | 64.9895ms | 2889 |
| Glaze | 4(Loss) | true | 2911.67 | 946.25 | 0.2987 | 0.0660066 | 2556.43 | 0.822482 | 320 | 102.154ms | 2889 |

----
### Twitter Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 7064.68 | 514.049 | 0.416035 | 0.621836 | 22365.5 | 0.330651 | 4890 | 58.7958ms | 3808 |
| Jsonifier | 2(Loss) | true | 6506.77 | 558.125 | 0.701017 | 0.334821 | 2449.29 | 0.36101 | 160 | 60.8979ms | 3808 |
| simdjson (ondemand) | 3(Loss) | true | 5410.19 | 671.25 | 0.758601 | 1.28676 | 2074.37 | 0.441239 | 80 | 72.8014ms | 3808 |
| Glaze | 4(Loss) | true | 3134.88 | 1158.45 | 0.385728 | 0.0682031 | 97638.8 | 0.77002 | 4890 | 130.556ms | 3808 |

----
### Twitter Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 7724.22 | 470.156 | 0.385006 | 0.430179 | 2097 | 0.301218 | 640 | 52.7396ms | 3808 |
| Jsonifier | 2(Loss) | true | 6975.45 | 520.625 | 0.435129 | 0.119904 | 1642.24 | 0.335777 | 320 | 57.8395ms | 3808 |
| simdjson (ondemand) | 3(Loss) | true | 5648.37 | 642.945 | 0.160322 | 0.613571 | 5195.66 | 0.418864 | 4890 | 68.906ms | 3808 |
| Glaze | 4(Loss) | true | 3356.76 | 1081.88 | 0.282383 | 0.289687 | 1493.32 | 0.718906 | 160 | 115.285ms | 3808 |

----
### Update Center Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Glaze | 1(Win) | true | 1427.81 | 3043.75 | 0.138752 | 0.082203 | 2853.77 | 1.71692 | 160 | 313.942ms | 4557 |
| Jsonifier | 2(Loss) | true | 1403.03 | 3097.5 | 0.181385 | 0.0806452 | 2525.32 | 1.74995 | 80 | 325.678ms | 4557 |
| Jsonifier (two-stage) | 3(Loss) | true | 1247.92 | 3482.5 | 0.288756 | 0.360231 | 4044.87 | 1.97324 | 40 | 373.934ms | 4557 |
| simdjson (ondemand) | 4(Loss) | true | 1147.79 | 3786.32 | 0.246349 | 0.0394286 | 425448 | 2.14016 | 4890 | 385.246ms | 4557 |

----
### Update Center Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1834.98 | 2368.36 | 0.577892 | 0.580624 | 239772 | 1.332 | 1280 | 294.873ms | 4557 |
| Glaze | 2(Loss) | true | 1788.76 | 2429.55 | 0.234909 | 0.154941 | 159280 | 1.36766 | 4890 | 297.927ms | 4557 |
| Jsonifier (two-stage) | 3(Loss) | true | 1563.27 | 2780 | 0.361774 | 0 | 3034.48 | 1.56519 | 30 | 326.213ms | 4557 |
| simdjson (ondemand) | 4(Loss) | true | 1332.07 | 3262.5 | 0.237614 | 0.229358 | 2403.85 | 1.84429 | 40 | 382.833ms | 4557 |

----
### Update Center Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 8703.84 | 519.688 | 0.302687 | 0.971463 | 1583.63 | 0.269016 | 640 | 55.1075ms | 4743 |
| Glaze | 2(Loss) | true | 4859.66 | 930.781 | 0.207371 | 0.151311 | 2384.37 | 0.493119 | 640 | 99.0305ms | 4743 |

----
### Update Center Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 16082.8 | 281.25 | 1.10058 | 0.442478 | 1533.02 | 0.136858 | 160 | 31.844ms | 4743 |
| Glaze | 2(Loss) | true | 6630.55 | 682.188 | 0.261045 | 0.455996 | 2029.64 | 0.359303 | 640 | 73.0633ms | 4743 |

----
### Update Center Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Glaze | 1(Win) | true | 1506.28 | 3363.2 | 0.524044 | 0.0673197 | 397605 | 1.6295 | 1280 | 351.726ms | 5312 |
| Jsonifier | 2(Loss) | true | 1452.07 | 3488.75 | 0.144166 | 0.0358166 | 2023.73 | 1.69157 | 80 | 370.348ms | 5312 |
| Jsonifier (two-stage) | 3(Loss) | true | 1420.02 | 3567.5 | 0.323478 | 0.349162 | 5326.92 | 1.73144 | 40 | 372.814ms | 5312 |
| simdjson (ondemand) | 4(Loss) | true | 1350.01 | 3752.5 | 0.211875 | 0.0665779 | 5056.96 | 1.81662 | 80 | 388.83ms | 5312 |

----
### Update Center Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Glaze | 1(Win) | true | 1902.25 | 2663.12 | 0.194715 | 0.590179 | 8604.62 | 1.28747 | 320 | 327.382ms | 5312 |
| Jsonifier | 2(Loss) | true | 1786.53 | 2835.62 | 0.137535 | 0.0220459 | 2433.57 | 1.37163 | 160 | 329.32ms | 5312 |
| Jsonifier (two-stage) | 3(Loss) | true | 1672.61 | 3028.75 | 0.101014 | 0.0206313 | 2995.3 | 1.46482 | 320 | 343.268ms | 5312 |
| simdjson (ondemand) | 4(Loss) | true | 1530.49 | 3310 | 0.222055 | 0.607903 | 1620.69 | 1.60068 | 30 | 392.667ms | 5312 |

----
### Update Center Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7635.74 | 732.515 | 0.444002 | 0.50591 | 51726.3 | 0.311465 | 4890 | 76.2919ms | 5865 |
| Glaze | 2(Loss) | true | 4618.98 | 1210.94 | 0.208659 | 0.180972 | 2043.01 | 0.523347 | 320 | 127.394ms | 5865 |

----
### Update Center Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 12132.6 | 461.016 | 0.295811 | 0.357143 | 2380.52 | 0.190748 | 1280 | 50.3887ms | 5865 |
| Glaze | 2(Loss) | true | 5781.19 | 967.5 | 0.775194 | 0.0862069 | 2250 | 0.41815 | 40 | 113.676ms | 5865 |

----
### Update Center Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 6685.99 | 650 | 0.430687 | 0.478469 | 2507.84 | 0.352249 | 320 | 69.1306ms | 4557 |
| Jsonifier (two-stage) | 2(Loss) | true | 6390.06 | 680.102 | 0.547403 | 1.1715 | 67775.4 | 0.371966 | 4890 | 71.9821ms | 4557 |
| simdjson (ondemand) | 3(Loss) | true | 5407.02 | 803.75 | 0.225556 | 0.0777001 | 1051.72 | 0.440874 | 320 | 84.5619ms | 4557 |
| Glaze | 4(Loss) | true | 4544.73 | 956.25 | 0.294123 | 0.130548 | 2531.35 | 0.528473 | 320 | 110.826ms | 4557 |

----
### Update Center Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7888.18 | 550.938 | 0.514351 | 0.170455 | 2569.65 | 0.297996 | 320 | 62.9104ms | 4557 |
| Jsonifier (two-stage) | 2(Loss) | true | 7556.33 | 575.133 | 0.383058 | 0.514766 | 23734.1 | 0.31162 | 4890 | 65.2888ms | 4557 |
| simdjson (ondemand) | 3(Loss) | true | 5973.74 | 727.5 | 0.69054 | 0 | 2018.99 | 0.399866 | 80 | 79.859ms | 4557 |
| Glaze | 4(Loss) | true | 4938.52 | 880 | 0.727855 | 0 | 1641.03 | 0.483805 | 40 | 96.4334ms | 4557 |

----
### Update Center Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 7135.1 | 710 | 0.244651 | 0.175747 | 965.517 | 0.331274 | 320 | 75.606ms | 5312 |
| Jsonifier | 2(Loss) | true | 7082.1 | 715.312 | 0.288578 | 0.304878 | 1363.54 | 0.335279 | 320 | 77.243ms | 5312 |
| simdjson (ondemand) | 3(Loss) | true | 5964.29 | 849.375 | 0.445234 | 0.221239 | 4576.41 | 0.40273 | 320 | 101.86ms | 5312 |
| Glaze | 4(Loss) | true | 4510.56 | 1123.12 | 0.153642 | 0.66335 | 1905.71 | 0.535269 | 640 | 118.756ms | 5312 |

----
### Update Center Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 8203.92 | 617.5 | 0.344519 | 0.101112 | 1448.28 | 0.288645 | 320 | 68.7872ms | 5312 |
| Jsonifier | 2(Loss) | true | 8009.36 | 632.5 | 0.564644 | 0.998004 | 4081.5 | 0.295418 | 320 | 70.0189ms | 5312 |
| simdjson (ondemand) | 3(Loss) | true | 6660.2 | 760.625 | 0.404313 | 0.0822368 | 6052.82 | 0.357838 | 640 | 83.2714ms | 5312 |
| Glaze | 4(Loss) | true | 4882.81 | 1037.5 | 0.26472 | 0.0602773 | 2413.79 | 0.494347 | 320 | 112.415ms | 5312 |

----
### Minify Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Minify%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Minify%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Minify%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 21287.3 | 20917.5 | 0.195086 | 0.377044 | 66609 | 0.116177 | 40 | 2086.29ms | 466906 |
| simdjson (ondemand) | 2(Loss) | true | 18516 | 24048.1 | 0.339504 | 0.443743 | 4.2661e+06 | 0.133498 | 640 | 2231.5ms | 466906 |
| Glaze | 3(Loss) | true | 1728.79 | 257565 | 0.389639 | 0.303851 | 4.02864e+07 | 1.43194 | 40 | 6937.4ms | 466906 |

----
### Minify Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Minify%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Minify%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Minify%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 22780.2 | 19546.7 | 0.194282 | 0.205058 | 43264.4 | 0.108481 | 30 | 2006.82ms | 466906 |
| simdjson (ondemand) | 2(Loss) | true | 22286.7 | 19979.5 | 0.197313 | 0.0957099 | 3.97851e+06 | 0.110927 | 2560 | 2019.06ms | 466906 |
| Glaze | 3(Loss) | true | 1621.88 | 274542 | 0.384717 | 0.448082 | 1.42794e+09 | 1.52632 | 1280 | 6947.28ms | 466906 |

----
### Prettify Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Prettify%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Prettify%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Prettify%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Glaze | 1(Win) | true | 2927.69 | 227826 | 0.126145 | 0.947277 | 1.05719e+08 | 0.84546 | 1280 | 5833.19ms | 699405 |
| Jsonifier | 2(Loss) | true | 2446.18 | 272672 | 0.389774 | 0.23377 | 3.61456e+08 | 1.01169 | 320 | 7010.94ms | 699405 |
| simdjson (ondemand) | 3(Loss) | true | 1682.33 | 434962 | 0.402504 | 1.517 | 2.45207e+08 | 1.47095 | 80 | 5641.1ms | 767297 |

----
### Prettify Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Prettify%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Prettify%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Prettify%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4487.93 | 148622 | 0.296972 | 0.159003 | 1.24674e+08 | 0.551524 | 640 | 7685.25ms | 699405 |
| Glaze | 2(Loss) | true | 2946.86 | 226344 | 0.123343 | 0.380775 | 9.97644e+07 | 0.84004 | 1280 | 5836.29ms | 699405 |
| simdjson (ondemand) | 3(Loss) | true | 1643.59 | 445216 | 0.187096 | 1.50383 | 4.44072e+08 | 1.5058 | 640 | 5632.82ms | 767297 |

----
### Validate Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Minify%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Validate%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Validate%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4240.11 | 142039 | 0.204876 | 0.400241 | 5.41971e+07 | 0.583752 | 640 | 7296.3ms | 631514 |
| Glaze | 2(Loss) | true | 2419.78 | 248890 | 0.330697 | 1.53759 | 2.70978e+07 | 1.02305 | 40 | 6676.31ms | 631514 |
