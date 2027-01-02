# Json-Performance: Jsonifier (Fused vs Two-Stage) vs Glaze vs simdjson (AVX512, Intel)
Just a bit of performance profiling of some JSON libraries (compiled and run on Linux 7.0.0-1021-aws using the GCC 16.2.0 compiler).  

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
| **simdjson (reflection)** | `icelake` |
| **Glaze** | utf8: `AVX512BW`, escape: `AVX2`, float: `SSE4.1`, struct-skip: `AVX512BW` |

> **How the sampling/convergence works (Intel(R) Xeon(R) 6975P-C-AVX512):**  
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

<p align="left"><a href="./graphs/Linux-GCC/Bool%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Bool%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 895.205 | 508925 | 0.0763356 | 0.209383 | 9.65923e+07 | 4.07505 | 7.4658 | 1.37212 | 0.0462689 | 640 | 7746.7ms | 477723 |
| Glaze | 2(Loss) | true | 867.105 | 525417 | 0.0891355 | 0.323989 | 1.40375e+08 | 4.19531 | 8.55907 | 1.37212 | 0.0497935 | 640 | 7991.16ms | 477723 |
| simdjson (reflection) | 3(Loss) | true | 649.746 | 701185 | 0.126624 | 0.00213028 | 2.52258e+08 | 5.60536 | 18.6067 | 4.72134 | 0.0497578 | 320 | 5056.72ms | 477723 |
| simdjson (ondemand) | 4(Loss) | true | 390.023 | 1.16812e+06 | 0.602261 | 0.181293 | 7.91884e+09 | 9.34775 | 44.4472 | 8.74518 | 0.0508793 | 160 | 7962.43ms | 477723 |

----
### Bool Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Bool%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Bool%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1474.72 | 308935 | 0.242028 | 0.0535667 | 4.47254e+07 | 2.47993 | 6.2814 | 0.837651 | 2.96458e-05 | 80 | 5172.94ms | 477723 |
| simdjson (reflection) | 2(Loss) | true | 185.1 | 2.46133e+06 | 0.326189 | 0.370479 | 1.03133e+10 | 19.7042 | 93.8624 | 20.6682 | 0.0545721 | 160 | 7978.8ms | 477723 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 29.6489 | 1.53663e+07 | 0.503964 | 3.6536 | 1.7991e+11 | 38.8627 | 100.106 | 21.6265 | 0.0489543 | 30 | 11276.5ms | 477723 |

----
### Bool Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Bool%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Bool%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3485.06 | 130727 | 0.115956 | 0.220173 | 2.94124e+07 | 1.05 | 4.39637 | 0.209425 | 1.49358e-05 | 1280 | 8497.5ms | 477723 |
| simdjson (reflection) | 2(Loss) | true | 1060.37 | 429652 | 0.38291 | 0.0213576 | 4.33059e+08 | 3.4354 | 7.23367 | 1.20943 | 0.043772 | 160 | 6008.98ms | 477723 |
| Glaze | 3(Loss) | true | 524.331 | 868901 | 0.707868 | 0.0813959 | 3.02647e+09 | 6.9077 | 13.5602 | 2.51202 | 0.0478389 | 80 | 5990.25ms | 477723 |

----
### Double Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Double%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Double%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 575.709 | 2.364e+06 | 0.0736048 | 0.0618781 | 4.84427e+08 | 6.30824 | 14.0422 | 2.50512 | 0.098675 | 160 | 7709.01ms | 1427089 |
| Glaze | 2(Loss) | true | 568.192 | 2.39528e+06 | 0.066085 | 0.0576959 | 4.00902e+08 | 6.40605 | 19.0819 | 2.69886 | 0.095945 | 160 | 7784.38ms | 1427089 |
| simdjson (ondemand) | 3(Loss) | true | 353.889 | 3.84577e+06 | 0.0956089 | 0.255465 | 1.08157e+09 | 10.2777 | 39.858 | 7.80043 | 0.0980873 | 80 | 5947.59ms | 1427089 |
| simdjson (reflection) | 4(Loss) | true | 348.435 | 3.90598e+06 | 0.322667 | 0.0263016 | 6.35375e+09 | 10.4499 | 41.9581 | 8.14314 | 0.097597 | 40 | 6040.49ms | 1427089 |

----
### Double Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Double%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Double%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 360.995 | 3.56869e+06 | 0.181567 | 0.00404474 | 1.67938e+09 | 10.039 | 42.3166 | 7.83776 | 0.0489848 | 40 | 5497.55ms | 1350860 |
| simdjson (reflection) | 2(Loss) | true | 315.207 | 4.08709e+06 | 0.594452 | 0.0118729 | 1.77086e+10 | 11.5408 | 44.7894 | 7.82933 | 0.0515006 | 30 | 6287.98ms | 1350860 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 67.8767 | 1.89787e+07 | 0.854721 | 12.752 | 7.89407e+11 | 20.1674 | 46.2517 | 8.12348 | 0.029698 | 30 | 5342.11ms | 1350784 |

----
### Double Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Double%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Double%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 762.923 | 1.68861e+06 | 0.194133 | 0.138244 | 1.7194e+09 | 4.7611 | 11.9245 | 0.959714 | 0.045817 | 160 | 6605.28ms | 1350860 |
| Glaze | 2(Loss) | true | 638.973 | 2.01606e+06 | 0.135323 | 0.00749165 | 2.97721e+08 | 5.65522 | 15.7962 | 1.36027 | 0.0293741 | 40 | 9598.87ms | 1350784 |
| simdjson (reflection) | 3(Loss) | true | 602.279 | 2.13901e+06 | 0.0838947 | 0.0236613 | 2.57623e+08 | 6.04567 | 14.5529 | 0.874877 | 0.0497946 | 80 | 8851.86ms | 1350860 |

----
### Int64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Int64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Int64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 677.469 | 706171 | 0.0828016 | 0.0732006 | 1.09408e+08 | 5.39073 | 13.3854 | 2.27219 | 0.0784219 | 320 | 5118.09ms | 501648 |
| Glaze | 2(Loss) | true | 404.721 | 1.18207e+06 | 0.0775681 | 0.132605 | 1.34516e+08 | 9.00683 | 26.5386 | 2.99273 | 0.103205 | 160 | 8115.12ms | 501648 |
| simdjson (reflection) | 3(Loss) | true | 401.461 | 1.19167e+06 | 0.18917 | 0.236291 | 2.03271e+08 | 9.06108 | 31.9316 | 7.58479 | 0.109478 | 40 | 8313.89ms | 501648 |
| simdjson (ondemand) | 4(Loss) | true | 209.837 | 2.27991e+06 | 0.255582 | 0.0612709 | 1.01864e+09 | 17.3679 | 74.8005 | 13.7119 | 0.106325 | 30 | 7441.16ms | 501648 |

----
### Int64 Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Int64%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Int64%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 790.191 | 605434 | 0.166182 | 0.0325451 | 8.09827e+07 | 4.61762 | 13.7746 | 1.89119 | 0.0405894 | 80 | 8946.62ms | 501648 |
| simdjson (reflection) | 2(Loss) | true | 195.759 | 2.44387e+06 | 0.135825 | 0.198665 | 1.76293e+09 | 18.5987 | 93.8032 | 20.5089 | 0.0631678 | 160 | 7928.37ms | 501648 |
| Glaze | 3(Loss) | true | 33.1717 | 1.44222e+07 | 0.398125 | 1.00708 | 1.31875e+11 | 38.0171 | 101.476 | 21.1131 | 0.079638 | 40 | 10080.6ms | 501648 |

----
### Int64 Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Int64%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Int64%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1190.52 | 401850 | 0.0823149 | 0.000278401 | 7.00267e+07 | 3.07312 | 10.0306 | 0.979138 | 0.0355814 | 640 | 7805.57ms | 501648 |
| simdjson (reflection) | 2(Loss) | true | 890.068 | 537497 | 0.248254 | 0.112689 | 7.12206e+07 | 4.10635 | 12.6159 | 1.78988 | 0.0565236 | 40 | 7021.59ms | 501648 |
| Glaze | 3(Loss) | true | 487.459 | 981433 | 0.279212 | 0.43618 | 1.20146e+09 | 7.47924 | 19.3432 | 2.8611 | 0.0783235 | 160 | 6424.72ms | 501648 |

----
### String Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/String%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/String%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1537.14 | 3.80139e+06 | 0.121026 | 0.321613 | 6.34988e+08 | 2.37003 | 7.84641 | 1.57907 | 0.0230078 | 30 | 5960.49ms | 6127099 |
| simdjson (ondemand) | 2(Loss) | true | 1121.9 | 5.20836e+06 | 0.0713705 | 0.087058 | 1.10543e+09 | 3.24603 | 10.5897 | 1.95402 | 0.0228094 | 80 | 8016.89ms | 6127099 |
| simdjson (reflection) | 3(Loss) | true | 1105.38 | 5.28617e+06 | 0.170985 | 0.119351 | 3.26783e+09 | 3.29973 | 10.6883 | 2.11577 | 0.0389352 | 40 | 8122.26ms | 6127099 |
| Glaze | 4(Loss) | true | 1002.18 | 5.83053e+06 | 0.361831 | 0.105378 | 1.33521e+10 | 3.63891 | 12.6078 | 2.48067 | 0.0385349 | 30 | 8929.41ms | 6127099 |

----
### String Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/String%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/String%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3161.23 | 1.84841e+06 | 0.0647437 | 0.00889604 | 2.29146e+08 | 1.1505 | 3.08571 | 0.467406 | 0.0141356 | 160 | 6052.46ms | 6127099 |
| Glaze | 2(Loss) | true | 1621.5 | 3.60361e+06 | 0.196101 | 0.0315464 | 1.49815e+09 | 2.24587 | 7.75874 | 1.33636 | 0.0258326 | 30 | 5589.78ms | 6127099 |
| simdjson (reflection) | 3(Loss) | true | 1490.92 | 3.91924e+06 | 0.0975229 | 0.1698 | 5.84354e+08 | 2.44879 | 7.40398 | 1.38085 | 0.0293293 | 40 | 6078.48ms | 6127099 |
| simdjson (ondemand) | 4(Loss) | true | 1457.52 | 4.00903e+06 | 0.109861 | 0.150493 | 5.81958e+08 | 2.4917 | 7.29287 | 1.2178 | 0.0149334 | 30 | 6218.26ms | 6127099 |

----
### String Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/String%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/String%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1602.32 | 3.64675e+06 | 0.0953607 | 0.181443 | 4.83739e+08 | 2.27327 | 6.77154 | 1.41255 | 0.021314 | 40 | 5652.7ms | 6127099 |
| Glaze | 2(Loss) | true | 1432.5 | 4.07906e+06 | 0.125834 | 0.627473 | 7.90382e+08 | 2.54375 | 9.69446 | 1.99614 | 0.0265847 | 30 | 6370.48ms | 6127095 |
| simdjson (reflection) | 3(Loss) | true | 1362.67 | 4.2881e+06 | 0.237451 | 0.510621 | 8.29407e+09 | 2.67059 | 9.086 | 1.85599 | 0.0235772 | 80 | 6546.17ms | 6127099 |

----
### String Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/String%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/String%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4233.99 | 1.38008e+06 | 0.288964 | 0.355762 | 1.27229e+09 | 0.854305 | 1.72082 | 0.22585 | 0.0134029 | 80 | 6969.74ms | 6127099 |
| simdjson (reflection) | 2(Loss) | true | 3599.59 | 1.62331e+06 | 0.123078 | 0.00339033 | 6.38681e+08 | 1.0118 | 2.23994 | 0.275309 | 0.0195548 | 160 | 8491.6ms | 6127099 |
| Glaze | 3(Loss) | true | 3159.39 | 1.84949e+06 | 0.0994502 | 0.00582492 | 5.41296e+08 | 1.15436 | 2.74619 | 0.417977 | 0.0248842 | 160 | 8815.47ms | 6127095 |

----
### Uint64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Uint64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Uint64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 661.053 | 724176 | 0.0827335 | 0.0543922 | 1.14869e+08 | 5.5024 | 13.1673 | 2.07044 | 0.0812315 | 320 | 5197.63ms | 501973 |
| simdjson (reflection) | 2(Loss) | true | 435.923 | 1.09817e+06 | 0.0678791 | 0.0233274 | 1.77813e+08 | 8.36097 | 28.5348 | 6.38665 | 0.109332 | 320 | 7610.96ms | 501973 |
| Glaze | 3(Loss) | true | 431.423 | 1.10963e+06 | 0.0829788 | 0.133435 | 1.35646e+08 | 8.44167 | 23.1399 | 3.1909 | 0.100324 | 160 | 7638.39ms | 501973 |
| simdjson (ondemand) | 4(Loss) | true | 208.303 | 2.29819e+06 | 0.129686 | 0.096536 | 7.10631e+08 | 17.4618 | 73.5697 | 13.8981 | 0.104967 | 80 | 7464.09ms | 501973 |

----
### Uint64 Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Uint64%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Uint64%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 827.644 | 578411 | 0.0720068 | 0.0774117 | 1.1102e+08 | 4.40885 | 12.1645 | 1.88027 | 0.0430028 | 640 | 8649.87ms | 501973 |
| simdjson (reflection) | 2(Loss) | true | 196.984 | 2.43024e+06 | 0.122782 | 0.360129 | 1.42459e+09 | 18.4537 | 91.1833 | 20.3354 | 0.0609807 | 160 | 7849.08ms | 501973 |
| Glaze | 3(Loss) | true | 157.293 | 3.04348e+06 | 0.245048 | 0.297848 | 4.44975e+09 | 23.0803 | 99.1898 | 21.3052 | 0.0808196 | 80 | 9752.12ms | 501973 |

----
### Uint64 Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Uint64%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Uint64%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1300.92 | 367986 | 0.308841 | 0.212804 | 1.03329e+08 | 2.79565 | 8.63099 | 0.978565 | 0.0361958 | 80 | 7407.02ms | 501973 |
| simdjson (reflection) | 2(Loss) | true | 808.305 | 592250 | 1.60287 | 0.450213 | 2.7035e+09 | 4.50297 | 11.2872 | 1.78898 | 0.0588222 | 30 | 7058.37ms | 501973 |
| Glaze | 3(Loss) | true | 508.221 | 941949 | 0.377472 | 0.0257777 | 2.02276e+09 | 7.1518 | 17.8 | 2.8596 | 0.0787947 | 160 | 6230.61ms | 501973 |

----
### Apache Builds Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1217.15 | 74163.7 | 0.127764 | 0.159392 | 1.14924e+07 | 3.00754 | 11.5999 | 2.34596 | 0.01716 | 1280 | 8228.75ms | 94653 |
| Jsonifier (two-stage) | 2(Loss) | true | 1189.5 | 75887.4 | 0.12001 | 0.0112592 | 1.06166e+07 | 3.07447 | 13.7721 | 2.79213 | 0.0124625 | 1280 | 8335.41ms | 94653 |
| Glaze | 3(Loss) | true | 1068.18 | 84506.3 | 0.090168 | 0.198446 | 1.48635e+07 | 3.42951 | 15.4926 | 3.16445 | 0.0186247 | 2560 | 8768.94ms | 94653 |
| simdjson (ondemand) | 4(Loss) | true | 964.384 | 93601.9 | 0.110127 | 0.0868667 | 2.72017e+07 | 3.79118 | 13.7294 | 2.86159 | 0.0199918 | 2560 | 9218.65ms | 94653 |
| simdjson (reflection) | 5(Loss) | true | 950.178 | 95001.3 | 0.088394 | 0.240932 | 9.0264e+06 | 3.84848 | 13.3402 | 2.61316 | 0.0169245 | 1280 | 9094.92ms | 94653 |

----
### Apache Builds Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2039.88 | 44251.6 | 0.192242 | 0.222083 | 1.85266e+07 | 1.79437 | 7.69565 | 1.45706 | 0.00563325 | 2560 | 7497.77ms | 94653 |
| Jsonifier (two-stage) | 2(Loss) | true | 1688.53 | 53459.7 | 0.0824782 | 0.0178744 | 4.97703e+06 | 2.17348 | 9.87592 | 1.90421 | 0.00854758 | 2560 | 7967.09ms | 94653 |
| Glaze | 3(Loss) | true | 1514.09 | 59618.9 | 0.0899284 | 0.0268561 | 7.35873e+06 | 2.41351 | 11.8235 | 2.32595 | 0.00977477 | 2560 | 8288.87ms | 94653 |
| simdjson (ondemand) | 4(Loss) | true | 1390.01 | 64940.7 | 0.111524 | 0.45822 | 6.71393e+06 | 2.62519 | 9.94328 | 1.9891 | 0.0084514 | 1280 | 8518.06ms | 94653 |
| simdjson (reflection) | 5(Loss) | true | 1288.87 | 70036.8 | 0.135564 | 0.0878764 | 5.76926e+06 | 2.86004 | 10.3448 | 1.91191 | 0.00604091 | 640 | 8747.03ms | 94653 |

----
### Apache Builds Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 17796.7 | 5072.2 | 0.193635 | 0.0894495 | 471705 | 0.211635 | 1.1555 | 0.18085 | 0.000402588 | 4890 | 9178.65ms | 94653 |
| simdjson (reflection) | 2(Loss) | true | 11139.1 | 8103.73 | 0.150578 | 0.343684 | 381182 | 0.336107 | 1.81408 | 0.261439 | 0.000117741 | 2560 | 9415.51ms | 94653 |
| Glaze | 3(Loss) | true | 4426.57 | 20392.3 | 0.424666 | 0.0999377 | 1.19991e+06 | 0.833846 | 4.32037 | 0.687997 | 0.000637592 | 160 | 5465.45ms | 94653 |

----
### Apache Builds Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 18821.4 | 4796.03 | 0.148524 | 0.0658186 | 248120 | 0.201663 | 1.14929 | 0.179466 | 0.000341517 | 4890 | 9099.72ms | 94653 |
| simdjson (reflection) | 2(Loss) | true | 11334.1 | 7964.3 | 0.135927 | 0.235121 | 573082 | 0.33002 | 1.8074 | 0.259918 | 7.74068e-05 | 4890 | 9374.59ms | 94653 |
| Glaze | 3(Loss) | true | 5223.3 | 17281.8 | 0.160772 | 0.0341238 | 988122 | 0.7081 | 4.26541 | 0.67589 | 0.000379841 | 1280 | 5278.64ms | 94653 |

----
### Apache Builds Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1536.21 | 77349.4 | 0.0882643 | 0.106868 | 1.19323e+07 | 2.39549 | 9.86944 | 2.0097 | 0.0113046 | 2560 | 8404.84ms | 124597 |
| simdjson (ondemand) | 2(Loss) | true | 1284.46 | 92509.8 | 0.084487 | 0.0660094 | 7.81925e+06 | 2.86696 | 10.6805 | 2.19128 | 0.013459 | 1280 | 9156.39ms | 124597 |
| Jsonifier (two-stage) | 3(Loss) | true | 1265.73 | 93878.9 | 0.141861 | 0.0550573 | 1.13513e+07 | 2.91293 | 11.1724 | 2.1977 | 0.0167715 | 640 | 9038.23ms | 124597 |
| simdjson (reflection) | 4(Loss) | true | 1236.64 | 96086.6 | 0.167358 | 0.214715 | 8.27501e+06 | 2.98206 | 10.3699 | 1.99801 | 0.0127257 | 320 | 9179.16ms | 124597 |
| Glaze | 5(Loss) | true | 1181.28 | 100590 | 0.294867 | 0.113079 | 7.03808e+06 | 3.12886 | 13.7975 | 2.81546 | 0.0166436 | 80 | 9581.36ms | 124597 |

----
### Apache Builds Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2353.04 | 50498.5 | 0.16605 | 0.155625 | 4.50003e+06 | 1.566 | 6.9079 | 1.33501 | 0.00528992 | 640 | 7769.14ms | 124597 |
| simdjson (ondemand) | 2(Loss) | true | 1796.84 | 66130 | 0.111793 | 0.10222 | 6.99582e+06 | 2.04165 | 7.78842 | 1.52393 | 0.00637554 | 1280 | 8540.15ms | 124597 |
| Jsonifier (two-stage) | 3(Loss) | true | 1768.91 | 67174.2 | 0.153078 | 0.196513 | 6.76718e+06 | 2.07944 | 8.20303 | 1.52104 | 0.0104274 | 640 | 8676.96ms | 124597 |
| simdjson (reflection) | 4(Loss) | true | 1647.98 | 72103.4 | 0.0789911 | 0.226863 | 8.3044e+06 | 2.22837 | 8.10321 | 1.46906 | 0.00454083 | 2560 | 8907.32ms | 124597 |
| Glaze | 5(Loss) | true | 1590.64 | 74702.5 | 0.179386 | 0.0576706 | 5.7464e+06 | 2.32275 | 11.0068 | 2.17804 | 0.00998504 | 320 | 9089.32ms | 124597 |

----
### Apache Builds Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 17326.6 | 7487.61 | 0.288025 | 0.0425258 | 297664 | 0.215306 | 1.11842 | 0.209281 | 0.000263658 | 640 | 9402.03ms | 136037 |
| Glaze | 2(Loss) | true | 4546.63 | 28542.5 | 0.10048 | 0.287782 | 2.10561e+06 | 0.808637 | 4.42756 | 0.750676 | 0.000598054 | 2560 | 5873.01ms | 136076 |
| simdjson (reflection) | 3(Loss) | true | 443.67 | 292413 | 0.133662 | 0.0595909 | 1.95532e+08 | 8.18011 | 32.8189 | 7.02949 | 0.0326282 | 1280 | 9854.76ms | 136037 |

----
### Apache Builds Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 16928 | 7663.94 | 0.120212 | 0.0921783 | 415056 | 0.222355 | 1.11379 | 0.208245 | 0.000211862 | 4890 | 9377.89ms | 136037 |
| Glaze | 2(Loss) | true | 5114.02 | 25375.8 | 0.149643 | 0.353532 | 1.8457e+06 | 0.719865 | 4.3883 | 0.742277 | 0.000543865 | 1280 | 5736.29ms | 136076 |
| simdjson (reflection) | 3(Loss) | true | 443.298 | 292659 | 0.233798 | 0.20262 | 1.49815e+08 | 8.27364 | 32.8189 | 7.02938 | 0.0331361 | 320 | 9870.52ms | 136037 |

----
### Apache Builds Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 2010.45 | 44899.6 | 0.253793 | 0.135334 | 4.15523e+06 | 1.83526 | 8.5947 | 1.72747 | 0.00560201 | 320 | 6730.94ms | 94653 |
| Jsonifier | 2(Loss) | true | 1946.92 | 46364.7 | 0.150655 | 0.117374 | 3.12262e+06 | 1.89188 | 7.4015 | 1.4109 | 0.00395846 | 640 | 6744.1ms | 94653 |
| simdjson (reflection) | 3(Loss) | true | 1840.91 | 49034.5 | 0.132169 | 0.177262 | 5.37616e+06 | 1.98958 | 7.98324 | 1.47162 | 0.00594042 | 1280 | 6965.71ms | 94653 |
| Glaze | 4(Loss) | true | 1687.26 | 53499.9 | 0.534235 | 0.112229 | 6.53523e+06 | 2.17145 | 10.6173 | 2.04239 | 0.00863206 | 80 | 7142.25ms | 94653 |
| simdjson (ondemand) | 5(Loss) | true | 1556.76 | 57984.7 | 0.211284 | 0.217708 | 4.80299e+06 | 2.35958 | 8.82318 | 1.791 | 0.0118084 | 320 | 7418.15ms | 94653 |

----
### Apache Builds Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 2508.63 | 35983.1 | 0.146442 | 0.0583471 | 3.55416e+06 | 1.45927 | 6.8319 | 1.30801 | 0.00465408 | 1280 | 6633.08ms | 94653 |
| Jsonifier | 2(Loss) | true | 2480.49 | 36391.2 | 0.100625 | 0.0983238 | 3.43277e+06 | 1.48578 | 5.64048 | 0.991853 | 0.00257334 | 2560 | 6580.81ms | 94653 |
| simdjson (reflection) | 3(Loss) | true | 2219.03 | 40679.1 | 0.20276 | 0.585259 | 1.7416e+07 | 1.66298 | 6.68375 | 1.16506 | 0.00446612 | 2560 | 6827.74ms | 94653 |
| simdjson (ondemand) | 4(Loss) | true | 2048.99 | 44055 | 0.183033 | 0.398937 | 4.1613e+06 | 1.79366 | 6.97475 | 1.35035 | 0.00652612 | 640 | 7025.14ms | 94653 |
| Glaze | 5(Loss) | true | 2032.02 | 44422.8 | 0.158191 | 0.122538 | 6.32099e+06 | 1.8186 | 8.80693 | 1.6107 | 0.0083839 | 1280 | 7070.09ms | 94653 |

----
### Apache Builds Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (reflection) | 1(Win) | true | 2370.62 | 50124.1 | 0.107649 | 0.0586093 | 3.72671e+06 | 1.55307 | 6.29646 | 1.13079 | 0.00456687 | 1280 | 6982.14ms | 124597 |
| Jsonifier (two-stage) | 2(Loss) | true | 2208.71 | 53798.4 | 0.107557 | 0.241025 | 8.5715e+06 | 1.65525 | 7.29804 | 1.39027 | 0.00513168 | 2560 | 7203.37ms | 124597 |
| Jsonifier | 3(Loss) | true | 2100.68 | 56565 | 0.139648 | 0.209292 | 3.99339e+06 | 1.75902 | 6.67035 | 1.29626 | 0.00495284 | 640 | 7269.83ms | 124597 |
| simdjson (ondemand) | 4(Loss) | true | 2070.53 | 57388.8 | 0.182285 | 0.141435 | 7.0038e+06 | 1.76169 | 6.93978 | 1.37495 | 0.00618976 | 640 | 7303.49ms | 124597 |
| Glaze | 5(Loss) | true | 1725.95 | 68846.1 | 0.187221 | 0.0580624 | 1.06327e+07 | 2.12184 | 9.86096 | 1.94188 | 0.010405 | 640 | 7937.7ms | 124597 |

----
### Apache Builds Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (reflection) | 1(Win) | true | 2775.17 | 42817.2 | 0.093676 | 0.0822381 | 4.11844e+06 | 1.32416 | 5.30943 | 0.897895 | 0.00353859 | 2560 | 6980.99ms | 124597 |
| Jsonifier (two-stage) | 2(Loss) | true | 2740.41 | 43360.3 | 0.180481 | 0.0747029 | 3.91945e+06 | 1.3445 | 5.96198 | 1.07245 | 0.00427656 | 640 | 6943.39ms | 124597 |
| simdjson (ondemand) | 3(Loss) | true | 2620 | 45353 | 0.17892 | 0.0251769 | 8.42831e+06 | 1.40852 | 5.53523 | 1.03945 | 0.00488368 | 1280 | 7044.39ms | 124597 |
| Jsonifier | 4(Loss) | true | 2544.06 | 46706.8 | 0.110192 | 0.00735025 | 6.78109e+06 | 1.45324 | 5.33241 | 0.977938 | 0.00414541 | 2560 | 7103.31ms | 124597 |
| Glaze | 5(Loss) | true | 2132.42 | 55723 | 0.177285 | 0.505435 | 1.24917e+07 | 1.73264 | 8.47716 | 1.61222 | 0.00643571 | 1280 | 7550.92ms | 124597 |

----
### Canada Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 812.582 | 2.64188e+06 | 0.102844 | 0.0290569 | 2.95289e+08 | 4.48815 | 25.0796 | 4.90925 | 0.00851117 | 40 | 8536.19ms | 2251027 |
| Jsonifier (two-stage) | 2(Loss) | true | 746.372 | 2.87624e+06 | 0.223661 | 0.0540905 | 1.65536e+09 | 4.87227 | 26.5053 | 5.264 | 0.00900256 | 40 | 9279.64ms | 2251027 |
| simdjson (ondemand) | 3(Loss) | true | 664.65 | 3.22989e+06 | 0.375208 | 0.0583879 | 1.17492e+10 | 5.48826 | 27.2361 | 5.0657 | 0.0118374 | 80 | 5026.13ms | 2251027 |
| simdjson (reflection) | 4(Loss) | true | 651.535 | 3.29491e+06 | 0.165243 | 0.141677 | 2.37149e+09 | 5.59677 | 26.7169 | 4.93588 | 0.00869672 | 80 | 5110.29ms | 2251027 |
| Glaze | 5(Loss) | true | 645.33 | 3.32659e+06 | 0.14854 | 0.0136919 | 1.95334e+09 | 5.65918 | 30.4172 | 5.72434 | 0.0125086 | 80 | 5158.16ms | 2251027 |

----
### Canada Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 997.89 | 2.15129e+06 | 0.0899536 | 0.0117972 | 2.99587e+08 | 3.66138 | 20.4229 | 3.78052 | 0.00787149 | 80 | 8489.37ms | 2251027 |
| Jsonifier (two-stage) | 2(Loss) | true | 898.656 | 2.38884e+06 | 0.141195 | 0.131077 | 3.413e+08 | 4.05182 | 21.8451 | 4.1373 | 0.00836578 | 30 | 9242.86ms | 2251027 |
| simdjson (ondemand) | 3(Loss) | true | 832.464 | 2.57878e+06 | 0.0697973 | 0.0929106 | 5.18356e+08 | 4.38535 | 22.5069 | 3.92126 | 0.00855126 | 160 | 9848.68ms | 2251027 |
| simdjson (reflection) | 4(Loss) | true | 775.956 | 2.76658e+06 | 0.235419 | 0.21053 | 1.69679e+09 | 4.70254 | 22.0266 | 3.79955 | 0.00688788 | 40 | 5049.86ms | 2251027 |
| Glaze | 5(Loss) | true | 769.677 | 2.78915e+06 | 0.0999619 | 0.42598 | 2.33204e+08 | 4.75429 | 25.7391 | 4.59406 | 0.0113133 | 30 | 5133.01ms | 2251027 |

----
### Canada Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1237.21 | 1.61128e+06 | 0.0948393 | 0.65025 | 3.73626e+08 | 2.95456 | 10.2892 | 0.802336 | 0.00580905 | 160 | 5328.6ms | 2090326 |
| simdjson (reflection) | 2(Loss) | true | 1105.61 | 1.80308e+06 | 0.131979 | 0.095244 | 2.26514e+08 | 3.30553 | 10.366 | 0.491598 | 0.00482837 | 40 | 5891.53ms | 2090326 |
| Glaze | 3(Loss) | true | 1065.54 | 1.8708e+06 | 0.0648834 | 0.00863395 | 2.35744e+08 | 3.42387 | 9.6751 | 0.598311 | 0.0114328 | 160 | 6108.66ms | 2090234 |

----
### Canada Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1236.53 | 1.61217e+06 | 0.12779 | 0.0540609 | 3.39549e+08 | 2.95668 | 10.2889 | 0.802268 | 0.00581714 | 80 | 5301.92ms | 2090326 |
| Glaze | 2(Loss) | true | 1138.55 | 1.75083e+06 | 0.0693642 | 0.0946146 | 2.35982e+08 | 3.20748 | 9.67061 | 0.59731 | 0.0114138 | 160 | 5771.11ms | 2090234 |
| simdjson (reflection) | 3(Loss) | true | 1105.83 | 1.80271e+06 | 0.0701241 | 0.013846 | 2.55684e+08 | 3.30581 | 10.3657 | 0.491531 | 0.00477672 | 160 | 5956.23ms | 2090326 |

----
### Canada Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1662.24 | 3.08276e+06 | 0.0628545 | 0.0183347 | 6.00722e+08 | 2.19556 | 12.253 | 2.34833 | 0.00346566 | 160 | 9879.47ms | 5373214 |
| Jsonifier (two-stage) | 2(Loss) | true | 1630.75 | 3.14229e+06 | 0.072865 | 0.0290691 | 4.19392e+08 | 2.23417 | 11.8066 | 2.21526 | 0.00384406 | 80 | 10075.1ms | 5373214 |
| simdjson (ondemand) | 3(Loss) | true | 1511.47 | 3.39028e+06 | 0.0954253 | 0.0980766 | 8.37315e+08 | 2.40848 | 11.9917 | 2.15855 | 0.00496103 | 80 | 5275.35ms | 5373214 |
| simdjson (reflection) | 4(Loss) | true | 1461.26 | 3.50676e+06 | 0.160326 | 0.0712433 | 2.52877e+09 | 2.49394 | 11.7744 | 2.10399 | 0.00367872 | 80 | 5436.32ms | 5373214 |
| Glaze | 5(Loss) | true | 1216.85 | 4.2111e+06 | 0.0700698 | 0.146353 | 6.96535e+08 | 2.99401 | 16.0354 | 2.9594 | 0.00514108 | 80 | 6502.64ms | 5373214 |

----
### Canada Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1969.7 | 2.60156e+06 | 0.0863711 | 0.147364 | 4.03918e+08 | 1.8457 | 10.3004 | 1.87665 | 0.00320439 | 80 | 9881.85ms | 5373214 |
| Jsonifier (two-stage) | 2(Loss) | true | 1935.13 | 2.64804e+06 | 0.0807186 | 0.0447593 | 3.65499e+08 | 1.88783 | 9.85419 | 1.74369 | 0.0035749 | 80 | 10032.8ms | 5373214 |
| simdjson (ondemand) | 3(Loss) | true | 1841.84 | 2.78217e+06 | 0.0648822 | 0.0197761 | 2.6068e+08 | 1.98076 | 10.0102 | 1.67914 | 0.00358236 | 80 | 5069.92ms | 5373214 |
| simdjson (reflection) | 4(Loss) | true | 1710.96 | 2.99498e+06 | 0.265927 | 0.169713 | 5.07461e+09 | 2.13208 | 9.80887 | 1.6281 | 0.00287 | 80 | 5352.17ms | 5373214 |
| Glaze | 5(Loss) | true | 1380.95 | 3.71071e+06 | 0.0915843 | 0.256772 | 3.4648e+08 | 2.63961 | 14.0752 | 2.4869 | 0.00467455 | 30 | 6526.64ms | 5373214 |

----
### Canada Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3251.88 | 1.95375e+06 | 0.141185 | 0.316464 | 1.21741e+09 | 1.12165 | 3.86525 | 0.427626 | 0.00198477 | 160 | 6372.1ms | 6661989 |
| Glaze | 2(Loss) | true | 2330.35 | 2.72632e+06 | 0.10137 | 0.0231895 | 2.29136e+08 | 1.56424 | 4.46039 | 0.523086 | 0.00362627 | 30 | 8765.65ms | 6661897 |
| simdjson (reflection) DID NOT CONVERGE | -(Loss) | false | 252.772 | 2.51348e+07 | 0.509642 | 2.96988 | 4.92269e+11 | 11.8404 | 35.7611 | 4.59651 | 0.0111869 | 30 | 7708.41ms | 6661989 |

----
### Canada Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3345.98 | 1.89881e+06 | 0.109396 | 0.0861422 | 1.29445e+08 | 1.09112 | 3.78055 | 0.410702 | 0.00190568 | 30 | 6233.49ms | 6661989 |
| Glaze | 2(Loss) | true | 2935.42 | 2.16435e+06 | 0.103348 | 0.0616046 | 8.00541e+08 | 1.2431 | 4.45873 | 0.522706 | 0.00361386 | 160 | 7021.79ms | 6661897 |
| simdjson (reflection) | 3(Loss) | true | 329.289 | 1.92942e+07 | 0.630032 | 1.33821 | 4.43301e+11 | 11.0575 | 35.7604 | 4.59572 | 0.0108159 | 30 | 5871.84ms | 6661989 |

----
### Canada Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 19383.7 | 110750 | 0.167716 | 0.0594819 | 2.2081e+07 | 0.188937 | 0.516228 | 0.0626039 | 5.31285e-06 | 640 | 5268.54ms | 2251027 |
| Glaze | 2(Loss) | true | 12533.8 | 171276 | 0.1445 | 0.0357856 | 3.92024e+07 | 0.291337 | 0.93007 | 0.112478 | 0.000236786 | 640 | 6814.62ms | 2251027 |
| Jsonifier (two-stage) | 3(Loss) | true | 8780.01 | 244504 | 0.0845183 | 0.175278 | 5.46617e+07 | 0.41633 | 1.79424 | 0.105635 | 6.91663e-06 | 1280 | 8789.38ms | 2251027 |
| simdjson (reflection) | 4(Loss) | true | 7317.5 | 293371 | 0.0870787 | 0.202767 | 8.35352e+07 | 0.498731 | 2.33742 | 0.359672 | 6.93225e-06 | 1280 | 9989.7ms | 2251027 |
| simdjson (ondemand) | 5(Loss) | true | 7184.6 | 298798 | 0.179019 | 0.270314 | 9.15598e+07 | 0.507731 | 2.33749 | 0.359695 | 8.48779e-06 | 320 | 5071.4ms | 2251027 |

----
### Canada Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 19421.2 | 110536 | 0.241239 | 0.0412732 | 2.2754e+07 | 0.188467 | 0.516169 | 0.0625893 | 3.0736e-06 | 320 | 5275.64ms | 2251027 |
| Glaze | 2(Loss) | true | 12548.5 | 171076 | 0.260579 | 0.0220236 | 3.17963e+07 | 0.291631 | 0.930003 | 0.112463 | 0.000235318 | 160 | 6829.23ms | 2251027 |
| Jsonifier (two-stage) | 3(Loss) | true | 8772.64 | 244709 | 0.1022 | 0.183089 | 8.006e+07 | 0.414646 | 1.79418 | 0.105621 | 5.29619e-06 | 1280 | 8782.64ms | 2251027 |
| simdjson (reflection) | 4(Loss) | true | 7312.77 | 293561 | 0.129651 | 0.0531219 | 9.27101e+07 | 0.499166 | 2.33736 | 0.359657 | 4.75339e-06 | 640 | 5002.68ms | 2251027 |
| simdjson (ondemand) | 5(Loss) | true | 7212.75 | 297632 | 0.172289 | 0.147928 | 8.41445e+07 | 0.506013 | 2.33741 | 0.359679 | 6.22216e-06 | 320 | 5060.34ms | 2251027 |

----
### Canada Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 20715.7 | 247363 | 0.138073 | 0.0491041 | 7.46565e+07 | 0.176701 | 0.515978 | 0.0625661 | 3.0324e-06 | 640 | 8849.02ms | 5373214 |
| Glaze | 2(Loss) | true | 13462.5 | 380634 | 0.196149 | 0.234474 | 1.78378e+08 | 0.270164 | 0.922312 | 0.109455 | 2.52351e-06 | 320 | 6117.18ms | 5373214 |
| Jsonifier (two-stage) | 3(Loss) | true | 9783.43 | 523773 | 0.0870387 | 0.0412634 | 6.65059e+07 | 0.37384 | 1.24443 | 0.0624134 | 3.01844e-06 | 320 | 7902.06ms | 5373214 |
| simdjson (reflection) STATISTICAL TIE | 4(Tie) | true | 8778.48 | 583734 | 0.0867504 | 0.00119756 | 8.20583e+07 | 0.415693 | 1.56029 | 0.186995 | 3.14116e-06 | 320 | 8685.14ms | 5373214 |
| simdjson (ondemand) STATISTICAL TIE | 4(Tie) | true | 8771.19 | 584219 | 0.127107 | 0.00151589 | 8.82283e+07 | 0.415362 | 1.56032 | 0.187005 | 3.82104e-06 | 160 | 8723.97ms | 5373214 |

----
### Canada Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 20571.1 | 249102 | 0.191771 | 0.01775 | 1.4605e+08 | 0.17759 | 0.515952 | 0.06256 | 2.11727e-06 | 640 | 8864.7ms | 5373214 |
| Glaze | 2(Loss) | true | 13382.6 | 382909 | 0.141985 | 0.24828 | 1.8917e+08 | 0.272717 | 0.922283 | 0.109449 | 1.62031e-06 | 640 | 6121.9ms | 5373214 |
| Jsonifier (two-stage) | 3(Loss) | true | 9810.28 | 522339 | 0.0847721 | 0.0184586 | 6.27424e+07 | 0.372709 | 1.24441 | 0.0624073 | 2.15886e-06 | 320 | 7900.15ms | 5373214 |
| simdjson (reflection) STATISTICAL TIE | 4(Tie) | true | 8798.69 | 582393 | 0.065027 | 0.0473966 | 9.17909e+07 | 0.414886 | 1.56026 | 0.186989 | 2.23359e-06 | 640 | 8693.48ms | 5373214 |
| simdjson (ondemand) STATISTICAL TIE | 4(Tie) | true | 8783 | 583434 | 0.112037 | 0.00750082 | 1.36728e+08 | 0.415669 | 1.56029 | 0.186998 | 2.92423e-06 | 320 | 8667.77ms | 5373214 |

----
### CitmCatalog Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1805.88 | 264205 | 0.108735 | 0.0710826 | 5.28204e+07 | 2.02647 | 8.64901 | 1.76046 | 0.0128742 | 640 | 9021.13ms | 500299 |
| Jsonifier (two-stage) | 2(Loss) | true | 1504.66 | 317097 | 0.131396 | 0.0392014 | 1.11104e+08 | 2.41633 | 9.83681 | 2.02294 | 0.0143075 | 640 | 5245.24ms | 500299 |
| Glaze | 3(Loss) | true | 1329.81 | 358790 | 0.139986 | 0.0479986 | 8.07235e+07 | 2.73946 | 11.8107 | 2.30436 | 0.0139129 | 320 | 5710.98ms | 500299 |
| simdjson (reflection) | 4(Loss) | true | 1281.1 | 372431 | 0.102868 | 0.0644612 | 9.39354e+07 | 2.85307 | 10.9568 | 2.10155 | 0.014724 | 640 | 5941.08ms | 500299 |
| simdjson (ondemand) | 5(Loss) | true | 1128.93 | 422633 | 0.126823 | 0.0472209 | 9.19338e+07 | 3.23459 | 12.5698 | 2.31286 | 0.0162574 | 320 | 6620.28ms | 500299 |

----
### CitmCatalog Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2321.83 | 205494 | 0.196689 | 0.0101762 | 5.2277e+07 | 1.57421 | 7.56723 | 1.4937 | 0.00802709 | 320 | 8682.21ms | 500299 |
| Jsonifier (two-stage) | 2(Loss) | true | 1894.71 | 251818 | 0.115144 | 0.0391663 | 5.38069e+07 | 1.93018 | 8.76463 | 1.75825 | 0.00952245 | 640 | 5097.19ms | 500299 |
| Glaze | 3(Loss) | true | 1593.71 | 299378 | 0.174494 | 0.0674498 | 8.73277e+07 | 2.30104 | 10.73 | 2.03715 | 0.0092009 | 320 | 5530.07ms | 500299 |
| simdjson (reflection) | 4(Loss) | true | 1573.04 | 303313 | 0.121994 | 0.211962 | 8.76276e+07 | 2.31719 | 9.86182 | 1.82754 | 0.00936484 | 640 | 5628.04ms | 500299 |
| simdjson (ondemand) | 5(Loss) | true | 1388.72 | 343571 | 0.136165 | 0.32364 | 7.00345e+07 | 2.63341 | 11.3793 | 2.01488 | 0.00936176 | 320 | 6186.17ms | 500299 |

----
### CitmCatalog Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (reflection) | 1(Win) | true | 8570.57 | 55669.8 | 0.111588 | 0.0650183 | 9.87911e+06 | 0.427951 | 1.90081 | 0.215869 | 0.00173325 | 2560 | 7338.01ms | 500299 |
| Jsonifier | 2(Loss) | true | 8083.91 | 59021.2 | 0.0984563 | 0.0379586 | 8.64457e+06 | 0.455284 | 1.95026 | 0.222283 | 0.00183343 | 2560 | 7535.9ms | 500299 |
| Glaze | 3(Loss) | true | 3467.92 | 137582 | 0.186359 | 0.189713 | 8.41459e+07 | 1.05712 | 4.19982 | 0.586581 | 0.00111248 | 1280 | 5856.89ms | 500299 |

----
### CitmCatalog Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (reflection) | 1(Win) | true | 8581.34 | 55600 | 0.272239 | 0.278002 | 1.8329e+06 | 0.429205 | 1.89959 | 0.215583 | 0.00176437 | 80 | 7303.55ms | 500299 |
| Jsonifier | 2(Loss) | true | 8113.15 | 58808.5 | 0.155717 | 0.00534071 | 1.0734e+07 | 0.451769 | 1.94904 | 0.221999 | 0.00180837 | 1280 | 7584.98ms | 500299 |
| Glaze | 3(Loss) | true | 4292.31 | 111157 | 0.233498 | 0.0719571 | 4.31144e+07 | 0.854117 | 4.184 | 0.583024 | 0.00108826 | 640 | 5074ms | 500299 |

----
### CitmCatalog Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2873.59 | 382295 | 0.104819 | 0.0187688 | 1.02768e+08 | 1.27357 | 5.36585 | 1.0953 | 0.00632119 | 640 | 6068.29ms | 1151920 |
| Jsonifier (two-stage) | 2(Loss) | true | 2783.98 | 394599 | 0.110214 | 0.0540894 | 1.21049e+08 | 1.30459 | 4.82323 | 0.908582 | 0.00585001 | 640 | 6246.61ms | 1151920 |
| simdjson (reflection) | 3(Loss) | true | 2532.74 | 433742 | 0.291476 | 0.0314518 | 1.27867e+08 | 1.44522 | 5.29858 | 0.943641 | 0.00551454 | 80 | 6758.28ms | 1151920 |
| simdjson (ondemand) | 4(Loss) | true | 2250.61 | 488115 | 0.291253 | 0.0101272 | 1.61687e+08 | 1.62133 | 5.99875 | 1.03564 | 0.00613691 | 80 | 7433.14ms | 1151920 |
| Glaze | 5(Loss) | true | 1876.87 | 585314 | 0.0791397 | 0.178692 | 1.37324e+08 | 1.94549 | 8.54159 | 1.62131 | 0.00732668 | 640 | 8682.74ms | 1151920 |

----
### CitmCatalog Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3467.71 | 316796 | 0.104308 | 0.0459063 | 6.98834e+07 | 1.0554 | 4.89806 | 0.979934 | 0.00437456 | 640 | 5885.9ms | 1151920 |
| Jsonifier (two-stage) | 2(Loss) | true | 3439.8 | 319366 | 0.109286 | 0.122234 | 7.7963e+07 | 1.05965 | 4.35504 | 0.793067 | 0.0037448 | 640 | 6138.78ms | 1151920 |
| simdjson (reflection) | 3(Loss) | true | 3128.72 | 351120 | 0.131059 | 0.133858 | 1.35526e+08 | 1.17375 | 4.81963 | 0.823779 | 0.00330001 | 640 | 6362.33ms | 1151920 |
| simdjson (ondemand) | 4(Loss) | true | 2780.56 | 395085 | 0.142355 | 0.19307 | 2.02445e+08 | 1.31329 | 5.48328 | 0.906442 | 0.00344357 | 640 | 6963.2ms | 1151920 |
| Glaze | 5(Loss) | true | 2111.04 | 520386 | 0.182837 | 0.145812 | 2.89686e+08 | 1.73817 | 8.07327 | 1.50597 | 0.00540738 | 320 | 8548ms | 1151920 |

----
### CitmCatalog Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 10630.7 | 129143 | 0.29611 | 0.152264 | 2.33972e+07 | 0.344996 | 1.31086 | 0.229266 | 0.000856246 | 160 | 5728.45ms | 1439562 |
| Glaze | 2(Loss) | true | 3699.89 | 371064 | 0.108267 | 0.0394495 | 1.03292e+08 | 0.988423 | 3.49092 | 0.564481 | 0.000867693 | 640 | 5976.16ms | 1439584 |
| simdjson (reflection) | 3(Loss) | true | 401.693 | 3.41772e+06 | 0.557537 | 0.36287 | 2.90476e+10 | 9.09044 | 34.3889 | 6.33712 | 0.0184757 | 80 | 5290.5ms | 1439562 |

----
### CitmCatalog Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 11916.9 | 115204 | 0.13561 | 0.0567028 | 3.12412e+07 | 0.30787 | 1.17285 | 0.204651 | 0.000707126 | 1280 | 5424.46ms | 1439562 |
| Glaze | 2(Loss) | true | 5385.71 | 254914 | 0.225473 | 0.108406 | 1.05713e+08 | 0.680564 | 3.48433 | 0.562989 | 0.000859306 | 320 | 8968.47ms | 1439584 |
| simdjson (reflection) | 3(Loss) | true | 405.609 | 3.38472e+06 | 0.822486 | 0.679812 | 3.10001e+10 | 9.01002 | 34.3905 | 6.33778 | 0.0185313 | 40 | 5282.22ms | 1439562 |

----
### CitmCatalog Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7239.51 | 65905.3 | 0.0873358 | 0.0472697 | 4.24068e+06 | 0.510133 | 1.72044 | 0.402026 | 0.000712193 | 1280 | 7749.73ms | 500299 |
| Jsonifier (two-stage) | 2(Loss) | true | 5776.37 | 82599 | 0.0885539 | 0.0759102 | 1.36964e+07 | 0.63814 | 3.0139 | 0.270402 | 0.000743106 | 2560 | 8629.43ms | 500299 |
| Glaze | 3(Loss) | true | 5472.68 | 87182.6 | 0.194852 | 0.0955484 | 4.61733e+06 | 0.674521 | 2.86973 | 0.491071 | 0.000846969 | 160 | 8929.22ms | 500299 |
| simdjson (reflection) | 4(Loss) | true | 4958.68 | 96219.7 | 0.0721943 | 0.144877 | 6.17651e+06 | 0.743829 | 3.71749 | 0.654587 | 0.00148017 | 1280 | 9325.3ms | 500299 |
| simdjson (ondemand) | 5(Loss) | true | 4930.18 | 96775.8 | 0.104662 | 0.0886316 | 6.56587e+06 | 0.747622 | 3.78699 | 0.666404 | 0.00155023 | 640 | 9317.04ms | 500299 |

----
### CitmCatalog Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7275.42 | 65580 | 0.138413 | 0.0463222 | 5.27322e+06 | 0.505466 | 1.69671 | 0.395795 | 0.000708501 | 640 | 7751.8ms | 500299 |
| Jsonifier (two-stage) | 2(Loss) | true | 5832.93 | 81798 | 0.106062 | 0.0270719 | 9.6342e+06 | 0.631961 | 2.99017 | 0.264172 | 0.00074371 | 1280 | 8576.16ms | 500299 |
| Glaze | 3(Loss) | true | 5514.75 | 86517.4 | 0.0661762 | 0.00199739 | 8.39171e+06 | 0.669319 | 2.84374 | 0.484315 | 0.000826932 | 2560 | 8808.43ms | 500299 |
| simdjson (ondemand) | 4(Loss) | true | 4986.17 | 95689.1 | 0.0546256 | 0.0959563 | 6.9945e+06 | 0.737951 | 3.76049 | 0.659644 | 0.00148548 | 2560 | 9267.2ms | 500299 |
| simdjson (reflection) | 5(Loss) | true | 4964.31 | 96110.4 | 0.101198 | 0.23317 | 1.21087e+07 | 0.741563 | 3.71285 | 0.653332 | 0.00146892 | 1280 | 9337.68ms | 500299 |

----
### CitmCatalog Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 14968.1 | 73393 | 0.12418 | 0.263962 | 5.31609e+06 | 0.246199 | 0.880191 | 0.146109 | 0.000268373 | 640 | 8169.3ms | 1151920 |
| Jsonifier (two-stage) | 2(Loss) | true | 8486.68 | 129445 | 0.11181 | 0.209275 | 2.68125e+07 | 0.43225 | 1.75856 | 0.131528 | 0.000316335 | 1280 | 5676.65ms | 1151920 |
| Glaze | 3(Loss) | true | 8098.93 | 135642 | 0.30443 | 0.0398807 | 6.82061e+06 | 0.456649 | 1.81907 | 0.26489 | 0.00100009 | 40 | 5673.23ms | 1151920 |
| simdjson (reflection) | 4(Loss) | true | 7721.66 | 142270 | 0.138862 | 0.0964813 | 2.49788e+07 | 0.475854 | 2.15384 | 0.315232 | 0.000413645 | 640 | 5991.61ms | 1151920 |
| simdjson (ondemand) | 5(Loss) | true | 7633.25 | 143917 | 0.191565 | 0.0738941 | 2.43226e+07 | 0.480564 | 2.18402 | 0.320364 | 0.000428898 | 320 | 6021.05ms | 1151920 |

----
### CitmCatalog Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 15061.4 | 72938.4 | 0.0740485 | 0.0654227 | 7.46768e+06 | 0.244342 | 0.869886 | 0.143403 | 0.000260639 | 2560 | 8161.06ms | 1151920 |
| Jsonifier (two-stage) | 2(Loss) | true | 8581.52 | 128014 | 0.293191 | 0.0537835 | 2.25391e+07 | 0.425593 | 1.74825 | 0.128822 | 0.000312343 | 160 | 5667.37ms | 1151920 |
| Glaze | 3(Loss) | true | 8143.59 | 134898 | 0.118 | 0.0637506 | 8.10829e+06 | 0.453 | 1.80779 | 0.261955 | 0.00100015 | 320 | 5671.93ms | 1151920 |
| simdjson (reflection) | 4(Loss) | true | 7784.59 | 141119 | 0.133917 | 0.107798 | 2.28574e+07 | 0.471993 | 2.15182 | 0.314687 | 0.000410197 | 640 | 5969.51ms | 1151920 |
| simdjson (ondemand) | 5(Loss) | true | 7754.69 | 141664 | 0.0935685 | 0.0534432 | 2.24898e+07 | 0.472929 | 2.17251 | 0.317428 | 0.000413612 | 1280 | 5946.01ms | 1151920 |

----
### Discord Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1862.63 | 28861.1 | 0.187186 | 0.0841363 | 1.8679e+06 | 1.98684 | 8.18893 | 1.72583 | 0.00293942 | 640 | 5890.01ms | 56369 |
| Jsonifier (two-stage) | 2(Loss) | true | 1636.98 | 32839.6 | 0.0970269 | 0.000146308 | 2.59908e+06 | 2.26064 | 10.0135 | 2.06965 | 0.00309917 | 2560 | 6065.04ms | 56369 |
| Glaze | 3(Loss) | true | 1472.12 | 36517.3 | 0.373308 | 0.0119136 | 2.97338e+06 | 2.51438 | 11.3723 | 2.33095 | 0.00657154 | 160 | 6245.55ms | 56369 |
| simdjson (reflection) | 4(Loss) | true | 1282.67 | 41910.7 | 0.131038 | 0.0935768 | 3.86059e+06 | 2.87452 | 12.1901 | 2.28186 | 0.00364022 | 1280 | 6535.01ms | 56369 |
| simdjson (ondemand) | 5(Loss) | true | 1127.11 | 47695.3 | 0.114913 | 0.108325 | 3.84503e+06 | 3.27729 | 12.952 | 2.64705 | 0.00864922 | 1280 | 6844.21ms | 56369 |

----
### Discord Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2569.09 | 20924.8 | 0.164184 | 0.0903734 | 3.0215e+06 | 1.44034 | 6.21045 | 1.26357 | 0.00176563 | 2560 | 5660.2ms | 56369 |
| Jsonifier (two-stage) | 2(Loss) | true | 2133.21 | 25200.3 | 0.167133 | 0.141829 | 2.27063e+06 | 1.73574 | 8.02388 | 1.60508 | 0.00223433 | 1280 | 5905.72ms | 56369 |
| Glaze | 3(Loss) | true | 2083 | 25807.8 | 0.170849 | 0.0976189 | 2.4885e+06 | 1.77733 | 9.13683 | 1.80553 | 0.00242328 | 1280 | 5944.82ms | 56369 |
| simdjson (reflection) STATISTICAL TIE | 4(Tie) | true | 1463.76 | 36725.7 | 0.193652 | 0.309244 | 3.23715e+06 | 2.52348 | 10.6964 | 1.93559 | 0.00340998 | 640 | 6488.94ms | 56369 |
| simdjson (ondemand) STATISTICAL TIE | 4(Tie) | true | 1458.91 | 36847.8 | 0.116605 | 0.247581 | 4.72608e+06 | 2.53032 | 10.7494 | 2.13891 | 0.00515379 | 2560 | 6534.71ms | 56369 |

----
### Discord Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 11550.2 | 4654.27 | 0.452385 | 0.0603583 | 283727 | 0.329603 | 1.4613 | 0.224627 | 0.000385268 | 640 | 9031.39ms | 56369 |
| simdjson (reflection) | 2(Loss) | true | 10817.8 | 4969.38 | 0.110371 | 0.418316 | 2406.59 | 0.353048 | 1.59879 | 0.275009 | 0.000355692 | 80 | 9135.81ms | 56369 |
| Glaze | 3(Loss) | true | 4448.7 | 12083.9 | 0.234985 | 0.0534959 | 1.03205e+06 | 0.831058 | 3.47058 | 0.512055 | 0.000325187 | 1280 | 5012.49ms | 56369 |

----
### Discord Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 12429.6 | 4324.99 | 0.534742 | 0.0857648 | 85581.2 | 0.307618 | 1.44957 | 0.221842 | 0.000324092 | 160 | 8983.92ms | 56369 |
| simdjson (reflection) | 2(Loss) | true | 11043.8 | 4867.67 | 0.515085 | 0.0388555 | 201164 | 0.343356 | 1.58798 | 0.272561 | 0.000269874 | 320 | 9115.36ms | 56369 |
| Glaze | 3(Loss) | true | 5011.99 | 10725.8 | 0.23158 | 0.266394 | 789717 | 0.742986 | 3.38074 | 0.492469 | 0.000199827 | 1280 | 9715.91ms | 56369 |

----
### Discord Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2319.24 | 34523.6 | 0.19655 | 0.00862709 | 2.94686e+06 | 1.58896 | 6.77537 | 1.42224 | 0.00216831 | 640 | 6180.71ms | 83958 |
| Jsonifier (two-stage) | 2(Loss) | true | 2109.88 | 37949.3 | 0.144696 | 0.182568 | 3.85947e+06 | 1.74554 | 7.20438 | 1.42449 | 0.00320587 | 1280 | 6356.63ms | 83958 |
| simdjson (reflection) | 3(Loss) | true | 1808.91 | 44263.5 | 0.0932071 | 0.0143541 | 4.35742e+06 | 2.03659 | 8.46974 | 1.54414 | 0.00310817 | 2560 | 6695.5ms | 83958 |
| Glaze | 4(Loss) | true | 1656.64 | 48332 | 0.0800799 | 0.118545 | 3.83492e+06 | 2.2268 | 10.2527 | 2.15454 | 0.00592916 | 2560 | 6907.17ms | 83958 |
| simdjson (ondemand) | 5(Loss) | true | 1573 | 50901.8 | 0.0822374 | 0.171916 | 4.48585e+06 | 2.34099 | 9.00709 | 1.79425 | 0.00717295 | 2560 | 7023.25ms | 83958 |

----
### Discord Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2944.7 | 27190.7 | 0.135296 | 0.143644 | 1.73228e+06 | 1.25751 | 5.45104 | 1.11332 | 0.0018429 | 1280 | 6043.82ms | 83958 |
| Jsonifier (two-stage) | 2(Loss) | true | 2740.04 | 29221.7 | 0.114049 | 0.0727044 | 2.84338e+06 | 1.34595 | 5.87739 | 1.1149 | 0.00161804 | 2560 | 6189.53ms | 83958 |
| Glaze | 3(Loss) | true | 2098.56 | 38154.1 | 0.123174 | 0.2697 | 2.82703e+06 | 1.75963 | 8.76715 | 1.80658 | 0.00408115 | 1280 | 6594.08ms | 83958 |
| simdjson (reflection) | 4(Loss) | true | 2066.3 | 38749.7 | 0.25265 | 0.392208 | 3.0671e+06 | 1.78333 | 7.47991 | 1.31431 | 0.00256244 | 320 | 6673.75ms | 83958 |
| simdjson (ondemand) | 5(Loss) | true | 1966.86 | 40708.9 | 0.130106 | 0.0720108 | 3.59074e+06 | 1.8737 | 7.52138 | 1.45241 | 0.00542959 | 1280 | 6709.07ms | 83958 |

----
### Discord Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 12560.5 | 7165.2 | 0.135562 | 0.237622 | 2830.44 | 0.302125 | 1.33222 | 0.236834 | 0.000614249 | 30 | 9370.3ms | 94370 |
| Glaze | 2(Loss) | true | 4093.91 | 21983.4 | 0.360237 | 0.132254 | 2.00686e+06 | 0.901359 | 3.84221 | 0.680948 | 0.000979456 | 320 | 5539.44ms | 94370 |
| simdjson (reflection) | 3(Loss) | true | 397.181 | 226592 | 0.274543 | 0.172444 | 2.47681e+08 | 9.22144 | 36.7778 | 7.4697 | 0.0269979 | 640 | 8087.66ms | 94370 |

----
### Discord Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 12515.6 | 7190.87 | 0.242106 | 0.0116535 | 775916 | 0.297423 | 1.32664 | 0.235562 | 0.00055072 | 2560 | 9385.82ms | 94370 |
| Glaze | 2(Loss) | true | 4806.04 | 18726.1 | 0.212544 | 0.121339 | 2.02769e+06 | 0.767665 | 3.78251 | 0.668094 | 0.000918592 | 1280 | 5422.83ms | 94370 |
| simdjson (reflection) | 3(Loss) | true | 394.057 | 228389 | 0.260038 | 0.526942 | 2.25738e+08 | 9.29269 | 36.7095 | 7.45592 | 0.0265746 | 640 | 8185.4ms | 94370 |

----
### Discord Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2183.36 | 24621.6 | 0.107247 | 0.137262 | 1.78502e+06 | 1.68607 | 6.71209 | 1.3627 | 0.0028774 | 2560 | 5685.91ms | 56369 |
| Jsonifier (two-stage) | 2(Loss) | true | 2122.45 | 25328.1 | 0.185252 | 0.0970156 | 1.409e+06 | 1.73599 | 7.94233 | 1.45509 | 0.00310122 | 640 | 5729.1ms | 56369 |
| simdjson (reflection) | 3(Loss) | true | 1838.74 | 29236.1 | 0.238372 | 0.23881 | 3.10835e+06 | 2.00264 | 7.81156 | 1.49939 | 0.00557121 | 640 | 5933.12ms | 56369 |
| simdjson (ondemand) | 4(Loss) | true | 1820.45 | 29529.9 | 0.109656 | 0.0936677 | 2.68432e+06 | 2.01857 | 8.02285 | 1.55877 | 0.00566071 | 2560 | 5931.62ms | 56369 |
| Glaze | 5(Loss) | true | 1090.24 | 49308 | 0.264562 | 0.196387 | 5.44552e+06 | 3.36366 | 17.318 | 3.18629 | 0.0091461 | 320 | 6933.76ms | 56369 |

----
### Discord Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2692.03 | 19969.2 | 0.137203 | 0.0930854 | 1.92172e+06 | 1.36688 | 5.34728 | 1.05661 | 0.00166876 | 2560 | 5642.32ms | 56369 |
| Jsonifier (two-stage) | 2(Loss) | true | 2603.42 | 20648.8 | 0.205853 | 0.388287 | 54203.4 | 1.41056 | 6.58247 | 1.1503 | 0.00219861 | 30 | 5675.51ms | 56369 |
| simdjson (ondemand) | 3(Loss) | true | 2264.98 | 23734.3 | 0.261402 | 0.163361 | 2.46348e+06 | 1.6183 | 6.47886 | 1.2245 | 0.00454078 | 640 | 5864.46ms | 56369 |
| simdjson (reflection) | 4(Loss) | true | 2164.28 | 24838.6 | 0.143526 | 0.119409 | 3.25351e+06 | 1.70149 | 6.61463 | 1.2308 | 0.00450688 | 2560 | 5885.24ms | 56369 |
| Glaze | 5(Loss) | true | 1228.7 | 43751.6 | 0.184724 | 0.0401254 | 4.18038e+06 | 2.97835 | 15.8129 | 2.85063 | 0.00762706 | 640 | 6852.34ms | 56369 |

----
### Discord Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2925.37 | 27370.5 | 0.119273 | 0.0285511 | 2.72828e+06 | 1.2639 | 5.16673 | 1.05617 | 0.00229055 | 2560 | 5803.83ms | 83958 |
| Jsonifier (two-stage) | 2(Loss) | true | 2838.43 | 28208.7 | 0.186805 | 0.0287616 | 1.77714e+06 | 1.30249 | 5.74518 | 1.00472 | 0.00190361 | 640 | 5864.14ms | 83958 |
| simdjson (reflection) | 3(Loss) | true | 2567.91 | 31180.5 | 0.161537 | 0.0242856 | 3.24729e+06 | 1.42778 | 5.53632 | 1.02096 | 0.00367925 | 1280 | 6030.58ms | 83958 |
| simdjson (ondemand) | 4(Loss) | true | 2551.12 | 31385.6 | 0.108141 | 0.228444 | 2.94906e+06 | 1.43856 | 5.67048 | 1.05885 | 0.00371733 | 2560 | 6012.29ms | 83958 |
| Glaze | 5(Loss) | true | 1321.15 | 60605.1 | 0.102113 | 0.236535 | 4.90221e+06 | 2.77874 | 14.4347 | 2.83313 | 0.00756506 | 1280 | 7519.52ms | 83958 |

----
### Discord Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3506.72 | 22832.9 | 0.120567 | 0.0245422 | 1.94007e+06 | 1.04949 | 4.245 | 0.849508 | 0.00150571 | 2560 | 5775.33ms | 83958 |
| Jsonifier (two-stage) | 2(Loss) | true | 3348.29 | 23913.3 | 0.181915 | 0.139636 | 4.84459e+06 | 1.09589 | 4.82916 | 0.799602 | 0.00155854 | 2560 | 5823.11ms | 83958 |
| simdjson (ondemand) | 3(Loss) | true | 3125.62 | 25616.9 | 0.12838 | 0.167837 | 2.76877e+06 | 1.17669 | 4.66018 | 0.839825 | 0.00308878 | 2560 | 5947.55ms | 83958 |
| simdjson (reflection) | 4(Loss) | true | 3022.48 | 26491.1 | 0.506782 | 0.0707756 | 1.44189e+06 | 1.22336 | 4.74313 | 0.841326 | 0.00295713 | 80 | 6019.68ms | 83958 |
| Glaze | 5(Loss) | true | 1453.03 | 55104.4 | 0.165171 | 0.0334055 | 1.06036e+07 | 2.53243 | 13.4152 | 2.60571 | 0.00683041 | 1280 | 7432.78ms | 83958 |

----
### Github Events Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1625.7 | 31285.3 | 0.125825 | 0.0498613 | 3.96694e+06 | 2.26487 | 8.05859 | 1.60995 | 0.000907796 | 2560 | 6052.81ms | 53331 |
| Jsonifier (two-stage) | 2(Loss) | true | 1381.67 | 36810.8 | 0.233883 | 0.393601 | 9.48765e+06 | 2.67305 | 9.42227 | 1.80664 | 0.00168542 | 1280 | 6315.99ms | 53331 |
| simdjson (ondemand) | 3(Loss) | true | 1290.99 | 39396.4 | 0.232103 | 0.217533 | 5.35124e+06 | 2.84879 | 9.20512 | 1.89325 | 0.00305545 | 640 | 6432.51ms | 53331 |
| simdjson (reflection) | 4(Loss) | true | 1240.06 | 41014.6 | 0.131247 | 0.156269 | 7.4182e+06 | 2.95992 | 9.81404 | 1.83914 | 0.00984746 | 2560 | 6491.15ms | 53331 |
| Glaze | 5(Loss) | true | 1087.65 | 46761.5 | 0.178059 | 0.12631 | 4.43694e+06 | 3.36401 | 11.6087 | 2.2868 | 0.0199332 | 640 | 6766.91ms | 53331 |

----
### Github Events Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2173.83 | 23396.7 | 0.268114 | 0.120904 | 2.51842e+06 | 1.69165 | 5.91508 | 1.11871 | 0.000648896 | 640 | 5926.07ms | 53331 |
| Jsonifier (two-stage) | 2(Loss) | true | 1798.45 | 28280.2 | 0.154978 | 0.0276867 | 4.91753e+06 | 2.04299 | 7.27536 | 1.31486 | 0.0011923 | 2560 | 6187.67ms | 53331 |
| simdjson (reflection) | 3(Loss) | true | 1487.67 | 34187.9 | 0.185878 | 0.170983 | 5.16907e+06 | 2.4735 | 7.93611 | 1.39803 | 0.00953259 | 1280 | 6571.17ms | 53331 |
| simdjson (ondemand) | 4(Loss) | true | 1430.31 | 35559 | 0.140418 | 0.0437177 | 3.19119e+06 | 2.57961 | 7.17148 | 1.42997 | 0.0118089 | 1280 | 6608.73ms | 53331 |
| Glaze | 5(Loss) | true | 1411.42 | 36034.9 | 0.302414 | 0.0994296 | 3.80015e+06 | 2.61357 | 9.44831 | 1.79148 | 0.0161251 | 320 | 6665.01ms | 53331 |

----
### Github Events Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 12115.2 | 4611.33 | 0.243095 | 0.120138 | 3769.89 | 0.316519 | 1.05734 | 0.168075 | 0.000170704 | 30 | 9090.68ms | 58581 |
| simdjson (reflection) | 2(Loss) | true | 10312 | 5417.7 | 0.168914 | 0.273046 | 2512.36 | 0.370043 | 1.30983 | 0.197675 | 0.000174118 | 30 | 9253.32ms | 58581 |
| Glaze | 3(Loss) | true | 5014.97 | 11140.1 | 0.189004 | 0.175892 | 1.1349e+06 | 0.739172 | 2.58089 | 0.387122 | 0.000250668 | 2560 | 9728.23ms | 58581 |

----
### Github Events Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 12498.5 | 4469.93 | 0.36659 | 0.275744 | 10740.4 | 0.305967 | 1.04696 | 0.165668 | 8.74857e-05 | 40 | 9108.32ms | 58581 |
| simdjson (reflection) | 2(Loss) | true | 10478.7 | 5331.49 | 0.180186 | 0.0689631 | 236254 | 0.360372 | 1.29948 | 0.195354 | 8.71856e-05 | 2560 | 9134.38ms | 58581 |
| Glaze | 3(Loss) | true | 6094.3 | 9167.13 | 0.13611 | 0.160801 | 761299 | 0.610088 | 2.49615 | 0.369011 | 0.000139893 | 4890 | 9534.33ms | 58581 |

----
### Github Events Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1772.28 | 35032.4 | 0.207805 | 0.342995 | 3.3918e+06 | 2.07015 | 7.32634 | 1.44414 | 0.0011152 | 640 | 6224.76ms | 65103 |
| simdjson (reflection) | 2(Loss) | true | 1668.02 | 37222 | 0.216612 | 0.081287 | 4.1605e+06 | 2.19771 | 8.21345 | 1.51614 | 0.00169714 | 640 | 6334.56ms | 65103 |
| Jsonifier (two-stage) | 3(Loss) | true | 1554.23 | 39947.3 | 0.136249 | 0.123277 | 3.79185e+06 | 2.37537 | 8.20569 | 1.52745 | 0.00100567 | 1280 | 6503.41ms | 65103 |
| simdjson (ondemand) | 4(Loss) | true | 1528.22 | 40627 | 0.137976 | 0.127261 | 4.02203e+06 | 2.3986 | 7.7106 | 1.55733 | 0.00285035 | 1280 | 6509.35ms | 65103 |
| Glaze | 5(Loss) | true | 1197.71 | 51838 | 0.410468 | 0.0237937 | 7.24391e+06 | 3.06593 | 10.7751 | 2.1277 | 0.0149805 | 160 | 7107.01ms | 65103 |

----
### Github Events Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2325.29 | 26700.8 | 0.166159 | 0.110636 | 2.51944e+06 | 1.58442 | 5.57715 | 1.04384 | 0.000882484 | 1280 | 6065.64ms | 65103 |
| Jsonifier (two-stage) | 2(Loss) | true | 1945.03 | 31920.9 | 0.263064 | 0.444442 | 2.25643e+06 | 1.89222 | 6.45269 | 1.12646 | 0.00076139 | 320 | 6358.37ms | 65103 |
| simdjson (reflection) | 3(Loss) | true | 1769.38 | 35089.8 | 0.227418 | 0.221045 | 4.07558e+06 | 2.08754 | 6.67568 | 1.156 | 0.0078911 | 640 | 6593.92ms | 65103 |
| simdjson (ondemand) | 4(Loss) | true | 1688.03 | 36780.8 | 0.164761 | 0.277194 | 4.70067e+06 | 2.17083 | 6.04776 | 1.18208 | 0.00959888 | 1280 | 6698.7ms | 65103 |
| Glaze | 5(Loss) | true | 1542.78 | 40243.6 | 0.143308 | 0.236761 | 4.25741e+06 | 2.39351 | 9.01172 | 1.725 | 0.0102184 | 1280 | 6837.77ms | 65103 |

----
### Github Events Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 11321.7 | 6635.78 | 0.317068 | 0.219286 | 566628 | 0.33006 | 1.07541 | 0.1866 | 0.000156492 | 1280 | 9296.69ms | 78778 |
| Glaze | 2(Loss) | true | 3732.29 | 20129.4 | 0.158758 | 0.135322 | 2.6144e+06 | 0.995613 | 3.05683 | 0.501562 | 0.000240336 | 2560 | 5470.99ms | 78778 |
| simdjson (reflection) | 3(Loss) | true | 476.309 | 157731 | 0.284346 | 0.00285486 | 6.43691e+07 | 7.63392 | 27.6403 | 6.5053 | 0.0368831 | 320 | 6320.34ms | 78778 |

----
### Github Events Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 11806.5 | 6363.3 | 0.18291 | 0.146329 | 10837.6 | 0.317761 | 1.06742 | 0.184633 | 0.000115832 | 80 | 9274.19ms | 78778 |
| Glaze | 2(Loss) | true | 4414.62 | 17018.1 | 0.181599 | 0.0376869 | 2.44507e+06 | 0.833959 | 2.98382 | 0.48591 | 0.000164798 | 2560 | 5305.73ms | 78778 |
| simdjson (reflection) | 3(Loss) | true | 476.529 | 157658 | 0.138617 | 0.0149129 | 6.11329e+07 | 7.6797 | 27.6416 | 6.50564 | 0.0376317 | 1280 | 6270.58ms | 78778 |

----
### Github Events Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7814.92 | 6508.12 | 0.17304 | 0.171161 | 620170 | 0.477214 | 1.42583 | 0.235979 | 0.000419378 | 4890 | 9319.28ms | 53331 |
| Jsonifier (two-stage) | 2(Loss) | true | 7555.69 | 6731.41 | 0.336212 | 0.143546 | 1.31123e+06 | 0.494877 | 2.01211 | 0.244755 | 0.000517735 | 2560 | 9270.41ms | 53331 |
| simdjson (reflection) | 3(Loss) | true | 6312.99 | 8056.47 | 0.201036 | 0.412427 | 1.28276e+06 | 0.591159 | 2.30774 | 0.334909 | 0.00108996 | 4890 | 9429.88ms | 53331 |
| simdjson (ondemand) | 4(Loss) | true | 5508.92 | 9232.37 | 0.348209 | 0.207456 | 1.32287e+06 | 0.671347 | 2.46795 | 0.382329 | 0.00129838 | 1280 | 9602.99ms | 53331 |
| Glaze | 5(Loss) | true | 5239.66 | 9706.82 | 0.172278 | 0.132554 | 1.36748e+06 | 0.713611 | 3.26647 | 0.519923 | 0.000985024 | 4890 | 9603.03ms | 53331 |

----
### Github Events Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 8337.32 | 6100.33 | 0.170813 | 0.289344 | 3257.4 | 0.455049 | 1.36054 | 0.220341 | 0.000390642 | 30 | 9309.63ms | 53331 |
| Jsonifier (two-stage) | 2(Loss) | true | 7919.12 | 6422.48 | 0.454386 | 0.133352 | 1.0901e+06 | 0.46951 | 1.94671 | 0.229116 | 0.000482585 | 1280 | 9300.39ms | 53331 |
| simdjson (reflection) | 3(Loss) | true | 6573.36 | 7737.35 | 0.186457 | 0.00544275 | 1.01778e+06 | 0.569342 | 2.25839 | 0.322571 | 0.0010639 | 4890 | 9406.94ms | 53331 |
| simdjson (ondemand) | 4(Loss) | true | 6002.65 | 8473 | 0.240289 | 0.0414263 | 1.06117e+06 | 0.621163 | 2.29641 | 0.341715 | 0.00128905 | 2560 | 9529.12ms | 53331 |
| Glaze | 5(Loss) | true | 5548.06 | 9167.23 | 0.157011 | 0.171057 | 1.01308e+06 | 0.66748 | 3.11588 | 0.48334 | 0.000958378 | 4890 | 9623.22ms | 53331 |

----
### Github Events Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) STATISTICAL TIE | 1(Tie) | true | 7460.35 | 8322.27 | 0.334615 | 0.165531 | 992623 | 0.501255 | 1.8875 | 0.213001 | 0.000539662 | 1280 | 9477.22ms | 65103 |
| Jsonifier STATISTICAL TIE | 1(Tie) | true | 7441.58 | 8343.26 | 0.156129 | 0.157263 | 829748 | 0.502344 | 1.61148 | 0.236625 | 0.000342292 | 4890 | 9419.9ms | 65103 |
| simdjson (reflection) | 3(Loss) | true | 6795.04 | 9137.12 | 0.172488 | 0.0491434 | 1.21463e+06 | 0.548309 | 2.06958 | 0.285333 | 0.00109658 | 4890 | 9520.89ms | 65103 |
| simdjson (ondemand) | 4(Loss) | true | 6073.44 | 10222.7 | 0.136115 | 0.123602 | 946788 | 0.614582 | 2.20136 | 0.324271 | 0.0012593 | 4890 | 9629.01ms | 65103 |
| Glaze | 5(Loss) | true | 5161.09 | 12029.8 | 0.233919 | 0.115683 | 2.02717e+06 | 0.721228 | 3.36135 | 0.566119 | 0.00111106 | 2560 | 5024.52ms | 65103 |

----
### Github Events Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7910.86 | 7848.33 | 0.366845 | 0.0577951 | 24868 | 0.477433 | 1.55457 | 0.223139 | 0.00031847 | 30 | 9447.59ms | 65103 |
| Jsonifier (two-stage) | 2(Loss) | true | 7765.3 | 7995.44 | 0.162034 | 0.066858 | 820741 | 0.482739 | 1.82881 | 0.199177 | 0.000510335 | 4890 | 9451.62ms | 65103 |
| simdjson (reflection) | 3(Loss) | true | 7097.82 | 8747.34 | 0.240586 | 0.188843 | 1.13379e+06 | 0.525108 | 2.02705 | 0.274796 | 0.00100339 | 2560 | 9527.21ms | 65103 |
| simdjson (ondemand) | 4(Loss) | true | 6562.96 | 9460.23 | 0.140839 | 0.245131 | 868078 | 0.569176 | 2.06067 | 0.290985 | 0.00126079 | 4890 | 9533.59ms | 65103 |
| Glaze | 5(Loss) | true | 5414.75 | 11466.3 | 0.190637 | 0.0709697 | 1.22321e+06 | 0.686282 | 3.22795 | 0.534338 | 0.00108949 | 2560 | 9760.98ms | 65103 |

----
### Google Maps Response Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1765.37 | 6380.99 | 0.310864 | 0.458509 | 1.00729e+06 | 2.11689 | 8.60896 | 1.52354 | 0.00184763 | 2560 | 9263.36ms | 11812 |
| Jsonifier (two-stage) | 2(Loss) | true | 1427.56 | 7890.96 | 0.308544 | 0.162067 | 758760 | 2.62328 | 11.4872 | 2.21732 | 0.00654062 | 1280 | 9407.69ms | 11812 |
| Glaze | 3(Loss) | true | 1369.34 | 8226.45 | 0.177734 | 0.386369 | 547275 | 2.73214 | 13.1073 | 2.71588 | 0.00231405 | 2560 | 9401.97ms | 11812 |
| simdjson (reflection) | 4(Loss) | true | 1107.48 | 10171.6 | 0.295047 | 0.0384503 | 576418 | 3.36652 | 11.9995 | 2.12712 | 0.00680267 | 640 | 9636.88ms | 11812 |
| simdjson (ondemand) | 5(Loss) | true | 959.672 | 11738.2 | 0.173525 | 0.285505 | 1.0621e+06 | 3.87044 | 14.9092 | 3.0072 | 0.00812372 | 2560 | 5046.67ms | 11812 |

----
### Google Maps Response Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1999.9 | 5632.69 | 0.403705 | 0.0328686 | 661866 | 1.88585 | 7.81866 | 1.33339 | 0.00144027 | 1280 | 9261.83ms | 11812 |
| Jsonifier (two-stage) | 2(Loss) | true | 1552.72 | 7254.88 | 0.192918 | 0.104942 | 957890 | 2.40037 | 10.6962 | 2.02718 | 0.00626149 | 4890 | 9409.26ms | 11812 |
| Glaze | 3(Loss) | true | 1536.45 | 7331.72 | 0.17831 | 0.148906 | 437523 | 2.44475 | 12.1292 | 2.48984 | 0.00230178 | 2560 | 9440.22ms | 11812 |
| simdjson (reflection) | 4(Loss) | true | 1190.89 | 9459.15 | 0.310776 | 0.11049 | 1.10614e+06 | 3.12421 | 11.4203 | 1.98756 | 0.00544064 | 1280 | 9691.65ms | 11812 |
| simdjson (ondemand) | 5(Loss) | true | 1027.85 | 10959.6 | 0.196553 | 0.379358 | 593960 | 3.63024 | 14.1761 | 2.83889 | 0.00827383 | 1280 | 5005.38ms | 11812 |

----
### Google Maps Response Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 9050.26 | 1244.69 | 0.220272 | 0.180941 | 1202.72 | 0.450287 | 1.87716 | 0.226973 | 0.000846597 | 160 | 8790.76ms | 11812 |
| simdjson (reflection) | 2(Loss) | true | 7853.87 | 1434.3 | 0.337431 | 0.00232407 | 702.7 | 0.516272 | 2.11395 | 0.280731 | 0.000846597 | 30 | 8811.66ms | 11812 |
| Glaze | 3(Loss) | true | 2731.87 | 4123.48 | 0.190412 | 0.185531 | 301456 | 1.3918 | 5.45157 | 0.815019 | 0.000997651 | 4890 | 9071.18ms | 11812 |

----
### Google Maps Response Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 10626.6 | 1060.05 | 0.137319 | 0.0616505 | 678.057 | 0.389398 | 1.82924 | 0.215713 | 0.000423298 | 320 | 8837.16ms | 11812 |
| simdjson (reflection) | 2(Loss) | true | 8984.9 | 1253.75 | 0.312907 | 0.296707 | 75259.2 | 0.45408 | 2.06553 | 0.269472 | 0.000425809 | 4890 | 8814.73ms | 11812 |
| Glaze | 3(Loss) | true | 3102.94 | 3630.36 | 0.280741 | 0.353769 | 265920 | 1.22562 | 5.15349 | 0.753048 | 0.000426804 | 2560 | 8981.4ms | 11812 |

----
### Google Maps Response Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2557.78 | 9465.97 | 0.329643 | 0.152595 | 29210.4 | 1.45244 | 5.40899 | 1.00353 | 0.00313403 | 30 | 9583.77ms | 25388 |
| Jsonifier (two-stage) | 2(Loss) | true | 2388.44 | 10137.1 | 0.43368 | 0.0938801 | 1.23694e+06 | 1.56985 | 6.30654 | 1.12094 | 0.00388526 | 640 | 9692.26ms | 25388 |
| simdjson (reflection) | 3(Loss) | true | 2116.75 | 11438.2 | 0.442777 | 0.0209506 | 1.6416e+06 | 1.7479 | 6.09995 | 1.02094 | 0.00308549 | 640 | 5007.51ms | 25388 |
| simdjson (ondemand) | 4(Loss) | true | 1878.21 | 12890.9 | 0.192177 | 0.77495 | 1.57113e+06 | 1.9676 | 7.43737 | 1.4265 | 0.00384255 | 2560 | 5090.6ms | 25388 |
| Glaze | 5(Loss) | true | 1724.56 | 14039.5 | 0.369808 | 0.177021 | 862590 | 2.14003 | 9.48543 | 1.86289 | 0.0063646 | 320 | 5161.29ms | 25388 |

----
### Google Maps Response Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2772.62 | 8732.51 | 0.169947 | 0.507167 | 1.077e+06 | 1.34195 | 5.02442 | 0.911218 | 0.00270102 | 4890 | 9562.43ms | 25388 |
| Jsonifier (two-stage) | 2(Loss) | true | 2552.7 | 9484.82 | 0.23635 | 0.227127 | 1.2865e+06 | 1.45817 | 5.92201 | 1.02864 | 0.00332168 | 2560 | 9622.21ms | 25388 |
| simdjson (reflection) | 3(Loss) | true | 2295.23 | 10548.8 | 0.19907 | 0.00386612 | 1.1289e+06 | 1.61967 | 5.81688 | 0.952734 | 0.0028547 | 2560 | 9758.86ms | 25388 |
| simdjson (ondemand) | 4(Loss) | true | 1975.42 | 12256.6 | 0.192049 | 0.0959973 | 1.41841e+06 | 1.86894 | 7.10615 | 1.3504 | 0.00389839 | 2560 | 5113.54ms | 25388 |
| Glaze | 5(Loss) | true | 1894.78 | 12778.2 | 0.18866 | 0.0736169 | 17434.9 | 1.98435 | 9.03951 | 1.76044 | 0.00629037 | 30 | 5142.42ms | 25388 |

----
### Google Maps Response Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 12744.1 | 2337.4 | 0.244198 | 0.304779 | 159316 | 0.304122 | 1.19398 | 0.210757 | 0.000378168 | 4890 | 8906.45ms | 31235 |
| Glaze | 2(Loss) | true | 4177.32 | 7130.9 | 0.17892 | 0.0345326 | 796008 | 0.890829 | 4.08161 | 0.701905 | 0.00128684 | 4890 | 9354.25ms | 31235 |
| simdjson (reflection) | 3(Loss) | true | 377.75 | 78856.4 | 0.234958 | 0.221233 | 4.39403e+07 | 9.67975 | 36.5096 | 6.91564 | 0.0170945 | 1280 | 8421.52ms | 31235 |

----
### Google Maps Response Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 15300.1 | 1946.92 | 0.172174 | 0.348932 | 54946.6 | 0.256189 | 1.17029 | 0.204642 | 0.000219747 | 4890 | 8841.31ms | 31235 |
| Glaze | 2(Loss) | true | 4824.9 | 6173.81 | 0.287425 | 0.0776054 | 806113 | 0.776641 | 3.94516 | 0.672867 | 0.00107349 | 2560 | 9269.21ms | 31235 |
| simdjson (reflection) | 3(Loss) | true | 381.654 | 78049.9 | 0.235589 | 0.148451 | 4.32775e+07 | 9.613 | 36.5231 | 6.92505 | 0.0169901 | 1280 | 8439.62ms | 31235 |

----
### Google Maps Response Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 2518.88 | 4472.15 | 0.37533 | 0.227924 | 360637 | 1.50599 | 6.68066 | 1.21664 | 0.0043523 | 1280 | 9100.73ms | 11812 |
| simdjson (reflection) | 2(Loss) | true | 2354.14 | 4785.11 | 0.678542 | 0.177656 | 674711 | 1.58986 | 6.62191 | 1.15256 | 0.0028066 | 640 | 9154.4ms | 11812 |
| simdjson (ondemand) | 3(Loss) | true | 2005.82 | 5616.07 | 0.402402 | 0.602037 | 653726 | 1.86964 | 8.08254 | 1.54766 | 0.00412928 | 1280 | 9172.01ms | 11812 |
| Jsonifier | 4(Loss) | true | 1965.12 | 5732.39 | 0.200512 | 0.285841 | 646041 | 1.91397 | 6.07332 | 1.00593 | 0.00398989 | 4890 | 9215.85ms | 11812 |
| Glaze | 5(Loss) | true | 1911.15 | 5894.27 | 0.208312 | 0.532396 | 737220 | 1.95584 | 9.51016 | 1.63817 | 0.00309243 | 4890 | 9216.18ms | 11812 |

----
### Google Maps Response Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 2552.45 | 4413.32 | 0.233831 | 1.84567 | 520767 | 1.47961 | 6.5607 | 1.18363 | 0.00408432 | 4890 | 9093.72ms | 11812 |
| simdjson (reflection) | 2(Loss) | true | 2436.77 | 4622.85 | 0.210662 | 0.701811 | 463768 | 1.55001 | 6.52464 | 1.12411 | 0.00237561 | 4890 | 9150.3ms | 11812 |
| simdjson (ondemand) | 3(Loss) | true | 2074.3 | 5430.66 | 0.206215 | 0.814503 | 613274 | 1.80617 | 7.91492 | 1.5072 | 0.00330311 | 4890 | 9228.13ms | 11812 |
| Glaze | 4(Loss) | true | 2050.82 | 5492.83 | 0.289071 | 0.106312 | 7563.52 | 1.85729 | 9.33068 | 1.59321 | 0.00294898 | 30 | 9179.62ms | 11812 |
| Jsonifier | 5(Loss) | true | 2006.62 | 5613.81 | 0.301186 | 0.0892647 | 731857 | 1.86195 | 5.95327 | 0.97291 | 0.00373739 | 2560 | 9205.58ms | 11812 |

----
### Google Maps Response Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (reflection) | 1(Win) | true | 4426.82 | 5469.36 | 0.213055 | 0.0523644 | 10863 | 0.85957 | 3.5891 | 0.565267 | 0.0013013 | 80 | 9210.75ms | 25388 |
| Jsonifier (two-stage) | 2(Loss) | true | 4265.39 | 5676.35 | 0.560685 | 0.0391273 | 648272 | 0.883989 | 3.76906 | 0.615291 | 0.0018141 | 640 | 9244.22ms | 25388 |
| simdjson (ondemand) | 3(Loss) | true | 3741.41 | 6471.33 | 0.244122 | 0.635422 | 638914 | 1.00328 | 4.26867 | 0.749094 | 0.00194814 | 2560 | 9304.49ms | 25388 |
| Jsonifier | 4(Loss) | true | 3034.51 | 7978.85 | 0.355738 | 0.0383435 | 2.06244e+06 | 1.22037 | 4.05865 | 0.711321 | 0.00204572 | 2560 | 9424.6ms | 25388 |
| Glaze | 5(Loss) | true | 2539.92 | 9532.55 | 0.142581 | 0.22145 | 903337 | 1.45704 | 7.02245 | 1.21707 | 0.00400622 | 4890 | 9594.23ms | 25388 |

----
### Google Maps Response Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (reflection) | 1(Win) | true | 4423.47 | 5473.51 | 0.340725 | 0.422538 | 890387 | 0.85043 | 3.53305 | 0.549827 | 0.0011455 | 2560 | 9199.19ms | 25388 |
| Jsonifier (two-stage) | 2(Loss) | true | 4283.77 | 5652.01 | 0.465082 | 0.418775 | 884453 | 0.870642 | 3.71325 | 0.599929 | 0.00168941 | 1280 | 9228.76ms | 25388 |
| simdjson (ondemand) | 3(Loss) | true | 3789.1 | 6389.88 | 0.760392 | 0.153848 | 755460 | 0.986808 | 4.19068 | 0.730266 | 0.00159955 | 320 | 9347.43ms | 25388 |
| Jsonifier | 4(Loss) | true | 3122.48 | 7754.05 | 0.404664 | 0.0290892 | 630124 | 1.19209 | 4.00284 | 0.695959 | 0.00188346 | 640 | 9449.71ms | 25388 |
| Glaze | 5(Loss) | true | 2617.01 | 9251.73 | 0.13857 | 0.0965823 | 803694 | 1.4158 | 6.93765 | 1.19612 | 0.0037698 | 4890 | 9621.47ms | 25388 |

----
### Instruments Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2102.35 | 49133.4 | 0.217713 | 0.0164566 | 3.66161e+06 | 1.74975 | 7.46514 | 1.52842 | 0.00240504 | 320 | 6939.24ms | 108313 |
| Jsonifier (two-stage) | 2(Loss) | true | 1992.62 | 51839.1 | 0.114073 | 0.0353177 | 4.476e+06 | 1.84876 | 8.31863 | 1.75314 | 0.00229528 | 1280 | 7095ms | 108313 |
| Glaze | 3(Loss) | true | 1636.31 | 63127 | 0.103354 | 0.0353852 | 1.08975e+07 | 2.24427 | 10.2244 | 1.95229 | 0.0032003 | 2560 | 7649.8ms | 108313 |
| simdjson (reflection) | 4(Loss) | true | 1414.56 | 73022.8 | 0.100923 | 0.0230376 | 1.39038e+07 | 2.58737 | 11.3338 | 1.77825 | 0.00176796 | 2560 | 8165.08ms | 108313 |
| simdjson (ondemand) | 5(Loss) | true | 1313.79 | 78624 | 0.0778499 | 0.0366753 | 9.59105e+06 | 2.78769 | 11.8939 | 2.28626 | 0.00264827 | 2560 | 8485.2ms | 108313 |

----
### Instruments Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2356.11 | 43841.4 | 0.120938 | 0.220194 | 7.19676e+06 | 1.55342 | 6.75708 | 1.3575 | 0.00214109 | 2560 | 6791.37ms | 108313 |
| Jsonifier (two-stage) | 2(Loss) | true | 2218.1 | 46569.3 | 0.090554 | 0.018867 | 4.55254e+06 | 1.65512 | 7.61505 | 1.58327 | 0.00213624 | 2560 | 6922.65ms | 108313 |
| Glaze | 3(Loss) | true | 1811.53 | 57021.2 | 0.165968 | 0.0703962 | 5.73191e+06 | 2.02371 | 9.54278 | 1.78618 | 0.00296653 | 640 | 7438.33ms | 108313 |
| simdjson (reflection) | 4(Loss) | true | 1453.49 | 71067.3 | 0.148286 | 0.00585747 | 7.10759e+06 | 2.51869 | 11.0842 | 1.71789 | 0.00190504 | 640 | 8168.86ms | 108313 |
| simdjson (ondemand) | 5(Loss) | true | 1403.58 | 73594.4 | 0.202405 | 0.0579651 | 7.10041e+06 | 2.60559 | 11.2802 | 2.13951 | 0.00264485 | 320 | 8336.97ms | 108313 |

----
### Instruments Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (reflection) | 1(Win) | true | 13000.8 | 7945.3 | 0.128135 | 0.0432301 | 506833 | 0.287941 | 1.34538 | 0.186589 | 0.000276994 | 4890 | 9405.17ms | 108313 |
| Jsonifier | 2(Loss) | true | 12703 | 8131.58 | 0.128438 | 0.242188 | 533387 | 0.293804 | 1.33032 | 0.192599 | 0.000294387 | 4890 | 9434.6ms | 108313 |
| Glaze | 3(Loss) | true | 3485.21 | 29638.2 | 0.145654 | 0.195389 | 4.77079e+06 | 1.06156 | 3.13654 | 0.407357 | 0.000399738 | 2560 | 5992.64ms | 108313 |

----
### Instruments Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (reflection) | 1(Win) | true | 13749.8 | 7512.5 | 0.136938 | 0.472796 | 270929 | 0.27355 | 1.33971 | 0.185287 | 0.000239493 | 2560 | 9329.91ms | 108313 |
| Jsonifier | 2(Loss) | true | 12810.3 | 8063.49 | 0.246928 | 0.0738414 | 507453 | 0.291502 | 1.32472 | 0.191251 | 0.000256772 | 1280 | 9417.28ms | 108313 |
| Glaze | 3(Loss) | true | 3675.82 | 28101.3 | 0.844047 | 0.0104988 | 4.50066e+06 | 1.00646 | 3.08353 | 0.396047 | 0.000336986 | 80 | 5847.53ms | 108313 |

----
### Instruments Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2951.43 | 59350.2 | 0.0999834 | 0.00413874 | 4.50724e+06 | 1.24892 | 5.65985 | 1.12357 | 0.00167398 | 1280 | 7434.03ms | 183677 |
| Jsonifier (two-stage) | 2(Loss) | true | 2934.02 | 59702.5 | 0.0939833 | 0.0535953 | 4.02991e+06 | 1.25782 | 5.48047 | 1.08441 | 0.00151189 | 1280 | 7494.28ms | 183677 |
| simdjson (reflection) | 3(Loss) | true | 2285.09 | 76657.1 | 0.144094 | 0.107199 | 1.56172e+07 | 1.60677 | 7.0693 | 1.07006 | 0.000981168 | 1280 | 8384.68ms | 183677 |
| simdjson (ondemand) | 4(Loss) | true | 2108.98 | 83058.1 | 0.101301 | 0.40883 | 9.06145e+06 | 1.74334 | 7.39814 | 1.36943 | 0.00158124 | 1280 | 8708.93ms | 183677 |
| Glaze | 5(Loss) | true | 1976.23 | 88637.7 | 0.112397 | 0.170003 | 1.27044e+07 | 1.86395 | 8.9366 | 1.73856 | 0.0030388 | 1280 | 8961.94ms | 183677 |

----
### Instruments Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) STATISTICAL TIE | 1(Tie) | true | 3262.52 | 53691.1 | 0.107119 | 0.0360387 | 8.46793e+06 | 1.12919 | 5.06278 | 0.983684 | 0.0013171 | 2560 | 7312.38ms | 183677 |
| Jsonifier STATISTICAL TIE | 1(Tie) | true | 3258.16 | 53762.8 | 0.146763 | 0.045904 | 3.98453e+06 | 1.1326 | 5.24949 | 1.02418 | 0.00150116 | 640 | 7255.57ms | 183677 |
| simdjson (reflection) | 3(Loss) | true | 2302.99 | 76061.1 | 0.0924224 | 0.176706 | 1.26508e+07 | 1.58801 | 6.93511 | 1.03742 | 0.0010518 | 2560 | 8478.43ms | 183677 |
| simdjson (ondemand) | 4(Loss) | true | 2256.78 | 77618.6 | 0.12543 | 0.121189 | 1.21324e+07 | 1.62585 | 7.04217 | 1.28408 | 0.00148431 | 1280 | 8485.05ms | 183677 |
| Glaze | 5(Loss) | true | 2103.48 | 83275.4 | 0.118112 | 0.0148325 | 6.1916e+06 | 1.75124 | 8.53849 | 1.64198 | 0.00277613 | 640 | 8832.78ms | 183677 |

----
### Instruments Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 13169.1 | 15494.6 | 0.135045 | 0.0219882 | 1.12088e+06 | 0.280333 | 1.17407 | 0.207952 | 0.000412305 | 2560 | 5242.5ms | 213963 |
| Glaze | 2(Loss) | true | 3583.64 | 56939.7 | 0.207992 | 0.167709 | 1.79529e+07 | 1.02364 | 3.76606 | 0.624791 | 0.000659098 | 1280 | 7358.45ms | 213963 |
| simdjson (reflection) | 3(Loss) | true | 343.581 | 593896 | 0.233136 | 0.102165 | 1.22693e+09 | 10.5732 | 39.579 | 8.22606 | 0.0433054 | 640 | 8810.96ms | 213963 |

----
### Instruments Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 13431 | 15192.6 | 0.241896 | 0.00469001 | 108047 | 0.276584 | 1.17114 | 0.207251 | 0.000402873 | 80 | 5222.05ms | 213963 |
| Glaze | 2(Loss) | true | 4274.86 | 47732.8 | 0.468618 | 0.350881 | 1.60112e+07 | 0.860399 | 3.73301 | 0.617789 | 0.00061506 | 320 | 6895.9ms | 213963 |
| simdjson (reflection) | 3(Loss) | true | 341.413 | 597667 | 0.321383 | 0.395548 | 1.18063e+09 | 10.6019 | 39.5912 | 8.22971 | 0.0430783 | 320 | 8837.85ms | 213963 |

----
### Instruments Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 5232.48 | 19741.2 | 0.207406 | 0.0124922 | 4.29171e+06 | 0.702959 | 2.81898 | 0.602329 | 0.000574987 | 2560 | 5486.47ms | 108313 |
| Jsonifier (two-stage) | 2(Loss) | true | 4924.21 | 20977 | 0.141314 | 0.204212 | 2.24955e+06 | 0.746951 | 3.7011 | 0.520002 | 0.00143967 | 2560 | 5485.46ms | 108313 |
| simdjson (reflection) | 3(Loss) | true | 4383.61 | 23564 | 0.147842 | 0.149416 | 3.10694e+06 | 0.840927 | 3.78248 | 0.618956 | 0.0014208 | 2560 | 5669.83ms | 108313 |
| simdjson (ondemand) | 4(Loss) | true | 4160.81 | 24825.8 | 0.125607 | 0.18192 | 2.48927e+06 | 0.884864 | 3.9633 | 0.670289 | 0.00211727 | 2560 | 5710.21ms | 108313 |
| Glaze | 5(Loss) | true | 2739.74 | 37702.6 | 0.137797 | 0.0382143 | 3.45485e+06 | 1.34129 | 7.53945 | 1.31507 | 0.001049 | 1280 | 6340.59ms | 108313 |

----
### Instruments Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 5542.92 | 18635.5 | 0.461413 | 0.0470425 | 1.183e+06 | 0.668496 | 2.68094 | 0.562149 | 0.000502364 | 160 | 5397.8ms | 108313 |
| Jsonifier (two-stage) | 2(Loss) | true | 5200.44 | 19862.8 | 0.286465 | 0.0742358 | 2.07207e+06 | 0.708296 | 3.56303 | 0.479823 | 0.00133036 | 640 | 5444.57ms | 108313 |
| simdjson (reflection) | 3(Loss) | true | 4528.6 | 22809.5 | 0.298311 | 0.19728 | 740784 | 0.816618 | 3.75517 | 0.611524 | 0.00135412 | 160 | 5586.17ms | 108313 |
| simdjson (ondemand) | 4(Loss) | true | 4413.6 | 23403.9 | 0.3855 | 0.259246 | 2.60479e+06 | 0.836846 | 3.79709 | 0.624911 | 0.00194255 | 320 | 5685.69ms | 108313 |
| Glaze | 5(Loss) | true | 2819.83 | 36631.8 | 0.119684 | 0.0170897 | 4.92067e+06 | 1.29981 | 7.37775 | 1.26973 | 0.000892736 | 2560 | 6288.15ms | 108313 |

----
### Instruments Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 6924.99 | 25295.1 | 0.112984 | 0.183664 | 2.09095e+06 | 0.533961 | 2.56648 | 0.321227 | 0.000753154 | 2560 | 5713.63ms | 183677 |
| Jsonifier | 2(Loss) | true | 6694.33 | 26166.6 | 0.336868 | 0.232163 | 2.48637e+06 | 0.547426 | 2.22069 | 0.453889 | 0.000670436 | 320 | 5767.92ms | 183677 |
| simdjson (reflection) | 3(Loss) | true | 6564.47 | 26684.3 | 0.0880572 | 0.308963 | 16563.9 | 0.569622 | 2.61708 | 0.386733 | 0.000797414 | 30 | 5788.85ms | 183677 |
| simdjson (ondemand) | 4(Loss) | true | 6120.71 | 28618.9 | 0.162593 | 0.0863303 | 5.54308e+06 | 0.603779 | 2.72421 | 0.417129 | 0.00121009 | 2560 | 5868.84ms | 183677 |
| Glaze | 5(Loss) | true | 3405.71 | 51433.6 | 0.116203 | 0.23984 | 9.14471e+06 | 1.08037 | 5.99127 | 1.12569 | 0.000834407 | 2560 | 7055.53ms | 183677 |

----
### Instruments Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 7205.13 | 24311.6 | 0.338736 | 0.104445 | 2.1702e+06 | 0.51269 | 2.48506 | 0.297533 | 0.000714008 | 320 | 5655.68ms | 183677 |
| Jsonifier | 2(Loss) | true | 7133.42 | 24556 | 0.214596 | 0.384345 | 444300 | 0.520751 | 2.13927 | 0.430195 | 0.000611842 | 160 | 5706.82ms | 183677 |
| simdjson (reflection) | 3(Loss) | true | 6550.98 | 26739.2 | 0.217988 | 0.320205 | 2.17442e+06 | 0.563852 | 2.60097 | 0.382351 | 0.000780123 | 640 | 5790.75ms | 183677 |
| simdjson (ondemand) | 4(Loss) | true | 6345.68 | 27604.3 | 0.245121 | 0.179457 | 5.86039e+06 | 0.580852 | 2.62569 | 0.390245 | 0.00111006 | 1280 | 5817.86ms | 183677 |
| Glaze | 5(Loss) | true | 3495.67 | 50110 | 0.173827 | 0.092288 | 9.71172e+06 | 1.05025 | 5.89487 | 1.09881 | 0.000725033 | 1280 | 7025.4ms | 183677 |

----
### Marine IK Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 635.561 | 2.75225e+06 | 0.294097 | 0.183841 | 2.6207e+09 | 5.74953 | 24.5022 | 4.90464 | 0.0272005 | 40 | 8875.66ms | 1834197 |
| simdjson (reflection) | 2(Loss) | true | 577.747 | 3.02767e+06 | 0.146622 | 0.152238 | 1.57653e+09 | 6.29387 | 28.8223 | 5.64823 | 0.0177296 | 80 | 9716.86ms | 1834197 |
| Jsonifier (two-stage) | 3(Loss) | true | 546.045 | 3.20345e+06 | 0.298477 | 0.00289904 | 2.7427e+09 | 6.68488 | 26.2614 | 5.19061 | 0.0353415 | 30 | 10283.4ms | 1834197 |
| simdjson (ondemand) | 4(Loss) | true | 493.858 | 3.54196e+06 | 0.219782 | 0.178198 | 4.84799e+09 | 7.36014 | 30.8864 | 5.88437 | 0.0240065 | 80 | 5482.43ms | 1834197 |
| Glaze | 5(Loss) | true | 475.594 | 3.67799e+06 | 0.258857 | 0.0664755 | 2.71932e+09 | 7.66915 | 32.8495 | 6.55009 | 0.0354867 | 30 | 5677.17ms | 1834197 |

----
### Marine IK Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 725.543 | 2.41092e+06 | 0.0789331 | 0.168965 | 5.79434e+08 | 5.04599 | 21.6507 | 4.23134 | 0.0260475 | 160 | 8921.68ms | 1834197 |
| simdjson (reflection) | 2(Loss) | true | 666.354 | 2.62507e+06 | 0.144066 | 0.183457 | 5.72093e+08 | 5.46454 | 25.9342 | 4.9591 | 0.0130668 | 40 | 9360.03ms | 1834197 |
| Jsonifier (two-stage) | 3(Loss) | true | 609.124 | 2.87171e+06 | 0.119214 | 0.0932187 | 9.3761e+08 | 5.98299 | 23.409 | 4.51691 | 0.034029 | 80 | 10283.5ms | 1834197 |
| simdjson (ondemand) | 4(Loss) | true | 558.166 | 3.13388e+06 | 0.268386 | 0.124039 | 2.82973e+09 | 6.50723 | 28.0085 | 5.20313 | 0.0194054 | 40 | 5344.99ms | 1834197 |
| Glaze | 5(Loss) | true | 525.281 | 3.33008e+06 | 0.149368 | 0.157199 | 1.97931e+09 | 6.93509 | 29.9964 | 5.87567 | 0.034 | 80 | 5682.02ms | 1834197 |

----
### Marine IK Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1456.89 | 1.25829e+06 | 0.119732 | 0.036137 | 1.81584e+08 | 2.51121 | 7.97381 | 1.18838 | 0.00500475 | 80 | 8579.05ms | 1922245 |
| simdjson (reflection) | 2(Loss) | true | 1039.01 | 1.76437e+06 | 0.177889 | 0.089559 | 2.95528e+08 | 3.50522 | 13.4702 | 0.99754 | 0.00108378 | 30 | 5796.96ms | 1922245 |
| Glaze | 3(Loss) | true | 710.199 | 2.46218e+06 | 0.245103 | 0.160005 | 5.82715e+09 | 5.14655 | 16.2205 | 1.04296 | 0.00103931 | 160 | 7955.13ms | 1833577 |

----
### Marine IK Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1452.6 | 1.26201e+06 | 0.0607152 | 0.457481 | 1.87875e+08 | 2.51098 | 7.97364 | 1.18835 | 0.0050182 | 320 | 8594.5ms | 1922245 |
| simdjson (reflection) | 2(Loss) | true | 1041.31 | 1.76047e+06 | 0.132446 | 0.00972884 | 8.69866e+08 | 3.49828 | 13.47 | 0.997501 | 0.00108515 | 160 | 5792.11ms | 1922245 |
| Glaze | 3(Loss) | true | 753.894 | 2.31947e+06 | 0.27139 | 0.315669 | 6.33996e+09 | 4.85183 | 16.2192 | 1.04265 | 0.00104727 | 160 | 7535.84ms | 1833577 |

----
### Marine IK Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (reflection) | 1(Win) | true | 2095.69 | 3.34555e+06 | 0.0893456 | 0.463531 | 7.1478e+08 | 1.74173 | 7.9245 | 1.4534 | 0.00430671 | 80 | 5219.63ms | 7351818 |
| Jsonifier (two-stage) | 2(Loss) | true | 2053.19 | 3.41481e+06 | 0.16546 | 0.068237 | 1.27696e+09 | 1.76983 | 7.26901 | 1.33079 | 0.00801173 | 40 | 5318.31ms | 7351818 |
| Jsonifier | 3(Loss) | true | 1918.53 | 3.65449e+06 | 0.156715 | 0.0121786 | 2.62401e+09 | 1.89377 | 8.15769 | 1.73588 | 0.0076492 | 80 | 5658.87ms | 7351818 |
| simdjson (ondemand) | 4(Loss) | true | 1823.99 | 3.8439e+06 | 0.232369 | 0.653198 | 6.38251e+09 | 1.99998 | 8.4384 | 1.51186 | 0.00584832 | 80 | 5991.97ms | 7351818 |
| Glaze | 5(Loss) | true | 1493.54 | 4.69436e+06 | 0.278328 | 0.00839934 | 1.36571e+10 | 2.44075 | 11.3946 | 2.29266 | 0.00900502 | 80 | 7200.88ms | 7351818 |

----
### Marine IK Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (reflection) | 1(Win) | true | 2333.48 | 3.00463e+06 | 0.267865 | 0.10989 | 1.94327e+09 | 1.55748 | 7.20271 | 1.2811 | 0.00313406 | 30 | 5106.82ms | 7351818 |
| Jsonifier (two-stage) | 2(Loss) | true | 2258.3 | 3.10466e+06 | 0.252681 | 0.279031 | 2.46169e+09 | 1.60865 | 6.55791 | 1.16289 | 0.00772505 | 40 | 5300.41ms | 7351818 |
| Jsonifier | 3(Loss) | true | 2104.67 | 3.33128e+06 | 0.110657 | 0.394952 | 1.0871e+09 | 1.7266 | 7.44652 | 1.56797 | 0.00738094 | 80 | 5687.8ms | 7351818 |
| simdjson (ondemand) | 4(Loss) | true | 2029.17 | 3.45523e+06 | 0.1122 | 0.325196 | 1.20234e+09 | 1.79333 | 7.72021 | 1.34199 | 0.00467222 | 80 | 5781.42ms | 7351818 |
| Glaze | 5(Loss) | true | 1608.39 | 4.35916e+06 | 0.112329 | 0.2477 | 9.59071e+08 | 2.26725 | 10.6823 | 2.12432 | 0.00864747 | 40 | 7199.22ms | 7351818 |

----
### Marine IK Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4969.61 | 1.92264e+06 | 0.10451 | 0.0202279 | 3.22996e+08 | 0.730219 | 2.29512 | 0.421264 | 0.00109157 | 80 | 6285.32ms | 10018896 |
| Glaze | 2(Loss) | true | 2174.06 | 4.35599e+06 | 0.0870408 | 0.369999 | 4.31262e+08 | 1.67535 | 4.53797 | 0.517324 | 0.00081263 | 30 | 6742.81ms | 9930228 |
| simdjson (reflection) | 3(Loss) | true | 247.275 | 3.86402e+07 | 0.958308 | 1.71063 | 4.11348e+12 | 11.4527 | 34.6668 | 4.84697 | 0.00819981 | 30 | 11878.3ms | 10018896 |

----
### Marine IK Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 5029.98 | 1.89956e+06 | 0.115836 | 0.293168 | 3.87331e+08 | 0.72514 | 2.26948 | 0.419206 | 0.00105608 | 80 | 6219.96ms | 10018896 |
| Glaze | 2(Loss) | true | 2985.68 | 3.17187e+06 | 0.223287 | 0.0408102 | 8.02565e+09 | 1.22223 | 4.53756 | 0.517231 | 0.000805109 | 160 | 10127.1ms | 9930228 |
| simdjson (reflection) | 3(Loss) | true | 331.778 | 2.87987e+07 | 0.694258 | 0.945082 | 1.19925e+12 | 10.9696 | 34.6659 | 4.84602 | 0.00742409 | 30 | 8650.81ms | 10018896 |

----
### Marine IK Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 20861.1 | 83851.3 | 0.0899892 | 0.0816988 | 1.45761e+07 | 0.176367 | 0.501895 | 0.0628706 | 6.23059e-06 | 2560 | 9031.24ms | 1834197 |
| Glaze | 2(Loss) | true | 11712.6 | 149346 | 0.0971221 | 0.0745122 | 2.69299e+07 | 0.312948 | 0.938842 | 0.110501 | 0.00112681 | 1280 | 6184.28ms | 1834197 |
| simdjson (reflection) STATISTICAL TIE | 3(Tie) | true | 4287.65 | 407969 | 0.263028 | 0.092163 | 7.3695e+08 | 0.851236 | 4.2282 | 0.775806 | 0.000186629 | 640 | 6487.71ms | 1834197 |
| simdjson (ondemand) STATISTICAL TIE | 3(Tie) | true | 4275.6 | 409118 | 0.275296 | 0.510112 | 8.11852e+08 | 0.855014 | 4.22825 | 0.775838 | 0.000187359 | 640 | 6473.36ms | 1834197 |
| Jsonifier (two-stage) | 5(Loss) | true | 4017.78 | 435371 | 0.159889 | 0.0749986 | 3.10123e+08 | 0.907983 | 3.22501 | 0.218908 | 0.000119721 | 640 | 6801.55ms | 1834197 |

----
### Marine IK Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 20915.1 | 83634.7 | 0.0906618 | 0.00620996 | 1.47184e+07 | 0.175706 | 0.501721 | 0.062827 | 4.58669e-06 | 2560 | 9012.48ms | 1834197 |
| Glaze | 2(Loss) | true | 11781.2 | 148476 | 0.103778 | 0.0600825 | 3.03901e+07 | 0.311624 | 0.938644 | 0.110455 | 0.00111867 | 1280 | 6173.36ms | 1834197 |
| simdjson (reflection) STATISTICAL TIE | 3(Tie) | true | 4284.67 | 408253 | 0.260238 | 0.422339 | 7.22401e+08 | 0.850837 | 4.22801 | 0.775761 | 0.000177259 | 640 | 6480.92ms | 1834197 |
| simdjson (ondemand) STATISTICAL TIE | 3(Tie) | true | 4272.2 | 409444 | 0.531874 | 0.192711 | 7.58797e+08 | 0.856498 | 4.22805 | 0.775791 | 0.00018794 | 160 | 6426.15ms | 1834197 |
| Jsonifier (two-stage) | 5(Loss) | true | 4009.17 | 436306 | 0.257377 | 0.671251 | 4.03527e+08 | 0.909731 | 3.22484 | 0.218864 | 0.000115809 | 320 | 6845.59ms | 1834197 |

----
### Marine IK Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 20748 | 337923 | 0.127681 | 0.105465 | 1.19144e+08 | 0.175991 | 0.516217 | 0.0626186 | 1.88814e-06 | 640 | 5556.19ms | 7351818 |
| Glaze | 2(Loss) | true | 12582.7 | 557212 | 0.122117 | 0.0776137 | 1.48163e+08 | 0.290208 | 0.926182 | 0.109677 | 0.000345133 | 320 | 8347.15ms | 7351818 |
| Jsonifier (two-stage) | 3(Loss) | true | 9312.69 | 752869 | 0.133557 | 0.0447454 | 3.23535e+08 | 0.389161 | 1.39936 | 0.0750701 | 2.45135e-06 | 320 | 5387.13ms | 7351818 |
| simdjson (reflection) | 4(Loss) | true | 8303.25 | 844397 | 0.0721901 | 0.113455 | 1.18904e+08 | 0.436811 | 1.7874 | 0.237463 | 2.75145e-06 | 320 | 5968.33ms | 7351818 |
| simdjson (ondemand) | 5(Loss) | true | 8255.71 | 849259 | 0.0834649 | 0.0261741 | 1.60782e+08 | 0.438118 | 1.78742 | 0.237471 | 3.15526e-06 | 320 | 5972.48ms | 7351818 |

----
### Marine IK Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 20609 | 340203 | 0.517569 | 0.0446299 | 9.3011e+07 | 0.176553 | 0.516172 | 0.0626077 | 1.44182e-06 | 30 | 5600.98ms | 7351818 |
| Glaze | 2(Loss) | true | 12550.3 | 558649 | 0.10387 | 0.302923 | 2.15494e+08 | 0.290499 | 0.926133 | 0.109665 | 0.000345089 | 640 | 8359.21ms | 7351818 |
| Jsonifier (two-stage) | 3(Loss) | true | 9322.77 | 752056 | 0.192857 | 0.228954 | 3.36583e+08 | 0.387927 | 1.39932 | 0.0750592 | 2.11087e-06 | 160 | 5358.71ms | 7351818 |
| simdjson (ondemand) | 4(Loss) | true | 8318.08 | 842892 | 0.0666324 | 0.0145629 | 1.0094e+08 | 0.437373 | 1.78737 | 0.23746 | 2.72764e-06 | 320 | 5998.46ms | 7351818 |
| simdjson (reflection) | 5(Loss) | true | 8286.36 | 846118 | 0.121785 | 0.0215944 | 1.69889e+08 | 0.437723 | 1.78736 | 0.237452 | 2.41692e-06 | 160 | 5963.91ms | 7351818 |

----
### Mesh Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1188.62 | 521979 | 0.0766337 | 0.185051 | 1.02406e+08 | 3.06165 | 15.9508 | 3.03583 | 0.0067789 | 640 | 7838.38ms | 650573 |
| Jsonifier (two-stage) | 2(Loss) | true | 978.317 | 634186 | 0.306989 | 0.0811248 | 1.1371e+08 | 3.70676 | 17.8454 | 3.23942 | 0.0100111 | 30 | 9285.31ms | 650573 |
| simdjson (ondemand) | 3(Loss) | true | 959.875 | 646371 | 0.126042 | 0.233327 | 1.06197e+08 | 3.80172 | 18.8026 | 2.92372 | 0.00309999 | 160 | 9471.72ms | 650573 |
| simdjson (reflection) | 4(Loss) | true | 929.828 | 667258 | 0.12571 | 0.0004674 | 1.12577e+08 | 3.92684 | 20.5777 | 3.77457 | 0.00402051 | 160 | 9753.04ms | 650573 |
| Glaze | 5(Loss) | true | 895.266 | 693017 | 0.0628572 | 0.188077 | 1.21444e+08 | 4.06965 | 19.7519 | 3.57465 | 0.0106549 | 640 | 10043.7ms | 650573 |

----
### Mesh Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1276.6 | 486006 | 0.121052 | 0.058617 | 1.10758e+08 | 2.84885 | 14.9041 | 2.79548 | 0.0066574 | 320 | 7824.07ms | 650573 |
| simdjson (ondemand) | 2(Loss) | true | 1098.64 | 564728 | 0.10099 | 0.128959 | 1.04084e+08 | 3.33188 | 17.6582 | 2.66226 | 0.00239156 | 320 | 8811.3ms | 650573 |
| Jsonifier (two-stage) | 3(Loss) | true | 1046.13 | 593074 | 0.120615 | 0.0306495 | 3.2749e+08 | 3.48655 | 16.7986 | 2.99903 | 0.00995386 | 640 | 9253.07ms | 650573 |
| Glaze STATISTICAL TIE | 4(Tie) | true | 995.566 | 623198 | 0.0677696 | 0.131324 | 1.14157e+08 | 3.65877 | 18.6427 | 3.32246 | 0.00997763 | 640 | 9486.11ms | 650573 |
| simdjson (reflection) STATISTICAL TIE | 4(Tie) | true | 992.255 | 625278 | 0.183922 | 0.0617624 | 1.05804e+08 | 3.65594 | 19.498 | 3.52528 | 0.00344016 | 80 | 9580.92ms | 650573 |

----
### Mesh Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier STATISTICAL TIE | 1(Tie) | true | 1327.71 | 472470 | 0.178451 | 0.0423809 | 2.27476e+08 | 2.74432 | 11.4088 | 1.15349 | 0.00167648 | 320 | 7156.51ms | 657773 |
| simdjson (reflection) STATISTICAL TIE | 1(Tie) | true | 1322.81 | 474219 | 0.0751781 | 0.02042 | 8.13431e+07 | 2.77636 | 10.044 | 0.727144 | 0.000298614 | 640 | 7149.85ms | 657773 |
| Glaze | 3(Loss) | true | 1109.73 | 552315 | 0.126094 | 0.0163871 | 7.76031e+07 | 3.28274 | 11.4171 | 0.782408 | 0.00033914 | 160 | 8259.28ms | 642692 |

----
### Mesh Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1337.79 | 468908 | 0.140575 | 0.0677337 | 1.3904e+08 | 2.73469 | 11.4079 | 1.15328 | 0.00165727 | 320 | 7100.57ms | 657773 |
| simdjson (reflection) | 2(Loss) | true | 1320.88 | 474912 | 0.0867452 | 0.0170159 | 1.08617e+08 | 2.77239 | 10.0431 | 0.726934 | 0.000284613 | 640 | 7158.63ms | 657773 |
| Glaze | 3(Loss) | true | 1186.22 | 516700 | 0.0831044 | 0.13717 | 1.18006e+08 | 3.09109 | 11.4147 | 0.781856 | 0.000329559 | 640 | 7718.64ms | 642692 |

----
### Mesh Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1538.68 | 660812 | 0.071988 | 0.127183 | 1.44829e+08 | 2.37702 | 12.1081 | 2.2197 | 0.00450929 | 640 | 9629.35ms | 1066167 |
| Jsonifier (two-stage) | 2(Loss) | true | 1519.68 | 669070 | 0.13828 | 0.041424 | 5.47825e+08 | 2.40293 | 11.2798 | 2.00952 | 0.00602642 | 640 | 9750.94ms | 1066167 |
| simdjson (ondemand) | 3(Loss) | true | 1504.15 | 675978 | 0.0612817 | 0.0189317 | 1.09827e+08 | 2.42936 | 11.8452 | 1.8054 | 0.00191557 | 640 | 9865.27ms | 1066167 |
| simdjson (reflection) | 4(Loss) | true | 1458.11 | 697323 | 0.134262 | 0.131474 | 1.40246e+08 | 2.50524 | 12.928 | 2.32457 | 0.00242371 | 160 | 5020.28ms | 1066167 |
| Glaze | 5(Loss) | true | 1259.51 | 807281 | 0.141296 | 0.232867 | 2.08175e+08 | 2.88964 | 14.8985 | 2.93092 | 0.00723437 | 160 | 5682.2ms | 1066167 |

----
### Mesh Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (ondemand) | 1(Win) | true | 1729.09 | 588041 | 0.0892187 | 0.130411 | 8.80801e+07 | 2.11651 | 11.1456 | 1.64567 | 0.00144044 | 320 | 9149.52ms | 1066167 |
| Jsonifier | 2(Loss) | true | 1629.29 | 624059 | 0.135341 | 0.0211053 | 1.14138e+08 | 2.24892 | 11.4697 | 2.07319 | 0.00438964 | 160 | 9631.24ms | 1066167 |
| Jsonifier (two-stage) | 3(Loss) | true | 1616.28 | 629083 | 0.13722 | 0.240976 | 4.76902e+08 | 2.2566 | 10.6414 | 1.86304 | 0.00591659 | 640 | 9754.31ms | 1066167 |
| simdjson (reflection) | 4(Loss) | true | 1567.34 | 648729 | 0.0931223 | 0.127177 | 1.16784e+08 | 2.33213 | 12.2683 | 2.17231 | 0.00209084 | 320 | 9941.45ms | 1066167 |
| Glaze | 5(Loss) | true | 1386.2 | 733497 | 0.110127 | 0.103523 | 2.08804e+08 | 2.63372 | 14.2211 | 2.7769 | 0.00675751 | 320 | 5426.27ms | 1066167 |

----
### Mesh Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2362.22 | 501033 | 0.0880543 | 0.00987309 | 6.22849e+07 | 1.55609 | 6.48649 | 0.731177 | 0.000879043 | 320 | 7587.08ms | 1241040 |
| Glaze | 2(Loss) | true | 1757.66 | 665190 | 0.0827233 | 0.0427312 | 9.6894e+07 | 2.0829 | 7.3739 | 0.710355 | 0.000114093 | 320 | 9688.06ms | 1225970 |
| simdjson (reflection) | 3(Loss) | true | 246.398 | 4.80341e+06 | 0.292902 | 0.0929431 | 1.58355e+10 | 14.7626 | 51.5696 | 6.53328 | 0.00427682 | 80 | 7348.81ms | 1241040 |

----
### Mesh Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2373.19 | 498717 | 0.295681 | 0.22583 | 6.52342e+07 | 1.54613 | 6.45696 | 0.725259 | 0.000890329 | 30 | 7585.95ms | 1241040 |
| Glaze | 2(Loss) | true | 1888.29 | 619173 | 0.074002 | 0.0110023 | 6.71833e+07 | 1.94443 | 7.3721 | 0.709947 | 0.000107237 | 320 | 9079ms | 1225970 |
| simdjson (reflection) | 3(Loss) | true | 245.846 | 4.81418e+06 | 0.428891 | 0.0862414 | 1.70529e+10 | 14.7193 | 51.5694 | 6.53322 | 0.00435588 | 40 | 7323.32ms | 1241040 |

----
### Mesh Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2886.21 | 214965 | 0.185692 | 0.00449803 | 2.54943e+07 | 1.27341 | 7.03462 | 1.25338 | 0.00156854 | 160 | 7786.36ms | 650573 |
| Glaze | 2(Loss) | true | 2093.67 | 296338 | 0.0574821 | 0.0469951 | 3.71407e+07 | 1.75358 | 8.03172 | 1.39303 | 0.0030024 | 1280 | 9882.37ms | 650573 |
| Jsonifier (two-stage) | 3(Loss) | true | 2014.73 | 307950 | 0.208381 | 0.168587 | 2.63546e+08 | 1.82036 | 9.09474 | 1.45075 | 0.0023472 | 640 | 5112.67ms | 650573 |
| simdjson (ondemand) | 4(Loss) | true | 1955.52 | 317274 | 0.153833 | 0.0328807 | 7.62284e+07 | 1.87303 | 9.73011 | 1.34135 | 0.000484568 | 320 | 5275.37ms | 650573 |
| simdjson (reflection) | 5(Loss) | true | 1940.34 | 319755 | 0.10243 | 0.00356487 | 6.86547e+07 | 1.88889 | 9.96756 | 1.63661 | 0.000415619 | 640 | 5271.37ms | 650573 |

----
### Mesh Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2893.54 | 214421 | 0.0913971 | 0.0958022 | 4.91597e+07 | 1.27085 | 7.03324 | 1.25305 | 0.00156582 | 1280 | 7731.34ms | 650573 |
| Glaze | 2(Loss) | true | 2218.31 | 279688 | 0.164727 | 0.177037 | 6.79248e+07 | 1.66053 | 8.00943 | 1.38843 | 0.00290244 | 320 | 9392.65ms | 650573 |
| simdjson (ondemand) | 3(Loss) | true | 2132.89 | 290889 | 0.0787033 | 0.0861884 | 3.35445e+07 | 1.72347 | 9.70684 | 1.33673 | 0.000417716 | 640 | 9742.77ms | 650573 |
| Jsonifier (two-stage) | 4(Loss) | true | 2029.7 | 305678 | 0.13776 | 0.114218 | 5.67447e+07 | 1.80667 | 9.09336 | 1.45042 | 0.00231881 | 320 | 5101.14ms | 650573 |
| simdjson (reflection) | 5(Loss) | true | 1947.48 | 318584 | 0.150081 | 0.070056 | 1.46313e+08 | 1.88149 | 9.96616 | 1.63628 | 0.000407352 | 640 | 5296.87ms | 650573 |

----
### Mesh Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3362.94 | 302348 | 0.299367 | 0.044515 | 1.31081e+08 | 1.08758 | 5.47421 | 0.967694 | 0.000962021 | 160 | 5035.05ms | 1066167 |
| Jsonifier (two-stage) | 2(Loss) | true | 2997.4 | 339219 | 0.379377 | 0.22045 | 1.32493e+08 | 1.21001 | 5.87149 | 0.894225 | 0.00141829 | 80 | 5576.96ms | 1066167 |
| simdjson (ondemand) | 3(Loss) | true | 2879.46 | 353114 | 0.379189 | 0.0976162 | 5.37852e+07 | 1.26647 | 6.30793 | 0.83966 | 0.000296483 | 30 | 5742.88ms | 1066167 |
| simdjson (reflection) | 4(Loss) | true | 2837.65 | 358317 | 0.119125 | 0.0114014 | 1.16606e+08 | 1.28654 | 6.45282 | 1.01983 | 0.000249109 | 640 | 5801.6ms | 1066167 |
| Glaze | 5(Loss) | true | 2746.29 | 370236 | 0.239653 | 1.28203 | 2.51926e+08 | 1.33381 | 6.55176 | 1.28601 | 0.00214543 | 320 | 5945.69ms | 1066167 |

----
### Mesh Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3371.14 | 301612 | 0.234021 | 0.274589 | 1.59426e+08 | 1.08853 | 5.47337 | 0.967489 | 0.000966406 | 320 | 5048.42ms | 1066167 |
| simdjson (ondemand) | 2(Loss) | true | 3091.38 | 328907 | 0.121937 | 0.122325 | 1.02944e+08 | 1.1766 | 6.29373 | 0.836841 | 0.000250461 | 640 | 5421.28ms | 1066167 |
| Jsonifier (two-stage) | 3(Loss) | true | 3022.45 | 336408 | 0.155617 | 0.0772073 | 8.76995e+07 | 1.20872 | 5.87065 | 0.894023 | 0.00138952 | 320 | 5529.53ms | 1066167 |
| Glaze | 4(Loss) | true | 2924.21 | 347710 | 0.43506 | 0.00819716 | 6.8652e+07 | 1.24303 | 6.53789 | 1.2832 | 0.00212984 | 30 | 5542.05ms | 1066167 |
| simdjson (reflection) | 5(Loss) | true | 2828.02 | 359536 | 0.117781 | 0.224531 | 1.14767e+08 | 1.28159 | 6.45197 | 1.01962 | 0.000244135 | 640 | 5803.1ms | 1066167 |

----
### Semantic Scholar Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1261.25 | 6.49392e+06 | 0.11173 | 0.109144 | 1.57933e+09 | 2.89259 | 9.17066 | 1.82293 | 0.0192749 | 30 | 9969.33ms | 8588350 |
| Jsonifier (two-stage) | 2(Loss) | true | 1159.4 | 7.06441e+06 | 0.370576 | 0.227457 | 2.74136e+10 | 3.1301 | 10.5901 | 2.03031 | 0.0217051 | 40 | 5017.95ms | 8588350 |
| simdjson (reflection) | 3(Loss) | true | 1132.86 | 7.22992e+06 | 0.128448 | 0.170301 | 2.58727e+09 | 3.20814 | 10.9032 | 2.08288 | 0.0202761 | 30 | 5163.27ms | 8588350 |
| simdjson (ondemand) | 4(Loss) | true | 1036.97 | 7.89846e+06 | 0.100159 | 0.0833733 | 1.87751e+09 | 3.49282 | 10.724 | 2.21254 | 0.025292 | 30 | 5624.98ms | 8588350 |
| Glaze | 5(Loss) | true | 991.222 | 8.26303e+06 | 0.178786 | 0.110544 | 8.72985e+09 | 3.66818 | 13.4461 | 2.66348 | 0.0273753 | 40 | 5872.96ms | 8588350 |

----
### Semantic Scholar Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1847.1 | 4.43424e+06 | 0.150559 | 0.163901 | 1.78284e+09 | 1.96998 | 6.49682 | 1.1969 | 0.0120924 | 40 | 9470.1ms | 8588350 |
| Jsonifier (two-stage) | 2(Loss) | true | 1660.35 | 4.933e+06 | 0.0944304 | 0.288394 | 6.5098e+08 | 2.1976 | 7.91688 | 1.40447 | 0.014436 | 30 | 10244.9ms | 8588350 |
| simdjson (reflection) | 3(Loss) | true | 1481.88 | 5.52708e+06 | 0.100763 | 0.472675 | 1.24067e+09 | 2.45769 | 8.58573 | 1.53448 | 0.0155471 | 40 | 5054.13ms | 8588350 |
| simdjson (ondemand) | 4(Loss) | true | 1465.72 | 5.58801e+06 | 0.125669 | 0.417507 | 1.47943e+09 | 2.48061 | 7.9287 | 1.56108 | 0.0157487 | 30 | 5273.15ms | 8588350 |
| Glaze | 5(Loss) | true | 1366.64 | 5.99316e+06 | 0.131381 | 0.189268 | 2.47991e+09 | 2.66855 | 10.6509 | 2.01122 | 0.018561 | 40 | 5558.63ms | 8588350 |

----
### Semantic Scholar Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7959.65 | 1.02903e+06 | 0.0537844 | 0.115587 | 9.80203e+07 | 0.457234 | 0.928105 | 0.143493 | 0.00627079 | 320 | 7187.65ms | 8588566 |
| Glaze | 2(Loss) | true | 3047.54 | 2.68764e+06 | 0.235994 | 0.146421 | 1.20688e+09 | 1.18872 | 2.57436 | 0.358409 | 0.0113605 | 30 | 8651.37ms | 8588562 |
| simdjson (reflection) | 3(Loss) | true | 2398.58 | 3.41482e+06 | 0.103998 | 0.0084221 | 5.04477e+08 | 0.845599 | 1.31781 | 0.195694 | 0.0102132 | 40 | 5298.94ms | 8588566 |

----
### Semantic Scholar Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7965.73 | 1.02824e+06 | 0.136209 | 0.0470615 | 7.8463e+07 | 0.457585 | 0.928065 | 0.143484 | 0.00627097 | 40 | 7170.7ms | 8588566 |
| simdjson (reflection) | 2(Loss) | true | 5553.04 | 1.47499e+06 | 0.0852299 | 0.085885 | 2.52862e+08 | 0.656619 | 1.31752 | 0.195439 | 0.0101372 | 160 | 9997.65ms | 8588566 |
| Glaze | 3(Loss) | true | 4571.87 | 1.79154e+06 | 0.294661 | 0.11866 | 1.1147e+09 | 0.797797 | 2.57312 | 0.358128 | 0.0113535 | 40 | 5894.25ms | 8588562 |

----
### Semantic Scholar Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1423.33 | 6.95353e+06 | 0.115027 | 0.147785 | 2.55901e+09 | 2.55929 | 8.45677 | 1.65477 | 0.0159488 | 40 | 10700.7ms | 10377903 |
| simdjson (reflection) | 2(Loss) | true | 1365.58 | 7.24755e+06 | 0.0849363 | 0.379772 | 1.13682e+09 | 2.67348 | 9.19045 | 1.73365 | 0.0158398 | 30 | 5165.86ms | 10377903 |
| Jsonifier (two-stage) | 3(Loss) | true | 1296.67 | 7.63274e+06 | 0.145368 | 0.142893 | 3.69336e+09 | 2.80895 | 9.23775 | 1.7279 | 0.0169074 | 30 | 5420.79ms | 10377903 |
| simdjson (ondemand) | 4(Loss) | true | 1250.21 | 7.91641e+06 | 0.0924942 | 0.389621 | 1.60845e+09 | 2.91643 | 9.04223 | 1.84088 | 0.0200352 | 30 | 5650.75ms | 10377903 |
| Glaze | 5(Loss) | true | 1072.58 | 9.22741e+06 | 0.121856 | 0.113866 | 5.05722e+09 | 3.39886 | 12.6327 | 2.48942 | 0.0241249 | 40 | 6624.77ms | 10377903 |

----
### Semantic Scholar Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2038.73 | 4.85457e+06 | 0.0575347 | 0.0498911 | 6.24094e+08 | 1.79112 | 6.24404 | 1.13676 | 0.0100376 | 80 | 10128.9ms | 10377903 |
| Jsonifier (two-stage) | 2(Loss) | true | 1782.8 | 5.55146e+06 | 0.101953 | 0.102008 | 9.61019e+08 | 2.04082 | 7.02572 | 1.21003 | 0.0109245 | 30 | 5230.42ms | 10377903 |
| simdjson (reflection) | 3(Loss) | true | 1766.12 | 5.6039e+06 | 0.171934 | 0.0742552 | 3.71334e+09 | 2.06653 | 7.27271 | 1.27979 | 0.0119475 | 40 | 5146.99ms | 10377903 |
| simdjson (ondemand) | 4(Loss) | true | 1755.8 | 5.63682e+06 | 0.101625 | 0.167223 | 1.31259e+09 | 2.07658 | 6.7286 | 1.30171 | 0.0120895 | 40 | 5281.32ms | 10377903 |
| Glaze | 5(Loss) | true | 1404.38 | 7.04734e+06 | 0.154601 | 0.152048 | 3.5612e+09 | 2.58629 | 10.3193 | 1.94981 | 0.016716 | 30 | 6291.06ms | 10377903 |

----
### Semantic Scholar Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3330.99 | 3.17183e+06 | 0.0426767 | 0.0332983 | 1.46585e+08 | 1.09494 | 2.49055 | 0.343427 | 0.0157062 | 80 | 10180.5ms | 11078530 |
| Glaze | 2(Loss) | true | 2961.56 | 3.56748e+06 | 0.0926005 | 0.213318 | 8.7305e+08 | 1.23191 | 3.07797 | 0.46505 | 0.0088686 | 80 | 5542.68ms | 11078526 |
| simdjson (reflection) | 3(Loss) | true | 224.065 | 4.71529e+07 | 0.593506 | 2.33894 | 2.34957e+12 | 11.6681 | 27.1894 | 6.56341 | 0.0530759 | 30 | 14063.8ms | 11078530 |

----
### Semantic Scholar Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 6685.35 | 1.58037e+06 | 0.156055 | 0.00926914 | 1.82471e+08 | 0.545395 | 1.0978 | 0.179481 | 0.00632888 | 30 | 5251.25ms | 11078530 |
| Glaze | 2(Loss) | true | 4133.12 | 2.55626e+06 | 0.20865 | 0.227624 | 2.2758e+09 | 0.882699 | 3.07701 | 0.464835 | 0.00886373 | 80 | 8238.7ms | 11078526 |
| simdjson (reflection) | 3(Loss) | true | 364.244 | 2.90061e+07 | 0.501889 | 1.94057 | 6.35793e+11 | 10.0145 | 27.1868 | 6.56195 | 0.0519779 | 30 | 8886.87ms | 11078530 |

----
### Semantic Scholar Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 5077.45 | 1.61311e+06 | 0.0996018 | 0.173294 | 4.1303e+08 | 0.715997 | 2.35927 | 0.350423 | 0.00488736 | 160 | 5328.81ms | 8588350 |
| Jsonifier | 2(Loss) | true | 4960.79 | 1.65105e+06 | 0.123619 | 0.102325 | 6.6651e+08 | 0.73093 | 1.79504 | 0.375141 | 0.00471942 | 160 | 5469.07ms | 8588350 |
| simdjson (ondemand) | 3(Loss) | true | 4244.35 | 1.92974e+06 | 0.20005 | 0.0871482 | 4.4709e+08 | 0.853749 | 2.50331 | 0.375458 | 0.00660685 | 30 | 6365.22ms | 8588350 |
| simdjson (reflection) | 4(Loss) | true | 4173.47 | 1.96251e+06 | 0.292123 | 0.0262944 | 9.86e+08 | 0.868691 | 2.62691 | 0.400069 | 0.0065044 | 30 | 6417.16ms | 8588350 |
| Glaze | 5(Loss) | true | 2914.67 | 2.81009e+06 | 0.0715913 | 0.256802 | 6.47561e+08 | 1.25207 | 4.94218 | 0.785836 | 0.00773083 | 160 | 9022.51ms | 8588350 |

----
### Semantic Scholar Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 5644.01 | 1.45118e+06 | 0.141847 | 0.0289391 | 3.38979e+08 | 0.641606 | 2.12046 | 0.297546 | 0.00467579 | 80 | 5221.49ms | 8588350 |
| Jsonifier | 2(Loss) | true | 5506.79 | 1.48734e+06 | 0.108679 | 0.229682 | 4.18056e+08 | 0.657756 | 1.55677 | 0.322412 | 0.00451893 | 160 | 5335.88ms | 8588350 |
| simdjson (ondemand) | 3(Loss) | true | 4794 | 1.70849e+06 | 0.118345 | 0.424506 | 3.27047e+08 | 0.755109 | 2.25032 | 0.319413 | 0.00603184 | 80 | 5968.36ms | 8588350 |
| simdjson (reflection) | 4(Loss) | true | 4586.45 | 1.7858e+06 | 0.124999 | 0.0373954 | 1.99315e+08 | 0.789184 | 2.40601 | 0.347632 | 0.00594574 | 40 | 6205.94ms | 8588350 |
| Glaze | 5(Loss) | true | 3087.97 | 2.65238e+06 | 0.376044 | 0.457208 | 3.97934e+09 | 1.18073 | 4.6974 | 0.732233 | 0.00744993 | 40 | 8927.18ms | 8588350 |

----
### Semantic Scholar Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 5544.22 | 1.78513e+06 | 0.113374 | 0.165511 | 3.27684e+08 | 0.653845 | 2.1681 | 0.297774 | 0.00310989 | 80 | 5925.78ms | 10377903 |
| Jsonifier | 2(Loss) | true | 5444.71 | 1.81775e+06 | 0.124218 | 0.0484748 | 4.07879e+08 | 0.664725 | 1.80849 | 0.36696 | 0.00396951 | 80 | 5946.37ms | 10377903 |
| simdjson (ondemand) | 3(Loss) | true | 4950.6 | 1.99918e+06 | 0.152259 | 0.0830179 | 2.77967e+08 | 0.736629 | 2.23845 | 0.320454 | 0.00456076 | 30 | 6541.02ms | 10377903 |
| simdjson (reflection) | 4(Loss) | true | 4853.52 | 2.03917e+06 | 0.157417 | 0.119613 | 3.09121e+08 | 0.748207 | 2.34113 | 0.340894 | 0.0044271 | 30 | 6633.2ms | 10377903 |
| Glaze | 5(Loss) | true | 3016.92 | 3.28055e+06 | 0.138826 | 0.177768 | 8.29652e+08 | 1.20414 | 4.83351 | 0.811946 | 0.00692045 | 40 | 5135.05ms | 10377903 |

----
### Semantic Scholar Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 6126.58 | 1.61544e+06 | 0.0972542 | 0.215981 | 3.9493e+08 | 0.59402 | 1.97003 | 0.253958 | 0.00292834 | 160 | 5780.97ms | 10377903 |
| Jsonifier | 2(Loss) | true | 5992.77 | 1.65151e+06 | 0.223112 | 0.0308067 | 4.07314e+08 | 0.604782 | 1.61073 | 0.323205 | 0.00380135 | 30 | 5817.14ms | 10377903 |
| simdjson (ondemand) | 3(Loss) | true | 5554.47 | 1.78183e+06 | 0.268841 | 0.147491 | 6.88411e+08 | 0.652834 | 2.02928 | 0.274071 | 0.00404668 | 30 | 6206.11ms | 10377903 |
| simdjson (reflection) | 4(Loss) | true | 5325.03 | 1.85861e+06 | 0.100082 | 0.179351 | 2.76804e+08 | 0.683854 | 2.15831 | 0.297509 | 0.00398323 | 80 | 6453.04ms | 10377903 |
| Glaze | 5(Loss) | true | 3074.28 | 3.21934e+06 | 0.351996 | 0.364715 | 1.0273e+10 | 1.18043 | 4.63013 | 0.767473 | 0.00673683 | 80 | 5195.06ms | 10377903 |

----
### Twitter Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1632.94 | 272684 | 0.121305 | 0.0434146 | 7.00258e+07 | 2.24478 | 6.65866 | 1.26216 | 0.00913076 | 640 | 9328.23ms | 466906 |
| Jsonifier (two-stage) | 2(Loss) | true | 1433.24 | 310679 | 0.154623 | 0.223998 | 7.3845e+07 | 2.54696 | 7.93192 | 1.42947 | 0.00936198 | 320 | 5166.41ms | 466906 |
| Glaze | 3(Loss) | true | 1341.75 | 331863 | 0.136334 | 0.120863 | 6.55054e+07 | 2.72961 | 10.1612 | 1.87665 | 0.0123884 | 320 | 5417.78ms | 466906 |
| simdjson (reflection) | 4(Loss) | true | 1288.62 | 345546 | 0.150666 | 0.156275 | 1.73469e+08 | 2.83369 | 8.80569 | 1.45593 | 0.0110128 | 640 | 5610.75ms | 466906 |
| simdjson (ondemand) | 5(Loss) | true | 1184.27 | 375992 | 0.105893 | 0.0941094 | 1.01453e+08 | 3.0865 | 9.04397 | 1.90095 | 0.0106618 | 640 | 6010.16ms | 466906 |

----
### Twitter Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2133.59 | 208698 | 0.0784291 | 0.413329 | 3.42926e+07 | 1.71976 | 5.25322 | 0.936499 | 0.00689051 | 1280 | 8576ms | 466906 |
| Jsonifier (two-stage) | 2(Loss) | true | 1854.89 | 240056 | 0.101339 | 0.105781 | 7.57515e+07 | 1.97275 | 6.52671 | 1.10447 | 0.00706506 | 1280 | 9471.4ms | 466906 |
| Glaze | 3(Loss) | true | 1680.88 | 264906 | 0.263529 | 0.0992103 | 3.89879e+07 | 2.1776 | 8.74747 | 1.54855 | 0.00973917 | 80 | 9825.01ms | 466906 |
| simdjson (ondemand) STATISTICAL TIE | 4(Tie) | true | 1527.6 | 291488 | 0.172748 | 0.265978 | 4.05685e+07 | 2.40453 | 7.61248 | 1.56744 | 0.00721829 | 160 | 5386.65ms | 466906 |
| simdjson (reflection) STATISTICAL TIE | 4(Tie) | true | 1525.49 | 291891 | 0.115119 | 0.0830976 | 7.22627e+07 | 2.40367 | 7.78539 | 1.21208 | 0.00750602 | 640 | 5402.49ms | 466906 |

----
### Twitter Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 14833.9 | 30599.2 | 0.223003 | 0.101366 | 5.96008e+06 | 0.248571 | 0.980465 | 0.141127 | 0.00028966 | 1280 | 5976.33ms | 475954 |
| simdjson (reflection) | 2(Loss) | true | 11196.9 | 40538.6 | 0.206046 | 0.0245963 | 4.46524e+06 | 0.328914 | 1.1428 | 0.171741 | 0.00028998 | 640 | 6588.31ms | 475954 |
| Glaze | 3(Loss) | true | 5082.79 | 89302.3 | 0.223812 | 0.00387305 | 5.11332e+07 | 0.722631 | 2.29207 | 0.35528 | 0.000304443 | 1280 | 9197.81ms | 475954 |

----
### Twitter Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 14986.2 | 30288.3 | 0.142635 | 0.174029 | 2.38895e+06 | 0.24657 | 0.979179 | 0.140822 | 0.000281709 | 1280 | 6011.68ms | 475954 |
| simdjson (reflection) | 2(Loss) | true | 11504.4 | 39454.8 | 0.109732 | 0.207909 | 4.79855e+06 | 0.319027 | 1.14153 | 0.171445 | 0.000280712 | 2560 | 6518.74ms | 475954 |
| Glaze | 3(Loss) | true | 6653.41 | 68221.5 | 0.392654 | 0.599198 | 4.59244e+07 | 0.553823 | 2.27687 | 0.352169 | 0.000279403 | 640 | 7867.91ms | 475954 |

----
### Twitter Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1919.21 | 313806 | 0.11409 | 0.101273 | 8.20346e+07 | 1.90344 | 5.68996 | 1.04184 | 0.00718069 | 640 | 5185.66ms | 631514 |
| Jsonifier (two-stage) | 2(Loss) | true | 1714.37 | 351301 | 0.100674 | 0.0200243 | 8.00515e+07 | 2.1367 | 6.28273 | 1.08863 | 0.00701054 | 640 | 5707.47ms | 631514 |
| simdjson (reflection) | 3(Loss) | true | 1651.76 | 364616 | 0.116205 | 0.0616091 | 1.14894e+08 | 2.21525 | 6.75995 | 1.09 | 0.00788446 | 640 | 5873.88ms | 631514 |
| simdjson (ondemand) | 4(Loss) | true | 1523.05 | 395430 | 0.0984732 | 0.183483 | 9.70411e+07 | 2.40259 | 6.93889 | 1.42015 | 0.00778388 | 640 | 6272.08ms | 631514 |
| Glaze | 5(Loss) | true | 1464.38 | 411272 | 0.141367 | 0.00277105 | 1.08169e+08 | 2.49961 | 9.16426 | 1.6989 | 0.0105287 | 320 | 6442.41ms | 631514 |

----
### Twitter Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2476.1 | 243229 | 0.150888 | 0.00317869 | 4.31014e+07 | 1.48178 | 4.65177 | 0.801751 | 0.00546043 | 320 | 9520.09ms | 631514 |
| Jsonifier (two-stage) | 2(Loss) | true | 2185.03 | 275629 | 0.196858 | 0.0803513 | 4.71059e+07 | 1.68005 | 5.24519 | 0.848882 | 0.00518274 | 160 | 5252.15ms | 631514 |
| simdjson (reflection) | 3(Loss) | true | 1942.95 | 309972 | 0.155551 | 0.134027 | 7.43944e+07 | 1.88544 | 6.01084 | 0.911456 | 0.00566132 | 320 | 5701.29ms | 631514 |
| simdjson (ondemand) | 4(Loss) | true | 1933.37 | 311508 | 0.154644 | 0.1042 | 7.42595e+07 | 1.89707 | 5.8852 | 1.17477 | 0.00533574 | 320 | 5702.12ms | 631514 |
| Glaze | 5(Loss) | true | 1761.55 | 341891 | 0.108723 | 0.010352 | 8.84293e+07 | 2.07809 | 8.12817 | 1.4592 | 0.00871783 | 640 | 5978.39ms | 631514 |

----
### Twitter Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 6990.03 | 97736.3 | 0.096769 | 0.455795 | 2.28994e+07 | 0.524293 | 2.03391 | 0.2927 | 0.00117905 | 2560 | 9646.88ms | 716365 |
| Glaze | 2(Loss) | true | 3198.49 | 213594 | 0.172956 | 0.787053 | 1.74687e+08 | 1.14518 | 2.94425 | 0.491209 | 0.000460329 | 1280 | 7953.71ms | 716365 |
| simdjson (reflection) | 3(Loss) | true | 382.35 | 1.78679e+06 | 0.227246 | 0.273579 | 2.6379e+09 | 9.55189 | 28.8315 | 6.74218 | 0.0658222 | 160 | 5904.95ms | 716365 |

----
### Twitter Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7055.57 | 96828.3 | 0.309565 | 0.159468 | 1.43756e+07 | 0.52008 | 2.03306 | 0.2925 | 0.00117588 | 160 | 9608.45ms | 716365 |
| Glaze | 2(Loss) | true | 4387.03 | 155727 | 0.229816 | 0.0606834 | 1.63945e+08 | 0.834988 | 2.93306 | 0.48869 | 0.000431945 | 1280 | 6240.09ms | 716365 |
| simdjson (reflection) | 3(Loss) | true | 379.183 | 1.80171e+06 | 0.32224 | 0.0592183 | 2.69662e+09 | 9.59738 | 28.8348 | 6.74265 | 0.0656539 | 80 | 5906.33ms | 716365 |

----
### Twitter Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 9129.26 | 48774.6 | 0.0987804 | 0.182502 | 5.9425e+06 | 0.40341 | 1.33366 | 0.277846 | 0.000401914 | 2560 | 6867.1ms | 466906 |
| Jsonifier (two-stage) | 2(Loss) | true | 8252.46 | 53956.8 | 0.119224 | 0.0355974 | 5.29701e+06 | 0.445466 | 1.93204 | 0.187918 | 0.000564 | 1280 | 7157.28ms | 466906 |
| simdjson (reflection) STATISTICAL TIE | 3(Tie) | true | 6656.81 | 66890.3 | 0.171402 | 0.236889 | 4.20636e+06 | 0.553773 | 2.34671 | 0.3403 | 0.00111858 | 320 | 7816.96ms | 466906 |
| simdjson (ondemand) STATISTICAL TIE | 3(Tie) | true | 6642.42 | 67035.2 | 0.0809895 | 0.0313465 | 7.54578e+06 | 0.555104 | 2.36644 | 0.341919 | 0.00122156 | 2560 | 7817.57ms | 466906 |
| Glaze | 5(Loss) | true | 2345.24 | 189863 | 0.0797439 | 0.00784631 | 1.46709e+07 | 1.56943 | 6.89199 | 1.08823 | 0.00220245 | 640 | 7032.26ms | 466906 |

----
### Twitter Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 9427.85 | 47229.9 | 0.196204 | 0.00295108 | 2.74788e+06 | 0.392111 | 1.30147 | 0.270153 | 0.000374654 | 320 | 6871.8ms | 466906 |
| Jsonifier (two-stage) | 2(Loss) | true | 8490.05 | 52446.9 | 0.0743224 | 0.135574 | 3.88972e+06 | 0.434355 | 1.90011 | 0.180308 | 0.00053797 | 2560 | 7136.51ms | 466906 |
| simdjson (ondemand) STATISTICAL TIE | 3(Tie) | true | 6782.78 | 65648 | 0.0930507 | 0.0352965 | 4.77631e+06 | 0.542977 | 2.33367 | 0.334446 | 0.00116089 | 1280 | 7820.42ms | 466906 |
| simdjson (reflection) STATISTICAL TIE | 3(Tie) | true | 6781.17 | 65663.7 | 0.13549 | 0.0435886 | 5.06578e+06 | 0.543517 | 2.33249 | 0.336813 | 0.00107324 | 640 | 7824.78ms | 466906 |
| Glaze | 5(Loss) | true | 2374.06 | 187559 | 0.0912742 | 0.207884 | 1.87565e+07 | 1.55131 | 6.84839 | 1.07805 | 0.00212184 | 640 | 7002.83ms | 466906 |

----
### Twitter Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 9900.54 | 60830.9 | 0.0932637 | 0.0028684 | 8.23974e+06 | 0.372336 | 1.21894 | 0.241876 | 0.000668406 | 2560 | 7523.1ms | 631514 |
| Jsonifier (two-stage) | 2(Loss) | true | 8742.83 | 68886 | 0.235095 | 0.0618665 | 4.19632e+06 | 0.421957 | 1.68031 | 0.147215 | 0.000440598 | 160 | 7944.45ms | 631514 |
| simdjson (reflection) STATISTICAL TIE | 3(Tie) | true | 7514.39 | 80147.4 | 0.0677032 | 0.131597 | 7.53767e+06 | 0.490302 | 1.98956 | 0.26683 | 0.000979632 | 2560 | 8506.59ms | 631514 |
| simdjson (ondemand) STATISTICAL TIE | 3(Tie) | true | 7511.4 | 80179.3 | 0.0785416 | 0.0066038 | 5.07614e+06 | 0.491014 | 2.00467 | 0.268149 | 0.00106248 | 1280 | 8516.38ms | 631514 |
| Glaze | 5(Loss) | true | 2749.79 | 219020 | 0.0988873 | 0.547698 | 6.00426e+07 | 1.33765 | 6.22447 | 1.02559 | 0.00155902 | 1280 | 7766.76ms | 631514 |

----
### Twitter Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 10078.7 | 59755.7 | 0.127397 | 0.088472 | 3.709e+06 | 0.366015 | 1.19532 | 0.23625 | 0.000654936 | 640 | 7502.07ms | 631514 |
| Jsonifier (two-stage) | 2(Loss) | true | 8868.56 | 67909.4 | 0.214308 | 0.0334111 | 6.77775e+06 | 0.415429 | 1.6567 | 0.141588 | 0.000421952 | 320 | 7926.23ms | 631514 |
| simdjson (ondemand) | 3(Loss) | true | 7650.62 | 78720.3 | 0.0593358 | 0.0497464 | 5.58531e+06 | 0.482141 | 1.9803 | 0.262588 | 0.00102978 | 2560 | 8470.49ms | 631514 |
| simdjson (reflection) | 4(Loss) | true | 7629.15 | 78941.7 | 0.0833065 | 0.167789 | 5.53581e+06 | 0.483265 | 1.9794 | 0.264328 | 0.000962982 | 1280 | 8515.4ms | 631514 |
| Glaze | 5(Loss) | true | 2794.13 | 215544 | 0.0597911 | 0.0371255 | 2.12597e+07 | 1.31597 | 6.19215 | 1.01806 | 0.00150374 | 1280 | 7741.21ms | 631514 |

----
### Update Center Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 901.529 | 563786 | 0.103975 | 0.131629 | 1.09961e+08 | 4.06582 | 10.9969 | 2.17433 | 0.0367207 | 320 | 8403.86ms | 532959 |
| Jsonifier (two-stage) | 2(Loss) | true | 761.114 | 667797 | 0.0758225 | 0.00530317 | 1.64083e+08 | 4.80835 | 13.5551 | 2.61851 | 0.0417827 | 640 | 9734.28ms | 532959 |
| simdjson (reflection) | 3(Loss) | true | 743.181 | 683910 | 0.111111 | 0.0904797 | 1.84783e+08 | 4.92301 | 13.6221 | 2.5922 | 0.0384057 | 320 | 9914.53ms | 532959 |
| Glaze | 4(Loss) | true | 729.885 | 696369 | 0.148484 | 0.0780101 | 1.71065e+08 | 5.02021 | 15.706 | 3.12478 | 0.0524496 | 160 | 5014.37ms | 532959 |
| simdjson (ondemand) | 5(Loss) | true | 676.895 | 750883 | 0.148759 | 0.107335 | 1.99633e+08 | 5.3911 | 13.5791 | 2.93062 | 0.0439383 | 160 | 5339.79ms | 532959 |

----
### Update Center Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1327.12 | 382987 | 0.114555 | 0.235224 | 1.23191e+08 | 2.7619 | 8.12781 | 1.49346 | 0.0247488 | 640 | 8154.07ms | 532959 |
| simdjson (reflection) | 2(Loss) | true | 1116.29 | 455322 | 0.0851925 | 0.0351544 | 9.62985e+07 | 3.28056 | 10.5567 | 1.85885 | 0.019951 | 640 | 8894.59ms | 532959 |
| Jsonifier (two-stage) | 3(Loss) | true | 1075.28 | 472687 | 0.114155 | 0.111923 | 9.31717e+07 | 3.40316 | 10.6841 | 1.93697 | 0.0297507 | 320 | 9531.76ms | 532959 |
| simdjson (ondemand) | 4(Loss) | true | 1004.92 | 505780 | 0.31447 | 0.0869516 | 1.01191e+08 | 3.64393 | 10.5373 | 2.20111 | 0.0253643 | 40 | 9753.06ms | 532959 |
| Glaze | 5(Loss) | true | 975.769 | 520891 | 0.170978 | 0.0786062 | 1.26909e+08 | 3.757 | 12.8258 | 2.44206 | 0.039743 | 160 | 9872.55ms | 532959 |

----
### Update Center Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 9053.74 | 59593 | 0.138325 | 0.0673384 | 1.73952e+07 | 0.405267 | 1.22339 | 0.182113 | 4.01515e-05 | 2560 | 7746.97ms | 565748 |
| simdjson (reflection) | 2(Loss) | true | 6026.51 | 89527.6 | 0.128973 | 0.187967 | 1.70655e+07 | 0.609742 | 1.57987 | 0.248079 | 0.006625 | 1280 | 9314.11ms | 565748 |
| Glaze | 3(Loss) | true | 2215.51 | 243528 | 0.12822 | 0.391876 | 6.24007e+07 | 1.65384 | 3.90191 | 0.649429 | 0.0147747 | 640 | 8748.94ms | 565748 |

----
### Update Center Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 9176.62 | 58795 | 0.121683 | 0.0747876 | 1.31033e+07 | 0.401125 | 1.22231 | 0.181867 | 4.82733e-05 | 2560 | 7717.47ms | 565748 |
| simdjson (reflection) | 2(Loss) | true | 6033.3 | 89426.9 | 0.140616 | 0.206353 | 2.02404e+07 | 0.608789 | 1.57881 | 0.247833 | 0.00648648 | 1280 | 9269.12ms | 565748 |
| Glaze | 3(Loss) | true | 3007.41 | 179404 | 0.395837 | 0.00978843 | 4.03446e+07 | 1.22054 | 3.88669 | 0.645949 | 0.0144714 | 80 | 6987.28ms | 565748 |

----
### Update Center Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1056.98 | 635902 | 0.12676 | 0.110666 | 4.1584e+08 | 3.46498 | 9.4206 | 1.85602 | 0.0280218 | 640 | 9315.62ms | 704785 |
| simdjson (reflection) | 2(Loss) | true | 950.477 | 707156 | 0.107263 | 0.0351311 | 1.8411e+08 | 3.84347 | 10.5474 | 1.97635 | 0.029127 | 320 | 5082.49ms | 704785 |
| Jsonifier (two-stage) | 3(Loss) | true | 886.276 | 758382 | 0.099619 | 0.0144988 | 1.82646e+08 | 4.12713 | 10.964 | 2.06386 | 0.0320411 | 320 | 5417.1ms | 704785 |
| simdjson (ondemand) | 4(Loss) | true | 867.864 | 774471 | 0.124334 | 0.0713301 | 1.48358e+08 | 4.21302 | 10.514 | 2.23218 | 0.0332621 | 160 | 5522.57ms | 704785 |
| Glaze | 5(Loss) | true | 835.766 | 804215 | 0.17444 | 0.143139 | 1.57444e+08 | 4.38234 | 13.8562 | 2.6958 | 0.0412632 | 80 | 5683.56ms | 704785 |

----
### Update Center Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1503.41 | 447074 | 0.120602 | 0.0280177 | 9.30285e+07 | 2.43767 | 7.25322 | 1.34202 | 0.0190339 | 320 | 9117.29ms | 704785 |
| simdjson (reflection) | 2(Loss) | true | 1430.87 | 469740 | 0.238314 | 0.00208364 | 1.00254e+08 | 2.55937 | 8.22197 | 1.4198 | 0.0152744 | 80 | 9151.4ms | 704785 |
| simdjson (ondemand) | 3(Loss) | true | 1278.45 | 525742 | 0.15497 | 0.153129 | 2.12418e+08 | 2.85508 | 8.21064 | 1.67945 | 0.0191789 | 320 | 10089.4ms | 704785 |
| Jsonifier (two-stage) | 4(Loss) | true | 1211.56 | 554769 | 0.170212 | 0.364596 | 1.42668e+08 | 3.0129 | 8.79928 | 1.55066 | 0.0227833 | 160 | 5301.83ms | 704785 |
| Glaze | 5(Loss) | true | 1076 | 624660 | 0.0887892 | 0.0451784 | 9.8437e+07 | 3.40563 | 11.6783 | 2.18043 | 0.0319812 | 320 | 5579.72ms | 704785 |

----
### Update Center Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3300.55 | 238277 | 0.337893 | 0.161077 | 2.07429e+08 | 1.10709 | 2.88685 | 0.401684 | 0.0171602 | 320 | 8470.16ms | 824646 |
| Glaze | 2(Loss) | true | 1042.47 | 754405 | 0.16827 | 0.0590234 | 1.28917e+08 | 2.02977 | 4.10928 | 0.720259 | 0.0116245 | 80 | 5397.38ms | 824646 |
| simdjson (reflection) | 3(Loss) | true | 360.387 | 2.18222e+06 | 0.338976 | 0.122459 | 4.37749e+09 | 10.1362 | 30.6859 | 6.95142 | 0.0806672 | 80 | 7092.26ms | 824646 |

----
### Update Center Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3313.99 | 237310 | 0.0857568 | 0.00999615 | 5.30125e+07 | 1.10567 | 2.88644 | 0.401597 | 0.0171392 | 1280 | 8485.08ms | 824646 |
| Glaze | 2(Loss) | true | 3152.35 | 249479 | 0.0883202 | 0.0521782 | 6.21437e+07 | 1.16442 | 4.10009 | 0.71781 | 0.0110751 | 1280 | 8732.37ms | 824646 |
| simdjson (reflection) | 3(Loss) | true | 360.265 | 2.18296e+06 | 0.322763 | 0.100016 | 3.97144e+09 | 10.1357 | 30.685 | 6.95131 | 0.0806183 | 80 | 7118.6ms | 824646 |

----
### Update Center Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 3489.24 | 145667 | 0.0642566 | 0.164182 | 1.12143e+07 | 1.0562 | 3.70246 | 0.645376 | 0.00710749 | 1280 | 5934.28ms | 532959 |
| simdjson (reflection) | 2(Loss) | true | 3142.44 | 161743 | 0.113544 | 0.198779 | 4.31708e+07 | 1.17174 | 3.75225 | 0.613149 | 0.00889819 | 1280 | 6326.29ms | 532959 |
| simdjson (ondemand) | 3(Loss) | true | 2799.75 | 181541 | 0.175438 | 0.00894606 | 6.49196e+07 | 1.31474 | 3.80129 | 0.645233 | 0.0117809 | 640 | 6829.22ms | 532959 |
| Jsonifier | 4(Loss) | true | 2484.67 | 204562 | 0.0837555 | 0.0725308 | 3.75741e+07 | 1.48175 | 3.24436 | 0.658407 | 0.00848089 | 1280 | 7437.6ms | 532959 |
| Glaze | 5(Loss) | true | 2156.54 | 235688 | 0.230858 | 0.0480384 | 4.73677e+07 | 1.70731 | 7.03105 | 1.16905 | 0.0118262 | 160 | 8245.38ms | 532959 |

----
### Update Center Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 4343.63 | 117015 | 0.0944741 | 0.370743 | 7.82148e+06 | 0.849418 | 3.27695 | 0.548954 | 0.0049643 | 640 | 5621.24ms | 532959 |
| simdjson (reflection) | 2(Loss) | true | 3811.74 | 133343 | 0.0830196 | 0.28187 | 1.56861e+07 | 0.966972 | 3.31087 | 0.513019 | 0.00691106 | 1280 | 6025.01ms | 532959 |
| simdjson (ondemand) | 3(Loss) | true | 3430.15 | 148177 | 0.21525 | 0.0119803 | 1.62768e+07 | 1.06806 | 3.35355 | 0.543786 | 0.00859589 | 160 | 6410.46ms | 532959 |
| Jsonifier | 4(Loss) | true | 2953.81 | 172073 | 0.193271 | 0.0479015 | 7.07843e+07 | 1.24605 | 2.81881 | 0.561991 | 0.00526017 | 640 | 7002.47ms | 532959 |
| Glaze | 5(Loss) | true | 2418.7 | 210141 | 0.120856 | 0.178037 | 4.12801e+07 | 1.52408 | 6.60822 | 1.07343 | 0.0094365 | 640 | 8035.25ms | 532959 |

----
### Update Center Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 3791.32 | 177282 | 0.0637869 | 0.0700424 | 1.63683e+07 | 0.971621 | 3.10179 | 0.505756 | 0.0055873 | 1280 | 6726.8ms | 704785 |
| simdjson (reflection) | 2(Loss) | true | 3672.69 | 183009 | 0.101312 | 0.109625 | 2.20014e+07 | 1.00269 | 3.08005 | 0.478675 | 0.00797575 | 640 | 6917.62ms | 704785 |
| simdjson (ondemand) | 3(Loss) | true | 3443.36 | 195197 | 0.0862741 | 0.121959 | 1.81505e+07 | 1.06928 | 3.11658 | 0.502908 | 0.00905687 | 640 | 7218.39ms | 704785 |
| Jsonifier | 4(Loss) | true | 3127.62 | 214903 | 0.110021 | 0.0523029 | 1.7889e+07 | 1.17814 | 3.00469 | 0.59978 | 0.00554808 | 320 | 7687.31ms | 704785 |
| Glaze | 5(Loss) | true | 2294.22 | 292969 | 0.0924341 | 0.059093 | 4.6934e+07 | 1.60598 | 6.41761 | 1.13477 | 0.0106365 | 640 | 9679.78ms | 704785 |

----
### Update Center Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 4572.83 | 146984 | 0.139292 | 0.0330097 | 1.34136e+07 | 0.805244 | 2.78099 | 0.433035 | 0.00400106 | 320 | 6418.88ms | 704785 |
| simdjson (reflection) | 2(Loss) | true | 4466.76 | 150475 | 0.190977 | 0.0884857 | 1.32132e+07 | 0.825354 | 2.74555 | 0.402967 | 0.00584274 | 160 | 6519.14ms | 704785 |
| simdjson (ondemand) | 3(Loss) | true | 4195.53 | 160203 | 0.181733 | 0.012634 | 1.35621e+07 | 0.877966 | 2.7783 | 0.426226 | 0.00643901 | 160 | 6746.42ms | 704785 |
| Jsonifier | 4(Loss) | true | 3579.58 | 187769 | 0.243878 | 0.112111 | 3.35516e+07 | 1.0287 | 2.68298 | 0.526869 | 0.00422996 | 160 | 7410.19ms | 704785 |
| Glaze | 5(Loss) | true | 2563.86 | 262158 | 0.0843638 | 0.113272 | 3.13053e+07 | 1.43734 | 6.09778 | 1.06242 | 0.00873073 | 640 | 9354.19ms | 704785 |

----
### Apache Builds Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1717.14 | 1461.77 | 0.345756 | 0.254369 | 124913 | 2.33303 | 6.41071 | 1.20555 | 0.00482787 | 4890 | 8774.24ms | 2632 |
| Jsonifier (two-stage) | 2(Loss) | true | 1436.17 | 1747.75 | 0.32343 | 0.163333 | 1278.14 | 2.75428 | 8.231 | 1.55851 | 0.00603153 | 40 | 8754.13ms | 2632 |
| Glaze | 3(Loss) | true | 1293.58 | 1940.41 | 0.218989 | 0.144572 | 88295.6 | 3.04203 | 11.2599 | 2.22227 | 0.00403777 | 4890 | 8781.18ms | 2632 |
| simdjson (reflection) | 4(Loss) | true | 1167.26 | 2150.39 | 0.278152 | 0.0815946 | 174948 | 3.34523 | 8.6991 | 1.57523 | 0.00722071 | 4890 | 8855.08ms | 2632 |
| simdjson (ondemand) | 5(Loss) | true | 1153.06 | 2176.87 | 0.258902 | 0.310066 | 155325 | 3.39064 | 9.47492 | 1.93161 | 0.00904286 | 4890 | 8813.19ms | 2632 |

----
### Apache Builds Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2023.18 | 1240.66 | 0.363588 | 0.162783 | 99502.3 | 2.01291 | 5.45251 | 0.952128 | 0.00416511 | 4890 | 8688.59ms | 2632 |
| Jsonifier (two-stage) | 2(Loss) | true | 1710.84 | 1467.16 | 0.438094 | 0.137572 | 13220.2 | 2.35867 | 7.32637 | 1.31839 | 0.00371866 | 320 | 8773.42ms | 2632 |
| Glaze | 3(Loss) | true | 1669.17 | 1503.79 | 0.110474 | 0.376716 | 883.165 | 2.41402 | 9.28116 | 1.74202 | 0.00432418 | 320 | 8738.27ms | 2632 |
| simdjson (ondemand) STATISTICAL TIE | 4(Tie) | true | 1326.29 | 1892.56 | 0.408508 | 0.345882 | 153017 | 2.96326 | 7.78723 | 1.52318 | 0.00923623 | 2560 | 8814.53ms | 2632 |
| simdjson (reflection) STATISTICAL TIE | 4(Tie) | true | 1314.86 | 1909.01 | 0.286648 | 0.180169 | 146427 | 2.99564 | 7.81574 | 1.34195 | 0.00610739 | 4890 | 8832.22ms | 2632 |

----
### Apache Builds Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 6097.77 | 411.637 | 0.314182 | 0.124658 | 267.616 | 0.79294 | 1.731 | 0.289894 | 0.00342658 | 160 | 8619.96ms | 2632 |
| simdjson (reflection) | 2(Loss) | true | 4802.81 | 522.625 | 0.316096 | 0.0334736 | 109.163 | 0.959717 | 2.37652 | 0.368541 | 0.00341945 | 40 | 8626.75ms | 2632 |
| Glaze | 3(Loss) | true | 2687.54 | 933.967 | 0.505042 | 0.27916 | 667.482 | 1.56782 | 4.62538 | 0.767857 | 0.00341945 | 30 | 8711ms | 2632 |

----
### Apache Builds Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7890.82 | 318.1 | 0.625075 | 0.510842 | 158.144 | 0.658767 | 1.54065 | 0.244301 | 0.00226064 | 40 | 8611.91ms | 2632 |
| simdjson (reflection) | 2(Loss) | true | 6029.57 | 416.294 | 0.100005 | 0.0766272 | 27.7308 | 0.80686 | 2.25722 | 0.339286 | 0.0018997 | 160 | 8648.46ms | 2632 |
| Glaze | 3(Loss) | true | 3114.52 | 805.925 | 0.622206 | 0.276845 | 1005.81 | 1.36449 | 4.269 | 0.69035 | 0.00190919 | 40 | 8678.39ms | 2632 |

----
### Apache Builds Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1780.53 | 1805.02 | 0.534376 | 0.0629718 | 238176 | 2.20541 | 6.0724 | 1.17033 | 0.0054094 | 2560 | 8781.33ms | 3370 |
| Jsonifier (two-stage) | 2(Loss) | true | 1687.8 | 1904.18 | 0.302674 | 0.0513403 | 162434 | 2.32752 | 7.04185 | 1.2819 | 0.00396953 | 4890 | 8776.59ms | 3370 |
| simdjson (reflection) | 3(Loss) | true | 1457.95 | 2204.39 | 0.287798 | 0.220269 | 196816 | 2.67855 | 7.01633 | 1.24392 | 0.00561765 | 4890 | 8792.28ms | 3370 |
| simdjson (ondemand) | 4(Loss) | true | 1417.37 | 2267.5 | 0.34198 | 0.0381607 | 153935 | 2.75084 | 7.74482 | 1.54807 | 0.00683826 | 2560 | 8808.17ms | 3370 |
| Glaze | 5(Loss) | true | 1403.76 | 2289.49 | 0.265042 | 0.533182 | 180059 | 2.76712 | 10.668 | 2.11514 | 0.00333946 | 4890 | 8819.59ms | 3370 |

----
### Apache Builds Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2095.03 | 1534.05 | 0.315375 | 0.0966005 | 936.254 | 1.92361 | 5.37092 | 0.98368 | 0.00462166 | 40 | 8773.25ms | 3370 |
| Jsonifier (two-stage) | 2(Loss) | true | 1942.24 | 1654.73 | 0.376165 | 0.432953 | 1162.34 | 2.0579 | 6.33472 | 1.09318 | 0.00327399 | 30 | 8797.39ms | 3370 |
| Glaze | 3(Loss) | true | 1681.83 | 1910.94 | 0.262571 | 0.1696 | 123112 | 2.33813 | 9.20476 | 1.75579 | 0.00351568 | 4890 | 8789.27ms | 3370 |
| simdjson (ondemand) | 4(Loss) | true | 1665.79 | 1929.34 | 0.313799 | 0.162725 | 179238 | 2.35766 | 6.30416 | 1.20327 | 0.00725 | 4890 | 8803.76ms | 3370 |
| simdjson (reflection) | 5(Loss) | true | 1594.45 | 2015.67 | 0.325058 | 0.0286651 | 209928 | 2.4672 | 6.32464 | 1.06113 | 0.00551255 | 4890 | 8800.88ms | 3370 |

----
### Apache Builds Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 6960.43 | 499.141 | 0.122809 | 0.44022 | 961.942 | 0.670748 | 1.56739 | 0.289596 | 0.00247349 | 2560 | 8623.07ms | 3643 |
| Glaze | 2(Loss) | true | 2505.18 | 1401.67 | 0.476707 | 0.105566 | 7143.54 | 1.62549 | 4.87127 | 0.835144 | 0.00267348 | 160 | 8752.93ms | 3682 |
| simdjson (reflection) | 3(Loss) | true | 384.843 | 9027.66 | 0.142688 | 0.140613 | 811401 | 9.71691 | 33.7609 | 7.34615 | 0.0241179 | 4890 | 9485.66ms | 3643 |

----
### Apache Builds Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 8579.68 | 404.938 | 0.420299 | 0.188656 | 231.73 | 0.572317 | 1.43892 | 0.258853 | 0.0016367 | 80 | 8678.45ms | 3643 |
| Glaze | 2(Loss) | true | 2960.99 | 1185.9 | 0.668056 | 0.089939 | 20084.9 | 1.38229 | 4.48751 | 0.752309 | 0.00135796 | 320 | 8711.44ms | 3682 |
| simdjson (reflection) | 3(Loss) | true | 384.017 | 9047.1 | 0.18214 | 0.137799 | 1.32781e+06 | 9.71349 | 33.773 | 7.34875 | 0.0242408 | 4890 | 9539.63ms | 3643 |

----
### Apache Builds Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2463.2 | 1019.03 | 0.410052 | 0.985854 | 85380.8 | 1.68727 | 4.37158 | 0.776217 | 0.00343336 | 4890 | 8695.57ms | 2632 |
| Jsonifier (two-stage) | 2(Loss) | true | 2361.16 | 1063.07 | 0.699646 | 0.264085 | 1659.58 | 1.75502 | 5.33169 | 0.964286 | 0.00382472 | 30 | 8704.49ms | 2632 |
| simdjson (reflection) | 3(Loss) | true | 2068.4 | 1213.54 | 0.42531 | 0.361075 | 68195.5 | 1.97716 | 5.17669 | 0.855627 | 0.0055946 | 2560 | 8755.04ms | 2632 |
| Glaze | 4(Loss) | true | 1783.4 | 1407.46 | 0.559433 | 0.451419 | 9919.51 | 2.26705 | 8.52318 | 1.54977 | 0.00343133 | 160 | 8762.82ms | 2632 |
| simdjson (ondemand) | 5(Loss) | true | 1743.58 | 1439.61 | 0.322163 | 0.316482 | 105184 | 2.30249 | 6.43389 | 1.25266 | 0.00606986 | 4890 | 8739.4ms | 2632 |

----
### Apache Builds Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2634.51 | 952.765 | 0.724843 | 0.161807 | 122095 | 1.58246 | 4.11284 | 0.707447 | 0.00268644 | 2560 | 8715.94ms | 2632 |
| Jsonifier (two-stage) | 2(Loss) | true | 2544.95 | 986.295 | 0.473281 | 0.191657 | 106552 | 1.62867 | 5.07143 | 0.895518 | 0.00304938 | 4890 | 8679.18ms | 2632 |
| simdjson (reflection) | 3(Loss) | true | 2240.5 | 1120.32 | 0.432729 | 0.410603 | 7520.83 | 1.85333 | 4.91148 | 0.785715 | 0.00488697 | 320 | 8732.46ms | 2632 |
| Glaze STATISTICAL TIE | 4(Tie) | true | 2085.44 | 1203.62 | 0.373237 | 0.314871 | 98685.7 | 1.95071 | 7.5057 | 1.29255 | 0.00334618 | 4890 | 8739.82ms | 2632 |
| simdjson (ondemand) STATISTICAL TIE | 4(Tie) | true | 2084.49 | 1204.17 | 0.358654 | 0.000330565 | 91207.9 | 1.96087 | 5.34499 | 0.993921 | 0.00495545 | 4890 | 8723ms | 2632 |

----
### Apache Builds Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2528.97 | 1270.82 | 0.315853 | 0.136487 | 78786.1 | 1.60559 | 4.48013 | 0.827598 | 0.00356945 | 4890 | 8711.04ms | 3370 |
| Jsonifier (two-stage) STATISTICAL TIE | 2(Tie) | true | 2341.56 | 1372.54 | 0.401339 | 0.454448 | 148381 | 1.71709 | 4.76796 | 0.810982 | 0.00345209 | 4890 | 8724.83ms | 3370 |
| simdjson (reflection) STATISTICAL TIE | 2(Tie) | true | 2295.62 | 1400.01 | 1.08731 | 1.0592 | 148304 | 1.74249 | 4.26528 | 0.6819 | 0.00484931 | 640 | 8756.95ms | 3370 |
| simdjson (ondemand) | 4(Loss) | true | 2196.72 | 1463.04 | 0.147423 | 0.125753 | 372.163 | 1.83879 | 5.24718 | 0.991988 | 0.00446588 | 80 | 8760.78ms | 3370 |
| Glaze | 5(Loss) | true | 1900.83 | 1690.78 | 0.230242 | 0.128805 | 606.179 | 2.10248 | 8.44184 | 1.58902 | 0.00267062 | 40 | 8730.7ms | 3370 |

----
### Apache Builds Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2740.43 | 1172.77 | 0.301535 | 0.113974 | 61151.8 | 1.49299 | 4.27657 | 0.773889 | 0.00297288 | 4890 | 8683.77ms | 3370 |
| simdjson (ondemand) | 2(Loss) | true | 2606.71 | 1232.92 | 0.217313 | 0.626662 | 287.148 | 1.57349 | 4.39674 | 0.789911 | 0.00422849 | 40 | 8766.32ms | 3370 |
| Jsonifier (two-stage) | 3(Loss) | true | 2553.41 | 1258.66 | 0.293588 | 0.10502 | 66773.5 | 1.59378 | 4.5647 | 0.757272 | 0.00261486 | 4890 | 8754.16ms | 3370 |
| simdjson (reflection) | 4(Loss) | true | 2437.86 | 1318.32 | 0.495935 | 0.669666 | 109429 | 1.65178 | 4.05817 | 0.627302 | 0.00403526 | 2560 | 8790.25ms | 3370 |
| Glaze | 5(Loss) | true | 2146.92 | 1496.97 | 0.326081 | 0.0595291 | 953.102 | 1.87405 | 7.63353 | 1.38754 | 0.00308605 | 40 | 8693.75ms | 3370 |

----
### Canada Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 761.839 | 6200.19 | 0.208282 | 0.175605 | 426925 | 4.92283 | 24.2685 | 4.66566 | 0.00812726 | 2560 | 9269.47ms | 4953 |
| Jsonifier (two-stage) | 2(Loss) | true | 693.901 | 6807.23 | 0.150706 | 0.113944 | 514646 | 5.41102 | 25.7604 | 5.02807 | 0.00803904 | 4890 | 9257.17ms | 4953 |
| simdjson (reflection) | 3(Loss) | true | 618.478 | 7637.38 | 0.26188 | 0.225486 | 1.95615e+06 | 6.0373 | 25.5233 | 4.64062 | 0.009856 | 4890 | 9384.01ms | 4953 |
| simdjson (ondemand) | 4(Loss) | true | 609.479 | 7750.14 | 0.316689 | 0.153832 | 771072 | 6.11804 | 28.1565 | 5.17949 | 0.00691926 | 1280 | 9409.72ms | 4953 |
| Glaze | 5(Loss) | true | 584.605 | 8079.9 | 0.274003 | 0.433759 | 14704.3 | 6.47122 | 31.1654 | 5.82738 | 0.0110371 | 30 | 9476.3ms | 4953 |

----
### Canada Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 937.51 | 5038.4 | 0.162223 | 0.288468 | 326676 | 4.02718 | 20.2229 | 3.72724 | 0.00543072 | 4890 | 9219.81ms | 4953 |
| Jsonifier (two-stage) | 2(Loss) | true | 821.868 | 5747.33 | 0.209994 | 0.0835966 | 372894 | 4.58483 | 21.7392 | 4.0953 | 0.00653494 | 2560 | 9307.62ms | 4953 |
| simdjson (ondemand) | 3(Loss) | true | 714.443 | 6611.51 | 0.151133 | 0.50948 | 488235 | 5.23988 | 24.32 | 4.3087 | 0.00658075 | 4890 | 9427.45ms | 4953 |
| simdjson (reflection) | 4(Loss) | true | 699.828 | 6749.58 | 0.217697 | 0.164458 | 552710 | 5.32799 | 21.8246 | 3.79386 | 0.0112505 | 2560 | 9435.86ms | 4953 |
| Glaze | 5(Loss) | true | 656.066 | 7199.81 | 0.280429 | 0.600565 | 521791 | 5.68264 | 26.9118 | 4.84171 | 0.0118424 | 1280 | 9510.06ms | 4953 |

----
### Canada Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (reflection) | 1(Win) | true | 1193.23 | 3700.47 | 0.232395 | 0.118538 | 2958.2 | 3.22204 | 10.2495 | 0.531317 | 0.00197084 | 40 | 8939.11ms | 4630 |
| Jsonifier | 2(Loss) | true | 1168.04 | 3780.28 | 0.28797 | 0.192879 | 303378 | 3.24695 | 10.2598 | 0.800433 | 0.0019565 | 2560 | 9027.1ms | 4630 |
| Glaze | 3(Loss) | true | 1137.51 | 3881.75 | 0.212307 | 0.00558199 | 2716.71 | 3.37829 | 10.1704 | 0.732397 | 0.00195464 | 40 | 9024.04ms | 4630 |

----
### Canada Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Glaze | 1(Win) | true | 1248.96 | 3535.35 | 0.189437 | 0.232838 | 7176.53 | 3.06137 | 9.59741 | 0.612095 | 0.00108261 | 160 | 8993.86ms | 4630 |
| simdjson (reflection) | 2(Loss) | true | 1224.86 | 3604.92 | 0.22099 | 0.1548 | 162471 | 3.11939 | 10.1441 | 0.506266 | 0.00113577 | 2560 | 8985.86ms | 4630 |
| Jsonifier | 3(Loss) | true | 1198.65 | 3683.73 | 0.25382 | 0.119576 | 223803 | 3.17012 | 10.1566 | 0.775811 | 0.00109021 | 2560 | 8962.51ms | 4630 |

----
### Canada Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1579.09 | 7188.07 | 0.118435 | 0.0703806 | 354397 | 2.38374 | 11.8408 | 2.23794 | 0.00348385 | 4890 | 9285.68ms | 11902 |
| Jsonifier (two-stage) | 2(Loss) | true | 1550.24 | 7321.87 | 0.136418 | 0.0873927 | 487865 | 2.42243 | 11.3808 | 2.09284 | 0.00302255 | 4890 | 9283.63ms | 11902 |
| simdjson (reflection) | 3(Loss) | true | 1449.33 | 7831.66 | 0.146355 | 0.217517 | 642440 | 2.58159 | 11.1167 | 1.94682 | 0.00338853 | 4890 | 9346.74ms | 11902 |
| simdjson (ondemand) | 4(Loss) | true | 1394.3 | 8140.74 | 0.142802 | 0.322435 | 660850 | 2.6873 | 12.1697 | 2.16501 | 0.00350643 | 4890 | 9389.23ms | 11902 |
| Glaze | 5(Loss) | true | 1064.41 | 10663.8 | 0.148387 | 0.0688187 | 640996 | 3.50748 | 16.2215 | 2.96034 | 0.00741886 | 2560 | 9674.29ms | 11902 |

----
### Canada Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 1874.32 | 6055.88 | 0.120406 | 0.165268 | 4253.43 | 2.02603 | 9.70635 | 1.70484 | 0.00206478 | 80 | 9322.06ms | 11902 |
| Jsonifier | 2(Loss) | true | 1854.52 | 6120.52 | 0.157212 | 0.58302 | 452750 | 2.02885 | 10.1759 | 1.85162 | 0.00301635 | 4890 | 9288.13ms | 11902 |
| simdjson (reflection) STATISTICAL TIE | 3(Tie) | true | 1626.17 | 6979.98 | 0.158914 | 0.176873 | 314972 | 2.317 | 9.66796 | 1.61628 | 0.00432976 | 2560 | 9395.45ms | 11902 |
| simdjson (ondemand) STATISTICAL TIE | 3(Tie) | true | 1620.87 | 7002.8 | 0.263496 | 0.0764565 | 217908 | 2.33194 | 10.6065 | 1.80978 | 0.00316281 | 640 | 9385.88ms | 11902 |
| Glaze | 5(Loss) | true | 1188.73 | 9548.56 | 0.165666 | 0.0155602 | 640596 | 3.14265 | 14.5249 | 2.5673 | 0.00702629 | 2560 | 9630.13ms | 11902 |

----
### Canada Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3123.72 | 4516.93 | 0.267741 | 0.193158 | 5850.28 | 1.21409 | 3.78344 | 0.416898 | 0.00121663 | 40 | 9067.23ms | 14795 |
| Glaze | 2(Loss) | true | 2469.96 | 5712.48 | 0.148122 | 0.117663 | 350105 | 1.52697 | 4.73322 | 0.587834 | 0.00072952 | 4890 | 9181.4ms | 14795 |
| simdjson (reflection) | 3(Loss) | true | 359.007 | 39301.7 | 0.196581 | 0.191955 | 1.52808e+07 | 10.24 | 37.0741 | 4.96986 | 0.005698 | 2560 | 6470.78ms | 14795 |

----
### Canada Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3216.13 | 4387.14 | 0.0913634 | 0.0123601 | 10282.2 | 1.18276 | 3.74931 | 0.408787 | 0.000956404 | 640 | 9018.84ms | 14795 |
| Glaze | 2(Loss) | true | 2759.82 | 5112.51 | 0.183101 | 0.286061 | 428506 | 1.36315 | 4.48037 | 0.536668 | 0.000412951 | 4890 | 9109.17ms | 14795 |
| simdjson (reflection) | 3(Loss) | true | 358.896 | 39313.9 | 0.171387 | 0.204921 | 1.16222e+07 | 10.3034 | 37.108 | 4.97898 | 0.00589782 | 2560 | 6401.65ms | 14795 |

----
### Canada Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 11162.2 | 423.175 | 0.434241 | 0.445028 | 135.071 | 0.428382 | 0.789219 | 0.109631 | 0.00205936 | 40 | 8583.46ms | 4953 |
| Glaze | 2(Loss) | true | 9028.73 | 523.169 | 0.176731 | 0.421085 | 136.783 | 0.508916 | 1.35897 | 0.212195 | 0.00178806 | 160 | 8630.64ms | 4953 |
| Jsonifier (two-stage) | 3(Loss) | true | 6175.78 | 764.85 | 0.252776 | 0.312582 | 149.515 | 0.704952 | 2.08338 | 0.160711 | 0.00201898 | 40 | 8660ms | 4953 |
| simdjson (ondemand) | 4(Loss) | true | 4787.22 | 986.7 | 0.19799 | 0.430556 | 114.493 | 0.876788 | 2.65415 | 0.420553 | 0.00302847 | 30 | 8677.49ms | 4953 |
| simdjson (reflection) | 5(Loss) | true | 4618.33 | 1022.78 | 0.429532 | 0.457668 | 94377.5 | 0.896755 | 2.62286 | 0.410055 | 0.00262529 | 4890 | 8689.4ms | 4953 |

----
### Canada Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 13796.3 | 342.377 | 0.585009 | 0.599487 | 19617.5 | 0.367774 | 0.762169 | 0.102969 | 0.00122258 | 4890 | 8655.95ms | 4953 |
| Glaze | 2(Loss) | true | 10580 | 446.46 | 0.0837083 | 0.300945 | 178.777 | 0.449139 | 1.32849 | 0.20533 | 0.00100949 | 1280 | 8606.84ms | 4953 |
| Jsonifier (two-stage) | 3(Loss) | true | 6848.95 | 689.675 | 0.787775 | 0.258032 | 1180.74 | 0.642681 | 2.05512 | 0.154048 | 0.00122148 | 40 | 8663.09ms | 4953 |
| simdjson (ondemand) | 4(Loss) | true | 5200.61 | 908.269 | 0.125463 | 0.197102 | 207.77 | 0.814865 | 2.62023 | 0.413285 | 0.00222088 | 160 | 8725.9ms | 4953 |
| simdjson (reflection) | 5(Loss) | true | 5060.23 | 933.464 | 0.543514 | 0.201937 | 125871 | 0.823216 | 2.59378 | 0.403393 | 0.00181923 | 4890 | 8694.36ms | 4953 |

----
### Canada Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 14929.8 | 760.267 | 0.26162 | 0.00438462 | 118.685 | 0.291055 | 0.674172 | 0.0924214 | 0.00109225 | 30 | 8646.42ms | 11902 |
| Glaze | 2(Loss) | true | 11427.8 | 993.25 | 0.246765 | 0.165846 | 240.295 | 0.36723 | 1.13115 | 0.146698 | 0.000840195 | 40 | 8659.58ms | 11902 |
| Jsonifier (two-stage) | 3(Loss) | true | 9816.13 | 1156.33 | 0.0811988 | 0.308216 | 70.5259 | 0.419885 | 1.36406 | 0.0854478 | 0.000840195 | 80 | 8715.64ms | 11902 |
| simdjson (reflection) | 4(Loss) | true | 8183.88 | 1386.95 | 0.402608 | 0.00120169 | 1247.23 | 0.494795 | 1.67224 | 0.20694 | 0.00109015 | 40 | 8746.74ms | 11902 |
| simdjson (ondemand) | 5(Loss) | true | 8055.38 | 1409.08 | 0.202178 | 0.138787 | 324.635 | 0.50306 | 1.68526 | 0.211309 | 0.0012855 | 40 | 8743.3ms | 11902 |

----
### Canada Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 16582 | 684.516 | 0.3568 | 0.333247 | 29169.2 | 0.264609 | 0.662662 | 0.0896489 | 0.000760797 | 4890 | 8635.82ms | 11902 |
| Glaze | 2(Loss) | true | 12551.8 | 904.3 | 0.118752 | 0.0497375 | 184.513 | 0.337492 | 1.1183 | 0.143589 | 0.000504642 | 160 | 8643.04ms | 11902 |
| Jsonifier (two-stage) | 3(Loss) | true | 10323.3 | 1099.52 | 0.362645 | 0.764768 | 77745.2 | 0.40233 | 1.3523 | 0.0826756 | 0.000505595 | 4890 | 8697.72ms | 11902 |
| simdjson (reflection) STATISTICAL TIE | 4(Tie) | true | 8373.21 | 1355.59 | 0.352019 | 0.00552368 | 111352 | 0.48339 | 1.66014 | 0.204168 | 0.000756949 | 4890 | 8715.17ms | 11902 |
| simdjson (ondemand) STATISTICAL TIE | 4(Tie) | true | 8288.07 | 1369.51 | 0.490705 | 0.264279 | 220842 | 0.485282 | 1.67115 | 0.208285 | 0.000940846 | 4890 | 8709.18ms | 11902 |

----
### CitmCatalog Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1208.58 | 2543.22 | 0.27503 | 0.326923 | 1957 | 3.23117 | 10.2386 | 1.99069 | 0.00525132 | 40 | 8860.25ms | 3223 |
| Jsonifier (two-stage) | 2(Loss) | true | 1054.99 | 2913.47 | 0.29509 | 0.0300285 | 189221 | 3.64568 | 11.7077 | 2.30903 | 0.00565152 | 2560 | 8912.73ms | 3223 |
| Glaze | 3(Loss) | true | 876.543 | 3506.61 | 0.171947 | 0.0572462 | 5816.79 | 4.39216 | 15.0599 | 2.93236 | 0.00614334 | 160 | 8941.95ms | 3223 |
| simdjson (reflection) | 4(Loss) | true | 849.685 | 3617.45 | 0.183093 | 0.696183 | 214516 | 4.50305 | 13.1288 | 2.45858 | 0.00796448 | 4890 | 8935.89ms | 3223 |
| simdjson (ondemand) | 5(Loss) | true | 836.145 | 3676.03 | 0.268839 | 0.0198035 | 250023 | 4.56266 | 14.2305 | 2.70307 | 0.00899892 | 2560 | 8963.89ms | 3223 |

----
### CitmCatalog Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1448.67 | 2121.73 | 0.221689 | 0.172414 | 108188 | 2.7089 | 8.8551 | 1.62054 | 0.00400001 | 4890 | 8838.61ms | 3223 |
| Jsonifier (two-stage) | 2(Loss) | true | 1251.09 | 2456.81 | 0.196063 | 0.32208 | 1856.2 | 3.11486 | 10.3996 | 1.95439 | 0.00434766 | 80 | 8881.7ms | 3223 |
| Glaze | 3(Loss) | true | 1020.93 | 3010.68 | 0.318 | 0.147214 | 234651 | 3.75652 | 13.2656 | 2.47937 | 0.00513206 | 2560 | 8891.48ms | 3223 |
| simdjson (ondemand) | 4(Loss) | true | 948.769 | 3239.66 | 0.174035 | 0.0620821 | 2543.09 | 4.0535 | 12.7223 | 2.31151 | 0.00778778 | 80 | 8978.01ms | 3223 |
| simdjson (reflection) | 5(Loss) | true | 898.968 | 3419.13 | 0.328234 | 0.373422 | 322432 | 4.24585 | 12.2358 | 2.18989 | 0.00708894 | 2560 | 9027.93ms | 3223 |

----
### CitmCatalog Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (reflection) STATISTICAL TIE | 1(Tie) | true | 4327 | 710.352 | 0.527506 | 0.124984 | 17972.7 | 1.0094 | 2.35464 | 0.32113 | 0.00279413 | 1280 | 8703.26ms | 3223 |
| Jsonifier STATISTICAL TIE | 1(Tie) | true | 4323.36 | 710.95 | 0.403816 | 0.29684 | 329.69 | 1.0303 | 2.32671 | 0.304065 | 0.0028157 | 40 | 8707.83ms | 3223 |
| Glaze | 3(Loss) | true | 2287.68 | 1343.59 | 0.347081 | 0.238159 | 106341 | 1.76274 | 5.27242 | 0.799566 | 0.00279725 | 4890 | 8775.69ms | 3223 |

----
### CitmCatalog Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (reflection) STATISTICAL TIE | 1(Tie) | true | 5369.56 | 572.429 | 0.0717385 | 0.249 | 215.853 | 0.846217 | 2.20137 | 0.284207 | 0.00155135 | 1280 | 8685.34ms | 3223 |
| Jsonifier STATISTICAL TIE | 1(Tie) | true | 5359.8 | 573.471 | 0.201628 | 0.649261 | 1711.33 | 0.852575 | 2.17406 | 0.267453 | 0.00155208 | 1280 | 8675.06ms | 3223 |
| Glaze | 3(Loss) | true | 2496.2 | 1231.35 | 0.334406 | 0.147992 | 5425.75 | 1.63808 | 4.66925 | 0.665839 | 0.0015562 | 320 | 8775.22ms | 3223 |

----
### CitmCatalog Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1751.4 | 3179.45 | 0.138828 | 0.0145444 | 3117.28 | 2.20941 | 7.26922 | 1.42405 | 0.00324114 | 160 | 8950.6ms | 5839 |
| Jsonifier (two-stage) | 2(Loss) | true | 1641.28 | 3392.78 | 0.236558 | 0.440268 | 314988 | 2.32628 | 7.13821 | 1.33019 | 0.00351049 | 4890 | 8956.15ms | 5839 |
| simdjson (reflection) | 3(Loss) | true | 1487.73 | 3742.97 | 0.314326 | 0.475996 | 354351 | 2.55302 | 7.66913 | 1.38123 | 0.00458702 | 2560 | 9020.54ms | 5839 |
| simdjson (ondemand) | 4(Loss) | true | 1453.26 | 3831.73 | 0.219212 | 0.0200124 | 2116.62 | 2.64215 | 8.27727 | 1.51618 | 0.00537763 | 30 | 8979.85ms | 5839 |
| Glaze | 5(Loss) | true | 1219.73 | 4565.35 | 0.163562 | 0.192385 | 8921.37 | 3.13242 | 11.3141 | 2.15671 | 0.00432651 | 160 | 9078.94ms | 5839 |

----
### CitmCatalog Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1966.86 | 2831.16 | 0.233805 | 0.125603 | 112170 | 1.96624 | 6.54736 | 1.22829 | 0.00251709 | 2560 | 8930.59ms | 5839 |
| Jsonifier (two-stage) | 2(Loss) | true | 1950.82 | 2854.44 | 0.315357 | 0.0661689 | 6482.4 | 1.99391 | 6.41617 | 1.13444 | 0.00261603 | 80 | 8918.8ms | 5839 |
| simdjson (reflection) STATISTICAL TIE | 3(Tie) | true | 1623.04 | 3430.9 | 0.34193 | 0.192681 | 352315 | 2.35192 | 7.03545 | 1.20415 | 0.00411263 | 2560 | 8986.31ms | 5839 |
| simdjson (ondemand) STATISTICAL TIE | 3(Tie) | true | 1616.56 | 3444.66 | 0.293478 | 0.0457133 | 261628 | 2.36871 | 7.44477 | 1.30005 | 0.00435167 | 2560 | 8988.8ms | 5839 |
| Glaze | 5(Loss) | true | 1348.82 | 4128.41 | 0.177655 | 0.146734 | 263044 | 2.82323 | 10.4718 | 1.93715 | 0.00360323 | 4890 | 9044.19ms | 5839 |

----
### CitmCatalog Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 6158.18 | 1074.44 | 0.402204 | 0.0728966 | 91320 | 0.671571 | 1.64111 | 0.25382 | 0.00129785 | 4890 | 8737.82ms | 6938 |
| Glaze | 2(Loss) | true | 2114.52 | 3139.04 | 0.616358 | 0.200277 | 479147 | 1.80919 | 4.6227 | 0.768966 | 0.00144498 | 1280 | 8935.23ms | 6960 |
| simdjson (reflection) | 3(Loss) | true | 371.997 | 17786.7 | 0.168379 | 0.109264 | 2.29619e+06 | 9.9776 | 37.2714 | 7.20909 | 0.0142627 | 2560 | 5319.2ms | 6938 |

----
### CitmCatalog Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7016.84 | 942.959 | 0.330692 | 1.07423 | 6223.2 | 0.605757 | 1.57178 | 0.237388 | 0.000722245 | 640 | 8730.79ms | 6938 |
| Glaze | 2(Loss) | true | 2266.5 | 2928.56 | 0.598466 | 0.370093 | 393186 | 1.68796 | 4.22874 | 0.686351 | 0.000870824 | 1280 | 8895.99ms | 6960 |
| simdjson (reflection) | 3(Loss) | true | 366.849 | 18036.3 | 0.17192 | 0.12105 | 2.46143e+06 | 10.1082 | 37.3185 | 7.22248 | 0.018005 | 2560 | 5307.68ms | 6938 |

----
### CitmCatalog Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4413.37 | 696.45 | 0.382455 | 0.4109 | 283.792 | 0.992212 | 2.3264 | 0.513186 | 0.00372324 | 40 | 8642.08ms | 3223 |
| Jsonifier (two-stage) | 2(Loss) | true | 3801.63 | 808.52 | 0.30771 | 0.0721358 | 3961.36 | 1.12704 | 3.20664 | 0.372945 | 0.00380226 | 640 | 8708.68ms | 3223 |
| simdjson (reflection) | 3(Loss) | true | 3235.15 | 950.094 | 0.367387 | 0.376374 | 15595.2 | 1.29678 | 3.50791 | 0.580205 | 0.00527556 | 1280 | 8725.5ms | 3223 |
| simdjson (ondemand) | 4(Loss) | true | 2995.8 | 1026 | 0.258578 | 0.452781 | 281.538 | 1.39393 | 3.82842 | 0.636053 | 0.00496432 | 40 | 8731.62ms | 3223 |
| Glaze | 5(Loss) | true | 2440.66 | 1259.37 | 0.507868 | 0.166032 | 26181.2 | 1.67368 | 5.23953 | 0.866584 | 0.0035012 | 640 | 8677.77ms | 3223 |

----
### CitmCatalog Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4764.72 | 645.094 | 0.690181 | 0.0942062 | 96934.9 | 0.917149 | 2.27522 | 0.502019 | 0.00241624 | 4890 | 8638.43ms | 3223 |
| Jsonifier (two-stage) | 2(Loss) | true | 4244.11 | 724.225 | 0.2232 | 0.16198 | 209.037 | 1.02825 | 3.16072 | 0.361775 | 0.00248992 | 80 | 8653.53ms | 3223 |
| simdjson (ondemand) STATISTICAL TIE | 3(Tie) | true | 3392.21 | 906.103 | 0.403304 | 0.740623 | 65302.5 | 1.23943 | 3.55694 | 0.580827 | 0.00393776 | 4890 | 8691.66ms | 3223 |
| simdjson (reflection) STATISTICAL TIE | 3(Tie) | true | 3228.33 | 952.1 | 2.84692 | 0.857341 | 29388.5 | 1.29179 | 3.45982 | 0.569035 | 0.00403351 | 40 | 8717.71ms | 3223 |
| Glaze | 5(Loss) | true | 2760.12 | 1113.61 | 0.371727 | 0.264762 | 5483.57 | 1.49702 | 5.0695 | 0.82749 | 0.00186647 | 320 | 8688.84ms | 3223 |

----
### CitmCatalog Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 6755.59 | 824.281 | 0.695157 | 0.547394 | 10506.7 | 0.633769 | 1.63024 | 0.320432 | 0.00203856 | 320 | 8700.83ms | 5839 |
| Jsonifier (two-stage) | 2(Loss) | true | 5379.64 | 1035.11 | 0.640237 | 0.140884 | 112433 | 0.768111 | 2.15636 | 0.218702 | 0.00208023 | 2560 | 8707.85ms | 5839 |
| simdjson (reflection) | 3(Loss) | true | 5082.32 | 1095.66 | 0.265626 | 0.651081 | 677.619 | 0.812155 | 2.35862 | 0.344408 | 0.00304847 | 80 | 8705.89ms | 5839 |
| simdjson (ondemand) | 4(Loss) | true | 4749.45 | 1172.45 | 0.591171 | 0.227873 | 15373.3 | 0.867937 | 2.49289 | 0.366672 | 0.0030779 | 320 | 8725.93ms | 5839 |
| Glaze | 5(Loss) | true | 3827.1 | 1455.02 | 0.316467 | 0.0732182 | 103682 | 1.04914 | 3.66005 | 0.608153 | 0.00189159 | 4890 | 8771.31ms | 5839 |

----
### CitmCatalog Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7471.49 | 745.3 | 0.794362 | 0.920785 | 1051.53 | 0.583667 | 1.6049 | 0.314266 | 0.00135868 | 30 | 8658.83ms | 5839 |
| Jsonifier (two-stage) | 2(Loss) | true | 5924.21 | 939.957 | 0.570194 | 0.362808 | 73536.3 | 0.705444 | 2.13102 | 0.212537 | 0.00134722 | 2560 | 8714.54ms | 5839 |
| simdjson (reflection) | 3(Loss) | true | 5423.56 | 1026.72 | 0.182912 | 0.0527289 | 141.076 | 0.771309 | 2.33208 | 0.338243 | 0.00240623 | 40 | 8673.28ms | 5839 |
| simdjson (ondemand) | 4(Loss) | true | 5299.22 | 1050.82 | 0.575704 | 0.778402 | 93689.7 | 0.783559 | 2.38568 | 0.344751 | 0.00211168 | 2560 | 8693.61ms | 5839 |
| Glaze | 5(Loss) | true | 4234.42 | 1315.06 | 0.317394 | 0.649246 | 2787.45 | 0.959867 | 3.56654 | 0.586402 | 0.001034 | 160 | 8715.22ms | 5839 |

----
### Discord Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1239.21 | 3737.88 | 0.226127 | 0.0948836 | 5715.38 | 3.10087 | 8.59867 | 1.72305 | 0.00353871 | 80 | 8944.7ms | 4857 |
| Jsonifier (two-stage) | 2(Loss) | true | 1172.12 | 3951.82 | 0.226161 | 0.197077 | 204489 | 3.25474 | 10.1095 | 2.00045 | 0.00408487 | 2560 | 8955.69ms | 4857 |
| Glaze | 3(Loss) | true | 1118.29 | 4142.02 | 0.432175 | 0.0134815 | 12817.6 | 3.42667 | 12.0754 | 2.42166 | 0.00423615 | 40 | 9008.08ms | 4857 |
| simdjson (reflection) | 4(Loss) | true | 1039 | 4458.14 | 0.284005 | 0.0366476 | 410393 | 3.64137 | 12.026 | 2.24408 | 0.00515348 | 2560 | 9038.05ms | 4857 |
| simdjson (ondemand) | 5(Loss) | true | 923.642 | 5014.93 | 0.217816 | 0.0174449 | 9545.49 | 4.11815 | 12.3577 | 2.57726 | 0.00941425 | 80 | 9084.75ms | 4857 |

----
### Discord Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1533.53 | 3020.48 | 0.22154 | 0.0854182 | 218960 | 2.51196 | 6.56805 | 1.24357 | 0.00173713 | 4890 | 8930.91ms | 4857 |
| Glaze | 2(Loss) | true | 1460.61 | 3171.28 | 0.363144 | 0.0844931 | 648541 | 2.62319 | 9.28187 | 1.77147 | 0.0035028 | 4890 | 8930.08ms | 4857 |
| Jsonifier (two-stage) | 3(Loss) | true | 1434.27 | 3229.51 | 0.241627 | 0.38666 | 297764 | 2.67051 | 8.098 | 1.52728 | 0.0026651 | 4890 | 8950.07ms | 4857 |
| simdjson (reflection) | 4(Loss) | true | 1228.31 | 3771.04 | 0.296552 | 0.121363 | 320157 | 3.10351 | 10.146 | 1.80708 | 0.00359573 | 2560 | 9030.74ms | 4857 |
| simdjson (ondemand) | 5(Loss) | true | 1122.14 | 4127.82 | 0.207621 | 0.12674 | 5875.92 | 3.4179 | 10.1188 | 2.07739 | 0.00934733 | 80 | 9095.52ms | 4857 |

----
### Discord Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 6533.14 | 709 | 0.273678 | 0.255411 | 1204.82 | 0.667598 | 1.62981 | 0.262302 | 0.00185428 | 320 | 8700.53ms | 4857 |
| simdjson (reflection) | 2(Loss) | true | 5219.37 | 887.462 | 0.321133 | 0.088815 | 649.771 | 0.814469 | 1.92341 | 0.332922 | 0.001853 | 80 | 8773.25ms | 4857 |
| Glaze | 3(Loss) | true | 2562.39 | 1807.69 | 0.366447 | 0.631053 | 214574 | 1.53127 | 4.16986 | 0.662756 | 0.00186365 | 4890 | 8773.75ms | 4857 |

----
### Discord Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7764.56 | 596.556 | 0.188776 | 0.177789 | 405.834 | 0.580086 | 1.56599 | 0.246654 | 0.00102944 | 320 | 8674.2ms | 4857 |
| simdjson (reflection) | 2(Loss) | true | 6030.75 | 768.062 | 0.109916 | 0.134898 | 114.034 | 0.71691 | 1.81532 | 0.305744 | 0.00121732 | 160 | 8710.93ms | 4857 |
| Glaze | 3(Loss) | true | 3444.85 | 1344.61 | 0.363374 | 1.2005 | 30557.2 | 1.1782 | 3.63022 | 0.547457 | 0.00103073 | 1280 | 8711.46ms | 4857 |

----
### Discord Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1539.15 | 4152.02 | 0.393865 | 0.230099 | 342314 | 2.46527 | 7.41315 | 1.47985 | 0.003222 | 1280 | 9012.12ms | 6701 |
| Jsonifier (two-stage) | 2(Loss) | true | 1476.07 | 4329.44 | 0.399894 | 0.173203 | 383674 | 2.57 | 7.86935 | 1.50433 | 0.00301611 | 1280 | 8971.77ms | 6701 |
| simdjson (reflection) | 3(Loss) | true | 1399.7 | 4565.66 | 0.272682 | 0.096424 | 396788 | 2.70636 | 8.88244 | 1.61633 | 0.00429757 | 2560 | 9021.64ms | 6701 |
| Glaze STATISTICAL TIE | 4(Tie) | true | 1259.84 | 5072.54 | 0.502079 | 0.0312246 | 415121 | 2.97505 | 11.021 | 2.25131 | 0.00354635 | 640 | 9132.8ms | 6701 |
| simdjson (ondemand) STATISTICAL TIE | 4(Tie) | true | 1259.38 | 5074.39 | 0.226368 | 0.592279 | 337783 | 3.00708 | 9.21236 | 1.87823 | 0.00634333 | 2560 | 9137.9ms | 6701 |

----
### Discord Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1912.46 | 3341.54 | 0.190433 | 0.0539765 | 198010 | 2.00709 | 5.92554 | 1.12804 | 0.00175178 | 4890 | 8934.49ms | 6701 |
| Jsonifier (two-stage) | 2(Loss) | true | 1841.52 | 3470.27 | 0.443654 | 0.57903 | 303407 | 2.07777 | 6.36248 | 1.14923 | 0.00153685 | 1280 | 9005.23ms | 6701 |
| Glaze | 3(Loss) | true | 1633.94 | 3911.15 | 0.144114 | 0.317451 | 155357 | 2.33759 | 8.87047 | 1.75407 | 0.00259593 | 4890 | 9059.84ms | 6701 |
| simdjson (reflection) | 4(Loss) | true | 1622.76 | 3938.08 | 0.227619 | 0.166259 | 392911 | 2.33952 | 7.62095 | 1.32249 | 0.00300074 | 4890 | 9008.53ms | 6701 |
| simdjson (ondemand) | 5(Loss) | true | 1489.99 | 4289 | 0.232761 | 0.21028 | 3986.51 | 2.57685 | 7.5332 | 1.504 | 0.00742427 | 40 | 9085.35ms | 6701 |

----
### Discord Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7164.49 | 981.828 | 0.118031 | 0.158572 | 429.748 | 0.586276 | 1.52115 | 0.265456 | 0.00122017 | 320 | 8700.35ms | 7376 |
| Glaze | 2(Loss) | true | 2064.94 | 3406.53 | 0.241145 | 0.380924 | 329983 | 1.84612 | 4.43289 | 0.761661 | 0.00123223 | 4890 | 8941.06ms | 7376 |
| simdjson (reflection) | 3(Loss) | true | 353.835 | 19880.2 | 0.142951 | 0.12995 | 2.06755e+06 | 10.4778 | 37.5163 | 7.9916 | 0.027697 | 2560 | 5412.7ms | 7376 |

----
### Discord Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7635.29 | 921.288 | 0.385043 | 0.413491 | 4026.78 | 0.554959 | 1.47939 | 0.255152 | 0.000678298 | 320 | 8701ms | 7376 |
| Glaze | 2(Loss) | true | 2330.75 | 3018.05 | 0.24721 | 0.0879586 | 272204 | 1.6458 | 4.07199 | 0.683841 | 0.000687994 | 4890 | 8907.14ms | 7376 |
| simdjson (reflection) | 3(Loss) | true | 351.304 | 20023.4 | 0.196784 | 0.131891 | 1.98731e+06 | 10.5431 | 37.5214 | 7.99282 | 0.0284479 | 1280 | 5432.19ms | 7376 |

----
### Discord Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3616.55 | 1280.78 | 0.213918 | 0.229729 | 36707.3 | 1.12768 | 3.26807 | 0.674903 | 0.00234271 | 4890 | 8736.62ms | 4857 |
| Jsonifier (two-stage) | 2(Loss) | true | 3062.73 | 1512.38 | 0.351005 | 0.254468 | 1127.21 | 1.31023 | 4.14886 | 0.653902 | 0.00247066 | 40 | 8734.3ms | 4857 |
| simdjson (reflection) | 3(Loss) | true | 2795.59 | 1656.89 | 0.304806 | 0.127699 | 124723 | 1.42052 | 4.01688 | 0.674491 | 0.00337114 | 4890 | 8772.53ms | 4857 |
| simdjson (ondemand) | 4(Loss) | true | 2648.12 | 1749.16 | 0.360495 | 0.127217 | 194432 | 1.48521 | 4.33148 | 0.762406 | 0.00394561 | 4890 | 8766.13ms | 4857 |
| Glaze | 5(Loss) | true | 1697.94 | 2728 | 0.37148 | 0.0266979 | 262906 | 2.26937 | 10.0992 | 1.74532 | 0.00313562 | 2560 | 8853.54ms | 4857 |

----
### Discord Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3922.06 | 1181.01 | 0.332861 | 0.147336 | 2472.6 | 1.05327 | 3.06506 | 0.620136 | 0.00189803 | 160 | 8750.15ms | 4857 |
| Jsonifier (two-stage) | 2(Loss) | true | 3251.75 | 1424.46 | 0.341835 | 0.207946 | 115943 | 1.23827 | 3.94544 | 0.599136 | 0.0020076 | 4890 | 8732.57ms | 4857 |
| simdjson (ondemand) | 3(Loss) | true | 2990.31 | 1549 | 0.424234 | 0.00259263 | 211166 | 1.32889 | 3.75973 | 0.636814 | 0.00392342 | 4890 | 8762.5ms | 4857 |
| simdjson (reflection) | 4(Loss) | true | 2873.6 | 1611.92 | 0.323588 | 0.228728 | 133039 | 1.38869 | 3.97838 | 0.653902 | 0.00286875 | 4890 | 8788.03ms | 4857 |
| Glaze | 5(Loss) | true | 1846.24 | 2508.88 | 0.381695 | 0.0349662 | 234764 | 2.09702 | 9.56413 | 1.62055 | 0.00243238 | 2560 | 8858.2ms | 4857 |

----
### Discord Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4284.48 | 1491.56 | 0.218666 | 0.0159204 | 851.009 | 0.942479 | 2.96389 | 0.609014 | 0.00149605 | 80 | 8746.77ms | 6701 |
| simdjson (reflection) STATISTICAL TIE | 2(Tie) | true | 3659.28 | 1746.4 | 0.446229 | 0.0997487 | 19433.6 | 1.08813 | 3.19072 | 0.505447 | 0.00279436 | 320 | 8782.38ms | 6701 |
| Jsonifier (two-stage) STATISTICAL TIE | 2(Tie) | true | 3611 | 1769.75 | 0.5818 | 0.196168 | 271402 | 1.08642 | 3.3404 | 0.494703 | 0.00160476 | 2560 | 8808.02ms | 6701 |
| simdjson (ondemand) | 4(Loss) | true | 3479.43 | 1836.67 | 0.273195 | 0.50404 | 123117 | 1.13567 | 3.41875 | 0.56917 | 0.00300892 | 4890 | 8819.01ms | 6701 |
| Glaze | 5(Loss) | true | 1937.7 | 3298.03 | 0.195742 | 0.27642 | 1667 | 1.99045 | 9.21206 | 1.72213 | 0.00348829 | 40 | 8872.07ms | 6701 |

----
### Discord Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4489.31 | 1423.51 | 0.351146 | 0.00857039 | 122181 | 0.896041 | 2.81615 | 0.569318 | 0.00122922 | 4890 | 8742.25ms | 6701 |
| Jsonifier (two-stage) | 2(Loss) | true | 4005.78 | 1595.34 | 0.339817 | 0.211196 | 143716 | 0.995293 | 3.19296 | 0.455008 | 0.00128339 | 4890 | 8771.24ms | 6701 |
| simdjson (ondemand) | 3(Loss) | true | 3936.54 | 1623.4 | 0.239277 | 0.0800148 | 452.662 | 1.01864 | 3.00433 | 0.478138 | 0.00318858 | 30 | 8822.44ms | 6701 |
| simdjson (reflection) | 4(Loss) | true | 3728.58 | 1713.94 | 0.365014 | 0.226204 | 191391 | 1.06415 | 3.14237 | 0.486346 | 0.00235401 | 4890 | 8748.81ms | 6701 |
| Glaze | 5(Loss) | true | 2077.24 | 3076.48 | 0.377026 | 0.0720171 | 172211 | 1.8615 | 8.82107 | 1.6314 | 0.00206208 | 1280 | 8927.87ms | 6701 |

----
### Github Events Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier STATISTICAL TIE | 1(Tie) | true | 1140.45 | 1414.05 | 0.292385 | 0.140618 | 83589.2 | 3.54098 | 7.17031 | 1.37788 | 0.00714573 | 4890 | 8727.29ms | 1691 |
| Glaze STATISTICAL TIE | 1(Tie) | true | 1134.57 | 1421.38 | 0.201195 | 0.00659526 | 1308.5 | 3.5679 | 10.3678 | 2.0479 | 0.00691159 | 160 | 8727.47ms | 1691 |
| simdjson (reflection) | 3(Loss) | true | 1049.48 | 1536.62 | 0.841953 | 0.567814 | 6695.32 | 3.84252 | 8.82673 | 1.61147 | 0.00887049 | 40 | 8743.48ms | 1691 |
| Jsonifier (two-stage) | 4(Loss) | true | 1015.87 | 1587.47 | 0.477619 | 0.00994214 | 73584 | 3.93706 | 8.76641 | 1.62389 | 0.00711349 | 1280 | 8780.25ms | 1691 |
| simdjson (ondemand) | 5(Loss) | true | 926.226 | 1741.11 | 0.675602 | 0.110798 | 44277.8 | 4.29376 | 8.64104 | 1.69604 | 0.0171773 | 320 | 8756.72ms | 1691 |

----
### Github Events Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1439.73 | 1120.11 | 0.482742 | 0.0614155 | 9356.29 | 2.87715 | 5.63454 | 0.99113 | 0.00586376 | 320 | 8745.66ms | 1691 |
| Glaze | 2(Loss) | true | 1420.88 | 1134.98 | 0.290907 | 0.835022 | 53307.8 | 2.90285 | 8.8149 | 1.66115 | 0.00591632 | 4890 | 8705.57ms | 1691 |
| Jsonifier (two-stage) | 3(Loss) | true | 1206.2 | 1336.97 | 0.433008 | 0.4822 | 85798.3 | 3.35619 | 7.22945 | 1.23714 | 0.00627633 | 2560 | 8768.97ms | 1691 |
| simdjson (reflection) | 4(Loss) | true | 1171.78 | 1376.25 | 0.407787 | 0.040917 | 80631.3 | 3.46635 | 7.97161 | 1.37374 | 0.00772818 | 2560 | 8760.82ms | 1691 |
| simdjson (ondemand) | 5(Loss) | true | 1093.33 | 1475 | 0.200448 | 0.0654231 | 2797.31 | 3.71718 | 7.23891 | 1.33885 | 0.0165564 | 320 | 8747.17ms | 1691 |

----
### Github Events Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4162.32 | 457.325 | 0.542615 | 0.12012 | 985.265 | 1.1405 | 1.56563 | 0.269038 | 0.00450902 | 160 | 8659.34ms | 1996 |
| simdjson (reflection) | 2(Loss) | true | 3965.39 | 480.038 | 0.448729 | 0.849427 | 371.201 | 1.19115 | 1.76603 | 0.29008 | 0.00450902 | 80 | 8611.74ms | 1996 |
| Glaze | 3(Loss) | true | 2850.07 | 667.891 | 0.658161 | 0.038703 | 49466.9 | 1.53912 | 3.7515 | 0.632265 | 0.00451822 | 2560 | 8667.57ms | 1996 |

----
### Github Events Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 5733.75 | 331.988 | 0.843577 | 0.109072 | 627.456 | 0.891815 | 1.33267 | 0.213427 | 0.00250501 | 80 | 8628.11ms | 1996 |
| simdjson (reflection) | 2(Loss) | true | 5235.34 | 363.593 | 0.0917584 | 0.00408269 | 142.473 | 0.958692 | 1.53457 | 0.23497 | 0.00250814 | 1280 | 8607.18ms | 1996 |
| Glaze | 3(Loss) | true | 3998.87 | 476.018 | 0.12988 | 0.0388818 | 489.261 | 1.17461 | 3.13577 | 0.488477 | 0.00250501 | 1280 | 8658.23ms | 1996 |

----
### Github Events Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1346.53 | 1528.4 | 0.278721 | 0.483454 | 1451.79 | 2.99588 | 6.50324 | 1.2354 | 0.00646432 | 80 | 8799.82ms | 2158 |
| Glaze | 2(Loss) | true | 1260.23 | 1633.06 | 0.199575 | 0.105358 | 1699.55 | 3.16534 | 9.76413 | 1.91242 | 0.00545644 | 160 | 8823.25ms | 2158 |
| simdjson (reflection) | 3(Loss) | true | 1231.24 | 1671.51 | 0.917626 | 0.707177 | 75283.1 | 3.21509 | 7.02178 | 1.25904 | 0.00754605 | 320 | 8780.24ms | 2158 |
| Jsonifier (two-stage) STATISTICAL TIE | 4(Tie) | true | 1168.66 | 1761.01 | 0.517201 | 1.18711 | 53091.2 | 3.40431 | 7.33874 | 1.31742 | 0.00649328 | 640 | 8816.53ms | 2158 |
| simdjson (ondemand) STATISTICAL TIE | 4(Tie) | true | 1144.93 | 1797.51 | 1.11501 | 0.0243451 | 32136.1 | 3.47682 | 6.92493 | 1.33642 | 0.0134326 | 80 | 8818.62ms | 2158 |

----
### Github Events Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1616.72 | 1272.97 | 0.282896 | 0.576927 | 16599.6 | 2.52445 | 5.35079 | 0.944393 | 0.0058916 | 1280 | 8779.66ms | 2158 |
| Glaze | 2(Loss) | true | 1556.07 | 1322.58 | 0.218149 | 0.0325961 | 1331.89 | 2.61964 | 8.61353 | 1.6228 | 0.00460785 | 160 | 8790.22ms | 2158 |
| Jsonifier (two-stage) | 3(Loss) | true | 1399.8 | 1470.23 | 0.683068 | 0.22624 | 16136.9 | 2.88909 | 6.20528 | 1.02827 | 0.0051089 | 160 | 8816.84ms | 2158 |
| simdjson (ondemand) | 4(Loss) | true | 1354.51 | 1519.39 | 0.617499 | 0.0934633 | 14084.2 | 2.98199 | 5.84523 | 1.06024 | 0.0129837 | 160 | 8782.61ms | 2158 |
| simdjson (reflection) | 5(Loss) | true | 1320.16 | 1558.93 | 0.353504 | 0.582955 | 148507 | 3.02117 | 6.41938 | 1.08758 | 0.00650379 | 4890 | 8873.56ms | 2158 |

----
### Github Events Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4813.15 | 567.867 | 0.301336 | 0.102186 | 1874.02 | 0.939652 | 1.47139 | 0.26134 | 0.00314027 | 640 | 8772.99ms | 2866 |
| Glaze | 2(Loss) | true | 2102.93 | 1299.72 | 0.415494 | 0.86274 | 142607 | 1.91042 | 4.30357 | 0.751921 | 0.00315332 | 4890 | 8772.84ms | 2866 |
| simdjson (reflection) | 3(Loss) | true | 379.351 | 7205.02 | 0.565241 | 0.212223 | 66343.5 | 9.96626 | 33.9606 | 7.44173 | 0.0191905 | 40 | 9400.73ms | 2866 |

----
### Github Events Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 6502.97 | 420.305 | 0.151458 | 0.975538 | 518.709 | 0.740948 | 1.3074 | 0.222261 | 0.00174459 | 1280 | 8717.13ms | 2866 |
| Glaze | 2(Loss) | true | 2609.64 | 1047.36 | 0.624177 | 0.319166 | 109407 | 1.57159 | 3.61165 | 0.601536 | 0.00175372 | 2560 | 8775.49ms | 2866 |
| simdjson (reflection) | 3(Loss) | true | 377.809 | 7234.42 | 0.131655 | 0.134689 | 443601 | 9.90121 | 33.9885 | 7.44714 | 0.0197838 | 4890 | 9322ms | 2866 |

----
### Github Events Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2884.97 | 558.988 | 0.45503 | 0.683682 | 31636.9 | 1.56382 | 2.67771 | 0.494974 | 0.00506156 | 4890 | 8696.01ms | 1691 |
| Jsonifier (two-stage) | 2(Loss) | true | 2548.24 | 632.853 | 0.807521 | 0.734694 | 8357.25 | 1.74316 | 3.23596 | 0.490242 | 0.00590996 | 320 | 8662.37ms | 1691 |
| simdjson (reflection) DID NOT CONVERGE | -(Loss) | false | 2331.61 | 691.654 | 0.602432 | 3.43617 | 44446.1 | 1.86612 | 3.55769 | 0.567127 | 0.00710402 | 2560 | 8702.54ms | 1691 |
| Glaze | 4(Loss) | true | 2164.29 | 745.122 | 0.477505 | 0.202809 | 61904 | 1.98194 | 5.87936 | 1.00651 | 0.00533366 | 4890 | 8708.82ms | 1691 |
| simdjson (ondemand) | 5(Loss) | true | 2133.82 | 755.764 | 0.313934 | 0.0423647 | 3602.72 | 2.03027 | 3.85452 | 0.651094 | 0.00945908 | 640 | 8674.94ms | 1691 |

----
### Github Events Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3661.5 | 440.438 | 1.46371 | 1.12249 | 6649.62 | 1.30487 | 2.5275 | 0.455943 | 0.00413956 | 160 | 8702.58ms | 1691 |
| Jsonifier (two-stage) | 2(Loss) | true | 3016.46 | 534.621 | 0.282147 | 0.887619 | 11126.4 | 1.52141 | 3.0822 | 0.451212 | 0.00414319 | 4890 | 8682.7ms | 1691 |
| simdjson (reflection) | 3(Loss) | true | 2633.86 | 612.281 | 0.827219 | 0.647202 | 125444 | 1.6819 | 3.40569 | 0.527502 | 0.00593108 | 4890 | 8685.67ms | 1691 |
| Glaze | 4(Loss) | true | 2380.05 | 677.577 | 0.522571 | 0.541369 | 8023.94 | 1.83932 | 5.5618 | 0.93081 | 0.00413956 | 640 | 8717.43ms | 1691 |
| simdjson (ondemand) | 5(Loss) | true | 2179.21 | 740.02 | 1.43604 | 2.0159 | 144555 | 1.95035 | 3.5275 | 0.574218 | 0.0082976 | 1280 | 8695.27ms | 1691 |

----
### Github Events Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 3163.07 | 650.644 | 1.38473 | 0.80327 | 12987.8 | 1.39919 | 2.8304 | 0.403614 | 0.00415025 | 160 | 8724.23ms | 2158 |
| Jsonifier | 2(Loss) | true | 2977.91 | 691.098 | 0.614624 | 2.33022 | 23094.4 | 1.46415 | 2.71965 | 0.492586 | 0.00509659 | 1280 | 8703.33ms | 2158 |
| simdjson (reflection) | 3(Loss) | true | 2800.52 | 734.873 | 0.850809 | 1.79525 | 100076 | 1.52622 | 2.96062 | 0.455516 | 0.00556776 | 2560 | 8722.28ms | 2158 |
| simdjson (ondemand) | 4(Loss) | true | 2552.19 | 806.379 | 0.71031 | 0.607478 | 83987.6 | 1.66923 | 3.19323 | 0.521316 | 0.0073196 | 2560 | 8720.56ms | 2158 |
| Glaze | 5(Loss) | true | 2186.76 | 941.132 | 0.444121 | 0.584945 | 44724.3 | 1.91502 | 5.69696 | 1.02317 | 0.00511614 | 2560 | 8734.26ms | 2158 |

----
### Github Events Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3761.19 | 547.175 | 0.478808 | 0.0258973 | 274.558 | 1.20656 | 2.60241 | 0.462002 | 0.0041937 | 40 | 8689.8ms | 2158 |
| Jsonifier (two-stage) | 2(Loss) | true | 3449.83 | 596.56 | 0.646665 | 0.50283 | 19049.2 | 1.29976 | 2.71131 | 0.373031 | 0.00324809 | 1280 | 8697.56ms | 2158 |
| simdjson (reflection) | 3(Loss) | true | 3302.78 | 623.12 | 0.685975 | 0.0218109 | 23386.8 | 1.34503 | 2.84152 | 0.424467 | 0.00463392 | 1280 | 8702ms | 2158 |
| simdjson (ondemand) | 4(Loss) | true | 2891.66 | 711.711 | 0.886348 | 1.46282 | 50936.1 | 1.50314 | 2.93698 | 0.461076 | 0.00603097 | 1280 | 8693.65ms | 2158 |
| Glaze | 5(Loss) | true | 2161.98 | 951.919 | 0.927882 | 1.42373 | 24965.2 | 1.93573 | 5.4393 | 0.962929 | 0.00418791 | 320 | 8744.63ms | 2158 |

----
### Google Maps Response Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1667.91 | 2510.1 | 0.434325 | 0.609243 | 3565.61 | 2.31312 | 8.78132 | 1.57054 | 0.00302202 | 30 | 8895.74ms | 4390 |
| Glaze | 2(Loss) | true | 1300.94 | 3218.15 | 0.147403 | 0.327335 | 14401.4 | 2.96618 | 13.1359 | 2.70067 | 0.00330723 | 640 | 8948.31ms | 4390 |
| Jsonifier (two-stage) | 3(Loss) | true | 1272.74 | 3289.47 | 0.368154 | 0.133202 | 375449 | 3.00831 | 11.5722 | 2.23637 | 0.00579762 | 2560 | 8935.36ms | 4390 |
| simdjson (reflection) | 4(Loss) | true | 1045.74 | 4003.5 | 0.315715 | 0.0599116 | 4792.81 | 3.66607 | 12.1485 | 2.16287 | 0.00633257 | 30 | 9017.93ms | 4390 |
| simdjson (ondemand) | 5(Loss) | true | 915.125 | 4574.93 | 0.145926 | 0.191984 | 3565.51 | 4.18279 | 15.0752 | 3.0082 | 0.00585137 | 80 | 9072.91ms | 4390 |

----
### Google Maps Response Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1852.66 | 2259.79 | 0.577799 | 0.534066 | 436447 | 2.08577 | 7.96925 | 1.36583 | 0.00185498 | 2560 | 8884.74ms | 4390 |
| Jsonifier (two-stage) | 2(Loss) | true | 1492.31 | 2805.47 | 0.256402 | 0.187187 | 2069.74 | 2.60532 | 10.8469 | 2.05171 | 0.00350228 | 40 | 8945.32ms | 4390 |
| Glaze | 3(Loss) | true | 1455.11 | 2877.2 | 0.257734 | 0.163393 | 268901 | 2.63896 | 11.9474 | 2.41982 | 0.00220584 | 4890 | 8901.9ms | 4390 |
| simdjson (reflection) | 4(Loss) | true | 1131.41 | 3700.37 | 0.207257 | 0.316672 | 287619 | 3.37874 | 11.3852 | 1.97517 | 0.00497147 | 4890 | 8991.52ms | 4390 |
| simdjson (ondemand) | 5(Loss) | true | 978.353 | 4279.26 | 0.367046 | 0.0960107 | 315784 | 3.88174 | 13.8841 | 2.74101 | 0.00652548 | 1280 | 9069.82ms | 4390 |

----
### Google Maps Response Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 6928.21 | 604.288 | 0.15989 | 0.481709 | 298.732 | 0.647906 | 2.02141 | 0.259453 | 0.0020494 | 320 | 8704.8ms | 4390 |
| simdjson (reflection) | 2(Loss) | true | 5889.91 | 710.814 | 0.132664 | 0.504127 | 569.109 | 0.742877 | 2.22847 | 0.312301 | 0.00205011 | 640 | 8615.08ms | 4390 |
| Glaze | 3(Loss) | true | 2378.48 | 1760.21 | 0.416327 | 0.278839 | 17184.9 | 1.67703 | 5.6123 | 0.857175 | 0.00205154 | 320 | 8800.04ms | 4390 |

----
### Google Maps Response Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 8543.01 | 490.065 | 0.610855 | 0.0140304 | 43821.9 | 0.542886 | 1.91208 | 0.233487 | 0.00114179 | 4890 | 8621.89ms | 4390 |
| simdjson (reflection) | 2(Loss) | true | 7624.71 | 549.087 | 0.195844 | 0.280796 | 92.5112 | 0.602101 | 2.11777 | 0.285421 | 0.00113895 | 80 | 8630.53ms | 4390 |
| Glaze | 3(Loss) | true | 2522.68 | 1659.6 | 0.289142 | 0.555789 | 112600 | 1.57438 | 5.15194 | 0.750799 | 0.00114645 | 4890 | 8792.62ms | 4390 |

----
### Google Maps Response Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2524.55 | 3542.63 | 0.3273 | 0.131273 | 344179 | 1.51302 | 5.55034 | 1.03651 | 0.00239877 | 2560 | 8938.77ms | 9378 |
| Jsonifier (two-stage) | 2(Loss) | true | 2328.05 | 3841.65 | 0.392159 | 0.245091 | 581033 | 1.62897 | 6.40361 | 1.1409 | 0.00316882 | 2560 | 9005.25ms | 9378 |
| simdjson (reflection) | 3(Loss) | true | 2055.8 | 4350.4 | 0.201112 | 0.0211685 | 374321 | 1.84748 | 6.19237 | 1.04127 | 0.00299565 | 4890 | 9028.9ms | 9378 |
| simdjson (ondemand) | 4(Loss) | true | 1787.01 | 5004.75 | 0.33691 | 0.0812388 | 727833 | 2.10078 | 7.58894 | 1.44231 | 0.00267127 | 2560 | 9132.91ms | 9378 |
| Glaze | 5(Loss) | true | 1702.37 | 5253.59 | 0.216012 | 0.0138392 | 329693 | 2.21057 | 9.56527 | 1.86447 | 0.00460723 | 2560 | 9113.14ms | 9378 |

----
### Google Maps Response Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2843.68 | 3145.06 | 0.259329 | 0.0044651 | 325289 | 1.35141 | 5.16645 | 0.940393 | 0.00158252 | 4890 | 8978.79ms | 9378 |
| Jsonifier (two-stage) | 2(Loss) | true | 2559.09 | 3494.82 | 0.287592 | 0.0974301 | 4040.76 | 1.48848 | 6.01983 | 1.04479 | 0.00276178 | 40 | 9003.54ms | 9378 |
| simdjson (reflection) | 3(Loss) | true | 2244.56 | 3984.55 | 0.291018 | 0.240429 | 344223 | 1.70039 | 5.83504 | 0.953403 | 0.00237841 | 2560 | 8994.76ms | 9378 |
| simdjson (ondemand) | 4(Loss) | true | 1957.06 | 4569.9 | 0.193027 | 0.0282713 | 380502 | 1.9427 | 7.01941 | 1.31489 | 0.00341244 | 4890 | 9085.69ms | 9378 |
| Glaze | 5(Loss) | true | 1840.08 | 4860.43 | 0.165933 | 0.5296 | 318072 | 2.0565 | 8.97665 | 1.72894 | 0.0047955 | 4890 | 9075.54ms | 9378 |

----
### Google Maps Response Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 9782.02 | 1123.21 | 0.8179 | 0.545656 | 6751.71 | 0.425111 | 1.27498 | 0.223331 | 0.000854961 | 80 | 8700.77ms | 11521 |
| Glaze | 2(Loss) | true | 3616.84 | 3037.81 | 0.268736 | 0.140538 | 325900 | 1.05971 | 4.25701 | 0.730927 | 0.00127355 | 4890 | 8897.79ms | 11521 |
| simdjson (reflection) | 3(Loss) | true | 379.48 | 28953.5 | 0.187286 | 0.734397 | 7.5275e+06 | 9.72726 | 36.1879 | 6.83 | 0.0161256 | 2560 | 5880.98ms | 11521 |

----
### Google Maps Response Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 11023.3 | 996.735 | 0.385451 | 0.325751 | 37786.5 | 0.379011 | 1.23088 | 0.212655 | 0.000435177 | 2560 | 8727.22ms | 11521 |
| Glaze | 2(Loss) | true | 4445.37 | 2471.62 | 0.313554 | 0.107459 | 153755 | 0.872959 | 3.97787 | 0.675462 | 0.000843229 | 2560 | 8819.43ms | 11521 |
| simdjson (reflection) | 3(Loss) | true | 375.652 | 29248.6 | 0.182707 | 0.18165 | 7.31069e+06 | 9.8295 | 36.2273 | 6.84076 | 0.0185063 | 2560 | 5878.08ms | 11521 |

----
### Google Maps Response Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 2158.02 | 1940.03 | 0.430512 | 0.103929 | 178579 | 1.81531 | 6.78794 | 1.23918 | 0.00418173 | 2560 | 8783.07ms | 4390 |
| Jsonifier | 2(Loss) | true | 2029.33 | 2063.06 | 0.267204 | 0.592886 | 148600 | 1.93292 | 6.18042 | 1.0328 | 0.00230646 | 4890 | 8823.85ms | 4390 |
| simdjson (reflection) | 3(Loss) | true | 1929.6 | 2169.69 | 0.312709 | 0.381527 | 225105 | 2.01437 | 6.77814 | 1.18656 | 0.00505494 | 4890 | 8858.21ms | 4390 |
| Glaze | 4(Loss) | true | 1748.7 | 2394.13 | 0.239796 | 0.211141 | 161173 | 2.21055 | 9.62073 | 1.65467 | 0.00342473 | 4890 | 8817.42ms | 4390 |
| simdjson (ondemand) | 5(Loss) | true | 1690.62 | 2476.39 | 0.378303 | 0.308272 | 224676 | 2.27942 | 8.27153 | 1.56765 | 0.0045405 | 2560 | 8876.72ms | 4390 |

----
### Google Maps Response Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 2225.46 | 1881.24 | 0.477231 | 0.212912 | 206341 | 1.76297 | 6.62096 | 1.19408 | 0.0037322 | 2560 | 8861.16ms | 4390 |
| Jsonifier | 2(Loss) | true | 2080.81 | 2012.02 | 0.395764 | 1.14834 | 162321 | 1.8853 | 6.0123 | 0.9877 | 0.00182855 | 2560 | 8825.75ms | 4390 |
| simdjson (reflection) | 3(Loss) | true | 2046.25 | 2046 | 0.451947 | 0.730568 | 218890 | 1.90697 | 6.60981 | 1.14101 | 0.00459576 | 2560 | 8838.11ms | 4390 |
| Glaze | 4(Loss) | true | 1844.68 | 2269.57 | 0.349513 | 0.611765 | 1887.7 | 2.12151 | 9.33394 | 1.58565 | 0.00367502 | 30 | 8840.08ms | 4390 |
| simdjson (ondemand) | 5(Loss) | true | 1762.17 | 2375.84 | 0.554486 | 0.30642 | 222140 | 2.1916 | 7.96059 | 1.49795 | 0.00388561 | 1280 | 8839.92ms | 4390 |

----
### Google Maps Response Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 3765.15 | 2375.36 | 0.414197 | 0.190545 | 247805 | 1.02978 | 3.83451 | 0.628387 | 0.00262712 | 2560 | 8839.28ms | 9378 |
| simdjson (reflection) | 2(Loss) | true | 3556.45 | 2514.75 | 0.343237 | 0.281853 | 364321 | 1.08049 | 3.6784 | 0.584241 | 0.00246908 | 4890 | 8908.31ms | 9378 |
| simdjson (ondemand) | 3(Loss) | true | 3162.31 | 2828.17 | 0.565864 | 0.150241 | 327827 | 1.21267 | 4.40403 | 0.767968 | 0.00228169 | 1280 | 8886.61ms | 9378 |
| Jsonifier | 4(Loss) | true | 2934.89 | 3047.32 | 0.223649 | 0.332956 | 227133 | 1.309 | 4.15793 | 0.733739 | 0.00255722 | 4890 | 8903.19ms | 9378 |
| Glaze | 5(Loss) | true | 2371.86 | 3770.7 | 0.208775 | 0.23686 | 303046 | 1.60082 | 7.10151 | 1.22745 | 0.00383297 | 4890 | 8971.62ms | 9378 |

----
### Google Maps Response Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) STATISTICAL TIE | 1(Tie) | true | 3756.07 | 2381.09 | 0.332603 | 0.691135 | 306700 | 1.02947 | 3.75634 | 0.607273 | 0.00252427 | 4890 | 8825.33ms | 9378 |
| simdjson (reflection) STATISTICAL TIE | 1(Tie) | true | 3712.65 | 2408.94 | 0.622536 | 0.429475 | 287867 | 1.03802 | 3.5996 | 0.562913 | 0.00224895 | 1280 | 8872.54ms | 9378 |
| simdjson (ondemand) | 3(Loss) | true | 3385.24 | 2641.93 | 0.317014 | 0.993217 | 179572 | 1.14028 | 4.23193 | 0.730006 | 0.0019203 | 2560 | 8906.79ms | 9378 |
| Jsonifier | 4(Loss) | true | 3142.67 | 2845.85 | 0.324003 | 0.237792 | 3400.8 | 1.23578 | 4.07976 | 0.712625 | 0.00240723 | 40 | 8915.35ms | 9378 |
| Glaze | 5(Loss) | true | 2463.59 | 3630.3 | 0.429126 | 0.293448 | 77661.1 | 1.54254 | 6.96428 | 1.19503 | 0.00324096 | 320 | 8999ms | 9378 |

----
### Instruments Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1713.24 | 2599 | 0.176576 | 0.239607 | 3369.72 | 2.26068 | 6.86999 | 1.40158 | 0.00277361 | 160 | 8898.79ms | 4669 |
| Jsonifier (two-stage) | 2(Loss) | true | 1540.55 | 2890.34 | 0.305791 | 0.0182552 | 199981 | 2.48751 | 7.76184 | 1.61255 | 0.00257198 | 2560 | 8918.71ms | 4669 |
| Glaze | 3(Loss) | true | 1216.15 | 3661.3 | 0.226811 | 0.122512 | 337216 | 3.13011 | 9.8927 | 1.85629 | 0.00432308 | 4890 | 8943.38ms | 4669 |
| simdjson (reflection) | 4(Loss) | true | 1175.28 | 3788.64 | 0.194282 | 0.263149 | 264936 | 3.24568 | 10.9859 | 1.74277 | 0.00508379 | 4890 | 9007.6ms | 4669 |
| simdjson (ondemand) | 5(Loss) | true | 1081.19 | 4118.32 | 0.138226 | 0.214217 | 158464 | 3.52862 | 11.8496 | 2.3097 | 0.00490806 | 4890 | 9029.34ms | 4669 |

----
### Instruments Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1839.55 | 2420.54 | 0.241973 | 0.10733 | 167753 | 2.11072 | 6.56073 | 1.32084 | 0.00220876 | 4890 | 8850.03ms | 4669 |
| Jsonifier (two-stage) | 2(Loss) | true | 1627.81 | 2735.4 | 0.247375 | 0.59472 | 223905 | 2.35731 | 7.49197 | 1.54166 | 0.00212637 | 4890 | 8884.38ms | 4669 |
| Glaze | 3(Loss) | true | 1348.03 | 3303.12 | 0.320376 | 0.17666 | 8959.02 | 2.86379 | 9.10795 | 1.66974 | 0.00444956 | 80 | 8959.81ms | 4669 |
| simdjson (reflection) | 4(Loss) | true | 1239.51 | 3592.3 | 0.285554 | 0.0151343 | 269377 | 3.08363 | 10.7207 | 1.67231 | 0.00446236 | 2560 | 8978.9ms | 4669 |
| simdjson (ondemand) | 5(Loss) | true | 1147.63 | 3879.9 | 0.188586 | 0.511325 | 261799 | 3.3192 | 11.0409 | 2.12894 | 0.00552988 | 4890 | 9014.21ms | 4669 |

----
### Instruments Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 6503.83 | 684.628 | 0.275699 | 0.086344 | 1140.07 | 0.681425 | 1.44206 | 0.219533 | 0.00192828 | 320 | 8705.74ms | 4669 |
| simdjson (reflection) | 2(Loss) | true | 5592.67 | 796.169 | 0.0751544 | 0.0585174 | 229.139 | 0.769813 | 1.51 | 0.219327 | 0.00193597 | 640 | 8660.35ms | 4669 |
| Glaze | 3(Loss) | true | 2626.01 | 1695.62 | 0.182532 | 0.0217425 | 3065.38 | 1.52051 | 3.65432 | 0.522596 | 0.00192895 | 320 | 8786.47ms | 4669 |

----
### Instruments Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7893.16 | 564.122 | 0.210092 | 0.243781 | 449.487 | 0.577709 | 1.34033 | 0.195545 | 0.00107223 | 320 | 8689.3ms | 4669 |
| simdjson (reflection) | 2(Loss) | true | 6585.99 | 676.087 | 0.109762 | 0.108965 | 44.0555 | 0.676049 | 1.40673 | 0.195117 | 0.00107089 | 80 | 8649.17ms | 4669 |
| Glaze | 3(Loss) | true | 3100.64 | 1436.06 | 0.357577 | 0.245949 | 128942 | 1.29739 | 3.05933 | 0.396017 | 0.00107519 | 4890 | 8761.41ms | 4669 |

----
### Instruments Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2406.43 | 3143.47 | 0.249868 | 0.0145783 | 2467.74 | 1.58832 | 5.31959 | 1.04097 | 0.00203606 | 40 | 8921.76ms | 7932 |
| Jsonifier (two-stage) | 2(Loss) | true | 2314.36 | 3268.53 | 0.486165 | 0.251772 | 323208 | 1.64918 | 5.12153 | 0.994201 | 0.00210431 | 1280 | 8949.02ms | 7932 |
| simdjson (reflection) | 3(Loss) | true | 1912.71 | 3954.89 | 0.146757 | 0.108765 | 10780 | 2.00621 | 6.85204 | 1.04792 | 0.00310254 | 320 | 8968.88ms | 7932 |
| simdjson (ondemand) | 4(Loss) | true | 1710.98 | 4421.17 | 0.333539 | 0.277491 | 278341 | 2.21689 | 7.35527 | 1.38112 | 0.0031052 | 1280 | 9019.22ms | 7932 |
| Glaze | 5(Loss) | true | 1544.98 | 4896.21 | 0.153654 | 0.323561 | 276769 | 2.44898 | 8.72353 | 1.68255 | 0.00353104 | 4890 | 9075.22ms | 7932 |

----
### Instruments Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2517.57 | 3004.7 | 0.288057 | 0.143027 | 191778 | 1.52682 | 5.16074 | 0.999244 | 0.00184808 | 2560 | 8916.24ms | 7932 |
| Jsonifier (two-stage) | 2(Loss) | true | 2461.13 | 3073.6 | 0.30864 | 0.0695413 | 230377 | 1.5613 | 4.96268 | 0.952472 | 0.00171546 | 2560 | 8912.92ms | 7932 |
| simdjson (reflection) | 3(Loss) | true | 1967.38 | 3844.98 | 0.301809 | 0.0871008 | 344742 | 1.9372 | 6.69592 | 1.00643 | 0.00283085 | 2560 | 9000.24ms | 7932 |
| simdjson (ondemand) | 4(Loss) | true | 1889.31 | 4003.88 | 0.338707 | 0.333285 | 58851.9 | 2.02577 | 6.88439 | 1.27521 | 0.00350755 | 320 | 8980.99ms | 7932 |
| Glaze | 5(Loss) | true | 1641.77 | 4607.57 | 0.232142 | 0.0234783 | 292880 | 2.30772 | 8.27496 | 1.57627 | 0.0037495 | 2560 | 9024.9ms | 7932 |

----
### Instruments Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7536.02 | 1170.45 | 0.119462 | 0.280088 | 312.815 | 0.547181 | 1.25181 | 0.225214 | 0.00117107 | 160 | 8683.09ms | 9249 |
| Glaze | 2(Loss) | true | 1990.74 | 4430.77 | 0.298594 | 0.342789 | 448086 | 1.90745 | 3.98562 | 0.675641 | 0.00122087 | 2560 | 9057.02ms | 9249 |
| simdjson (reflection) | 3(Loss) | true | 362.123 | 24357.9 | 0.140647 | 0.0190523 | 3.00456e+06 | 10.2215 | 39.0848 | 8.13553 | 0.0269468 | 2560 | 5671.38ms | 9249 |

----
### Instruments Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 8397.96 | 1050.32 | 0.104469 | 0.0148742 | 385.271 | 0.497035 | 1.19235 | 0.210942 | 0.000648719 | 320 | 8743.17ms | 9249 |
| Glaze | 2(Loss) | true | 2147.67 | 4107.03 | 0.219122 | 0.0144211 | 396036 | 1.77064 | 3.67997 | 0.613365 | 0.000786621 | 4890 | 9040.92ms | 9249 |
| simdjson (reflection) | 3(Loss) | true | 361.532 | 24397.7 | 0.201799 | 0.142117 | 6.2055e+06 | 10.2336 | 39.1043 | 8.14148 | 0.0269531 | 2560 | 5621.77ms | 9249 |

----
### Instruments Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 5075.5 | 877.295 | 0.768387 | 0.0817276 | 58164.8 | 0.832057 | 2.29985 | 0.509531 | 0.00233856 | 1280 | 8700.36ms | 4669 |
| Jsonifier (two-stage) | 2(Loss) | true | 3826.99 | 1163.5 | 0.228269 | 0.385274 | 282.154 | 1.07497 | 3.39409 | 0.427501 | 0.00281109 | 40 | 8726.99ms | 4669 |
| simdjson (reflection) | 3(Loss) | true | 3605.47 | 1234.99 | 0.20394 | 0.116534 | 507.481 | 1.13778 | 3.55322 | 0.585779 | 0.00352859 | 80 | 8715.13ms | 4669 |
| simdjson (ondemand) | 4(Loss) | true | 3254.1 | 1368.34 | 0.322132 | 0.670079 | 95008.6 | 1.23928 | 3.77576 | 0.6284 | 0.0040927 | 4890 | 8715.79ms | 4669 |
| Glaze | 5(Loss) | true | 2356.77 | 1889.32 | 0.282916 | 0.651849 | 139713 | 1.6739 | 7.05055 | 1.21718 | 0.00275866 | 4890 | 8781.21ms | 4669 |

----
### Instruments Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 5444.96 | 817.767 | 0.699078 | 0.31546 | 83666.2 | 0.781517 | 2.22725 | 0.491326 | 0.00171661 | 2560 | 8681.34ms | 4669 |
| Jsonifier (two-stage) | 2(Loss) | true | 4040.48 | 1102.03 | 0.192682 | 0.00680612 | 360.708 | 1.02802 | 3.32063 | 0.409295 | 0.00236132 | 80 | 8711.93ms | 4669 |
| simdjson (reflection) STATISTICAL TIE | 3(Tie) | true | 3692.09 | 1206.01 | 0.337167 | 0.556535 | 80853.9 | 1.1047 | 3.47633 | 0.567145 | 0.00307313 | 4890 | 8753.32ms | 4669 |
| simdjson (ondemand) STATISTICAL TIE | 3(Tie) | true | 3681.75 | 1209.4 | 0.284016 | 0.190539 | 471.938 | 1.11328 | 3.49668 | 0.569073 | 0.00357678 | 40 | 8716.52ms | 4669 |
| Glaze | 5(Loss) | true | 2579.76 | 1726.01 | 0.415556 | 0.239231 | 32925.2 | 1.54547 | 6.80681 | 1.15871 | 0.00231246 | 640 | 8774.95ms | 4669 |

----
### Instruments Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 6362.37 | 1188.95 | 0.363362 | 0.0210225 | 746.562 | 0.646706 | 1.8583 | 0.384014 | 0.00150971 | 40 | 8732.74ms | 7932 |
| Jsonifier (two-stage) | 2(Loss) | true | 5592.03 | 1352.74 | 0.199133 | 0.0267903 | 580.5 | 0.727551 | 2.3733 | 0.264498 | 0.00167045 | 80 | 8728.55ms | 7932 |
| simdjson (reflection) | 3(Loss) | true | 5106.02 | 1481.5 | 0.349466 | 0.395305 | 131075 | 0.785483 | 2.47693 | 0.366869 | 0.00226233 | 4890 | 8714.41ms | 7932 |
| simdjson (ondemand) | 4(Loss) | true | 4825.03 | 1567.77 | 0.323163 | 0.0706793 | 125522 | 0.827954 | 2.60792 | 0.391957 | 0.0024824 | 4890 | 8771.4ms | 7932 |
| Glaze | 5(Loss) | true | 3230.26 | 2341.78 | 0.185814 | 0.0373509 | 1514.73 | 1.21244 | 5.42562 | 0.997605 | 0.00166257 | 80 | 8843.32ms | 7932 |

----
### Instruments Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 6736.61 | 1122.9 | 0.406072 | 0.0653498 | 623.748 | 0.615675 | 1.81505 | 0.373298 | 0.0012397 | 30 | 8715.65ms | 7932 |
| Jsonifier (two-stage) | 2(Loss) | true | 5761.96 | 1312.84 | 0.553664 | 0.0340205 | 135257 | 0.702007 | 2.33006 | 0.253782 | 0.00119394 | 2560 | 8718.67ms | 7932 |
| simdjson (reflection) | 3(Loss) | true | 5341.26 | 1416.25 | 0.580458 | 0.0594858 | 173006 | 0.751769 | 2.43167 | 0.3559 | 0.00196317 | 2560 | 8738.5ms | 7932 |
| simdjson (ondemand) | 4(Loss) | true | 5238 | 1444.17 | 0.316904 | 0.0486854 | 102423 | 0.769242 | 2.44365 | 0.357035 | 0.00233823 | 4890 | 8794.11ms | 7932 |
| Glaze | 5(Loss) | true | 3413.91 | 2215.8 | 0.213408 | 0.176319 | 894.421 | 1.15026 | 5.27748 | 0.962809 | 0.00133321 | 40 | 8841.8ms | 7932 |

----
### Marine IK Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 634.777 | 6916.94 | 0.133433 | 0.15239 | 416546 | 5.91122 | 21.8718 | 4.43675 | 0.0101605 | 4890 | 9275.91ms | 4604 |
| Jsonifier (two-stage) | 2(Loss) | true | 591.385 | 7424.46 | 0.14901 | 0.186619 | 598510 | 6.3269 | 23.492 | 4.70441 | 0.009481 | 4890 | 9298.6ms | 4604 |
| simdjson (reflection) | 3(Loss) | true | 503.501 | 8720.38 | 0.233921 | 0.0089581 | 532620 | 7.43505 | 25.2307 | 5.17873 | 0.00976172 | 1280 | 9490.79ms | 4604 |
| Glaze | 4(Loss) | true | 459.032 | 9565.17 | 0.113861 | 0.0492831 | 580021 | 8.14624 | 34.0668 | 7.0757 | 0.00843612 | 4890 | 9522.63ms | 4604 |
| simdjson (ondemand) | 5(Loss) | true | 402.561 | 10907 | 0.155175 | 0.0532025 | 733318 | 9.25893 | 33.3161 | 6.86718 | 0.0149411 | 2560 | 9641.74ms | 4604 |

----
### Marine IK Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 747.513 | 5873.77 | 0.209815 | 0.012767 | 388818 | 5.03122 | 18.2471 | 3.59568 | 0.00750333 | 2560 | 9283.5ms | 4604 |
| Jsonifier (two-stage) | 2(Loss) | true | 697.167 | 6297.94 | 0.181984 | 0.336826 | 336282 | 5.41129 | 19.9801 | 3.88771 | 0.00705891 | 2560 | 9338.38ms | 4604 |
| simdjson (reflection) | 3(Loss) | true | 574.919 | 7637.1 | 0.245181 | 0.0832955 | 10518.4 | 6.57711 | 23.1072 | 4.68825 | 0.00818129 | 30 | 9507.27ms | 4604 |
| Glaze | 4(Loss) | true | 516.572 | 8499.72 | 0.141268 | 0.123661 | 705022 | 7.23487 | 29.9265 | 6.10361 | 0.00911353 | 4890 | 9531.05ms | 4604 |
| simdjson (ondemand) | 5(Loss) | true | 443.933 | 9890.49 | 0.109637 | 0.0744283 | 574987 | 8.42407 | 29.736 | 6.05915 | 0.0157696 | 4890 | 9707.26ms | 4604 |

----
### Marine IK Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1815.06 | 2584.03 | 0.348421 | 0.0789421 | 103757 | 2.13943 | 5.0732 | 0.708012 | 0.00224192 | 1280 | 8892.43ms | 4918 |
| simdjson (reflection) | 2(Loss) | true | 1281.63 | 3659.53 | 0.34317 | 0.144065 | 201873 | 2.98134 | 9.60797 | 0.754779 | 0.00204161 | 1280 | 8967.09ms | 4918 |
| Glaze | 3(Loss) | true | 850.243 | 5164.07 | 0.420943 | 0.240212 | 18901.3 | 4.46056 | 13.0285 | 1.12489 | 0.00216116 | 40 | 9095.29ms | 4604 |

----
### Marine IK Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1939.64 | 2418.07 | 0.178872 | 0.185238 | 11972.9 | 2.01678 | 4.97214 | 0.683815 | 0.00142906 | 640 | 8886.65ms | 4918 |
| simdjson (reflection) | 2(Loss) | true | 1330.92 | 3524 | 0.328258 | 0.00567569 | 5352.56 | 2.9003 | 9.50752 | 0.730988 | 0.00142334 | 40 | 8963.67ms | 4918 |
| Glaze | 3(Loss) | true | 936.491 | 4688.48 | 0.237504 | 0.0231339 | 39678.5 | 4.07706 | 12.3905 | 0.983927 | 0.00152042 | 320 | 9052.89ms | 4604 |

----
### Marine IK Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 2094.32 | 8308.1 | 0.374364 | 0.0208588 | 29021.1 | 1.80062 | 6.7066 | 1.23886 | 0.00234585 | 30 | 9503.35ms | 18245 |
| Jsonifier | 2(Loss) | true | 1827.6 | 9520.59 | 0.112745 | 0.0400252 | 563414 | 2.04472 | 7.89362 | 1.66259 | 0.00348033 | 4890 | 9592.76ms | 18245 |
| simdjson (reflection) | 3(Loss) | true | 1805.29 | 9638.21 | 0.13391 | 0.313796 | 814568 | 2.06719 | 7.16399 | 1.36465 | 0.00213529 | 4890 | 9585.01ms | 18245 |
| simdjson (ondemand) | 4(Loss) | true | 1476.08 | 11787.8 | 0.165206 | 0.0435939 | 970868 | 2.51833 | 9.06723 | 1.75796 | 0.00387902 | 2560 | 5006.28ms | 18245 |
| Glaze | 5(Loss) | true | 1290.84 | 13479.4 | 0.365328 | 0.0821412 | 775992 | 2.88593 | 12.4243 | 2.46224 | 0.0050209 | 320 | 5104.01ms | 18245 |

----
### Marine IK Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 2357.05 | 7382.01 | 0.286955 | 0.00674102 | 574365 | 1.59348 | 5.79567 | 1.0285 | 0.00186455 | 1280 | 9450.38ms | 18245 |
| Jsonifier | 2(Loss) | true | 2059.68 | 8447.79 | 0.131754 | 0.228899 | 605795 | 1.80484 | 6.91932 | 1.43793 | 0.0030271 | 4890 | 9609.63ms | 18245 |
| simdjson (reflection) | 3(Loss) | true | 2026.83 | 8584.72 | 0.254078 | 0.256434 | 608970 | 1.84776 | 6.51664 | 1.2151 | 0.00163799 | 1280 | 9615.59ms | 18245 |
| simdjson (ondemand) | 4(Loss) | true | 1632.73 | 10656.9 | 0.243045 | 0.391139 | 858705 | 2.28003 | 8.19581 | 1.5635 | 0.00371292 | 1280 | 5009.15ms | 18245 |
| Glaze | 5(Loss) | true | 1401.43 | 12415.8 | 0.241411 | 0.155917 | 574964 | 2.66588 | 11.3503 | 2.21132 | 0.00431 | 640 | 5091.44ms | 18245 |

----
### Marine IK Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4823.68 | 4921.52 | 0.270451 | 0.0892364 | 453541 | 0.782029 | 1.81794 | 0.334753 | 0.000486583 | 2560 | 9131.27ms | 24893 |
| Glaze | 2(Loss) | true | 2316.17 | 10120.3 | 0.203098 | 0.0233573 | 1.08153e+06 | 1.60945 | 4.08166 | 0.519875 | 0.000632845 | 2560 | 9623.94ms | 24579 |
| simdjson (reflection) | 3(Loss) | true | 393.731 | 60294.5 | 0.430152 | 0.0251411 | 4.30506e+07 | 9.35843 | 34.238 | 5.33789 | 0.00879 | 640 | 7497.36ms | 24893 |

----
### Marine IK Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 5003.43 | 4744.71 | 0.376168 | 0.202212 | 50968.8 | 0.759721 | 1.79826 | 0.330093 | 0.000336189 | 160 | 9096.7ms | 24893 |
| Glaze | 2(Loss) | true | 2714.12 | 8636.46 | 0.162789 | 0.419508 | 966559 | 1.3761 | 3.89524 | 0.481224 | 0.000458644 | 4890 | 9506.98ms | 24579 |
| simdjson (reflection) | 3(Loss) | true | 398.529 | 59568.6 | 0.296179 | 0.0569961 | 3.98432e+07 | 9.2601 | 34.2392 | 5.33893 | 0.00987222 | 1280 | 7450.51ms | 24893 |

----
### Marine IK Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 6628.06 | 662.444 | 0.451484 | 0.334167 | 22899.3 | 0.664227 | 1.2765 | 0.216551 | 0.00212511 | 2560 | 8677.97ms | 4604 |
| Glaze | 2(Loss) | true | 4229.92 | 1038.01 | 0.421409 | 0.0206134 | 93566.9 | 0.978324 | 3.10948 | 0.513685 | 0.00214115 | 4890 | 8695.84ms | 4604 |
| Jsonifier (two-stage) | 3(Loss) | true | 3594.95 | 1221.36 | 0.428537 | 0.774539 | 133959 | 1.12662 | 3.80799 | 0.356212 | 0.00220112 | 4890 | 8725.59ms | 4604 |
| simdjson (ondemand) STATISTICAL TIE | 4(Tie) | true | 3120.56 | 1407.03 | 0.883858 | 0.291855 | 197961 | 1.27608 | 4.64075 | 0.854041 | 0.00348966 | 1280 | 8816.9ms | 4604 |
| simdjson (reflection) STATISTICAL TIE | 4(Tie) | true | 3054.78 | 1437.33 | 0.814065 | 0.427962 | 175243 | 1.30272 | 4.61859 | 0.841008 | 0.00320798 | 1280 | 8788.04ms | 4604 |

----
### Marine IK Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7379.07 | 595.023 | 0.658458 | 0.398435 | 75064.1 | 0.603514 | 1.20721 | 0.199175 | 0.00173975 | 4890 | 8669.47ms | 4604 |
| Glaze | 2(Loss) | true | 4435.6 | 989.881 | 0.402651 | 0.136481 | 77684 | 0.935491 | 3.03041 | 0.495222 | 0.00164043 | 4890 | 8677.52ms | 4604 |
| Jsonifier (two-stage) | 3(Loss) | true | 3720.02 | 1180.3 | 0.446808 | 0.11605 | 135998 | 1.09729 | 3.7374 | 0.338836 | 0.00187189 | 4890 | 8717.85ms | 4604 |
| simdjson (reflection) | 4(Loss) | true | 3283.44 | 1337.23 | 1.21326 | 1.21177 | 336921 | 1.21341 | 4.54214 | 0.823198 | 0.00269552 | 1280 | 8766.46ms | 4604 |
| simdjson (ondemand) | 5(Loss) | true | 3156.95 | 1390.81 | 0.61862 | 0.416183 | 94752.9 | 1.27395 | 4.55821 | 0.835144 | 0.00304559 | 1280 | 8788.44ms | 4604 |

----
### Marine IK Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 12773.8 | 1362.14 | 0.717447 | 0.515015 | 122246 | 0.314212 | 0.754124 | 0.11066 | 0.000548309 | 1280 | 8812.57ms | 18245 |
| Glaze | 2(Loss) | true | 8760.33 | 1986.2 | 0.302862 | 0.0498346 | 176948 | 0.44723 | 1.55714 | 0.230858 | 0.000780066 | 4890 | 8821.13ms | 18245 |
| simdjson (reflection) | 3(Loss) | true | 8204.98 | 2120.64 | 0.139844 | 0.0796385 | 703.576 | 0.480739 | 1.89477 | 0.255577 | 0.000822828 | 80 | 8817.32ms | 18245 |
| Jsonifier (two-stage) | 4(Loss) | true | 8006.01 | 2173.34 | 0.862129 | 0.569425 | 449376 | 0.482632 | 1.55982 | 0.11099 | 0.000604618 | 1280 | 8860.84ms | 18245 |
| simdjson (ondemand) | 5(Loss) | true | 7658.3 | 2272.02 | 0.936525 | 0.0522937 | 289762 | 0.507524 | 1.90036 | 0.258866 | 0.000932619 | 640 | 8868.48ms | 18245 |

----
### Marine IK Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 15011.8 | 1159.08 | 0.324662 | 0.471563 | 566.43 | 0.275274 | 0.736202 | 0.106276 | 0.000439847 | 40 | 8777.7ms | 18245 |
| Glaze | 2(Loss) | true | 9092.45 | 1913.65 | 0.260689 | 0.221791 | 121697 | 0.43163 | 1.53741 | 0.226144 | 0.000667869 | 4890 | 8829.77ms | 18245 |
| Jsonifier (two-stage) STATISTICAL TIE | 3(Tie) | true | 8167.1 | 2130.47 | 0.395118 | 0.285936 | 346510 | 0.473823 | 1.54201 | 0.106605 | 0.000494743 | 4890 | 8835.14ms | 18245 |
| simdjson (reflection) STATISTICAL TIE | 3(Tie) | true | 8104.16 | 2147.02 | 0.398051 | 0.359992 | 186977 | 0.482256 | 1.87547 | 0.251083 | 0.000713594 | 2560 | 8846.23ms | 18245 |
| simdjson (ondemand) | 5(Loss) | true | 7876.19 | 2209.16 | 0.774355 | 1.33263 | 23411.3 | 0.494072 | 1.87953 | 0.254097 | 0.000822143 | 80 | 8846.15ms | 18245 |

----
### Mesh Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 698.992 | 1663.15 | 0.251405 | 0.530918 | 699.31 | 5.64077 | 18.42 | 3.68007 | 0.0142535 | 40 | 8753.39ms | 1219 |
| Jsonifier (two-stage) | 2(Loss) | true | 644.7 | 1803.21 | 0.388445 | 0.604121 | 125600 | 6.09739 | 19.9722 | 3.84907 | 0.013038 | 2560 | 8767.27ms | 1219 |
| Glaze | 3(Loss) | true | 538.731 | 2157.9 | 0.366277 | 0.106092 | 159927 | 7.23383 | 27.895 | 5.40362 | 0.0132434 | 2560 | 8839.26ms | 1219 |
| simdjson (reflection) | 4(Loss) | true | 501.439 | 2318.39 | 0.539357 | 0.186901 | 25017.5 | 7.75582 | 24.0984 | 4.75636 | 0.0147047 | 160 | 8879.18ms | 1219 |
| simdjson (ondemand) | 5(Loss) | true | 489.212 | 2376.33 | 0.28705 | 0.00280324 | 227530 | 7.89293 | 26.831 | 4.80968 | 0.0120743 | 4890 | 8848.37ms | 1219 |

----
### Mesh Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 780.934 | 1488.64 | 0.421227 | 0.0874091 | 50329.3 | 5.12874 | 16.936 | 3.2781 | 0.0127884 | 1280 | 8754.9ms | 1219 |
| Jsonifier (two-stage) | 2(Loss) | true | 711.532 | 1633.84 | 0.270527 | 0.367062 | 95531.8 | 5.58761 | 18.484 | 3.44627 | 0.0102275 | 4890 | 8782.5ms | 1219 |
| Glaze | 3(Loss) | true | 705.814 | 1647.08 | 0.168275 | 0.117011 | 1229.1 | 5.65137 | 21.452 | 3.96062 | 0.0122949 | 160 | 8797.78ms | 1219 |
| simdjson (ondemand) | 4(Loss) | true | 633.369 | 1835.47 | 0.451005 | 0.169755 | 87713.8 | 6.21633 | 20.1321 | 3.32322 | 0.0106145 | 1280 | 8865.37ms | 1219 |
| simdjson (reflection) | 5(Loss) | true | 581.544 | 1999.04 | 0.266078 | 1.03514 | 18106.8 | 6.73535 | 20.9319 | 4.02953 | 0.0123552 | 640 | 8855.22ms | 1219 |

----
### Mesh Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1158.8 | 1029.55 | 0.183218 | 0.307439 | 284.656 | 3.58253 | 11.0353 | 1.32872 | 0.00852318 | 80 | 8775.16ms | 1251 |
| simdjson (reflection) | 2(Loss) | true | 995.919 | 1197.94 | 0.76941 | 0.0725733 | 217482 | 4.04638 | 11.0504 | 0.884094 | 0.00887072 | 2560 | 8800.17ms | 1251 |
| Glaze | 3(Loss) | true | 828.544 | 1359.36 | 0.163186 | 0.0154048 | 1574.66 | 4.86017 | 12.8908 | 1.04403 | 0.00857324 | 320 | 8764.45ms | 1181 |

----
### Mesh Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1290.8 | 924.269 | 0.15213 | 0.0709517 | 316.336 | 3.2381 | 10.6315 | 1.23102 | 0.00542066 | 160 | 8793.17ms | 1251 |
| simdjson (reflection) | 2(Loss) | true | 1136.09 | 1050.13 | 0.199046 | 0.109034 | 699.058 | 3.6523 | 10.6251 | 0.784972 | 0.00582034 | 160 | 8761.81ms | 1251 |
| Glaze | 3(Loss) | true | 924.505 | 1218.26 | 0.227071 | 0.0626283 | 1224.41 | 4.39165 | 12.3461 | 0.917136 | 0.00558848 | 160 | 8754.44ms | 1181 |

----
### Mesh Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 1092.69 | 1882.58 | 0.223357 | 0.137587 | 5657.92 | 3.61166 | 11.8108 | 2.23737 | 0.00866076 | 320 | 8860.6ms | 2157 |
| Jsonifier | 2(Loss) | true | 945.115 | 2176.53 | 0.300925 | 0.463526 | 209776 | 4.09173 | 14.4094 | 2.70932 | 0.0104257 | 4890 | 8855.5ms | 2157 |
| simdjson (reflection) | 3(Loss) | true | 848.122 | 2425.45 | 0.698366 | 0.177537 | 183624 | 4.56602 | 14.0117 | 2.71026 | 0.00849342 | 640 | 8867.78ms | 2157 |
| simdjson (ondemand) | 4(Loss) | true | 823.292 | 2498.6 | 0.276397 | 0.117082 | 233222 | 4.67847 | 15.5559 | 2.74038 | 0.00686944 | 4890 | 8876.5ms | 2157 |
| Glaze | 5(Loss) | true | 810.942 | 2536.65 | 0.253772 | 0.146254 | 202636 | 4.73284 | 19.197 | 3.8076 | 0.0073924 | 4890 | 8911.61ms | 2157 |

----
### Mesh Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (ondemand) | 1(Win) | true | 1143.59 | 1798.78 | 0.22078 | 0.0149384 | 2523.47 | 3.43536 | 11.7815 | 1.90271 | 0.00604717 | 160 | 8838.04ms | 2157 |
| Jsonifier (two-stage) STATISTICAL TIE | 2(Tie) | true | 1093.3 | 1881.53 | 0.475902 | 0.440739 | 205257 | 3.56479 | 10.9699 | 2.00974 | 0.00724857 | 2560 | 8866.52ms | 2157 |
| Jsonifier STATISTICAL TIE | 2(Tie) | true | 1086.38 | 1893.51 | 0.427018 | 0.308496 | 167366 | 3.59932 | 12.9666 | 2.36254 | 0.00778008 | 2560 | 8882.58ms | 2157 |
| simdjson (reflection) | 4(Loss) | true | 1030.91 | 1995.41 | 0.23376 | 0.243404 | 3481.16 | 3.79772 | 12.2443 | 2.30413 | 0.00722068 | 160 | 8900.27ms | 2157 |
| Glaze | 5(Loss) | true | 1018.5 | 2019.71 | 0.164766 | 0.0738224 | 54153.5 | 3.86786 | 15.7005 | 3.01576 | 0.00645703 | 4890 | 8832.55ms | 2157 |

----
### Mesh Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2070.75 | 1181.76 | 0.381017 | 0.503674 | 99141.5 | 1.96378 | 5.99962 | 0.799301 | 0.00420594 | 4890 | 8755ms | 2566 |
| Glaze | 2(Loss) | true | 1178.11 | 2029.4 | 0.327941 | 0.48079 | 113388 | 3.30965 | 8.66933 | 1.02912 | 0.00412828 | 2560 | 8862.04ms | 2507 |
| simdjson (reflection) | 3(Loss) | true | 219.334 | 11157.1 | 0.121326 | 0.0809613 | 896021 | 16.978 | 59.228 | 8.57678 | 0.0170854 | 4890 | 9713.92ms | 2566 |

----
### Mesh Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2337.38 | 1046.95 | 0.334212 | 0.133122 | 59869.7 | 1.77158 | 5.80204 | 0.750977 | 0.00236043 | 4890 | 8700.92ms | 2566 |
| Glaze | 2(Loss) | true | 1309.33 | 1826.02 | 0.337077 | 0.0764781 | 185259 | 2.99694 | 7.84684 | 0.845237 | 0.00253385 | 4890 | 8841.48ms | 2507 |
| simdjson (reflection) | 3(Loss) | true | 218.81 | 11183.8 | 0.211334 | 0.0303919 | 715033 | 16.976 | 59.1093 | 8.54443 | 0.0170398 | 1280 | 5000.45ms | 2566 |

----
### Mesh Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1770.49 | 656.615 | 0.359066 | 0.245028 | 27181.8 | 2.48978 | 5.73011 | 1.05496 | 0.0103961 | 4890 | 8675.55ms | 1219 |
| Glaze | 2(Loss) | true | 1677.65 | 692.95 | 0.212345 | 0.137283 | 173.213 | 2.5968 | 7.23954 | 1.32896 | 0.00815217 | 80 | 8714.1ms | 1219 |
| Jsonifier (two-stage) | 3(Loss) | true | 1558.86 | 745.756 | 0.2948 | 0.0369646 | 23635 | 2.7725 | 7.13866 | 1.08368 | 0.00983793 | 4890 | 8689.18ms | 1219 |
| simdjson (reflection) | 4(Loss) | true | 1409.52 | 824.767 | 0.46254 | 0.271519 | 436.599 | 3.04066 | 7.34947 | 1.27892 | 0.013563 | 30 | 8683.22ms | 1219 |
| simdjson (ondemand) | 5(Loss) | true | 1324.61 | 877.641 | 0.754303 | 0.765306 | 14024.1 | 3.17888 | 8.43724 | 1.38802 | 0.0100851 | 320 | 8705.6ms | 1219 |

----
### Mesh Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Glaze | 1(Win) | true | 2222.9 | 522.979 | 0.6124 | 0.49941 | 26259 | 2.04704 | 6.02461 | 1.04102 | 0.00493072 | 2560 | 8669.43ms | 1219 |
| Jsonifier | 2(Loss) | true | 2165.46 | 536.85 | 0.17841 | 0.72428 | 36.6949 | 2.11378 | 5.53651 | 1.00574 | 0.00818294 | 40 | 8655.31ms | 1219 |
| simdjson (ondemand) | 3(Loss) | true | 1840.05 | 631.793 | 0.380851 | 0.922372 | 7410.87 | 2.41449 | 7.03692 | 1.08614 | 0.0064192 | 1280 | 8677.86ms | 1219 |
| Jsonifier (two-stage) | 4(Loss) | true | 1728.34 | 672.629 | 0.382211 | 1.60473 | 32319.6 | 2.53686 | 6.94506 | 1.03446 | 0.00657333 | 4890 | 8637.54ms | 1219 |
| simdjson (reflection) | 5(Loss) | true | 1479 | 786.024 | 0.329019 | 0.864674 | 17122 | 2.90909 | 7.19114 | 1.23954 | 0.0104453 | 2560 | 8708.5ms | 1219 |

----
### Mesh Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 2526.38 | 814.237 | 0.341106 | 0.195349 | 617.12 | 1.69688 | 4.38062 | 0.617061 | 0.00614859 | 80 | 8654.47ms | 2157 |
| Jsonifier | 2(Loss) | true | 2487.17 | 827.075 | 0.239922 | 0.0423357 | 1260.03 | 1.72141 | 4.11961 | 0.741771 | 0.00730905 | 320 | 8665.61ms | 2157 |
| simdjson (ondemand) STATISTICAL TIE | 3(Tie) | true | 2401.13 | 856.712 | 0.689616 | 0.173328 | 2792.38 | 1.77111 | 5.16087 | 0.806676 | 0.00555169 | 80 | 8700.27ms | 2157 |
| Glaze STATISTICAL TIE | 3(Tie) | true | 2386.01 | 862.141 | 0.239792 | 0.135384 | 1367.65 | 1.77666 | 5.33333 | 0.996291 | 0.00477805 | 320 | 8710.74ms | 2157 |
| simdjson (reflection) | 5(Loss) | true | 2311.22 | 890.041 | 0.504167 | 2.18343 | 25773.8 | 1.83605 | 4.54613 | 0.745016 | 0.00773282 | 1280 | 8704.55ms | 2157 |

----
### Mesh Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (ondemand) STATISTICAL TIE | 1(Tie) | true | 3104.95 | 662.516 | 0.484737 | 0.0268934 | 3300.31 | 1.43075 | 4.36949 | 0.636069 | 0.00370596 | 320 | 8677.04ms | 2157 |
| Glaze STATISTICAL TIE | 1(Tie) | true | 3077.55 | 668.413 | 0.2143 | 0.0280437 | 164.144 | 1.43135 | 4.60732 | 0.833102 | 0.00307719 | 80 | 8667.3ms | 2157 |
| Jsonifier | 3(Loss) | true | 2872.07 | 716.234 | 0.245703 | 0.0178919 | 991.02 | 1.519 | 3.99954 | 0.7121 | 0.00546621 | 320 | 8624.69ms | 2157 |
| Jsonifier (two-stage) | 4(Loss) | true | 2833.18 | 726.066 | 0.378838 | 0.910223 | 9684.36 | 1.53671 | 4.27121 | 0.589244 | 0.00403555 | 1280 | 8667.75ms | 2157 |
| simdjson (reflection) | 5(Loss) | true | 2616.15 | 786.3 | 0.455747 | 0.11884 | 385.252 | 1.64948 | 4.45665 | 0.722763 | 0.00577963 | 30 | 8657.2ms | 2157 |

----
### Semantic Scholar Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1595.62 | 2062.01 | 0.333654 | 0.367719 | 231463 | 2.44176 | 6.13537 | 1.07449 | 0.00308788 | 4890 | 8792.11ms | 3450 |
| simdjson (reflection) STATISTICAL TIE | 2(Tie) | true | 1483.13 | 2218.4 | 0.568052 | 0.190392 | 203265 | 2.62335 | 7.80261 | 1.34145 | 0.00466553 | 1280 | 8836.15ms | 3450 |
| Jsonifier (two-stage) STATISTICAL TIE | 2(Tie) | true | 1473.59 | 2232.76 | 0.304917 | 0.180734 | 226650 | 2.64387 | 7.61073 | 1.30087 | 0.00294935 | 4890 | 8842.29ms | 3450 |
| Glaze | 4(Loss) | true | 1291.33 | 2547.9 | 0.302357 | 0.0209367 | 1780.44 | 3.01771 | 11.1009 | 2.13623 | 0.00454106 | 30 | 8850.44ms | 3450 |
| simdjson (ondemand) | 5(Loss) | true | 1209.53 | 2720.22 | 0.323555 | 0.0975279 | 198310 | 3.17916 | 8.76116 | 1.79768 | 0.00789742 | 2560 | 8917.38ms | 3450 |

----
### Semantic Scholar Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1816.42 | 1811.35 | 0.246713 | 0.307066 | 97655.9 | 2.18164 | 5.38059 | 0.873915 | 0.00305889 | 4890 | 8805.24ms | 3450 |
| Jsonifier (two-stage) | 2(Loss) | true | 1657.12 | 1985.47 | 0.548407 | 0.918024 | 303511 | 2.36004 | 6.90348 | 1.11131 | 0.00317403 | 2560 | 8837.87ms | 3450 |
| simdjson (reflection) | 3(Loss) | true | 1633.08 | 2014.71 | 0.363184 | 0.0161181 | 261810 | 2.39153 | 7.10667 | 1.15305 | 0.00369396 | 4890 | 8889.22ms | 3450 |
| Glaze | 4(Loss) | true | 1493.75 | 2202.63 | 0.230257 | 0.399872 | 125782 | 2.60847 | 9.72175 | 1.78696 | 0.00427486 | 4890 | 8836.43ms | 3450 |
| simdjson (ondemand) | 5(Loss) | true | 1448.53 | 2271.39 | 0.310566 | 0.261115 | 127389 | 2.69816 | 7.33768 | 1.4458 | 0.00828374 | 2560 | 8895.28ms | 3450 |

----
### Semantic Scholar Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier STATISTICAL TIE | 1(Tie) | true | 5943.89 | 553.539 | 0.678456 | 0.315642 | 36106.1 | 0.756552 | 1.36058 | 0.22058 | 0.00265229 | 2560 | 8682.57ms | 3450 |
| simdjson (reflection) STATISTICAL TIE | 1(Tie) | true | 5927.44 | 555.075 | 0.188716 | 0.173701 | 175.567 | 0.772984 | 1.57246 | 0.254493 | 0.0026087 | 160 | 8681.74ms | 3450 |
| Glaze | 3(Loss) | true | 3426.82 | 960.125 | 0.556181 | 0.274151 | 2281.28 | 1.22949 | 3.52 | 0.563188 | 0.00303623 | 80 | 8713.55ms | 3450 |

----
### Semantic Scholar Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 8827.89 | 372.702 | 1.44684 | 0.155922 | 74440.3 | 0.555491 | 1.19565 | 0.182899 | 0.00145505 | 2560 | 8637.47ms | 3450 |
| simdjson (reflection) | 2(Loss) | true | 7836.44 | 419.856 | 0.0937286 | 0.0639691 | 24.7779 | 0.617873 | 1.41014 | 0.217101 | 0.00144928 | 160 | 8627.88ms | 3450 |
| Glaze | 3(Loss) | true | 4553.92 | 722.493 | 0.305807 | 0.250803 | 23871 | 0.95841 | 2.90986 | 0.426087 | 0.00160238 | 4890 | 8683.21ms | 3450 |

----
### Semantic Scholar Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1823.88 | 2259.38 | 0.403774 | 0.282365 | 213056 | 2.12608 | 5.96112 | 1.03124 | 0.00305711 | 2560 | 8870.86ms | 4321 |
| simdjson (reflection) | 2(Loss) | true | 1727.21 | 2385.83 | 0.284498 | 0.780245 | 225293 | 2.24061 | 6.46934 | 1.09142 | 0.00395822 | 4890 | 8874.81ms | 4321 |
| Jsonifier (two-stage) | 3(Loss) | true | 1598.12 | 2578.55 | 0.592588 | 0.418922 | 298859 | 2.40936 | 6.63689 | 1.09743 | 0.00247501 | 1280 | 8920.05ms | 4321 |
| simdjson (ondemand) | 4(Loss) | true | 1448.39 | 2845.1 | 0.488182 | 1.00341 | 246927 | 2.6553 | 7.19926 | 1.44828 | 0.00654706 | 1280 | 8984.25ms | 4321 |
| Glaze | 5(Loss) | true | 1404.92 | 2933.15 | 0.286414 | 0.311199 | 180674 | 2.73963 | 10.7239 | 2.03471 | 0.00364327 | 2560 | 8898.71ms | 4321 |

----
### Semantic Scholar Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2090.22 | 1971.48 | 0.372987 | 0.0864718 | 17303 | 1.88701 | 5.39736 | 0.879889 | 0.00284295 | 320 | 8875.91ms | 4321 |
| simdjson (reflection) | 2(Loss) | true | 1925.91 | 2139.68 | 0.449321 | 0.702174 | 236620 | 2.02059 | 5.90651 | 0.938674 | 0.00327281 | 2560 | 8903.9ms | 4321 |
| Jsonifier (two-stage) | 3(Loss) | true | 1741.39 | 2366.4 | 0.465281 | 0.334029 | 310346 | 2.22362 | 6.03333 | 0.937283 | 0.0023461 | 2560 | 8971.81ms | 4321 |
| Glaze STATISTICAL TIE | 4(Tie) | true | 1637.65 | 2516.3 | 0.382423 | 0.124367 | 3704.01 | 2.38157 | 9.5987 | 1.75376 | 0.00387642 | 40 | 8885.87ms | 4321 |
| simdjson (ondemand) STATISTICAL TIE | 4(Tie) | true | 1628.55 | 2530.37 | 0.762647 | 0.2254 | 119170 | 2.37379 | 6.05925 | 1.16593 | 0.00647492 | 320 | 8937.47ms | 4321 |

----
### Semantic Scholar Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 6574.13 | 675.131 | 0.507539 | 0.353308 | 1878.61 | 0.668516 | 1.37043 | 0.223893 | 0.00192711 | 160 | 8689.06ms | 4654 |
| Glaze | 2(Loss) | true | 2217.64 | 2001.41 | 0.289034 | 0.461422 | 85665.8 | 1.77501 | 3.87752 | 0.626128 | 0.00207088 | 2560 | 8883.23ms | 4654 |
| simdjson (reflection) | 3(Loss) | true | 423.919 | 10469.9 | 0.269737 | 0.0171503 | 1.02089e+06 | 8.70875 | 31.6109 | 7.23679 | 0.0141399 | 1280 | 9693.38ms | 4654 |

----
### Semantic Scholar Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7972.28 | 556.729 | 1.42387 | 1.67462 | 80433.7 | 0.566568 | 1.26902 | 0.199614 | 0.00107737 | 1280 | 8724.82ms | 4654 |
| Glaze | 2(Loss) | true | 2469.9 | 1796.99 | 0.33936 | 0.0241421 | 181854 | 1.59047 | 3.43189 | 0.523636 | 0.0012396 | 4890 | 8890.6ms | 4654 |
| simdjson (reflection) | 3(Loss) | true | 417.659 | 10626.9 | 0.267078 | 0.26089 | 1.03109e+06 | 8.8559 | 31.5049 | 7.21509 | 0.0144417 | 1280 | 9724.37ms | 4654 |

----
### Semantic Scholar Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) STATISTICAL TIE | 1(Tie) | true | 3728.14 | 882.525 | 0.916121 | 1.52314 | 20917.5 | 1.13494 | 2.74087 | 0.430145 | 0.00289855 | 320 | 8728.88ms | 3450 |
| Jsonifier STATISTICAL TIE | 1(Tie) | true | 3710.59 | 886.698 | 0.834526 | 1.77542 | 140175 | 1.11886 | 2.17855 | 0.463769 | 0.00292505 | 2560 | 8777.88ms | 3450 |
| simdjson (ondemand) STATISTICAL TIE | 3(Tie) | true | 2914.29 | 1128.98 | 0.461155 | 0.592251 | 132549 | 1.39362 | 2.99102 | 0.454785 | 0.00413058 | 4890 | 8753.66ms | 3450 |
| simdjson (reflection) STATISTICAL TIE | 3(Tie) | true | 2872.75 | 1145.31 | 0.622384 | 0.112595 | 130077 | 1.40832 | 3.10493 | 0.475653 | 0.00358265 | 2560 | 8778.53ms | 3450 |
| Glaze | 5(Loss) | true | 2110.97 | 1558.61 | 0.766969 | 0.480086 | 45727.6 | 1.89075 | 6.72435 | 1.07797 | 0.0031721 | 320 | 8836.68ms | 3450 |

----
### Semantic Scholar Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4318.57 | 761.868 | 0.611931 | 1.00835 | 55642.2 | 0.99731 | 2.05246 | 0.429855 | 0.00232462 | 2560 | 8729.11ms | 3450 |
| Jsonifier (two-stage) | 2(Loss) | true | 4244.54 | 775.155 | 0.590185 | 0.61309 | 13394.7 | 1.00804 | 2.61478 | 0.396232 | 0.00231929 | 640 | 8707.64ms | 3450 |
| simdjson (reflection) STATISTICAL TIE | 3(Tie) | true | 3592.21 | 915.921 | 0.379709 | 0.695211 | 59146.2 | 1.17025 | 2.97856 | 0.441451 | 0.00318034 | 4890 | 8730.62ms | 3450 |
| simdjson (ondemand) STATISTICAL TIE | 3(Tie) | true | 3572.73 | 920.914 | 0.703327 | 0.499783 | 26849.3 | 1.17923 | 2.74058 | 0.398261 | 0.00325996 | 640 | 8779.74ms | 3450 |
| Glaze | 5(Loss) | true | 2225.15 | 1478.63 | 0.567447 | 0.157704 | 180224 | 1.78447 | 6.47536 | 1.02203 | 0.00260779 | 2560 | 8802.8ms | 3450 |

----
### Semantic Scholar Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 4740.53 | 869.275 | 0.259433 | 0.0738708 | 203.435 | 0.897171 | 2.44619 | 0.352928 | 0.00230849 | 40 | 8709.91ms | 4321 |
| Jsonifier | 2(Loss) | true | 4263.87 | 966.453 | 0.388149 | 0.256362 | 36024.6 | 0.978707 | 2.23143 | 0.463088 | 0.00254842 | 2560 | 8716.52ms | 4321 |
| simdjson (ondemand) | 3(Loss) | true | 3936.6 | 1046.8 | 0.396899 | 0.119767 | 84410.1 | 1.05144 | 2.58876 | 0.374683 | 0.0031583 | 4890 | 8694.16ms | 4321 |
| simdjson (reflection) | 4(Loss) | true | 3825.54 | 1077.19 | 0.436432 | 1.26552 | 56579.1 | 1.07913 | 2.6797 | 0.391345 | 0.00295731 | 2560 | 8693.35ms | 4321 |
| Glaze | 5(Loss) | true | 2436.69 | 1691.16 | 0.365531 | 0.399735 | 186863 | 1.62053 | 6.45083 | 1.09165 | 0.00255451 | 4890 | 8774.14ms | 4321 |

----
### Semantic Scholar Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 4970.87 | 828.996 | 0.927488 | 1.17512 | 151343 | 0.844424 | 2.34552 | 0.325851 | 0.00185703 | 2560 | 8720.13ms | 4321 |
| Jsonifier | 2(Loss) | true | 4579.6 | 899.823 | 0.229524 | 0.267991 | 20858.3 | 0.921623 | 2.13053 | 0.436012 | 0.00208555 | 4890 | 8748.57ms | 4321 |
| simdjson (ondemand) | 3(Loss) | true | 4420.6 | 932.188 | 0.905372 | 0.192054 | 22793.5 | 0.953798 | 2.3888 | 0.329553 | 0.00271928 | 320 | 8693.36ms | 4321 |
| simdjson (reflection) | 4(Loss) | true | 3730.19 | 1104.72 | 0.914659 | 1.47353 | 65343.8 | 1.10126 | 2.5788 | 0.364036 | 0.00267046 | 640 | 8693.75ms | 4321 |
| Glaze | 5(Loss) | true | 2577.05 | 1599.05 | 0.376536 | 0.177914 | 1450.1 | 1.55085 | 6.2467 | 1.04652 | 0.00252835 | 40 | 8808.61ms | 4321 |

----
### Twitter Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1329.99 | 2071.57 | 0.263097 | 0.580707 | 891.151 | 2.94727 | 5.33887 | 0.950848 | 0.00380755 | 30 | 8804.19ms | 2889 |
| Glaze | 2(Loss) | true | 1250.99 | 2202.39 | 0.354933 | 0.205027 | 156430 | 3.11216 | 8.84631 | 1.58671 | 0.0048173 | 2560 | 8782.92ms | 2889 |
| simdjson (reflection) | 3(Loss) | true | 1200.84 | 2294.37 | 0.448596 | 0.0917488 | 271192 | 3.22033 | 8.01938 | 1.26134 | 0.00592482 | 2560 | 8857.2ms | 2889 |
| Jsonifier (two-stage) | 4(Loss) | true | 1180.86 | 2333.18 | 0.28085 | 0.595386 | 109922 | 3.29976 | 6.72483 | 1.1485 | 0.00417397 | 2560 | 8847.53ms | 2889 |
| simdjson (ondemand) | 5(Loss) | true | 1025.26 | 2687.28 | 0.309373 | 0.3005 | 176942 | 3.76547 | 7.78297 | 1.59744 | 0.015502 | 2560 | 8887.29ms | 2889 |

----
### Twitter Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1418.4 | 1942.45 | 0.265267 | 0.0461938 | 8496 | 2.77771 | 4.81724 | 0.813776 | 0.00311526 | 320 | 8820.12ms | 2889 |
| Glaze | 2(Loss) | true | 1374.38 | 2004.66 | 0.325833 | 0.0018706 | 6826.43 | 2.8698 | 8.25545 | 1.43233 | 0.00537816 | 160 | 8776.15ms | 2889 |
| simdjson (reflection) | 3(Loss) | true | 1291.99 | 2132.49 | 0.653714 | 0.319973 | 248748 | 3.01274 | 7.45448 | 1.11561 | 0.00523159 | 1280 | 8872.07ms | 2889 |
| Jsonifier (two-stage) | 4(Loss) | true | 1256.79 | 2192.22 | 0.349735 | 0.370764 | 150483 | 3.09747 | 6.1942 | 1.00935 | 0.00423779 | 2560 | 8890.03ms | 2889 |
| simdjson (ondemand) | 5(Loss) | true | 1063.2 | 2591.38 | 0.571474 | 0.204822 | 140358 | 3.64682 | 7.39599 | 1.4936 | 0.0162248 | 640 | 8909.81ms | 2889 |

----
### Twitter Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4669.53 | 605.144 | 0.596247 | 0.243301 | 2083 | 0.954478 | 1.46777 | 0.232872 | 0.00294676 | 160 | 8680.97ms | 2963 |
| simdjson (reflection) | 2(Loss) | true | 4456.73 | 634.038 | 0.236302 | 0.0335266 | 359.156 | 0.998688 | 1.69997 | 0.260547 | 0.00303746 | 160 | 8726.32ms | 2963 |
| Glaze | 3(Loss) | true | 3379.92 | 836.038 | 0.416716 | 0.029894 | 1942.01 | 1.26062 | 3.11914 | 0.504219 | 0.0030459 | 160 | 8726.07ms | 2963 |

----
### Twitter Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 5746.1 | 491.766 | 0.14577 | 0.115204 | 1315.51 | 0.808139 | 1.30611 | 0.195073 | 0.00168787 | 2560 | 8727.63ms | 2963 |
| simdjson (reflection) | 2(Loss) | true | 5446.06 | 518.859 | 0.105481 | 0.0427804 | 95.8516 | 0.847385 | 1.53831 | 0.22241 | 0.00168748 | 320 | 8690ms | 2963 |
| Glaze | 3(Loss) | true | 4462.72 | 633.188 | 0.227978 | 0.500884 | 1333.62 | 0.998368 | 2.64259 | 0.39487 | 0.00168748 | 640 | 8707.68ms | 2963 |

----
### Twitter Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (reflection) | 1(Win) | true | 1575.08 | 2305.65 | 0.646026 | 0.458034 | 283986 | 2.45366 | 6.27968 | 0.961924 | 0.00473202 | 1280 | 8902.13ms | 3808 |
| Jsonifier | 2(Loss) | true | 1510.02 | 2405 | 0.252456 | 0.264624 | 180264 | 2.54626 | 4.9291 | 0.856356 | 0.00352004 | 4890 | 8925.91ms | 3808 |
| Jsonifier (two-stage) | 3(Loss) | true | 1426.74 | 2545.38 | 0.453776 | 0.142587 | 170765 | 2.6993 | 5.55068 | 0.908876 | 0.0031609 | 1280 | 8932.23ms | 3808 |
| Glaze | 4(Loss) | true | 1404.48 | 2585.72 | 0.485221 | 0.0896347 | 100745 | 2.73735 | 8.41465 | 1.51077 | 0.00343684 | 640 | 8917.56ms | 3808 |
| simdjson (ondemand) | 5(Loss) | true | 1351.38 | 2687.32 | 0.233762 | 0.38651 | 192971 | 2.84572 | 6.14391 | 1.22637 | 0.0120012 | 4890 | 8962.38ms | 3808 |

----
### Twitter Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (reflection) STATISTICAL TIE | 1(Tie) | true | 1707.94 | 2126.3 | 0.289122 | 0.215516 | 184808 | 2.2828 | 5.8947 | 0.860821 | 0.00410196 | 4890 | 8919.32ms | 3808 |
| Jsonifier STATISTICAL TIE | 1(Tie) | true | 1699.54 | 2136.8 | 0.315128 | 0.0524559 | 221724 | 2.28372 | 4.53231 | 0.752103 | 0.00296652 | 4890 | 8893.95ms | 3808 |
| Glaze | 3(Loss) | true | 1523.32 | 2384 | 0.488877 | 0.119796 | 43467.4 | 2.56002 | 8.04727 | 1.41098 | 0.00289194 | 320 | 8920.71ms | 3808 |
| Jsonifier (two-stage) | 4(Loss) | true | 1490.84 | 2435.94 | 0.281308 | 0.726046 | 229617 | 2.5817 | 5.14732 | 0.802259 | 0.00280805 | 4890 | 8923.48ms | 3808 |
| simdjson (ondemand) | 5(Loss) | true | 1425.58 | 2547.45 | 0.263978 | 0.0281248 | 1808.87 | 2.7106 | 5.85032 | 1.14758 | 0.0122505 | 40 | 8926.24ms | 3808 |

----
### Twitter Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 5325.25 | 770.067 | 0.443986 | 0.0994595 | 350.685 | 0.809636 | 1.33977 | 0.229535 | 0.00209302 | 30 | 8728.24ms | 4300 |
| Glaze | 2(Loss) | true | 1903.84 | 2153.97 | 0.370193 | 0.0739729 | 81384.8 | 2.05381 | 3.96093 | 0.681628 | 0.00209775 | 1280 | 8862.26ms | 4300 |
| simdjson (reflection) | 3(Loss) | true | 394.712 | 10389.3 | 0.133534 | 0.4042 | 941169 | 9.38017 | 31.8502 | 7.34745 | 0.0255198 | 4890 | 9671.07ms | 4300 |

----
### Twitter Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 6258.49 | 655.237 | 0.260282 | 0.344106 | 232.69 | 0.714372 | 1.22628 | 0.202561 | 0.00118605 | 80 | 8738.73ms | 4300 |
| Glaze | 2(Loss) | true | 2231.87 | 1837.38 | 0.26825 | 0.105049 | 15547.5 | 1.7663 | 3.2986 | 0.533023 | 0.00116424 | 640 | 8860.07ms | 4300 |
| simdjson (reflection) | 3(Loss) | true | 394.501 | 10394.9 | 0.270692 | 0.245228 | 1.01345e+06 | 9.39775 | 31.8574 | 7.35024 | 0.0262369 | 1280 | 9703.79ms | 4300 |

----
### Twitter Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4182.33 | 658.763 | 0.941566 | 0.809437 | 98491.6 | 1.049 | 2.08688 | 0.442714 | 0.00378632 | 2560 | 8618.68ms | 2889 |
| Jsonifier (two-stage) | 2(Loss) | true | 3979.1 | 692.41 | 0.492249 | 0.756603 | 56807.5 | 1.09461 | 2.51956 | 0.300796 | 0.00346572 | 4890 | 8709.21ms | 2889 |
| simdjson (reflection) | 3(Loss) | true | 3384.19 | 814.129 | 0.50368 | 0.53091 | 82225.1 | 1.25564 | 2.63968 | 0.392179 | 0.00452765 | 4890 | 8720.52ms | 2889 |
| simdjson (ondemand) | 4(Loss) | true | 3157.58 | 872.556 | 0.480796 | 0.0329565 | 86063.1 | 1.33188 | 2.64521 | 0.388024 | 0.00515282 | 4890 | 8693.49ms | 2889 |
| Glaze | 5(Loss) | true | 1926.59 | 1430.08 | 0.39551 | 1.1981 | 156437 | 2.07471 | 8.27034 | 1.37487 | 0.0031118 | 4890 | 8746.66ms | 2889 |

----
### Twitter Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4589.01 | 600.383 | 0.876536 | 0.147845 | 70898.4 | 0.96769 | 2.02285 | 0.426792 | 0.00277372 | 2560 | 8600.37ms | 2889 |
| Jsonifier (two-stage) | 2(Loss) | true | 4280.64 | 643.634 | 0.722897 | 0.000485526 | 27710.3 | 1.03634 | 2.45521 | 0.28488 | 0.00277886 | 1280 | 8694.58ms | 2889 |
| simdjson (reflection) | 3(Loss) | true | 3737.35 | 737.197 | 1.02746 | 0.751247 | 18359 | 1.16067 | 2.5739 | 0.375909 | 0.00381836 | 320 | 8705.32ms | 2889 |
| simdjson (ondemand) | 4(Loss) | true | 3506.55 | 785.721 | 0.498876 | 1.066 | 75133 | 1.21976 | 2.56976 | 0.370718 | 0.00416147 | 4890 | 8708.86ms | 2889 |
| Glaze | 5(Loss) | true | 1997.85 | 1379.07 | 0.49766 | 0.267945 | 120581 | 2.01306 | 8.20076 | 1.3586 | 0.00243759 | 2560 | 8743.39ms | 2889 |

----
### Twitter Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4736.48 | 766.728 | 0.538256 | 0.897997 | 83285.5 | 0.904824 | 1.94013 | 0.40205 | 0.0021097 | 4890 | 8710.73ms | 3808 |
| Jsonifier (two-stage) | 2(Loss) | true | 4196.91 | 865.302 | 0.509294 | 1.46868 | 94969.1 | 1.00269 | 2.16676 | 0.236345 | 0.00263373 | 4890 | 8753.6ms | 3808 |
| simdjson (reflection) | 3(Loss) | true | 3919.21 | 926.613 | 0.48939 | 1.46803 | 100558 | 1.0656 | 2.24186 | 0.311975 | 0.00362288 | 4890 | 8773.32ms | 3808 |
| simdjson (ondemand) | 4(Loss) | true | 3593.28 | 1010.66 | 0.807642 | 0.210279 | 85282.5 | 1.15345 | 2.24606 | 0.308824 | 0.00404022 | 1280 | 8691.42ms | 3808 |
| Glaze | 5(Loss) | true | 2084.46 | 1742.23 | 0.410024 | 0.416957 | 249538 | 1.88016 | 7.47349 | 1.33666 | 0.00238724 | 4890 | 8791.74ms | 3808 |

----
### Twitter Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4690.11 | 774.309 | 0.663652 | 1.50919 | 67600.4 | 0.910872 | 1.89182 | 0.389971 | 0.00184839 | 2560 | 8750.29ms | 3808 |
| Jsonifier (two-stage) | 2(Loss) | true | 4363.09 | 832.344 | 1.39947 | 1.34544 | 43419.5 | 0.976157 | 2.11791 | 0.224265 | 0.00210576 | 320 | 8755.29ms | 3808 |
| simdjson (ondemand) | 3(Loss) | true | 4053.46 | 895.925 | 0.549119 | 2.23386 | 118355 | 1.03133 | 2.18882 | 0.295695 | 0.00328326 | 4890 | 8716.7ms | 3808 |
| simdjson (reflection) | 4(Loss) | true | 3945.4 | 920.463 | 0.64615 | 1.65411 | 90556.5 | 1.05557 | 2.19196 | 0.299633 | 0.00307402 | 2560 | 8755.41ms | 3808 |
| Glaze | 5(Loss) | true | 2148.16 | 1690.56 | 0.37401 | 0.604749 | 195495 | 1.83304 | 7.41938 | 1.32379 | 0.00185972 | 4890 | 8832.18ms | 3808 |

----
### Update Center Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2214.53 | 1962.44 | 0.326205 | 0.00748486 | 52454.8 | 1.77481 | 4.49002 | 0.816327 | 0.0032973 | 1280 | 8848.97ms | 4557 |
| simdjson (reflection) STATISTICAL TIE | 2(Tie) | true | 1685.55 | 2578.33 | 0.292702 | 0.934803 | 278508 | 2.29157 | 6.42002 | 1.10863 | 0.00417479 | 4890 | 8944.56ms | 4557 |
| Jsonifier (two-stage) STATISTICAL TIE | 2(Tie) | true | 1671.54 | 2599.93 | 0.531701 | 0.0546286 | 244607 | 2.29988 | 6.27145 | 1.079 | 0.0030842 | 1280 | 8961.89ms | 4557 |
| Glaze | 4(Loss) | true | 1566.43 | 2774.4 | 0.400158 | 0.340744 | 315530 | 2.42752 | 9.02085 | 1.70331 | 0.00487574 | 2560 | 8950.58ms | 4557 |
| simdjson (ondemand) | 5(Loss) | true | 1437.99 | 3022.21 | 0.254979 | 0.196176 | 290379 | 2.66506 | 6.07571 | 1.21527 | 0.0103883 | 4890 | 8981.97ms | 4557 |

----
### Update Center Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2905.53 | 1495.73 | 0.466193 | 0.304384 | 1458.69 | 1.39122 | 3.65986 | 0.600176 | 0.00242118 | 30 | 8870.93ms | 4557 |
| simdjson (reflection) | 2(Loss) | true | 2008.13 | 2164.15 | 0.591982 | 0.00324886 | 105044 | 1.96196 | 5.67852 | 0.913978 | 0.00352343 | 640 | 8929.98ms | 4557 |
| Jsonifier (two-stage) | 3(Loss) | true | 1968.67 | 2207.53 | 0.637647 | 0.00191111 | 126810 | 1.97799 | 5.42835 | 0.859996 | 0.00240084 | 640 | 8936.31ms | 4557 |
| Glaze | 4(Loss) | true | 1894.42 | 2294.05 | 0.097952 | 0.278872 | 3231.57 | 2.06938 | 8.02414 | 1.45074 | 0.00417764 | 640 | 8924.44ms | 4557 |
| simdjson (ondemand) | 5(Loss) | true | 1546.53 | 2810.1 | 0.37003 | 0.388154 | 138397 | 2.50134 | 5.56989 | 1.07461 | 0.00990166 | 1280 | 8950.85ms | 4557 |

----
### Update Center Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 9031.85 | 500.814 | 0.419823 | 0.0328539 | 21617 | 0.514588 | 1.0622 | 0.166562 | 0.0019009 | 4890 | 8696.38ms | 4743 |
| simdjson (reflection) | 2(Loss) | true | 7703.95 | 587.138 | 0.122229 | 0.323618 | 164.809 | 0.585209 | 1.30719 | 0.210837 | 0.00189753 | 320 | 8663.02ms | 4743 |
| Glaze | 3(Loss) | true | 3946.57 | 1146.13 | 0.465399 | 0.183637 | 72837.9 | 1.04089 | 3.31183 | 0.575374 | 0.00208803 | 2560 | 8781.64ms | 4743 |

----
### Update Center Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 12493.9 | 362.039 | 0.278871 | 0.10778 | 1304.75 | 0.402597 | 0.955303 | 0.140628 | 0.00105419 | 1280 | 8644.89ms | 4743 |
| simdjson (reflection) | 2(Loss) | true | 9714.94 | 465.6 | 0.248345 | 0.4561 | 40.1103 | 0.484658 | 1.19966 | 0.184693 | 0.00105419 | 30 | 8698.48ms | 4743 |
| Glaze | 3(Loss) | true | 5854.2 | 772.655 | 0.120192 | 0.151641 | 551.957 | 0.735962 | 2.67278 | 0.432638 | 0.00125217 | 640 | 8739.59ms | 4743 |

----
### Update Center Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2356.93 | 2149.37 | 0.274739 | 0.165534 | 170518 | 1.66198 | 4.62858 | 0.850527 | 0.00287384 | 4890 | 8798.24ms | 5312 |
| simdjson (reflection) | 2(Loss) | true | 2023.2 | 2503.91 | 0.813745 | 0.196077 | 66425.6 | 1.93209 | 5.60203 | 0.950866 | 0.00371211 | 160 | 8905.29ms | 5312 |
| Jsonifier (two-stage) | 3(Loss) | true | 1883.54 | 2689.57 | 0.304501 | 0.0129423 | 171705 | 2.05464 | 5.89477 | 0.988895 | 0.00269812 | 2560 | 8892.11ms | 5312 |
| simdjson (ondemand) | 4(Loss) | true | 1704.56 | 2971.98 | 0.279809 | 0.491106 | 177033 | 2.26131 | 5.34978 | 1.05102 | 0.00898408 | 2560 | 8933.77ms | 5312 |
| Glaze | 5(Loss) | true | 1666.56 | 3039.75 | 0.265052 | 0.258914 | 2596.55 | 2.32624 | 8.86163 | 1.64759 | 0.00452278 | 40 | 8914.05ms | 5312 |

----
### Update Center Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2980.95 | 1699.43 | 0.686703 | 0.00698812 | 21790.4 | 1.34133 | 3.86465 | 0.654932 | 0.00214844 | 160 | 8829.85ms | 5312 |
| simdjson (reflection) | 2(Loss) | true | 2279.88 | 2222.01 | 0.615975 | 0.117646 | 119894 | 1.72107 | 4.97816 | 0.785768 | 0.00309794 | 640 | 8908.11ms | 5312 |
| Jsonifier (two-stage) | 3(Loss) | true | 2216.54 | 2285.51 | 0.455512 | 0.178342 | 34682.8 | 1.77319 | 5.11898 | 0.789533 | 0.00205608 | 320 | 8862.75ms | 5312 |
| Glaze | 4(Loss) | true | 1905.68 | 2658.32 | 0.258847 | 0.159188 | 3787.84 | 2.04744 | 8.06871 | 1.44578 | 0.00362858 | 80 | 8894.02ms | 5312 |
| simdjson (ondemand) | 5(Loss) | true | 1842.21 | 2749.92 | 0.271871 | 0.209108 | 273321 | 2.09503 | 4.92791 | 0.936372 | 0.00875696 | 4890 | 8921.68ms | 5312 |

----
### Update Center Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 8442.85 | 662.49 | 0.328965 | 0.181865 | 6079.49 | 0.523507 | 1.10776 | 0.180733 | 0.00153453 | 1280 | 8653.33ms | 5865 |
| Glaze | 2(Loss) | true | 3019.91 | 1852.14 | 0.397066 | 1.1208 | 264473 | 1.29693 | 3.58261 | 0.625236 | 0.00170873 | 4890 | 8821.45ms | 5865 |
| simdjson (reflection) | 3(Loss) | true | 500.34 | 11179 | 0.134809 | 0.129625 | 1.11058e+06 | 7.39808 | 27.0539 | 6.78994 | 0.0176385 | 4890 | 9761.69ms | 5865 |

----
### Update Center Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 10235.7 | 546.449 | 0.662768 | 1.30482 | 64140.3 | 0.445704 | 1.02814 | 0.161467 | 0.000854781 | 4890 | 8648.43ms | 5865 |
| Glaze | 2(Loss) | true | 3831.03 | 1460 | 0.390095 | 0.450653 | 158619 | 1.04644 | 3.10435 | 0.522422 | 0.00102358 | 4890 | 8790.58ms | 5865 |
| simdjson (reflection) | 3(Loss) | true | 505.95 | 11055 | 0.170552 | 0.416043 | 910073 | 7.3672 | 27.0596 | 6.79139 | 0.018144 | 2560 | 9735.47ms | 5865 |

----
### Update Center Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4555.35 | 954.02 | 0.437116 | 0.487979 | 11129.9 | 0.923061 | 1.76125 | 0.324775 | 0.00300739 | 640 | 8700.78ms | 4557 |
| Jsonifier (two-stage) | 2(Loss) | true | 4443.63 | 978.006 | 0.481107 | 0.734344 | 108262 | 0.934343 | 2.18126 | 0.312488 | 0.00285661 | 4890 | 8706.64ms | 4557 |
| simdjson (reflection) STATISTICAL TIE | 3(Tie) | true | 3878.52 | 1120.5 | 0.633476 | 0.712168 | 128981 | 1.05326 | 2.21505 | 0.302831 | 0.00385002 | 2560 | 8768.82ms | 4557 |
| simdjson (ondemand) STATISTICAL TIE | 3(Tie) | true | 3855.12 | 1127.3 | 0.637901 | 1.21008 | 16547.7 | 1.07194 | 2.26728 | 0.324775 | 0.00456303 | 320 | 8756.91ms | 4557 |
| Glaze | 5(Loss) | true | 3365.52 | 1291.3 | 0.332143 | 0.0215165 | 89952.4 | 1.2065 | 4.1591 | 0.651746 | 0.00306457 | 4890 | 8746.22ms | 4557 |

----
### Update Center Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 5207.24 | 834.587 | 0.557839 | 0.26738 | 3468.02 | 0.819711 | 1.67413 | 0.302831 | 0.00201887 | 160 | 8716.7ms | 4557 |
| Jsonifier (two-stage) | 2(Loss) | true | 5061.22 | 858.665 | 0.494891 | 0.66234 | 88303 | 0.837798 | 2.09437 | 0.290543 | 0.00197795 | 4890 | 8691.63ms | 4557 |
| simdjson (reflection) DID NOT CONVERGE | -(Loss) | false | 4240.33 | 1024.9 | 0.393542 | 2.82951 | 79552 | 0.977813 | 2.1275 | 0.280888 | 0.00325704 | 4890 | 8718.93ms | 4557 |
| simdjson (ondemand) DID NOT CONVERGE | -(Loss) | false | 4164.62 | 1043.53 | 0.699777 | 3.36695 | 34127.8 | 0.993859 | 2.1795 | 0.302831 | 0.0035272 | 640 | 8762.76ms | 4557 |
| Glaze | 5(Loss) | true | 3716.03 | 1169.5 | 0.530555 | 0.0123902 | 98559.9 | 1.10145 | 4.07177 | 0.629803 | 0.00217548 | 2560 | 8750.51ms | 4557 |

----
### Update Center Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 4668.79 | 1085.06 | 0.569703 | 0.229198 | 24456 | 0.887055 | 2.06664 | 0.278614 | 0.00244729 | 640 | 8728.79ms | 5312 |
| Jsonifier STATISTICAL TIE | 2(Tie) | true | 4475.96 | 1131.81 | 1.79079 | 0.225347 | 65728.8 | 0.901824 | 1.89608 | 0.352033 | 0.00264848 | 160 | 8745.21ms | 5312 |
| simdjson (reflection) STATISTICAL TIE | 2(Tie) | true | 4346.85 | 1165.42 | 1.2696 | 0.13331 | 140113 | 0.933991 | 2.03784 | 0.268261 | 0.00332119 | 640 | 8708.56ms | 5312 |
| simdjson (ondemand) | 4(Loss) | true | 4137.63 | 1224.35 | 0.488612 | 1.47936 | 175005 | 0.976494 | 2.08265 | 0.287087 | 0.00380718 | 4890 | 8745.8ms | 5312 |
| Glaze | 5(Loss) | true | 3250.78 | 1558.37 | 1.18765 | 0.672255 | 219227 | 1.21688 | 4.42903 | 0.741341 | 0.00271555 | 640 | 8732.37ms | 5312 |

----
### Update Center Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 5334.82 | 949.595 | 0.653498 | 0.0538591 | 98584 | 0.779344 | 1.82154 | 0.333208 | 0.00169715 | 2560 | 8741.92ms | 5312 |
| Jsonifier (two-stage) | 2(Loss) | true | 5096.26 | 994.047 | 0.711761 | 2.31698 | 32037.7 | 0.821484 | 1.9921 | 0.259791 | 0.00169781 | 640 | 8734.08ms | 5312 |
| simdjson (reflection) | 3(Loss) | true | 4862.82 | 1041.76 | 0.454789 | 0.910644 | 109766 | 0.846939 | 1.96273 | 0.249436 | 0.00275569 | 4890 | 8702.22ms | 5312 |
| simdjson (ondemand) | 4(Loss) | true | 4618.26 | 1096.93 | 0.755742 | 0.266865 | 87966.3 | 0.892909 | 2.00734 | 0.268261 | 0.0030144 | 1280 | 8722.46ms | 5312 |
| Glaze | 5(Loss) | true | 3473.54 | 1458.43 | 0.396904 | 0.249111 | 163852 | 1.14754 | 4.35411 | 0.722516 | 0.00180026 | 4890 | 8781.74ms | 5312 |

----
### Minify Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Minify%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Minify%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Minify%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 18147.5 | 24536.5 | 0.473165 | 0.0128364 | 1.0783e+06 | 0.204221 | 0.692987 | 0.0496053 | 0.000220735 | 80 | 5713.04ms | 466906 |
| simdjson (ondemand) | 2(Loss) | true | 14579.5 | 30541.2 | 0.148471 | 0.117817 | 82245.6 | 0.256343 | 0.78214 | 0.0329552 | 0.000396975 | 40 | 6047.37ms | 466906 |
| Glaze | 3(Loss) | true | 1862.21 | 239111 | 0.123001 | 0.25999 | 2.768e+07 | 1.97184 | 9.6443 | 1.99603 | 0.00272082 | 320 | 8370.52ms | 466906 |

----
### Minify Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Minify%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Minify%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Minify%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 18228.2 | 24427.9 | 0.107748 | 0.297994 | 1.77349e+06 | 0.202988 | 0.69188 | 0.0493547 | 0.000194022 | 2560 | 5732.31ms | 466906 |
| simdjson (ondemand) | 2(Loss) | true | 14046.8 | 31699.5 | 0.111432 | 0.0472098 | 3.19419e+06 | 0.262898 | 0.781076 | 0.0327133 | 0.000363808 | 2560 | 6044.63ms | 466906 |
| Glaze | 3(Loss) | true | 1875.57 | 237408 | 0.0746745 | 0.00556891 | 2.01148e+07 | 1.96289 | 9.64311 | 1.99577 | 0.0026687 | 640 | 8343.97ms | 466906 |

----
### Prettify Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Prettify%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Prettify%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Prettify%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3301.68 | 202020 | 0.083283 | 0.0191126 | 3.62335e+07 | 1.11413 | 4.44786 | 1.13489 | 0.00228693 | 1280 | 7393.55ms | 699405 |
| Glaze | 2(Loss) | true | 2573.71 | 259161 | 0.251714 | 0.100536 | 3.40443e+07 | 1.42962 | 6.50532 | 1.42506 | 0.00227109 | 80 | 8908.69ms | 699405 |
| simdjson (ondemand) | 3(Loss) | true | 1853.77 | 394736 | 0.271878 | 0.452469 | 1.84281e+08 | 1.97025 | 6.35369 | 0.951435 | 0.00344554 | 160 | 6273.12ms | 767297 |

----
### Prettify Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Prettify%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Prettify%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Prettify%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3293.14 | 202544 | 0.236616 | 0.149798 | 1.83746e+07 | 1.11814 | 4.44709 | 1.13472 | 0.00225182 | 80 | 7406.81ms | 699405 |
| Glaze | 2(Loss) | true | 2584.42 | 258087 | 0.234158 | 0.0567993 | 2.92172e+07 | 1.42325 | 6.50457 | 1.42489 | 0.0022673 | 80 | 8861.19ms | 699405 |
| simdjson (ondemand) | 3(Loss) | true | 1881.06 | 389010 | 0.221 | 0.130082 | 2.36512e+08 | 1.94448 | 6.35355 | 0.9514 | 0.00373486 | 320 | 6187.33ms | 767297 |

----
### Validate Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Minify%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Validate%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Validate%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4811.59 | 125168 | 0.147082 | 0.0867773 | 2.16913e+07 | 0.764091 | 3.21778 | 0.334088 | 0.000422034 | 640 | 5411.31ms | 631514 |
| Glaze | 2(Loss) | true | 1720.99 | 349948 | 0.0672058 | 0.0753682 | 3.53997e+07 | 2.13791 | 9.28959 | 1.6055 | 0.00888688 | 640 | 5575.14ms | 631514 |
