# Json-Performance: Jsonifier (Fused vs Two-Stage) vs Glaze vs simdjson (AVX512, Intel)
Just a bit of performance profiling of some JSON libraries (compiled and run on Linux 7.0.0-1021-aws using the GCC 16.2.0 compiler).  

Latest results: (Dec 26, 2026)
#### Here are the commits we used:
----
| Jsonifier: [4b90ac0](https://github.com/nihilai-collective/Jsonifier/commit/4b90ac0)  
| Glaze: [ee58258b](https://github.com/stephenberry/glaze/commit/ee58258b)  
| simdjson: [75070390e](https://github.com/simdjson/simdjson/commit/75070390e)  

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
*Generated with BenchmarkSuite commit: [e9bab72](https://github.com/nihilai-collective/benchmarksuite/commit/e9bab72)*

----
### Bool Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Bool%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Bool%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3414.51 | 1.32423 | 8156.43ms | 905 | 30 | 336.116 | 252.767 | 0.184283 | 1.65451 | 5.60331 | 1.38895 | 0.00559853 | 0 | 0 | 1(Win) | true |
| Glaze | 2026.46 | 0.155754 | 8180.64ms | 905 | 640 | 281.631 | 425.903 | 0.227239 | 2.45717 | 6.81989 | 1.38895 | 0.00552831 | 0 | 0 | 2(Loss) | true |
| simdjson (reflection) | 1054.34 | 0.566271 | 8160.2ms | 905 | 320 | 6875.95 | 818.591 | 0.503278 | 4.08567 | 17.4243 | 4.92376 | 0.00875691 | 0 | 0 | 3(Loss) | true |
| simdjson (ondemand) | 426.991 | 0.873763 | 8223.08ms | 905 | 1280 | 399261 | 2021.3 | 0.321369 | 9.16711 | 43.7315 | 9.22984 | 0.0102892 | 0 | 0 | 4(Loss) | true |

----
### Bool Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Bool%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Bool%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1715.34 | 0.656267 | 8147.87ms | 905 | 40 | 436.131 | 503.15 | 0.0827431 | 2.74083 | 6.73923 | 0.946961 | 0.0101105 | 0 | 0 | 1(Win) | true |
| simdjson (reflection) | 177.877 | 0.329748 | 8396.95ms | 905 | 40 | 10239.6 | 4852.1 | 0.174876 | 21.4672 | 92.4409 | 21.2762 | 0.0724586 | 0 | 0 | 2(Loss) | true |
| Glaze | 161.703 | 0.236545 | 8390.65ms | 905 | 2560 | 408065 | 5337.41 | 0.274299 | 23.2973 | 94.6138 | 22.0309 | 0.103861 | 0 | 0 | 3(Loss) | true |

----
### Bool Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Bool%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Bool%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 4691.26 | 0.20534 | 8170.3ms | 905 | 80 | 11.4171 | 183.975 | 0.040783 | 1.35841 | 3.58785 | 0.272928 | 0.00661602 | 0 | 0 | 1(Win) | true |
| simdjson (reflection) | 1725.89 | 0.483791 | 8164.13ms | 905 | 160 | 936.497 | 500.075 | 0.343625 | 2.73771 | 10.2276 | 1.93591 | 0.00589779 | 0 | 0 | 2(Loss) | true |
| Glaze | 753.992 | 0.104815 | 8175.62ms | 905 | 80 | 115.159 | 1144.67 | 0.0851045 | 5.52117 | 13.0166 | 2.70829 | 0.00798343 | 0 | 0 | 3(Loss) | true |

----
### Double Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Double%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Double%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 964.991 | 0.126961 | 8194.51ms | 1811 | 80 | 413.069 | 1789.76 | 0.233115 | 4.13553 | 16.8664 | 3.48426 | 0.00279542 | 0 | 0 | 1(Win) | true |
| Glaze | 881.288 | 0.0984367 | 8227.52ms | 1811 | 40 | 148.859 | 1959.75 | 0.0144597 | 4.51063 | 21.2816 | 3.54721 | 0.00331309 | 0 | 0 | 2(Loss) | true |
| simdjson (ondemand) | 330.36 | 0.350552 | 8356.91ms | 1811 | 2560 | 859816 | 5227.94 | 0.0425715 | 11.3627 | 55.6549 | 11.3954 | 0.00550758 | 0 | 0 | 3(Loss) | true |
| simdjson (reflection) | 310.952 | 0.256536 | 8377.57ms | 1811 | 2560 | 519740 | 5554.24 | 0.693199 | 12.1538 | 59.455 | 11.9326 | 0.0058322 | 0 | 0 | 4(Loss) | true |

----
### Double Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Double%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Double%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 332.053 | 0.18675 | 8366.85ms | 1997 | 320 | 36712.3 | 5735.49 | 0.676943 | 11.4072 | 49.7129 | 9.95413 | 0.020947 | 0 | 0 | 1(Win) | true |
| simdjson (reflection) | 282.199 | 0.266486 | 8436.67ms | 1997 | 30 | 9703.17 | 6748.73 | 0.0395292 | 13.3942 | 58.8358 | 10.3822 | 0.0187782 | 0 | 0 | 2(Loss) | true |
| Glaze | 237.584 | 0.185548 | 8453.65ms | 1798 | 2560 | 459091 | 7217.28 | 0.0331127 | 15.8094 | 63.5364 | 11.7091 | 0.0261886 | 0 | 0 | 3(Loss) | true |

----
### Double Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Double%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Double%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 935.849 | 0.270392 | 8203.45ms | 1997 | 2560 | 77512.5 | 2035.04 | 0.0532176 | 4.20594 | 14.672 | 1.38758 | 0.00328188 | 0 | 0 | 1(Win) | true |
| simdjson (reflection) | 643.008 | 0.343277 | 8281.23ms | 1997 | 2560 | 264638 | 2961.84 | 0.153635 | 5.97639 | 21.1823 | 1.51277 | 0.0027778 | 0 | 0 | 2(Loss) | true |
| Glaze | 556.881 | 0.142174 | 8287.13ms | 1798 | 80 | 1533.15 | 3079.12 | 0.163462 | 6.96323 | 22.5901 | 2.0317 | 0.00342742 | 0 | 0 | 3(Loss) | true |

----
### Int64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Int64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Int64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1434.97 | 0.182808 | 8184.22ms | 1313 | 640 | 1628.61 | 872.614 | 0.126435 | 2.96036 | 10.4227 | 1.98096 | 0.00676171 | 0 | 0 | 1(Win) | true |
| simdjson (reflection) | 679.132 | 0.0841645 | 8206.08ms | 1313 | 80 | 192.65 | 1843.79 | 0.446127 | 5.87293 | 25.1889 | 6.53313 | 0.0052361 | 0 | 0 | 2(Loss) | true |
| Glaze | 592.094 | 0.214326 | 8213.42ms | 1313 | 40 | 821.789 | 2114.82 | 0.344394 | 6.6634 | 20.23 | 2.48896 | 0.00456969 | 0 | 0 | 3(Loss) | true |
| simdjson (ondemand) | 288.667 | 0.0499135 | 8370ms | 1313 | 40 | 187.512 | 4337.77 | 0.336022 | 13.3051 | 56.1478 | 11.0228 | 0.00778751 | 0 | 0 | 4(Loss) | true |

----
### Int64 Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Int64%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Int64%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 946.698 | 0.42586 | 8176.06ms | 1313 | 80 | 2538.22 | 1322.67 | 0.38898 | 4.3016 | 14.3155 | 2.53385 | 0.0119573 | 0 | 0 | 1(Win) | true |
| simdjson (reflection) | 243.057 | 0.273105 | 8310.4ms | 1313 | 30 | 5938.74 | 5151.77 | 0.129238 | 15.6889 | 69.1922 | 15.2061 | 0.0370145 | 0 | 0 | 2(Loss) | true |
| Glaze | 228.748 | 0.350985 | 8372.75ms | 1313 | 1280 | 472501 | 5474.04 | 0.0500195 | 16.47 | 73.1954 | 16.0343 | 0.0354972 | 0 | 0 | 3(Loss) | true |

----
### Int64 Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Int64%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Int64%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2639.42 | 0.577002 | 8124.39ms | 1313 | 160 | 1198.91 | 474.413 | 0.0921344 | 1.81508 | 7.00762 | 0.87738 | 0.00380807 | 0 | 0 | 1(Win) | true |
| simdjson (reflection) | 1844.69 | 0.34015 | 8139.09ms | 1313 | 160 | 852.991 | 678.8 | 0.343693 | 2.41621 | 11.4737 | 1.6687 | 0.00459825 | 0 | 0 | 2(Loss) | true |
| Glaze | 940.022 | 0.207292 | 8223.71ms | 1313 | 160 | 1219.94 | 1332.07 | 0.528749 | 4.33803 | 15.7677 | 2.48058 | 0.00753998 | 0 | 0 | 3(Loss) | true |

----
### String Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/String%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/String%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1113.65 | 0.683686 | 8280.22ms | 4215 | 1280 | 779509 | 3609.51 | 0.0629666 | 3.39914 | 12.9878 | 2.56477 | 0.00491567 | 0 | 0 | 1(Win) | true |
| Glaze | 756.702 | 0.280319 | 8412.94ms | 4215 | 2560 | 567663 | 5312.18 | 0.231793 | 4.97108 | 20.696 | 4.26347 | 0.00610552 | 0 | 0 | 2(Loss) | true |
| simdjson (reflection) | 693.9 | 0.286375 | 8378.03ms | 4215 | 2560 | 704550 | 5792.96 | 0.351983 | 5.41593 | 20.7418 | 4.34659 | 0.00732336 | 0 | 0 | 3(Loss) | true |
| simdjson (ondemand) | 506.845 | 0.378093 | 8508.59ms | 4215 | 640 | 575471 | 7930.9 | 0.0927417 | 7.40815 | 19.4319 | 3.62961 | 0.0138164 | 0 | 0 | 4(Loss) | true |

----
### String Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/String%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/String%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2062.55 | 0.46872 | 8203.87ms | 4215 | 2560 | 213625 | 1948.91 | 0.374482 | 1.90712 | 7.78672 | 1.34923 | 0.00191578 | 0 | 0 | 1(Win) | true |
| Glaze | 1121.84 | 0.289865 | 8288.51ms | 4215 | 40 | 4315 | 3583.15 | 0.125894 | 3.43249 | 15.3345 | 3.03084 | 0.00374259 | 0 | 0 | 2(Loss) | true |
| simdjson (reflection) | 842.675 | 0.317485 | 8342.54ms | 4215 | 1280 | 293584 | 4770.21 | 0.0479472 | 4.51221 | 17.7314 | 3.72408 | 0.00484894 | 0 | 0 | 3(Loss) | true |
| simdjson (ondemand) | 591.304 | 0.234608 | 8443.96ms | 4215 | 2560 | 651178 | 6798.09 | 0.395405 | 6.32899 | 17.3381 | 3.186 | 0.00613842 | 0 | 0 | 4(Loss) | true |

----
### String Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/String%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/String%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1986.22 | 0.438175 | 8206.01ms | 4215 | 2560 | 201314 | 2023.81 | 0.659684 | 1.97146 | 6.7864 | 1.31524 | 0.00540341 | 0 | 0 | 1(Win) | true |
| simdjson (reflection) | 858.478 | 0.788221 | 8346.93ms | 4215 | 160 | 217948 | 4682.4 | 0.237353 | 4.43031 | 14.9621 | 3.10161 | 0.0247746 | 0 | 0 | 2(Loss) | true |
| Glaze | 692.438 | 0.198678 | 8362.26ms | 4215 | 2560 | 340545 | 5805.19 | 0.267108 | 5.43375 | 24.8375 | 5.40795 | 0.00695952 | 0 | 0 | 3(Loss) | true |

----
### String Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/String%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/String%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 5055.62 | 0.535025 | 8135.03ms | 4215 | 2560 | 46326.9 | 795.102 | 0.624872 | 0.859424 | 3.41566 | 0.46643 | 0.0019382 | 0 | 0 | 1(Win) | true |
| simdjson (reflection) | 3496.75 | 0.0992001 | 8188.86ms | 4215 | 320 | 416.14 | 1149.56 | 0.253258 | 1.19095 | 5.70558 | 0.801661 | 0.0023406 | 0 | 0 | 2(Loss) | true |
| Glaze | 2587.87 | 0.22703 | 8188.22ms | 4215 | 80 | 994.871 | 1553.3 | 0.352836 | 1.56477 | 7.14377 | 1.22064 | 0.00205516 | 0 | 0 | 3(Loss) | true |

----
### Uint64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Uint64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Uint64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1949.54 | 0.200828 | 8150.1ms | 1213 | 80 | 113.604 | 593.375 | 0.631731 | 2.33619 | 10.2696 | 1.81864 | 0.00501855 | 0 | 0 | 1(Win) | true |
| simdjson (reflection) | 852.25 | 0.112109 | 8194.19ms | 1213 | 320 | 740.995 | 1357.36 | 0.44146 | 4.77139 | 23.8953 | 5.83842 | 0.00659779 | 0 | 0 | 2(Loss) | true |
| Glaze | 544.107 | 0.143375 | 8234ms | 1213 | 30 | 278.754 | 2126.07 | 0.00940793 | 7.25796 | 18.7329 | 2.83759 | 0.0064853 | 0 | 0 | 3(Loss) | true |
| simdjson (ondemand) | 256.664 | 0.386055 | 8392.51ms | 1213 | 2560 | 775051 | 4507.09 | 0.22875 | 14.7128 | 59.8269 | 12.028 | 0.0176193 | 0 | 0 | 4(Loss) | true |

----
### Uint64 Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Uint64%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Uint64%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 956.325 | 0.252276 | 8179.51ms | 1213 | 80 | 744.994 | 1209.64 | 0.157856 | 4.31842 | 13.8104 | 2.57214 | 0.0107894 | 0 | 0 | 1(Win) | true |
| simdjson (reflection) | 214.575 | 0.185432 | 8371.56ms | 1213 | 80 | 7995.07 | 5391.16 | 0.383806 | 17.7376 | 75.2135 | 16.69 | 0.0486603 | 0 | 0 | 2(Loss) | true |
| Glaze | 206.895 | 0.231791 | 8392.32ms | 1213 | 2560 | 429988 | 5591.28 | 0.0931585 | 18.1839 | 79.6999 | 17.892 | 0.0379199 | 0 | 0 | 3(Loss) | true |

----
### Uint64 Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Uint64%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Uint64%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2502.83 | 0.739386 | 8162.82ms | 1213 | 80 | 934.314 | 462.2 | 0.799485 | 1.93402 | 6.50783 | 0.949711 | 0.00412201 | 0 | 0 | 1(Win) | true |
| simdjson (reflection) | 1769.8 | 0.63333 | 8182.76ms | 1213 | 2560 | 43870.6 | 653.637 | 0.0527975 | 2.52883 | 11.4073 | 1.80627 | 0.00421798 | 0 | 0 | 2(Loss) | true |
| Glaze | 885.132 | 0.352024 | 8201.48ms | 1213 | 2560 | 54186.5 | 1306.93 | 0.0161373 | 4.63863 | 15.7139 | 2.68508 | 0.00742187 | 0 | 0 | 3(Loss) | true |

----
### Apache Builds Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1431.15 | 0.113444 | 5643.45ms | 94653 | 1280 | 6.55347e+06 | 63074 | 0.24911 | 2.56977 | 11.4665 | 2.31534 | 0.0079292 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 1302.47 | 0.233608 | 5808.73ms | 94653 | 640 | 1.67762e+07 | 69305.6 | 0.00105061 | 2.82519 | 13.6224 | 2.75992 | 0.00973503 | 0 | 0 | 2(Loss) | true |
| Glaze | 1159.07 | 0.401073 | 6055.05ms | 94653 | 80 | 7.80529e+06 | 77880.1 | 0.0397724 | 3.17712 | 15.3292 | 3.13077 | 0.013901 | 0 | 0 | 3(Loss) | true |
| simdjson (ondemand) | 1096.99 | 0.136563 | 6171.82ms | 94653 | 640 | 8.08179e+06 | 82287.1 | 0.195172 | 3.36 | 13.5835 | 2.82906 | 0.011107 | 0 | 0 | 4(Loss) | true |
| simdjson (reflection) | 1057.7 | 0.341811 | 6215.95ms | 94653 | 80 | 6.80773e+06 | 85343.5 | 0.139213 | 3.47332 | 13.1851 | 2.57682 | 0.0083987 | 0 | 0 | 5(Loss) | true |

----
### Apache Builds Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2180.37 | 0.193774 | 5494.18ms | 94653 | 1280 | 8.23777e+06 | 41400.3 | 0.0791204 | 1.6902 | 7.59816 | 1.41983 | 0.00384596 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 1870.96 | 0.130614 | 5699.35ms | 94653 | 1280 | 5.08308e+06 | 48247 | 0.135246 | 1.96675 | 9.75717 | 1.86582 | 0.0063661 | 0 | 0 | 2(Loss) | true |
| Glaze | 1633.25 | 0.11855 | 5859.81ms | 94653 | 1280 | 5.49516e+06 | 55269.1 | 0.0938317 | 2.25535 | 11.6609 | 2.27423 | 0.00774417 | 0 | 0 | 3(Loss) | true |
| simdjson (ondemand) | 1466.04 | 0.198473 | 5998.29ms | 94653 | 320 | 4.77892e+06 | 61572.7 | 0.0665459 | 2.51912 | 9.85108 | 1.95457 | 0.00723207 | 0 | 0 | 4(Loss) | true |
| simdjson (reflection) | 1336.76 | 0.125794 | 6148.37ms | 94653 | 1280 | 9.23616e+06 | 67527.6 | 0.323859 | 2.7517 | 10.2654 | 1.88289 | 0.00483004 | 0 | 0 | 5(Loss) | true |

----
### Apache Builds Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 18224.6 | 0.583841 | 8317.9ms | 94653 | 640 | 535207 | 4953.09 | 0.119766 | 0.207858 | 1.15486 | 0.180734 | 0.00037786 | 0 | 0 | 1(Win) | true |
| simdjson (reflection) | 11470.2 | 0.130463 | 8516.48ms | 94653 | 40 | 4216.57 | 7869.8 | 0.255635 | 0.32976 | 1.8129 | 0.261164 | 0.00023322 | 0 | 0 | 2(Loss) | true |
| Glaze | 4627.34 | 0.139361 | 9104.12ms | 94653 | 2560 | 1.89204e+06 | 19507.6 | 0.303933 | 0.798692 | 4.32053 | 0.687755 | 0.000196664 | 0 | 0 | 3(Loss) | true |

----
### Apache Builds Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 19219.3 | 0.299468 | 8307.75ms | 94653 | 1280 | 253224 | 4696.75 | 0.0803601 | 0.197771 | 1.14928 | 0.179466 | 0.000328907 | 0 | 0 | 1(Win) | true |
| simdjson (reflection) | 11618.5 | 0.156912 | 8494.91ms | 94653 | 80 | 11889.8 | 7769.36 | 0.020437 | 0.324685 | 1.80739 | 0.259918 | 7.9765e-05 | 0 | 0 | 2(Loss) | true |
| Glaze | 5364.15 | 0.261279 | 8973.64ms | 94653 | 640 | 1.23725e+06 | 16828 | 0.0132109 | 0.689594 | 4.26534 | 0.675879 | 0.000141916 | 0 | 0 | 3(Loss) | true |

----
### Apache Builds Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1715.91 | 0.324294 | 5833.93ms | 124597 | 160 | 8.0691e+06 | 69249.1 | 0.320167 | 2.15173 | 9.77694 | 1.98439 | 0.00628301 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 1467.7 | 0.100618 | 6138.96ms | 124597 | 1280 | 8.49373e+06 | 80959.8 | 0.344819 | 2.5013 | 11.0847 | 2.17317 | 0.0086997 | 0 | 0 | 2(Loss) | true |
| simdjson (ondemand) | 1379.18 | 0.110461 | 6249.72ms | 124597 | 1280 | 1.15931e+07 | 86155.9 | 0.133707 | 2.65836 | 10.5787 | 2.1667 | 0.00904517 | 0 | 0 | 3(Loss) | true |
| simdjson (reflection) | 1368.44 | 0.0929524 | 6263.07ms | 124597 | 1280 | 8.33866e+06 | 86832.5 | 0.047755 | 2.69378 | 10.2868 | 1.97793 | 0.00655063 | 0 | 0 | 4(Loss) | true |
| Glaze | 1229.99 | 0.0906995 | 6526.38ms | 124597 | 1280 | 9.82726e+06 | 96606.5 | 0.0470171 | 2.99384 | 13.6673 | 2.78828 | 0.0139166 | 0 | 0 | 5(Loss) | true |

----
### Apache Builds Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2514.3 | 0.288508 | 5641.69ms | 124597 | 320 | 5.94905e+06 | 47259.6 | 0.110464 | 1.46376 | 6.82585 | 1.30162 | 0.00361904 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 2039.02 | 0.109583 | 5936.46ms | 124597 | 1280 | 5.21996e+06 | 58275.6 | 0.27489 | 1.81127 | 8.13269 | 1.49069 | 0.00525856 | 0 | 0 | 2(Loss) | true |
| simdjson (ondemand) | 1863.52 | 0.224897 | 6083.16ms | 124597 | 320 | 6.58057e+06 | 63763.8 | 0.0309244 | 1.97289 | 7.73554 | 1.5024 | 0.0056533 | 0 | 0 | 3(Loss) | true |
| simdjson (reflection) | 1718.68 | 0.152211 | 6214.4ms | 124597 | 640 | 7.08754e+06 | 69137.1 | 0.158525 | 2.13773 | 8.03463 | 1.44325 | 0.00365967 | 0 | 0 | 4(Loss) | true |
| Glaze | 1638.16 | 0.135841 | 6310.25ms | 124597 | 640 | 6.21363e+06 | 72535.6 | 0.136503 | 2.24929 | 10.8852 | 2.14115 | 0.00853112 | 0 | 0 | 5(Loss) | true |

----
### Apache Builds Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 17307.3 | 0.211161 | 8512.03ms | 136037 | 2560 | 641393 | 7495.99 | 0.0342123 | 0.216887 | 1.11755 | 0.209105 | 0.000256631 | 0 | 0 | 1(Win) | true |
| Glaze | 4590.57 | 0.111568 | 9590.7ms | 136076 | 2560 | 2.54651e+06 | 28269.3 | 0.00841307 | 0.804301 | 4.42517 | 0.750037 | 0.000507997 | 0 | 0 | 2(Loss) | true |
| simdjson (reflection) | 493.11 | 0.476549 | 5439.27ms | 136037 | 80 | 1.25757e+08 | 263096 | 0.153075 | 7.44152 | 32.7359 | 6.96799 | 0.0270973 | 0 | 0 | 3(Loss) | true |

----
### Apache Builds Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 17823.4 | 0.218749 | 8482.59ms | 136037 | 2560 | 649031 | 7278.92 | 0.108356 | 0.210308 | 1.11377 | 0.208245 | 0.00021861 | 0 | 0 | 1(Win) | true |
| Glaze | 5104.97 | 0.12099 | 9420.21ms | 136076 | 2560 | 2.42169e+06 | 25420.8 | 0.166088 | 0.725038 | 4.38827 | 0.742269 | 0.000618999 | 0 | 0 | 2(Loss) | true |
| simdjson (reflection) | 491.691 | 0.176373 | 5455.44ms | 136037 | 640 | 1.38604e+08 | 263855 | 0.193198 | 7.46274 | 32.7355 | 6.96804 | 0.0271128 | 0 | 0 | 3(Loss) | true |

----
### Apache Builds Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2151.92 | 0.126068 | 5124.51ms | 94653 | 1280 | 3.57958e+06 | 41947.7 | 0.203531 | 1.71239 | 8.4704 | 1.69355 | 0.00480775 | 0 | 0 | 1(Win) | true |
| simdjson (reflection) | 1953.55 | 0.230262 | 5233.71ms | 94653 | 320 | 3.62257e+06 | 46207.3 | 0.19998 | 1.89034 | 7.86406 | 1.43675 | 0.00551878 | 0 | 0 | 2(Loss) | true |
| Jsonifier | 1874.87 | 0.165856 | 5285.11ms | 94653 | 1280 | 8.16209e+06 | 48146.4 | 0.0645043 | 1.95771 | 7.15154 | 1.41174 | 0.00384015 | 0 | 0 | 3(Loss) | true |
| Glaze | 1759.74 | 0.228406 | 5369.8ms | 94653 | 320 | 4.39277e+06 | 51296.4 | 0.0223467 | 2.10091 | 10.5315 | 2.01925 | 0.00728354 | 0 | 0 | 4(Loss) | true |
| simdjson (ondemand) | 1550.83 | 0.169784 | 5536.2ms | 94653 | 640 | 6.25046e+06 | 58206.3 | 0.18639 | 2.37422 | 8.79689 | 1.77973 | 0.0115964 | 0 | 0 | 5(Loss) | true |

----
### Apache Builds Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2796.52 | 0.309913 | 5033.73ms | 94653 | 320 | 3.20231e+06 | 32278.8 | 0.520416 | 1.32251 | 6.7115 | 1.27536 | 0.00369197 | 0 | 0 | 1(Win) | true |
| Jsonifier | 2315.89 | 0.358602 | 5197.98ms | 94653 | 640 | 1.25037e+07 | 38977.7 | 0.00576418 | 1.59007 | 5.39094 | 0.993157 | 0.00285584 | 0 | 0 | 2(Loss) | true |
| simdjson (reflection) | 2280.25 | 0.179902 | 5229.06ms | 94653 | 640 | 3.24607e+06 | 39587 | 0.260988 | 1.62118 | 6.67282 | 1.15816 | 0.0043106 | 0 | 0 | 3(Loss) | true |
| Glaze | 2154.88 | 0.544556 | 5282.43ms | 94653 | 80 | 4.16292e+06 | 41890.1 | 0.0145939 | 1.71489 | 8.73012 | 1.59023 | 0.00600351 | 0 | 0 | 4(Loss) | true |
| simdjson (ondemand) | 2082.02 | 0.344732 | 5316.04ms | 94653 | 160 | 3.57422e+06 | 43356 | 0.139347 | 1.77687 | 6.95979 | 1.34107 | 0.00633835 | 0 | 0 | 5(Loss) | true |

----
### Apache Builds Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (reflection) | 2439.65 | 0.11271 | 5271.71ms | 124597 | 1280 | 3.8574e+06 | 48705.8 | 0.315604 | 1.50984 | 6.20953 | 1.10478 | 0.00393339 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 2264.36 | 0.147621 | 5378.28ms | 124597 | 640 | 3.84059e+06 | 52476.1 | 0.0720101 | 1.63227 | 7.23494 | 1.36606 | 0.00500127 | 0 | 0 | 2(Loss) | true |
| Jsonifier | 2054.57 | 0.150156 | 5543.91ms | 124597 | 640 | 4.82659e+06 | 57834.5 | 0.140083 | 1.79545 | 6.44161 | 1.31037 | 0.00436392 | 0 | 0 | 3(Loss) | true |
| simdjson (ondemand) | 1981.75 | 0.111383 | 5569.6ms | 124597 | 1280 | 5.70905e+06 | 59959.5 | 0.16303 | 1.86145 | 6.9205 | 1.36557 | 0.00880806 | 0 | 0 | 4(Loss) | true |
| Glaze | 1822.49 | 0.194642 | 5714.4ms | 124597 | 320 | 5.1536e+06 | 65199.3 | 0.0561807 | 2.02141 | 9.80293 | 1.92625 | 0.00795259 | 0 | 0 | 5(Loss) | true |

----
### Apache Builds Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (reflection) | 2802.55 | 0.177025 | 5283.29ms | 124597 | 640 | 3.60542e+06 | 42398.8 | 0.144312 | 1.31878 | 5.31899 | 0.897165 | 0.00335423 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 2749.69 | 0.165492 | 5309.24ms | 124597 | 640 | 3.27329e+06 | 43214 | 0.0224551 | 1.34261 | 5.9004 | 1.04893 | 0.004062 | 0 | 0 | 2(Loss) | true |
| simdjson (ondemand) | 2553.06 | 0.115695 | 5371.75ms | 124597 | 1280 | 3.71134e+06 | 46542.1 | 0.178173 | 1.44908 | 5.52833 | 1.03322 | 0.00504358 | 0 | 0 | 3(Loss) | true |
| Jsonifier | 2490.92 | 0.106536 | 5395.13ms | 124597 | 1280 | 3.306e+06 | 47703.3 | 0.0129987 | 1.48257 | 5.10629 | 0.993241 | 0.00322226 | 0 | 0 | 4(Loss) | true |
| Glaze | 2185.41 | 0.105793 | 5594.9ms | 124597 | 1280 | 4.23522e+06 | 54371.9 | 0.438476 | 1.69063 | 8.41707 | 1.59614 | 0.00618948 | 0 | 0 | 5(Loss) | true |

----
### Canada Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 827.749 | 0.11233 | 8589.95ms | 2251027 | 30 | 2.5461e+08 | 2.59348e+06 | 0.0225014 | 4.41969 | 25.1456 | 4.92035 | 0.00748036 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 757.196 | 0.134732 | 9327.38ms | 2251027 | 30 | 4.37733e+08 | 2.83513e+06 | 0.0139222 | 4.81971 | 26.5097 | 5.2665 | 0.00829617 | 0 | 0 | 2(Loss) | true |
| Glaze | 669.8 | 0.144425 | 5084.9ms | 2251027 | 40 | 8.57068e+08 | 3.20505e+06 | 0.0524889 | 5.46024 | 30.4985 | 5.73549 | 0.0101796 | 0 | 0 | 3(Loss) | true |
| simdjson (ondemand) | 649.173 | 0.381816 | 5222.05ms | 2251027 | 30 | 4.78266e+09 | 3.30689e+06 | 0.295553 | 5.62907 | 28.0391 | 5.25083 | 0.0126813 | 0 | 0 | 4(Loss) | true |
| simdjson (reflection) | 614.658 | 0.15701 | 5501.08ms | 2251027 | 80 | 2.40569e+09 | 3.49259e+06 | 0.0378244 | 5.93982 | 28.0877 | 5.20848 | 0.00870161 | 0 | 0 | 5(Loss) | true |

----
### Canada Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1017.99 | 0.113062 | 8597.93ms | 2251027 | 30 | 1.70542e+08 | 2.10881e+06 | 0.0058504 | 3.59413 | 20.4045 | 3.77464 | 0.00692127 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 911.644 | 0.117286 | 9335.75ms | 2251027 | 40 | 3.05113e+08 | 2.35481e+06 | 0.236474 | 4.00737 | 21.8313 | 4.1329 | 0.00771479 | 0 | 0 | 2(Loss) | true |
| Glaze | 792.18 | 0.0704423 | 5089.59ms | 2251027 | 80 | 2.91522e+08 | 2.70992e+06 | 0.165032 | 4.6182 | 25.7027 | 4.58287 | 0.00943667 | 0 | 0 | 3(Loss) | true |
| simdjson (ondemand) | 785.809 | 0.0847414 | 5118.08ms | 2251027 | 80 | 4.28755e+08 | 2.73189e+06 | 0.0189045 | 4.64978 | 23.3222 | 4.10784 | 0.00921848 | 0 | 0 | 4(Loss) | true |
| simdjson (reflection) | 720.494 | 0.191936 | 5446.95ms | 2251027 | 80 | 2.61639e+09 | 2.97955e+06 | 0.165679 | 5.07249 | 23.4111 | 4.07074 | 0.00721291 | 0 | 0 | 5(Loss) | true |

----
### Canada Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1232.27 | 0.0769284 | 5551.09ms | 2090326 | 160 | 2.47804e+08 | 1.61774e+06 | 0.00456134 | 2.96947 | 10.2892 | 0.802326 | 0.00579193 | 0 | 0 | 1(Win) | true |
| simdjson (reflection) | 1110.13 | 0.0550085 | 6108.36ms | 2090326 | 160 | 1.56119e+08 | 1.79572e+06 | 0.00428677 | 3.29459 | 10.3659 | 0.491567 | 0.00475184 | 0 | 0 | 2(Loss) | true |
| Glaze | 1073.15 | 0.0451547 | 6301.62ms | 2090234 | 160 | 1.12563e+08 | 1.85753e+06 | 0.16273 | 3.40846 | 9.6745 | 0.598286 | 0.0114607 | 0 | 0 | 3(Loss) | true |

----
### Canada Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1234.46 | 0.0996442 | 5556.54ms | 2090326 | 80 | 2.07142e+08 | 1.61487e+06 | 0.130724 | 2.96409 | 10.2889 | 0.802268 | 0.00579614 | 0 | 0 | 1(Win) | true |
| Glaze | 1139.21 | 0.103952 | 5960.43ms | 2090234 | 80 | 2.64689e+08 | 1.74981e+06 | 0.0168104 | 3.20817 | 9.67014 | 0.597309 | 0.0114792 | 0 | 0 | 2(Loss) | true |
| simdjson (reflection) | 1106.12 | 0.174638 | 6114.57ms | 2090326 | 40 | 3.96244e+08 | 1.80224e+06 | 0.0201866 | 3.29876 | 10.3657 | 0.491531 | 0.00479351 | 0 | 0 | 3(Loss) | true |

----
### Canada Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1685.97 | 0.0446729 | 9979.12ms | 5373214 | 160 | 2.94969e+08 | 3.03937e+06 | 0.123873 | 2.16801 | 12.245 | 2.34814 | 0.00330977 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 1626.26 | 0.0395662 | 10293.9ms | 5373214 | 160 | 2.48688e+08 | 3.15096e+06 | 0.0720605 | 2.24628 | 11.8294 | 2.21501 | 0.00352719 | 0 | 0 | 2(Loss) | true |
| simdjson (ondemand) | 1457.26 | 0.0508962 | 5542.28ms | 5373214 | 80 | 2.56245e+08 | 3.51639e+06 | 0.05677 | 2.50425 | 12.3367 | 2.23591 | 0.00528221 | 0 | 0 | 3(Loss) | true |
| simdjson (reflection) | 1361.09 | 0.226478 | 5893.68ms | 5373214 | 80 | 5.81615e+09 | 3.76485e+06 | 0.289253 | 2.68215 | 12.3573 | 2.2184 | 0.00366196 | 0 | 0 | 4(Loss) | true |
| Glaze | 1235.64 | 0.0846069 | 6487.55ms | 5373214 | 30 | 3.69333e+08 | 4.14708e+06 | 0.0465637 | 2.95218 | 16.0291 | 2.95881 | 0.00484822 | 0 | 0 | 5(Loss) | true |

----
### Canada Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1996.74 | 0.123972 | 9999.92ms | 5373214 | 80 | 8.09779e+08 | 2.56633e+06 | 0.0375292 | 1.82564 | 10.2944 | 1.87467 | 0.00300995 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 1928.12 | 0.0426562 | 10277ms | 5373214 | 160 | 2.05629e+08 | 2.65767e+06 | 0.0326925 | 1.89486 | 9.87926 | 1.74163 | 0.0033153 | 0 | 0 | 2(Loss) | true |
| simdjson (ondemand) | 1733.21 | 0.0860406 | 5465.08ms | 5373214 | 80 | 5.17679e+08 | 2.95653e+06 | 0.204314 | 2.1045 | 10.3607 | 1.75725 | 0.00393083 | 0 | 0 | 3(Loss) | true |
| simdjson (reflection) | 1594.14 | 0.193 | 5819.08ms | 5373214 | 80 | 3.07907e+09 | 3.21445e+06 | 0.411798 | 2.29089 | 10.3981 | 1.74177 | 0.00300486 | 0 | 0 | 4(Loss) | true |
| Glaze | 1408.64 | 0.0920027 | 6492.29ms | 5373214 | 30 | 3.3604e+08 | 3.63776e+06 | 0.215606 | 2.59565 | 14.068 | 2.48461 | 0.00448984 | 0 | 0 | 5(Loss) | true |

----
### Canada Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3248.03 | 0.138487 | 6606.69ms | 6661989 | 160 | 1.1741e+09 | 1.95607e+06 | 0.24049 | 1.12425 | 3.86521 | 0.427616 | 0.00194328 | 0 | 0 | 1(Win) | true |
| Glaze | 2331.93 | 0.069363 | 9001.21ms | 6661897 | 80 | 2.85699e+08 | 2.72447e+06 | 0.0730597 | 1.56538 | 4.46004 | 0.523031 | 0.0036267 | 0 | 0 | 2(Loss) | true |
| simdjson (reflection) | 337.88 | 0.543164 | 5719.97ms | 6661989 | 30 | 3.12943e+11 | 1.88036e+07 | 0.65517 | 10.8071 | 36.5463 | 4.69515 | 0.0110755 | 0 | 0 | 3(Loss) | true |

----
### Canada Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3299.18 | 0.171005 | 6490.96ms | 6661989 | 80 | 8.67572e+08 | 1.92574e+06 | 0.018545 | 1.10752 | 3.78055 | 0.410702 | 0.00188003 | 0 | 0 | 1(Win) | true |
| Glaze | 2909.36 | 0.108553 | 7328.6ms | 6661897 | 30 | 1.68581e+08 | 2.18374e+06 | 0.0946606 | 1.25599 | 4.45858 | 0.522706 | 0.00362382 | 0 | 0 | 2(Loss) | true |
| simdjson (reflection) | 331.127 | 0.612076 | 5838.94ms | 6661989 | 30 | 4.13761e+11 | 1.91871e+07 | 0.612058 | 11.0282 | 36.5422 | 4.69309 | 0.0111101 | 0 | 0 | 3(Loss) | true |

----
### Canada Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 19324.3 | 0.183201 | 7164.51ms | 2251027 | 640 | 2.65086e+07 | 111090 | 0.318455 | 0.189559 | 0.523565 | 0.0651108 | 3.43579e-05 | 0 | 0 | 1(Win) | true |
| Glaze | 12568.5 | 0.183103 | 8684.07ms | 2251027 | 640 | 6.25987e+07 | 170804 | 0.0833796 | 0.291348 | 0.93007 | 0.112478 | 0.000237296 | 0 | 0 | 2(Loss) | true |
| Jsonifier (two-stage) | 8677.08 | 0.147608 | 5308.16ms | 2251027 | 640 | 8.53522e+07 | 247404 | 0.128436 | 0.421612 | 1.79426 | 0.10564 | 6.96002e-06 | 0 | 0 | 3(Loss) | true |
| simdjson (reflection) | 7129.03 | 0.135461 | 6013.06ms | 2251027 | 640 | 1.0649e+08 | 301127 | 0.107284 | 0.513423 | 2.35305 | 0.359672 | 6.92531e-06 | 0 | 0 | 4(Loss) | true |
| simdjson (ondemand) | 7084.27 | 0.129442 | 6046.53ms | 2251027 | 640 | 9.84701e+07 | 303030 | 0.0490585 | 0.516025 | 2.35311 | 0.359695 | 8.00815e-06 | 0 | 0 | 5(Loss) | true |

----
### Canada Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 19469.5 | 0.13869 | 7133.66ms | 2251027 | 1280 | 2.99331e+07 | 110262 | 0.0437269 | 0.187969 | 0.523504 | 0.0650961 | 3.5178e-05 | 0 | 0 | 1(Win) | true |
| Glaze | 12595.9 | 0.200847 | 8684.96ms | 2251027 | 320 | 3.74958e+07 | 170432 | 0.00172904 | 0.290283 | 0.930002 | 0.112462 | 0.000230148 | 0 | 0 | 2(Loss) | true |
| Jsonifier (two-stage) | 8774.11 | 0.136115 | 5300.34ms | 2251027 | 640 | 7.09819e+07 | 244668 | 0.156019 | 0.415325 | 1.7942 | 0.105626 | 5.00952e-06 | 0 | 0 | 3(Loss) | true |
| simdjson (ondemand) STATISTICAL TIE | 7115.99 | 0.189307 | 6030.51ms | 2251027 | 320 | 1.0437e+08 | 301679 | 0.410602 | 0.514052 | 2.35304 | 0.359679 | 5.76265e-06 | 0 | 0 | 4(Tie) | true |
| simdjson (reflection) STATISTICAL TIE | 7106.98 | 0.29044 | 6024.98ms | 2251027 | 160 | 1.23147e+08 | 302062 | 0.0239454 | 0.514695 | 2.35298 | 0.359657 | 4.73395e-06 | 0 | 0 | 4(Tie) | true |

----
### Canada Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 20649.6 | 0.442331 | 5358.84ms | 5373214 | 80 | 9.63891e+07 | 248154 | 0.116868 | 0.177544 | 0.515984 | 0.0625738 | 2.99402e-06 | 0 | 0 | 1(Win) | true |
| Glaze | 13303 | 0.271304 | 7065.54ms | 5373214 | 160 | 1.74744e+08 | 385199 | 0.191928 | 0.275334 | 0.922313 | 0.109455 | 2.44267e-06 | 0 | 0 | 2(Loss) | true |
| Jsonifier (two-stage) | 9707.74 | 0.101563 | 8909.43ms | 5373214 | 320 | 9.19723e+07 | 527857 | 0.128372 | 0.377015 | 1.27569 | 0.0624154 | 3.36972e-06 | 0 | 0 | 3(Loss) | true |
| simdjson (reflection) | 8733.84 | 0.147184 | 9673.29ms | 5373214 | 160 | 1.19316e+08 | 586717 | 0.00561205 | 0.418391 | 1.57592 | 0.186995 | 3.13942e-06 | 0 | 0 | 4(Loss) | true |
| simdjson (ondemand) | 8645.82 | 0.11256 | 9720.02ms | 5373214 | 640 | 2.84844e+08 | 592691 | 0.0318947 | 0.422241 | 1.57594 | 0.187005 | 3.65179e-06 | 0 | 0 | 5(Loss) | true |

----
### Canada Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 20617.4 | 0.299807 | 5331.96ms | 5373214 | 160 | 8.88386e+07 | 248542 | 0.186543 | 0.177745 | 0.515958 | 0.0625676 | 2.08441e-06 | 0 | 0 | 1(Win) | true |
| Glaze | 13054.6 | 0.421317 | 7063.9ms | 5373214 | 40 | 1.09401e+08 | 392529 | 0.127742 | 0.279457 | 0.922283 | 0.109449 | 1.59588e-06 | 0 | 0 | 2(Loss) | true |
| Jsonifier (two-stage) | 9705.66 | 0.104704 | 8901.37ms | 5373214 | 320 | 9.77898e+07 | 527970 | 0.0584741 | 0.376654 | 1.27567 | 0.0624093 | 2.42522e-06 | 0 | 0 | 3(Loss) | true |
| simdjson (ondemand) STATISTICAL TIE | 8728.55 | 0.191141 | 9670.81ms | 5373214 | 80 | 1.00736e+08 | 587073 | 0.0807871 | 0.418678 | 1.57591 | 0.186998 | 2.72416e-06 | 0 | 0 | 4(Tie) | true |
| simdjson (reflection) STATISTICAL TIE | 8714.65 | 0.086927 | 9669.62ms | 5373214 | 640 | 1.67208e+08 | 588009 | 0.0518069 | 0.419081 | 1.57589 | 0.186989 | 2.24261e-06 | 0 | 0 | 4(Tie) | true |

----
### CitmCatalog Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1860.66 | 0.218876 | 5337.94ms | 500299 | 160 | 5.04016e+07 | 256427 | 0.285185 | 1.97477 | 8.60207 | 1.74712 | 0.0115034 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 1553.03 | 0.171277 | 6071.36ms | 500299 | 320 | 8.86033e+07 | 307221 | 0.036842 | 2.35683 | 9.7973 | 2.01223 | 0.0135286 | 0 | 0 | 2(Loss) | true |
| Glaze | 1391.03 | 0.210004 | 6401.37ms | 500299 | 160 | 8.30157e+07 | 342998 | 0.00381729 | 2.64835 | 11.7588 | 2.29067 | 0.0130463 | 0 | 0 | 3(Loss) | true |
| simdjson (reflection) | 1300.37 | 0.127224 | 6791.32ms | 500299 | 640 | 1.39458e+08 | 366912 | 0.15593 | 2.81201 | 10.9408 | 2.09219 | 0.0136361 | 0 | 0 | 4(Loss) | true |
| simdjson (ondemand) | 1148.28 | 0.102306 | 7422.23ms | 500299 | 640 | 1.15651e+08 | 415510 | 0.0784057 | 3.18112 | 12.5512 | 2.30306 | 0.0150532 | 0 | 0 | 5(Loss) | true |

----
### CitmCatalog Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2337.86 | 0.240545 | 5201.41ms | 500299 | 640 | 1.54239e+08 | 204085 | 0.897407 | 1.56705 | 7.53406 | 1.48296 | 0.00741299 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 1930.85 | 0.179144 | 5949.99ms | 500299 | 320 | 6.27068e+07 | 247104 | 0.122403 | 1.8918 | 8.72274 | 1.74648 | 0.00879675 | 0 | 0 | 2(Loss) | true |
| Glaze | 1650.46 | 0.176438 | 6286.99ms | 500299 | 160 | 4.16251e+07 | 289085 | 0.0685087 | 2.22844 | 10.6885 | 2.02576 | 0.00869017 | 0 | 0 | 3(Loss) | true |
| simdjson (reflection) | 1603.61 | 0.286899 | 6494.65ms | 500299 | 320 | 2.33169e+08 | 297531 | 0.118093 | 2.2804 | 9.84692 | 1.81912 | 0.00742205 | 0 | 0 | 4(Loss) | true |
| simdjson (ondemand) | 1427.83 | 0.220259 | 6987.01ms | 500299 | 160 | 8.66753e+07 | 334160 | 0.361334 | 2.56743 | 11.3777 | 2.01066 | 0.00810921 | 0 | 0 | 5(Loss) | true |

----
### CitmCatalog Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (reflection) | 8405.37 | 0.181984 | 5572.93ms | 500299 | 640 | 6.82954e+06 | 56764 | 0.141422 | 0.438349 | 1.90067 | 0.215835 | 0.0017177 | 0 | 0 | 1(Win) | true |
| Jsonifier | 8215.12 | 0.181829 | 5603.83ms | 500299 | 640 | 7.13735e+06 | 58078.5 | 0.254611 | 0.448402 | 1.9501 | 0.222247 | 0.00189104 | 0 | 0 | 2(Loss) | true |
| Glaze | 3561.32 | 0.319089 | 7652.75ms | 500299 | 320 | 5.84805e+07 | 133973 | 0.125282 | 1.0302 | 4.19445 | 0.586176 | 0.00112142 | 0 | 0 | 3(Loss) | true |

----
### CitmCatalog Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (reflection) | 8573.92 | 0.145583 | 5528.25ms | 500299 | 1280 | 8.40096e+06 | 55648.1 | 0.0469309 | 0.429506 | 1.89958 | 0.215583 | 0.00172432 | 0 | 0 | 1(Win) | true |
| Jsonifier | 8273.53 | 0.313192 | 5604.23ms | 500299 | 160 | 5.21937e+06 | 57668.5 | 0.0333368 | 0.44627 | 1.94901 | 0.221999 | 0.00189503 | 0 | 0 | 2(Loss) | true |
| Glaze | 4353.37 | 0.285531 | 6847.58ms | 500299 | 640 | 6.26753e+07 | 109598 | 0.426905 | 0.844959 | 4.17983 | 0.582938 | 0.0010977 | 0 | 0 | 3(Loss) | true |

----
### CitmCatalog Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2897.36 | 0.173024 | 6961.83ms | 1151920 | 320 | 1.37721e+08 | 379158 | 0.038654 | 1.25689 | 5.33282 | 1.09139 | 0.00612584 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 2807.27 | 0.222665 | 7157.47ms | 1151920 | 160 | 1.2148e+08 | 391326 | 0.154997 | 1.29782 | 4.83959 | 0.90436 | 0.00568946 | 0 | 0 | 2(Loss) | true |
| simdjson (reflection) | 2560.72 | 0.214227 | 7659.55ms | 1151920 | 160 | 1.35142e+08 | 429004 | 0.145057 | 1.4243 | 5.29992 | 0.939569 | 0.00536318 | 0 | 0 | 3(Loss) | true |
| simdjson (ondemand) | 2296.73 | 0.106332 | 8264.65ms | 1151920 | 640 | 1.65553e+08 | 478314 | 0.291873 | 1.58291 | 6.00602 | 1.03298 | 0.0061631 | 0 | 0 | 4(Loss) | true |
| Glaze | 1883.2 | 0.0917699 | 9546.26ms | 1151920 | 640 | 1.83414e+08 | 583346 | 0.259511 | 1.94 | 8.53108 | 1.61811 | 0.00725141 | 0 | 0 | 5(Loss) | true |

----
### CitmCatalog Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3475.64 | 0.312087 | 6848.08ms | 1151920 | 80 | 7.78428e+07 | 316073 | 0.0606121 | 1.0459 | 4.8659 | 0.976003 | 0.00416958 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 3412.64 | 0.168935 | 7065.34ms | 1151920 | 320 | 9.46346e+07 | 321908 | 0.0980871 | 1.0655 | 4.37407 | 0.789334 | 0.00368446 | 0 | 0 | 2(Loss) | true |
| simdjson (reflection) | 3114.87 | 0.261655 | 7316.34ms | 1151920 | 320 | 2.72505e+08 | 352681 | 0.140978 | 1.16956 | 4.82822 | 0.821906 | 0.00297906 | 0 | 0 | 3(Loss) | true |
| simdjson (ondemand) | 2835.64 | 0.281133 | 7771.71ms | 1151920 | 320 | 3.79591e+08 | 387410 | 0.465165 | 1.28433 | 5.48963 | 0.904073 | 0.00314851 | 0 | 0 | 4(Loss) | true |
| Glaze | 2110.08 | 0.27666 | 9403.31ms | 1151920 | 40 | 8.29851e+07 | 520623 | 0.0193075 | 1.72785 | 8.06199 | 1.50224 | 0.00533327 | 0 | 0 | 5(Loss) | true |

----
### CitmCatalog Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 10345.2 | 0.156 | 7729.26ms | 1439562 | 1280 | 5.48575e+07 | 132706 | 0.101209 | 0.353286 | 1.31085 | 0.229261 | 0.000842546 | 0 | 0 | 1(Win) | true |
| Glaze | 3669.38 | 0.249961 | 6924.93ms | 1439584 | 320 | 2.79889e+08 | 374149 | 0.369925 | 0.990663 | 3.48939 | 0.564288 | 0.000876831 | 0 | 0 | 2(Loss) | true |
| simdjson (reflection) | 391.16 | 0.499041 | 5500.77ms | 1439562 | 80 | 2.45422e+10 | 3.50975e+06 | 0.112071 | 9.29279 | 34.751 | 6.46339 | 0.0151338 | 0 | 0 | 3(Loss) | true |

----
### CitmCatalog Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 11626.4 | 0.122929 | 7345.3ms | 1439562 | 1280 | 2.69705e+07 | 118082 | 0.174343 | 0.314698 | 1.1729 | 0.204657 | 0.000727073 | 0 | 0 | 1(Win) | true |
| Glaze | 5261.5 | 0.26247 | 5545.45ms | 1439584 | 320 | 1.50095e+08 | 260932 | 0.0439999 | 0.689412 | 3.48353 | 0.562988 | 0.000861575 | 0 | 0 | 2(Loss) | true |
| simdjson (reflection) | 397.243 | 0.583328 | 5452.2ms | 1439562 | 80 | 3.25135e+10 | 3.456e+06 | 0.251485 | 9.1509 | 34.7494 | 6.46282 | 0.0153964 | 0 | 0 | 3(Loss) | true |

----
### CitmCatalog Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 7352.93 | 0.102753 | 5719.29ms | 500299 | 1280 | 5.69036e+06 | 64888.7 | 0.385433 | 0.497325 | 1.63825 | 0.394448 | 0.00111609 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 5734.61 | 0.111718 | 6191.35ms | 500299 | 1280 | 1.10589e+07 | 83200.5 | 0.0455188 | 0.636843 | 3.01332 | 0.27086 | 0.000760108 | 0 | 0 | 2(Loss) | true |
| Glaze | 5379.35 | 0.183372 | 6339.5ms | 500299 | 320 | 8.46476e+06 | 88695.1 | 0.0203618 | 0.681113 | 2.8698 | 0.491089 | 0.000899006 | 0 | 0 | 3(Loss) | true |
| simdjson (ondemand) STATISTICAL TIE | 4949.67 | 0.096004 | 6538.02ms | 500299 | 1280 | 1.09622e+07 | 96394.8 | 0.00110628 | 0.739752 | 3.80268 | 0.666422 | 0.00121104 | 0 | 0 | 4(Tie) | true |
| simdjson (reflection) STATISTICAL TIE | 4939.79 | 0.227913 | 6544.8ms | 500299 | 160 | 7.75358e+06 | 96587.6 | 0.126652 | 0.738691 | 3.73282 | 0.654519 | 0.00120525 | 0 | 0 | 4(Tie) | true |

----
### CitmCatalog Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 7331.06 | 0.133122 | 5715.39ms | 500299 | 640 | 4.80404e+06 | 65082.3 | 0.00607127 | 0.501259 | 1.61467 | 0.388256 | 0.00111455 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 5763.11 | 0.202958 | 6178.6ms | 500299 | 320 | 9.0346e+06 | 82789.1 | 0.120632 | 0.633392 | 2.98976 | 0.264668 | 0.000764012 | 0 | 0 | 2(Loss) | true |
| Glaze | 5413.23 | 0.167096 | 6321.99ms | 500299 | 320 | 6.94108e+06 | 88140.1 | 0.175329 | 0.675409 | 2.84374 | 0.484313 | 0.000881941 | 0 | 0 | 3(Loss) | true |
| simdjson (ondemand) | 5005 | 0.120419 | 6517.26ms | 500299 | 640 | 8.43374e+06 | 95329.1 | 0.148924 | 0.732403 | 3.77611 | 0.659644 | 0.00117159 | 0 | 0 | 4(Loss) | true |
| simdjson (reflection) | 4976.63 | 0.0821088 | 6537.5ms | 500299 | 1280 | 7.93191e+06 | 95872.5 | 0.0859404 | 0.735732 | 3.72847 | 0.653331 | 0.00119212 | 0 | 0 | 5(Loss) | true |

----
### CitmCatalog Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 14222.3 | 0.154141 | 6079.65ms | 1151920 | 640 | 9.07249e+06 | 77242.1 | 0.109804 | 0.257014 | 0.827413 | 0.143418 | 0.000270225 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 8167.36 | 0.149322 | 7657.33ms | 1151920 | 640 | 2.58171e+07 | 134506 | 0.397084 | 0.450542 | 1.78933 | 0.131514 | 0.00031978 | 0 | 0 | 2(Loss) | true |
| Glaze | 7890.1 | 0.130671 | 7665.33ms | 1151920 | 1280 | 4.23692e+07 | 139232 | 0.102965 | 0.461735 | 1.8191 | 0.264899 | 0.000983815 | 0 | 0 | 3(Loss) | true |
| simdjson (reflection) | 7376.31 | 0.196365 | 8062.42ms | 1151920 | 320 | 2.7368e+07 | 148930 | 0.0310137 | 0.49391 | 2.16933 | 0.315203 | 0.000420239 | 0 | 0 | 4(Loss) | true |
| simdjson (ondemand) | 7299.25 | 0.201212 | 8068.38ms | 1151920 | 320 | 2.93459e+07 | 150503 | 0.0693941 | 0.498876 | 2.19968 | 0.320373 | 0.000433448 | 0 | 0 | 5(Loss) | true |

----
### CitmCatalog Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 14386.4 | 0.210256 | 6071.07ms | 1151920 | 320 | 8.24872e+06 | 76360.7 | 0.131313 | 0.25466 | 0.81719 | 0.140729 | 0.000264623 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 8165.72 | 0.15007 | 7656.73ms | 1151920 | 1280 | 5.2174e+07 | 134533 | 0.0548003 | 0.446035 | 1.7791 | 0.128825 | 0.000310802 | 0 | 0 | 2(Loss) | true |
| Glaze | 7962.38 | 0.240182 | 7624.99ms | 1151920 | 160 | 1.75695e+07 | 137968 | 0.0777924 | 0.458842 | 1.80779 | 0.261955 | 0.000979468 | 0 | 0 | 3(Loss) | true |
| simdjson (reflection) STATISTICAL TIE | 7398.79 | 0.165782 | 8036.27ms | 1151920 | 640 | 3.87773e+07 | 148478 | 0.00138382 | 0.492784 | 2.16744 | 0.314687 | 0.000417547 | 0 | 0 | 4(Tie) | true |
| simdjson (ondemand) STATISTICAL TIE | 7388.89 | 0.206162 | 8048.81ms | 1151920 | 320 | 3.00645e+07 | 148677 | 0.0841247 | 0.492741 | 2.18813 | 0.317428 | 0.00041612 | 0 | 0 | 4(Tie) | true |

----
### Discord Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1928.28 | 0.149837 | 9601.97ms | 56369 | 2560 | 4.46706e+06 | 27878.6 | 0.053511 | 1.91039 | 8.21494 | 1.72912 | 0.00228319 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 1623.05 | 0.322606 | 9882.75ms | 56369 | 320 | 3.65353e+06 | 33121.4 | 0.0860767 | 2.26198 | 10.0473 | 2.0757 | 0.00283916 | 0 | 0 | 2(Loss) | true |
| Glaze | 1472.1 | 0.191713 | 5010.7ms | 56369 | 640 | 3.13683e+06 | 36517.8 | 0.00918988 | 2.50313 | 11.3816 | 2.33092 | 0.00809465 | 0 | 0 | 3(Loss) | true |
| simdjson (reflection) | 1273.65 | 0.195733 | 5131.85ms | 56369 | 1280 | 8.73621e+06 | 42207.7 | 0.00528608 | 2.89371 | 12.2235 | 2.28403 | 0.00395706 | 0 | 0 | 4(Loss) | true |
| simdjson (ondemand) | 1170.34 | 0.127749 | 5234.98ms | 56369 | 1280 | 4.40736e+06 | 45933.2 | 0.225026 | 3.14731 | 12.9845 | 2.64984 | 0.00660985 | 0 | 0 | 5(Loss) | true |

----
### Discord Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2571.77 | 0.395228 | 9446.11ms | 56369 | 320 | 2.18405e+06 | 20903 | 0.0196631 | 1.43154 | 6.24902 | 1.27017 | 0.00154795 | 0 | 0 | 1(Win) | true |
| Glaze STATISTICAL TIE | 2093.38 | 0.189187 | 9720.08ms | 56369 | 1280 | 3.02117e+06 | 25679.8 | 0.138557 | 1.75074 | 9.17272 | 1.81204 | 0.00203086 | 0 | 0 | 2(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 2089.05 | 0.172575 | 9727.03ms | 56369 | 1280 | 2.52435e+06 | 25733.1 | 0.00457238 | 1.76248 | 8.07041 | 1.61351 | 0.00174446 | 0 | 0 | 2(Tie) | true |
| simdjson (reflection) | 1481.83 | 0.289677 | 5125.39ms | 56369 | 30 | 331309 | 36277.9 | 0.112247 | 2.51646 | 10.7072 | 1.93679 | 0.00352854 | 0 | 0 | 4(Loss) | true |
| simdjson (ondemand) | 1361.28 | 0.270695 | 5196.08ms | 56369 | 320 | 3.65676e+06 | 39490.5 | 0.142663 | 2.7076 | 10.7647 | 2.13885 | 0.00840527 | 0 | 0 | 5(Loss) | true |

----
### Discord Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 11796.1 | 0.357557 | 8349.41ms | 56369 | 2560 | 679733 | 4557.26 | 0.819182 | 0.321132 | 1.4577 | 0.223776 | 0.000382455 | 0 | 0 | 1(Win) | true |
| simdjson (reflection) | 10415.2 | 0.240505 | 8413.73ms | 56369 | 2560 | 394485 | 5161.44 | 0.00927183 | 0.362735 | 1.59781 | 0.274868 | 0.000363647 | 0 | 0 | 2(Loss) | true |
| Glaze | 4551.12 | 0.157356 | 8771.25ms | 56369 | 2560 | 884405 | 11812 | 0.392627 | 0.819062 | 3.46409 | 0.510245 | 0.00033974 | 0 | 0 | 3(Loss) | true |

----
### Discord Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 12326.2 | 0.421009 | 8325.71ms | 56369 | 1280 | 431534 | 4361.25 | 0.312256 | 0.30902 | 1.44869 | 0.221718 | 0.000313199 | 0 | 0 | 1(Win) | true |
| simdjson (reflection) | 10640.8 | 0.348551 | 8426.62ms | 56369 | 1280 | 396895 | 5052.04 | 0.134486 | 0.355591 | 1.58797 | 0.272561 | 0.000293296 | 0 | 0 | 2(Loss) | true |
| Glaze | 5182.2 | 0.24358 | 8690.03ms | 56369 | 1280 | 817236 | 10373.5 | 0.169548 | 0.719985 | 3.38067 | 0.49247 | 0.000238468 | 0 | 0 | 3(Loss) | true |

----
### Discord Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2311.3 | 0.29148 | 9971.57ms | 83958 | 160 | 1.63137e+06 | 34642.3 | 0.11976 | 1.58548 | 6.77522 | 1.42433 | 0.00234291 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 2168.38 | 0.316961 | 5031.55ms | 83958 | 320 | 4.38342e+06 | 36925.5 | 0.0875924 | 1.69148 | 7.25047 | 1.42694 | 0.00234109 | 0 | 0 | 2(Loss) | true |
| simdjson (reflection) | 1797.23 | 0.193751 | 5208.46ms | 83958 | 640 | 4.76852e+06 | 44551.1 | 0.104654 | 2.03648 | 8.52309 | 1.55129 | 0.00301176 | 0 | 0 | 3(Loss) | true |
| Glaze STATISTICAL TIE | 1648.08 | 0.181597 | 5331.32ms | 83958 | 640 | 4.98158e+06 | 48582.9 | 0.0251729 | 2.22834 | 10.295 | 2.16197 | 0.00647249 | 0 | 0 | 4(Tie) | true |
| simdjson (ondemand) STATISTICAL TIE | 1647.1 | 0.170441 | 5320ms | 83958 | 640 | 4.39354e+06 | 48612 | 0.245025 | 2.22319 | 9.02595 | 1.79383 | 0.00560159 | 0 | 0 | 4(Tie) | true |

----
### Discord Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2959.62 | 0.157019 | 9806.7ms | 83958 | 1280 | 2.30977e+06 | 27053.7 | 0.0598127 | 1.24279 | 5.4578 | 1.11671 | 0.00145195 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 2708.25 | 0.268985 | 9904.81ms | 83958 | 2560 | 1.61899e+07 | 29564.7 | 0.0926461 | 1.3528 | 5.92955 | 1.11839 | 0.00143883 | 0 | 0 | 2(Loss) | true |
| simdjson (reflection) STATISTICAL TIE | 2065.38 | 0.201628 | 5161.92ms | 83958 | 640 | 3.91026e+06 | 38767 | 0.0810318 | 1.77661 | 7.4967 | 1.31647 | 0.00246509 | 0 | 0 | 3(Tie) | true |
| Glaze STATISTICAL TIE | 2061.46 | 0.27904 | 5194.07ms | 83958 | 160 | 1.87944e+06 | 38840.8 | 0.190592 | 1.79094 | 8.81384 | 1.81503 | 0.00430476 | 0 | 0 | 3(Tie) | true |
| simdjson (ondemand) | 1940.92 | 0.138243 | 5285.58ms | 83958 | 1280 | 4.16296e+06 | 41252.8 | 0.139142 | 1.88773 | 7.54538 | 1.45394 | 0.00573337 | 0 | 0 | 5(Loss) | true |

----
### Discord Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 12263.8 | 0.292748 | 8497.91ms | 94370 | 30 | 13846.1 | 7338.53 | 0.117327 | 0.305825 | 1.33221 | 0.236834 | 0.000565505 | 0 | 0 | 1(Win) | true |
| Glaze | 4235.36 | 0.193997 | 9238.58ms | 94370 | 2560 | 4.35027e+06 | 21249.3 | 0.0954269 | 0.867862 | 3.84128 | 0.680672 | 0.000985197 | 0 | 0 | 2(Loss) | true |
| simdjson (reflection) | 407.413 | 0.157036 | 9779.86ms | 94370 | 1280 | 1.54031e+08 | 220902 | 0.248164 | 8.96455 | 37.1777 | 7.54513 | 0.0273956 | 0 | 0 | 3(Loss) | true |

----
### Discord Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 12624 | 0.113579 | 8458.65ms | 94370 | 80 | 5245.2 | 7129.16 | 0.401194 | 0.299758 | 1.32663 | 0.235562 | 0.000522809 | 0 | 0 | 1(Win) | true |
| Glaze | 5096.79 | 0.373713 | 9012.99ms | 94370 | 30 | 130639 | 17657.8 | 0.0865721 | 0.735694 | 3.78244 | 0.668083 | 0.000980184 | 0 | 0 | 2(Loss) | true |
| simdjson (reflection) | 407.081 | 0.240822 | 9789.58ms | 94370 | 640 | 1.81418e+08 | 221082 | 0.0855278 | 8.98322 | 37.181 | 7.54606 | 0.027465 | 0 | 0 | 3(Loss) | true |

----
### Discord Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2184.19 | 0.126301 | 9427.72ms | 56369 | 2560 | 2.47375e+06 | 24612.2 | 0.182047 | 1.68949 | 7.95343 | 1.45626 | 0.00216595 | 0 | 0 | 1(Win) | true |
| simdjson (reflection) | 1888.12 | 0.15581 | 9537.01ms | 56369 | 1280 | 2.51895e+06 | 28471.5 | 0.296882 | 1.95993 | 7.83064 | 1.49827 | 0.00405359 | 0 | 0 | 2(Loss) | true |
| simdjson (ondemand) | 1757.87 | 0.141669 | 9695.42ms | 56369 | 2560 | 4.80503e+06 | 30581.1 | 0.367817 | 2.08908 | 8.05351 | 1.56121 | 0.00660708 | 0 | 0 | 3(Loss) | true |
| Jsonifier | 1423.54 | 0.266189 | 5006.9ms | 56369 | 320 | 3.2335e+06 | 37763.5 | 0.118824 | 2.59473 | 9.59567 | 2.43254 | 0.00333245 | 0 | 0 | 4(Loss) | true |
| Glaze | 1100.48 | 0.118975 | 5289.19ms | 56369 | 1280 | 4.32356e+06 | 48849.3 | 0.387244 | 3.34927 | 17.387 | 3.19954 | 0.00769406 | 0 | 0 | 5(Loss) | true |

----
### Discord Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2661.81 | 0.13703 | 9335.09ms | 56369 | 2560 | 1.96064e+06 | 20195.9 | 0.233234 | 1.38882 | 6.60407 | 1.15418 | 0.00160914 | 0 | 0 | 1(Win) | true |
| simdjson (reflection) | 2168.36 | 0.228662 | 9540.28ms | 56369 | 1280 | 4.11352e+06 | 24791.8 | 0.410133 | 1.70067 | 6.64301 | 1.23552 | 0.00366997 | 0 | 0 | 2(Loss) | true |
| simdjson (ondemand) | 2155 | 0.165708 | 9568.59ms | 56369 | 1280 | 2.18717e+06 | 24945.5 | 0.0665173 | 1.71786 | 6.53136 | 1.23199 | 0.00591838 | 0 | 0 | 3(Loss) | true |
| Jsonifier | 1596.08 | 0.16953 | 5044.07ms | 56369 | 1280 | 4.17324e+06 | 33681.1 | 0.36478 | 2.30311 | 8.24964 | 2.13126 | 0.00255263 | 0 | 0 | 4(Loss) | true |
| Glaze | 1211.24 | 0.37358 | 5278.15ms | 56369 | 160 | 4.39856e+06 | 44382.5 | 0.147545 | 3.05237 | 15.876 | 2.86244 | 0.00753306 | 0 | 0 | 5(Loss) | true |

----
### Discord Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2851.24 | 0.301769 | 9558.58ms | 83958 | 320 | 2.29803e+06 | 28082 | 0.27221 | 1.29616 | 5.80121 | 1.00415 | 0.00169091 | 0 | 0 | 1(Win) | true |
| simdjson (reflection) | 2614.41 | 0.197597 | 9691.02ms | 83958 | 1280 | 4.68757e+06 | 30625.9 | 0.0327307 | 1.40309 | 5.55662 | 1.02083 | 0.00329138 | 0 | 0 | 2(Loss) | true |
| simdjson (ondemand) | 2518.96 | 0.145248 | 9725.98ms | 83958 | 1280 | 2.72841e+06 | 31786.3 | 0.174228 | 1.46617 | 5.72734 | 1.06756 | 0.0043525 | 0 | 0 | 3(Loss) | true |
| Jsonifier | 1846.74 | 0.127042 | 5169.65ms | 83958 | 1280 | 3.88341e+06 | 43356.7 | 0.223158 | 1.98974 | 7.57565 | 1.95155 | 0.00365792 | 0 | 0 | 4(Loss) | true |
| Glaze | 1334.94 | 0.118669 | 5583.84ms | 83958 | 1280 | 6.48459e+06 | 59979.1 | 0.0646906 | 2.75495 | 14.4604 | 2.83732 | 0.00735726 | 0 | 0 | 5(Loss) | true |

----
### Discord Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3365.8 | 0.143038 | 9507.81ms | 83958 | 2560 | 2.96406e+06 | 23788.8 | 0.138027 | 1.09423 | 4.88991 | 0.799876 | 0.00136434 | 0 | 0 | 1(Win) | true |
| simdjson (reflection) | 3084.7 | 0.179417 | 9627.01ms | 83958 | 1280 | 2.77611e+06 | 25956.7 | 0.351657 | 1.19711 | 4.7609 | 0.844161 | 0.00252435 | 0 | 0 | 2(Loss) | true |
| simdjson (ondemand) | 3035.8 | 0.35673 | 9660.99ms | 83958 | 320 | 2.83275e+06 | 26374.8 | 0.204959 | 1.21607 | 4.69359 | 0.843327 | 0.00396374 | 0 | 0 | 3(Loss) | true |
| Jsonifier | 2059.64 | 0.202428 | 5121.84ms | 83958 | 30 | 185782 | 38875 | 0.0242717 | 1.81018 | 6.6635 | 1.74715 | 0.00321589 | 0 | 0 | 4(Loss) | true |
| Glaze | 1477 | 0.175817 | 5514.28ms | 83958 | 1280 | 1.16277e+07 | 54210.2 | 0.0685344 | 2.49293 | 13.4417 | 2.61017 | 0.00630212 | 0 | 0 | 5(Loss) | true |

----
### Github Events Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1484.11 | 0.127591 | 9878.45ms | 53331 | 2560 | 4.89451e+06 | 34270.1 | 0.0704155 | 2.48738 | 7.99696 | 1.59299 | 0.00632311 | 0 | 0 | 1(Win) | true |
| simdjson (reflection) | 1352.44 | 0.154962 | 5017.12ms | 53331 | 1280 | 4.34689e+06 | 37606.3 | 0.0620689 | 2.73153 | 9.68338 | 1.80315 | 0.00422888 | 0 | 0 | 2(Loss) | true |
| Jsonifier (two-stage) | 1330.9 | 0.306396 | 5035.33ms | 53331 | 320 | 4.3872e+06 | 38215.2 | 1.2554 | 2.7789 | 9.33257 | 1.78015 | 0.00504778 | 0 | 0 | 3(Loss) | true |
| simdjson (ondemand) | 1273.91 | 0.200005 | 5063.5ms | 53331 | 1280 | 8.16163e+06 | 39924.7 | 0.0389546 | 2.89676 | 9.18368 | 1.88119 | 0.00401585 | 0 | 0 | 4(Loss) | true |
| Glaze | 1117.54 | 0.130444 | 5228.56ms | 53331 | 1280 | 4.51118e+06 | 45510.9 | 0.270863 | 3.29564 | 11.5712 | 2.27509 | 0.018078 | 0 | 0 | 5(Loss) | true |

----
### Github Events Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2004.6 | 0.262342 | 9738.8ms | 53331 | 640 | 2.83544e+06 | 25371.9 | 0.0829422 | 1.84596 | 5.8649 | 1.10551 | 0.00443474 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 1736.44 | 0.179689 | 9931.28ms | 53331 | 1280 | 3.54561e+06 | 29290 | 0.104331 | 2.12935 | 7.20656 | 1.29473 | 0.00349171 | 0 | 0 | 2(Loss) | true |
| simdjson (reflection) | 1463.2 | 0.29697 | 5117.76ms | 53331 | 640 | 6.81956e+06 | 34759.7 | 0.00783117 | 2.51988 | 7.95568 | 1.40036 | 0.00979748 | 0 | 0 | 3(Loss) | true |
| simdjson (ondemand) | 1429.7 | 0.280353 | 5118.7ms | 53331 | 320 | 3.18296e+06 | 35574.2 | 0.00617585 | 2.58937 | 7.17265 | 1.42735 | 0.0113888 | 0 | 0 | 4(Loss) | true |
| Glaze | 1417.71 | 0.321235 | 5156.48ms | 53331 | 320 | 4.2499e+06 | 35875 | 0.0263345 | 2.59148 | 9.44515 | 1.78871 | 0.0147675 | 0 | 0 | 5(Loss) | true |

----
### Github Events Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 12090.7 | 0.491737 | 8342.26ms | 58581 | 160 | 82602.3 | 4620.66 | 0.185517 | 0.31547 | 1.05449 | 0.16758 | 0.000177105 | 0 | 0 | 1(Win) | true |
| simdjson (reflection) | 10131.1 | 0.357485 | 8432.04ms | 58581 | 1280 | 497427 | 5514.45 | 0.0530281 | 0.37196 | 1.30851 | 0.197419 | 0.000172704 | 0 | 0 | 2(Loss) | true |
| Glaze | 5115.47 | 0.561802 | 8638.76ms | 58581 | 320 | 1.20464e+06 | 10921.2 | 0.0714554 | 0.725475 | 2.57742 | 0.385962 | 0.000251948 | 0 | 0 | 3(Loss) | true |

----
### Github Events Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 12569.1 | 0.227704 | 8369.33ms | 58581 | 80 | 8194.81 | 4444.81 | 0.557917 | 0.30437 | 1.04546 | 0.165514 | 0.000103703 | 0 | 0 | 1(Win) | true |
| simdjson (reflection) | 10624.3 | 0.188596 | 8411.85ms | 58581 | 160 | 15736.2 | 5258.45 | 0.24874 | 0.358611 | 1.29947 | 0.195353 | 8.70589e-05 | 0 | 0 | 2(Loss) | true |
| Glaze | 5932.33 | 0.407472 | 8569.95ms | 58581 | 640 | 942408 | 9417.41 | 0.114164 | 0.628969 | 2.49571 | 0.36884 | 0.000158034 | 0 | 0 | 3(Loss) | true |

----
### Github Events Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1658.9 | 0.124018 | 10022.1ms | 65103 | 2560 | 5.51534e+06 | 37426.7 | 0.0634246 | 2.22641 | 7.24891 | 1.42235 | 0.00478135 | 0 | 0 | 1(Win) | true |
| simdjson (reflection) | 1525.4 | 0.171496 | 5108.46ms | 65103 | 1280 | 6.23662e+06 | 40702 | 0.223471 | 2.40343 | 8.14317 | 1.49239 | 0.00655778 | 0 | 0 | 2(Loss) | true |
| simdjson (ondemand) | 1451.76 | 0.493698 | 5148.4ms | 65103 | 160 | 7.1327e+06 | 42766.7 | 0.115908 | 2.52365 | 7.66533 | 1.54091 | 0.00625614 | 0 | 0 | 3(Loss) | true |
| Jsonifier (two-stage) | 1419.64 | 0.195763 | 5196.63ms | 65103 | 640 | 4.69125e+06 | 43734.4 | 0.132985 | 2.60239 | 8.1795 | 1.50972 | 0.00608917 | 0 | 0 | 4(Loss) | true |
| Glaze | 1301.51 | 0.383266 | 5274.95ms | 65103 | 160 | 5.34842e+06 | 47703.7 | 0.113511 | 2.83849 | 10.7433 | 2.11603 | 0.00854771 | 0 | 0 | 5(Loss) | true |

----
### Github Events Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2167.13 | 0.140894 | 9915.94ms | 65103 | 2560 | 4.17115e+06 | 28649.4 | 0.111063 | 1.70508 | 5.51151 | 1.02589 | 0.00339028 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 1816.7 | 0.148811 | 5120.89ms | 65103 | 1280 | 3.31068e+06 | 34175.7 | 0.0159833 | 2.04628 | 6.44229 | 1.11338 | 0.0042677 | 0 | 0 | 2(Loss) | true |
| simdjson (reflection) | 1782.57 | 0.188537 | 5140.84ms | 65103 | 320 | 1.37991e+06 | 34830 | 0.165621 | 2.08009 | 6.69626 | 1.15728 | 0.00785832 | 0 | 0 | 3(Loss) | true |
| simdjson (ondemand) | 1690.34 | 0.167183 | 5190.84ms | 65103 | 1280 | 4.82667e+06 | 36730.6 | 0.157026 | 2.18507 | 6.06997 | 1.18336 | 0.00985005 | 0 | 0 | 4(Loss) | true |
| Glaze | 1483.24 | 0.258761 | 5314.38ms | 65103 | 320 | 3.75427e+06 | 41859 | 0.0748831 | 2.49077 | 8.9969 | 1.71845 | 0.012041 | 0 | 0 | 5(Loss) | true |

----
### Github Events Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 11104.9 | 0.262931 | 8454.18ms | 78778 | 2560 | 810027 | 6765.32 | 0.431725 | 0.336355 | 1.0727 | 0.186067 | 0.00015731 | 0 | 0 | 1(Win) | true |
| Glaze | 3598.25 | 0.238609 | 9180.56ms | 78778 | 1280 | 3.17696e+06 | 20879.2 | 0.555019 | 1.02875 | 3.05427 | 0.501067 | 0.000246718 | 0 | 0 | 2(Loss) | true |
| simdjson (reflection) | 493.533 | 0.172694 | 7991.74ms | 78778 | 640 | 4.42297e+07 | 152226 | 0.0294273 | 7.44213 | 27.7933 | 6.524 | 0.0362129 | 0 | 0 | 3(Loss) | true |

----
### Github Events Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 11610.2 | 0.313037 | 8422.28ms | 78778 | 1280 | 525212 | 6470.93 | 0.163674 | 0.32429 | 1.06617 | 0.184557 | 9.8229e-05 | 0 | 0 | 1(Win) | true |
| Glaze | 4394.39 | 0.262961 | 9000.26ms | 78778 | 1280 | 2.58705e+06 | 17096.5 | 0.16432 | 0.839436 | 2.98359 | 0.48591 | 0.000152039 | 0 | 0 | 2(Loss) | true |
| simdjson (reflection) | 486.452 | 0.245087 | 8042.41ms | 78778 | 320 | 4.5848e+07 | 154442 | 0.3492 | 7.55423 | 27.8086 | 6.52783 | 0.0385216 | 0 | 0 | 3(Loss) | true |

----
### Github Events Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 7426.46 | 0.290963 | 8439.97ms | 53331 | 2560 | 1.01651e+06 | 6848.54 | 0.113627 | 0.505563 | 2.02738 | 0.247792 | 0.000588373 | 0 | 0 | 1(Win) | true |
| simdjson (reflection) | 6142.56 | 0.249189 | 8481.35ms | 53331 | 2560 | 1.08983e+06 | 8280 | 0.0442418 | 0.608734 | 2.32715 | 0.335734 | 0.00112786 | 0 | 0 | 2(Loss) | true |
| Jsonifier | 6058.69 | 0.283298 | 8581.86ms | 53331 | 1280 | 723935 | 8394.62 | 0.368515 | 0.617455 | 1.61133 | 0.271381 | 0.000392361 | 0 | 0 | 3(Loss) | true |
| simdjson (ondemand) | 5657.13 | 0.189304 | 8558.37ms | 53331 | 40 | 11586.4 | 8990.5 | 0.30719 | 0.663503 | 2.45913 | 0.377435 | 0.00128021 | 0 | 0 | 4(Loss) | true |
| Glaze | 5243.44 | 0.200529 | 8613.45ms | 53331 | 2560 | 968544 | 9699.81 | 0.177234 | 0.712781 | 3.28526 | 0.523598 | 0.000987275 | 0 | 0 | 5(Loss) | true |

----
### Github Events Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 7922.41 | 0.121357 | 8416.16ms | 53331 | 80 | 4855.83 | 6419.81 | 0.0945235 | 0.479027 | 1.94979 | 0.229679 | 0.000678311 | 0 | 0 | 1(Win) | true |
| simdjson (reflection) | 6406.24 | 0.196113 | 8488.83ms | 53331 | 2560 | 620593 | 7939.2 | 0.18551 | 0.586305 | 2.28428 | 0.324671 | 0.00109525 | 0 | 0 | 2(Loss) | true |
| Jsonifier | 6314.23 | 0.292838 | 8555.94ms | 53331 | 1280 | 712171 | 8054.89 | 0.111382 | 0.592067 | 1.53385 | 0.253267 | 0.000331011 | 0 | 0 | 3(Loss) | true |
| simdjson (ondemand) | 5924.33 | 0.20706 | 8523.67ms | 53331 | 640 | 202233 | 8585 | 0.162937 | 0.635829 | 2.3392 | 0.347265 | 0.00134818 | 0 | 0 | 4(Loss) | true |
| Glaze | 5600.04 | 0.278418 | 8605.45ms | 53331 | 1280 | 818435 | 9082.16 | 0.152574 | 0.668325 | 3.11894 | 0.483959 | 0.000970223 | 0 | 0 | 5(Loss) | true |

----
### Github Events Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 7553.91 | 0.195474 | 8533.6ms | 65103 | 2560 | 660808 | 8219.19 | 0.444112 | 0.496071 | 1.89463 | 0.214214 | 0.000579754 | 0 | 0 | 1(Win) | true |
| simdjson (reflection) | 6866.4 | 0.326251 | 8596.69ms | 65103 | 1280 | 1.11393e+06 | 9042.16 | 0.636072 | 0.543203 | 2.08831 | 0.286008 | 0.00109051 | 0 | 0 | 2(Loss) | true |
| Jsonifier STATISTICAL TIE | 6376.95 | 0.305617 | 8616.14ms | 65103 | 1280 | 1.13329e+06 | 9736.17 | 0.117168 | 0.582036 | 1.66731 | 0.290509 | 0.000602627 | 0 | 0 | 3(Tie) | true |
| simdjson (ondemand) STATISTICAL TIE | 6323.88 | 0.306388 | 8627.62ms | 65103 | 1280 | 1.15822e+06 | 9817.88 | 0.193796 | 0.589965 | 2.19434 | 0.319755 | 0.00125838 | 0 | 0 | 3(Tie) | true |
| Glaze | 5146.59 | 0.331385 | 8732.26ms | 65103 | 640 | 1.02284e+06 | 12063.7 | 0.414129 | 0.722335 | 3.36252 | 0.566195 | 0.00112723 | 0 | 0 | 5(Loss) | true |

----
### Github Events Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 7937.39 | 0.261809 | 8562.84ms | 65103 | 40 | 16775.5 | 7822.1 | 0.112801 | 0.472999 | 1.83111 | 0.199376 | 0.000538378 | 0 | 0 | 1(Win) | true |
| simdjson (reflection) | 7107.24 | 0.362138 | 8603.67ms | 65103 | 1280 | 1.28103e+06 | 8735.75 | 0.664563 | 0.524273 | 2.04898 | 0.276086 | 0.00104477 | 0 | 0 | 2(Loss) | true |
| simdjson (ondemand) | 6629.3 | 0.2277 | 8614.6ms | 65103 | 2560 | 1.16421e+06 | 9365.55 | 0.279326 | 0.562513 | 2.09397 | 0.294595 | 0.00124683 | 0 | 0 | 3(Loss) | true |
| Jsonifier | 6581.33 | 0.229579 | 8615.75ms | 65103 | 2560 | 1.20083e+06 | 9433.82 | 0.074194 | 0.564352 | 1.60386 | 0.275671 | 0.000571672 | 0 | 0 | 4(Loss) | true |
| Glaze | 5458.42 | 0.620444 | 8680.22ms | 65103 | 160 | 796879 | 11374.5 | 0.318337 | 0.684537 | 3.22862 | 0.534476 | 0.00109192 | 0 | 0 | 5(Loss) | true |

----
### Google Maps Response Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1748.61 | 0.426705 | 8454.08ms | 11812 | 1280 | 967222 | 6442.15 | 0.800677 | 2.13815 | 8.58839 | 1.51033 | 0.0019311 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 1445.73 | 0.258702 | 8542.82ms | 11812 | 2560 | 1.04019e+06 | 7791.79 | 0.114625 | 2.58043 | 11.433 | 2.20488 | 0.00627536 | 0 | 0 | 2(Loss) | true |
| Glaze | 1402.68 | 0.123926 | 8545.25ms | 11812 | 1280 | 126782 | 8030.89 | 1.37669 | 2.68029 | 13.1241 | 2.72071 | 0.00254998 | 0 | 0 | 3(Loss) | true |
| simdjson (reflection) | 1101.18 | 0.427695 | 8735.87ms | 11812 | 320 | 612561 | 10229.8 | 0.0389947 | 3.38007 | 11.9488 | 2.11184 | 0.00662144 | 0 | 0 | 4(Loss) | true |
| simdjson (ondemand) | 927.808 | 0.17689 | 8769.73ms | 11812 | 2560 | 1.1808e+06 | 12141.3 | 0.0441029 | 3.97631 | 14.98 | 3.01947 | 0.00847936 | 0 | 0 | 5(Loss) | true |

----
### Google Maps Response Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1953.05 | 0.364972 | 8455.63ms | 11812 | 1280 | 567218 | 5767.8 | 0.131383 | 1.92938 | 7.80308 | 1.32179 | 0.00180874 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 1590.33 | 0.49005 | 8549.52ms | 11812 | 640 | 771140 | 7083.31 | 0.0856176 | 2.35929 | 10.6479 | 2.01634 | 0.00592036 | 0 | 0 | 2(Loss) | true |
| Glaze | 1548.12 | 0.372829 | 8550.86ms | 11812 | 320 | 235507 | 7276.42 | 0.216327 | 2.42677 | 12.1411 | 2.49255 | 0.0026472 | 0 | 0 | 3(Loss) | true |
| simdjson (reflection) | 1177.44 | 0.225379 | 8683.04ms | 11812 | 2560 | 1.19025e+06 | 9567.2 | 0.124518 | 3.14413 | 11.3982 | 1.97621 | 0.00552623 | 0 | 0 | 4(Loss) | true |
| simdjson (ondemand) | 992.327 | 0.257923 | 8786.61ms | 11812 | 1280 | 1.0973e+06 | 11351.9 | 0.4962 | 3.73049 | 14.1897 | 2.83788 | 0.0088058 | 0 | 0 | 5(Loss) | true |

----
### Google Maps Response Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 8850.15 | 0.191635 | 8216.56ms | 11812 | 320 | 1903.9 | 1272.84 | 0.371307 | 0.462425 | 1.88038 | 0.226803 | 0.000846597 | 0 | 0 | 1(Win) | true |
| simdjson (reflection) | 7631.27 | 0.203824 | 8256.28ms | 11812 | 80 | 724.196 | 1476.14 | 0.350193 | 0.530076 | 2.10989 | 0.279885 | 0.000846597 | 0 | 0 | 2(Loss) | true |
| Glaze | 2680.64 | 0.351014 | 8398.7ms | 11812 | 2560 | 557003 | 4202.28 | 0.176286 | 1.40869 | 5.4492 | 0.814172 | 0.00109545 | 0 | 0 | 3(Loss) | true |

----
### Google Maps Response Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 10198.6 | 0.692303 | 8229.19ms | 11812 | 2560 | 149693 | 1104.55 | 0.385333 | 0.401878 | 1.83644 | 0.216475 | 0.000427168 | 0 | 0 | 1(Win) | true |
| simdjson (reflection) | 8959.87 | 0.598511 | 8225.78ms | 11812 | 640 | 36238.3 | 1257.25 | 0.0450093 | 0.45917 | 2.06544 | 0.269472 | 0.000430045 | 0 | 0 | 2(Loss) | true |
| Glaze | 3178.34 | 0.507924 | 8342.81ms | 11812 | 1280 | 414814 | 3544.24 | 0.00597324 | 1.19398 | 5.15256 | 0.753049 | 0.000441156 | 0 | 0 | 3(Loss) | true |

----
### Google Maps Response Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2598.97 | 0.389019 | 8635.49ms | 25388 | 640 | 840574 | 9315.96 | 0.148084 | 1.42798 | 5.36439 | 0.994801 | 0.00293175 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 2389.06 | 0.203296 | 8621.18ms | 25388 | 2560 | 1.08668e+06 | 10134.5 | 0.474344 | 1.55447 | 6.30109 | 1.11249 | 0.00348739 | 0 | 0 | 2(Loss) | true |
| simdjson (reflection) | 2172.23 | 0.182156 | 8707.18ms | 25388 | 2560 | 1.05529e+06 | 11146.1 | 0.109217 | 1.71156 | 6.067 | 1.00945 | 0.00316277 | 0 | 0 | 3(Loss) | true |
| simdjson (ondemand) | 1871.23 | 0.282002 | 8824.35ms | 25388 | 1280 | 1.70419e+06 | 12939 | 0.353991 | 1.97377 | 7.49118 | 1.43505 | 0.00392779 | 0 | 0 | 4(Loss) | true |
| Glaze | 1735.24 | 0.15092 | 8818.66ms | 25388 | 2560 | 1.13519e+06 | 13953 | 0.432134 | 2.14047 | 9.4846 | 1.86289 | 0.00631901 | 0 | 0 | 5(Loss) | true |

----
### Google Maps Response Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2825.47 | 0.298798 | 8584.01ms | 25388 | 80 | 52447.1 | 8569.15 | 0.140423 | 1.3342 | 5.00004 | 0.907515 | 0.00281925 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 2537.59 | 0.346894 | 8677.14ms | 25388 | 1280 | 1.40223e+06 | 9541.29 | 0.0935135 | 1.47011 | 5.93678 | 1.02521 | 0.00349956 | 0 | 0 | 2(Loss) | true |
| simdjson (reflection) | 2361.12 | 0.25108 | 8734.79ms | 25388 | 40 | 26516 | 10254.4 | 0.0926474 | 1.59596 | 5.82062 | 0.948913 | 0.00279561 | 0 | 0 | 3(Loss) | true |
| simdjson (ondemand) | 2009.84 | 0.176388 | 8780.51ms | 25388 | 2560 | 1.15588e+06 | 12046.7 | 0.000110248 | 1.8528 | 7.12041 | 1.34981 | 0.00397887 | 0 | 0 | 4(Loss) | true |
| Glaze | 1862.03 | 0.421258 | 8838.23ms | 25388 | 160 | 480067 | 13003 | 0.165331 | 2.00863 | 9.02194 | 1.75646 | 0.00634847 | 0 | 0 | 5(Loss) | true |

----
### Google Maps Response Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 13254.5 | 0.117658 | 8289.97ms | 31235 | 640 | 4474.87 | 2247.39 | 0.484388 | 0.297926 | 1.19152 | 0.209252 | 0.000320054 | 0 | 0 | 1(Win) | true |
| Glaze | 4204.1 | 0.239297 | 8509.05ms | 31235 | 2560 | 735955 | 7085.48 | 0.0176669 | 0.889957 | 4.0769 | 0.700433 | 0.00133739 | 0 | 0 | 2(Loss) | true |
| simdjson (reflection) | 387.255 | 0.30965 | 6031.34ms | 31235 | 1280 | 7.26174e+07 | 76921 | 0.0920227 | 9.50225 | 36.7693 | 6.99683 | 0.0171726 | 0 | 0 | 3(Loss) | true |

----
### Google Maps Response Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 14314.5 | 0.372387 | 8272.14ms | 31235 | 2560 | 153731 | 2080.97 | 0.161135 | 0.274695 | 1.17324 | 0.204931 | 0.000163679 | 0 | 0 | 1(Win) | true |
| Glaze | 4988.65 | 0.396082 | 8482.08ms | 31235 | 1280 | 715976 | 5971.16 | 0.0264352 | 0.749016 | 3.94468 | 0.672835 | 0.00117044 | 0 | 0 | 2(Loss) | true |
| simdjson (reflection) | 386.253 | 0.259445 | 6029.11ms | 31235 | 1280 | 5.12436e+07 | 77120.5 | 0.0871758 | 9.52746 | 36.8149 | 7.00926 | 0.0180375 | 0 | 0 | 3(Loss) | true |

----
### Google Maps Response Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2608.42 | 0.27977 | 8347.71ms | 11812 | 2560 | 373710 | 4318.63 | 0.489027 | 1.45549 | 6.59956 | 1.20886 | 0.00393548 | 0 | 0 | 1(Win) | true |
| simdjson (reflection) | 2428.49 | 0.204388 | 8344.57ms | 11812 | 40 | 3595.37 | 4638.6 | 0.0940491 | 1.56987 | 6.63689 | 1.15256 | 0.00273239 | 0 | 0 | 2(Loss) | true |
| simdjson (ondemand) | 2037.45 | 0.153637 | 8421.08ms | 11812 | 80 | 5772.32 | 5528.86 | 0.437364 | 1.86218 | 8.11937 | 1.5519 | 0.00395255 | 0 | 0 | 3(Loss) | true |
| Glaze | 1950.11 | 0.251577 | 8425.17ms | 11812 | 2560 | 540641 | 5776.48 | 0.167493 | 1.93172 | 9.51025 | 1.63817 | 0.00313267 | 0 | 0 | 4(Loss) | true |
| Jsonifier | 1922.14 | 0.288522 | 8450.52ms | 11812 | 2560 | 731943 | 5860.56 | 0.726196 | 1.9548 | 5.79733 | 1.03217 | 0.00382192 | 0 | 0 | 5(Loss) | true |

----
### Google Maps Response Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2733.08 | 0.424246 | 8394.36ms | 11812 | 1280 | 391368 | 4121.64 | 0.0387665 | 1.39078 | 6.48028 | 1.17584 | 0.00355531 | 0 | 0 | 1(Win) | true |
| simdjson (reflection) | 2451.55 | 0.340097 | 8363.28ms | 11812 | 1280 | 312596 | 4594.98 | 0.663871 | 1.54622 | 6.5635 | 1.12885 | 0.00246538 | 0 | 0 | 2(Loss) | true |
| simdjson (ondemand) | 2096.8 | 0.437176 | 8394.87ms | 11812 | 1280 | 706080 | 5372.37 | 0.39254 | 1.79235 | 7.91899 | 1.50483 | 0.00326118 | 0 | 0 | 3(Loss) | true |
| Glaze STATISTICAL TIE | 2016.43 | 0.439116 | 8461.37ms | 11812 | 30 | 18053.4 | 5586.5 | 0.523023 | 1.87547 | 9.3306 | 1.59313 | 0.00299977 | 0 | 0 | 4(Tie) | true |
| Jsonifier STATISTICAL TIE | 1999.87 | 0.597496 | 8455.83ms | 11812 | 640 | 724929 | 5632.78 | 0.150546 | 1.87511 | 5.67753 | 0.999154 | 0.00331985 | 0 | 0 | 4(Tie) | true |

----
### Google Maps Response Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (reflection) | 4408.45 | 0.149993 | 8423.94ms | 25388 | 40 | 2714.49 | 5492.15 | 0.0803532 | 0.863362 | 3.60442 | 0.565267 | 0.00128998 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 4243.4 | 0.321686 | 8352.95ms | 25388 | 2560 | 862448 | 5705.77 | 0.183937 | 0.889923 | 3.77627 | 0.618324 | 0.00215231 | 0 | 0 | 2(Loss) | true |
| simdjson (ondemand) | 3624.9 | 0.383887 | 8493.93ms | 25388 | 1280 | 841556 | 6679.32 | 0.39986 | 1.02957 | 4.28435 | 0.749094 | 0.00187887 | 0 | 0 | 3(Loss) | true |
| Jsonifier | 3280.52 | 0.243668 | 8505.41ms | 25388 | 2560 | 827955 | 7380.5 | 0.11417 | 1.1365 | 3.91331 | 0.747952 | 0.00210496 | 0 | 0 | 4(Loss) | true |
| Glaze | 2508.58 | 0.200235 | 8647.66ms | 25388 | 2560 | 956139 | 9651.61 | 0.167986 | 1.47693 | 7.02253 | 1.21707 | 0.00414023 | 0 | 0 | 5(Loss) | true |

----
### Google Maps Response Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) STATISTICAL TIE | 4420.59 | 0.256341 | 8426.75ms | 25388 | 40 | 7884.84 | 5477.07 | 0.264984 | 0.846326 | 3.72077 | 0.602962 | 0.00189657 | 0 | 0 | 1(Tie) | true |
| simdjson (reflection) STATISTICAL TIE | 4391.86 | 0.58462 | 8448.52ms | 25388 | 640 | 664796 | 5512.9 | 0.669615 | 0.853944 | 3.55948 | 0.552033 | 0.0011355 | 0 | 0 | 1(Tie) | true |
| simdjson (ondemand) | 3847.7 | 0.307512 | 8479.03ms | 25388 | 2560 | 958560 | 6292.55 | 0.178445 | 0.968825 | 4.20092 | 0.729164 | 0.00154262 | 0 | 0 | 3(Loss) | true |
| Jsonifier | 3372.15 | 0.253211 | 8507.4ms | 25388 | 2560 | 846156 | 7179.96 | 0.0266383 | 1.10301 | 3.85781 | 0.73259 | 0.00193603 | 0 | 0 | 4(Loss) | true |
| Glaze | 2653.1 | 0.114754 | 8629.46ms | 25388 | 40 | 4386.78 | 9125.88 | 0.138152 | 1.42311 | 6.93769 | 1.19612 | 0.0038985 | 0 | 0 | 5(Loss) | true |

----
### Instruments Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2109.27 | 0.173761 | 5294.9ms | 108313 | 640 | 4.63423e+06 | 48972 | 0.0176282 | 1.74549 | 7.48883 | 1.53135 | 0.00231822 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 1999.29 | 0.156281 | 5372.29ms | 108313 | 640 | 4.17253e+06 | 51665.9 | 0.259076 | 1.84547 | 8.32161 | 1.7536 | 0.00227359 | 0 | 0 | 2(Loss) | true |
| Glaze | 1704.12 | 0.301147 | 5600.76ms | 108313 | 160 | 5.33136e+06 | 60615.1 | 0.0132891 | 2.16127 | 10.1411 | 1.93278 | 0.00284932 | 0 | 0 | 3(Loss) | true |
| simdjson (reflection) | 1439.29 | 0.201719 | 5895.59ms | 108313 | 320 | 6.70665e+06 | 71768.2 | 0.00790367 | 2.55657 | 11.3432 | 1.77683 | 0.0017864 | 0 | 0 | 4(Loss) | true |
| simdjson (ondemand) | 1337.88 | 0.0962108 | 6052.76ms | 108313 | 1280 | 7.06296e+06 | 77208.4 | 0.106186 | 2.75513 | 11.9042 | 2.28484 | 0.00256944 | 0 | 0 | 5(Loss) | true |

----
### Instruments Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2370.76 | 0.115273 | 5218.28ms | 108313 | 1280 | 3.2289e+06 | 43570.6 | 0.340779 | 1.55733 | 6.78179 | 1.36026 | 0.00209975 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 2226.55 | 0.11831 | 5338.86ms | 108313 | 1280 | 3.8561e+06 | 46392.6 | 0.106966 | 1.6575 | 7.61942 | 1.58377 | 0.00192292 | 0 | 0 | 2(Loss) | true |
| Glaze | 1855.07 | 0.229464 | 5526.3ms | 108313 | 320 | 5.22422e+06 | 55682.7 | 0.131158 | 1.98685 | 9.4695 | 1.7698 | 0.00257835 | 0 | 0 | 3(Loss) | true |
| simdjson (reflection) | 1467.33 | 0.154943 | 5913.67ms | 108313 | 640 | 7.61432e+06 | 70397 | 0.0987635 | 2.50428 | 11.1325 | 1.72485 | 0.00173572 | 0 | 0 | 4(Loss) | true |
| simdjson (ondemand) | 1412.96 | 0.141482 | 5984.34ms | 108313 | 640 | 6.84679e+06 | 73105.9 | 0.0897857 | 2.60355 | 11.3222 | 2.14449 | 0.00266821 | 0 | 0 | 5(Loss) | true |

----
### Instruments Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 13861.9 | 0.159266 | 8516.14ms | 108313 | 30 | 4225.56 | 7451.77 | 0.0478863 | 0.273144 | 1.3294 | 0.192322 | 0.000297287 | 0 | 0 | 1(Win) | true |
| simdjson (reflection) | 12448.2 | 0.321548 | 8526.76ms | 108313 | 30 | 21358.1 | 8298.03 | 0.338976 | 0.30291 | 1.34462 | 0.186404 | 0.00030775 | 0 | 0 | 2(Loss) | true |
| Glaze | 3594.69 | 0.226268 | 9594.29ms | 108313 | 1280 | 5.41123e+06 | 28735.5 | 0.157272 | 1.02796 | 3.13579 | 0.407209 | 0.000382911 | 0 | 0 | 3(Loss) | true |

----
### Instruments Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 13925.1 | 0.214038 | 8475.13ms | 108313 | 2560 | 645337 | 7417.92 | 0.0414234 | 0.268767 | 1.32471 | 0.191251 | 0.000260458 | 0 | 0 | 1(Win) | true |
| simdjson (reflection) | 13739.7 | 0.143614 | 8551ms | 108313 | 30 | 3497.21 | 7518.03 | 0.0500767 | 0.275452 | 1.3397 | 0.185287 | 0.000274513 | 0 | 0 | 2(Loss) | true |
| Glaze | 3670.86 | 0.234744 | 9581.71ms | 108313 | 1280 | 5.58502e+06 | 28139.2 | 0.19796 | 1.00595 | 3.0835 | 0.396047 | 0.000327408 | 0 | 0 | 3(Loss) | true |

----
### Instruments Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2967.32 | 0.145383 | 5585.37ms | 183677 | 1280 | 9.42796e+06 | 59032.3 | 0.0132643 | 1.24097 | 5.63024 | 1.12072 | 0.00159245 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 2931.76 | 0.440105 | 5602.21ms | 183677 | 40 | 2.76582e+06 | 59748.3 | 0.427922 | 1.25695 | 5.49962 | 1.08189 | 0.00146725 | 0 | 0 | 2(Loss) | true |
| simdjson (reflection) | 2288.16 | 0.0933153 | 6001.78ms | 183677 | 1280 | 6.53208e+06 | 76554 | 0.00813013 | 1.60954 | 7.07682 | 1.06811 | 0.000905215 | 0 | 0 | 3(Loss) | true |
| simdjson (ondemand) | 2113.3 | 0.197234 | 6194.71ms | 183677 | 320 | 8.55265e+06 | 82888.2 | 0.202216 | 1.73179 | 7.40659 | 1.36759 | 0.00148581 | 0 | 0 | 4(Loss) | true |
| Glaze | 1988.39 | 0.130022 | 6334.9ms | 183677 | 640 | 8.39693e+06 | 88095.5 | 0.0143946 | 1.85058 | 8.92478 | 1.7357 | 0.00281105 | 0 | 0 | 5(Loss) | true |

----
### Instruments Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier STATISTICAL TIE | 3265.37 | 0.157681 | 5500.15ms | 183677 | 640 | 4.5791e+06 | 53644.1 | 0.0816139 | 1.12714 | 5.21749 | 1.0208 | 0.0014487 | 0 | 0 | 1(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 3259.81 | 0.276793 | 5506.1ms | 183677 | 160 | 3.5396e+06 | 53735.7 | 0.0720951 | 1.13379 | 5.08529 | 0.981718 | 0.00126945 | 0 | 0 | 1(Tie) | true |
| simdjson (reflection) | 2329.23 | 0.18638 | 6042.34ms | 183677 | 320 | 6.28688e+06 | 75204.3 | 0.0562285 | 1.58183 | 6.95109 | 1.0373 | 0.00101314 | 0 | 0 | 3(Loss) | true |
| simdjson (ondemand) | 2248.16 | 0.0903182 | 6101.44ms | 183677 | 1280 | 6.33893e+06 | 77916.2 | 0.101536 | 1.63606 | 7.05373 | 1.28314 | 0.00140588 | 0 | 0 | 4(Loss) | true |
| Glaze | 2115.65 | 0.0908473 | 6250.78ms | 183677 | 1280 | 7.24193e+06 | 82796.1 | 0.194957 | 1.74028 | 8.53008 | 1.64002 | 0.00256351 | 0 | 0 | 5(Loss) | true |

----
### Instruments Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 13028.3 | 0.236037 | 8962.9ms | 213963 | 2560 | 3.49868e+06 | 15662.2 | 0.0101373 | 0.284629 | 1.17353 | 0.207798 | 0.000416378 | 0 | 0 | 1(Win) | true |
| Glaze | 3629.22 | 0.178671 | 5522.23ms | 213963 | 1280 | 1.29172e+07 | 56224.5 | 0.351865 | 1.01401 | 3.76358 | 0.624188 | 0.000643398 | 0 | 0 | 2(Loss) | true |
| simdjson (reflection) | 348.068 | 0.232755 | 9636.64ms | 213963 | 320 | 5.95796e+08 | 586238 | 0.111904 | 10.5181 | 40.2412 | 8.46118 | 0.0419899 | 0 | 0 | 3(Loss) | true |

----
### Instruments Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 13240.6 | 0.133029 | 8980.37ms | 213963 | 2560 | 1.07596e+06 | 15411 | 0.537497 | 0.27998 | 1.17114 | 0.207251 | 0.000391496 | 0 | 0 | 1(Win) | true |
| Glaze | 4287.35 | 0.207732 | 5285.97ms | 213963 | 1280 | 1.25117e+07 | 47593.7 | 0.0738924 | 0.860673 | 3.73298 | 0.617785 | 0.000608097 | 0 | 0 | 2(Loss) | true |
| simdjson (reflection) | 347.28 | 0.174652 | 9659.79ms | 213963 | 640 | 6.73975e+08 | 587569 | 0.237007 | 10.4933 | 40.2414 | 8.46127 | 0.0415305 | 0 | 0 | 3(Loss) | true |

----
### Instruments Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 5019.29 | 0.283718 | 9145.46ms | 108313 | 640 | 2.18188e+06 | 20579.7 | 0.295885 | 0.736234 | 3.71413 | 0.52076 | 0.00138232 | 0 | 0 | 1(Win) | true |
| simdjson (reflection) | 4590.25 | 0.237456 | 9239.17ms | 108313 | 640 | 1.8274e+06 | 22503.2 | 0.290055 | 0.80816 | 3.80076 | 0.619529 | 0.00141922 | 0 | 0 | 2(Loss) | true |
| simdjson (ondemand) | 4273.01 | 0.126234 | 9330.39ms | 108313 | 2560 | 2.38387e+06 | 24173.9 | 0.486223 | 0.866099 | 3.97901 | 0.670317 | 0.00212838 | 0 | 0 | 3(Loss) | true |
| Jsonifier | 3431.06 | 0.14852 | 9655.88ms | 108313 | 2560 | 5.11819e+06 | 30106 | 0.011213 | 1.07428 | 3.45999 | 0.87791 | 0.00119926 | 0 | 0 | 4(Loss) | true |
| Glaze | 2769.35 | 0.147423 | 5012.77ms | 108313 | 1280 | 3.87032e+06 | 37299.4 | 0.164305 | 1.32723 | 7.53954 | 1.3151 | 0.00105825 | 0 | 0 | 5(Loss) | true |

----
### Instruments Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 5253.45 | 0.315297 | 9135.84ms | 108313 | 2560 | 9.83901e+06 | 19662.4 | 0.206793 | 0.702138 | 3.57308 | 0.479906 | 0.00129556 | 0 | 0 | 1(Win) | true |
| simdjson (reflection) | 4671.9 | 0.23652 | 9245.15ms | 108313 | 640 | 1.75022e+06 | 22109.9 | 0.00392939 | 0.792966 | 3.7708 | 0.611524 | 0.00137722 | 0 | 0 | 2(Loss) | true |
| simdjson (ondemand) | 4492.02 | 0.115911 | 9304.12ms | 108313 | 2560 | 1.81873e+06 | 22995.3 | 0.301212 | 0.824143 | 3.81272 | 0.624911 | 0.00194694 | 0 | 0 | 3(Loss) | true |
| Jsonifier | 3534.47 | 0.388619 | 9636.99ms | 108313 | 1280 | 1.65109e+07 | 29225.1 | 0.203036 | 1.03921 | 3.31895 | 0.837056 | 0.00112764 | 0 | 0 | 4(Loss) | true |
| Glaze | 2841.14 | 0.145072 | 5001.49ms | 108313 | 1280 | 3.56086e+06 | 36357 | 0.145822 | 1.29234 | 7.37773 | 1.26972 | 0.000886724 | 0 | 0 | 5(Loss) | true |

----
### Instruments Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 6785.79 | 0.122774 | 9417.54ms | 183677 | 2560 | 2.57135e+06 | 25813.9 | 0.111535 | 0.545435 | 2.6013 | 0.321652 | 0.000758896 | 0 | 0 | 1(Win) | true |
| simdjson (reflection) | 6267.64 | 0.22872 | 9614.98ms | 183677 | 640 | 2.61512e+06 | 27948 | 0.0868828 | 0.584309 | 2.63405 | 0.387038 | 0.000794712 | 0 | 0 | 2(Loss) | true |
| simdjson (ondemand) | 5983.59 | 0.0984982 | 9591.82ms | 183677 | 2560 | 2.12854e+06 | 29274.8 | 0.179735 | 0.617657 | 2.73941 | 0.417026 | 0.00121053 | 0 | 0 | 3(Loss) | true |
| Jsonifier | 5015.62 | 0.101812 | 9867.98ms | 183677 | 2560 | 3.23668e+06 | 34924.5 | 0.0865651 | 0.735518 | 2.76338 | 0.686205 | 0.000856208 | 0 | 0 | 4(Loss) | true |
| Glaze | 3410.28 | 0.178898 | 5377.1ms | 183677 | 640 | 5.40406e+06 | 51364.8 | 0.539984 | 1.07754 | 5.99084 | 1.12558 | 0.000847199 | 0 | 0 | 5(Loss) | true |

----
### Instruments Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 7012.79 | 0.15535 | 9353.05ms | 183677 | 2560 | 3.85468e+06 | 24978.4 | 0.159424 | 0.528074 | 2.51812 | 0.297561 | 0.000736947 | 0 | 0 | 1(Win) | true |
| simdjson (reflection) | 6392.52 | 0.125716 | 9576.48ms | 183677 | 2560 | 3.03797e+06 | 27402 | 0.0961196 | 0.57886 | 2.61659 | 0.382351 | 0.000773179 | 0 | 0 | 2(Loss) | true |
| simdjson (ondemand) | 6232.92 | 0.160212 | 9535.97ms | 183677 | 2560 | 5.18989e+06 | 28103.7 | 0.250987 | 0.592574 | 2.64131 | 0.390245 | 0.00111046 | 0 | 0 | 3(Loss) | true |
| Jsonifier | 5160.81 | 0.146405 | 9850.32ms | 183677 | 1280 | 3.16079e+06 | 33942 | 0.038935 | 0.715035 | 2.68021 | 0.662114 | 0.000810182 | 0 | 0 | 4(Loss) | true |
| Glaze | 3514.63 | 0.225309 | 5292.78ms | 183677 | 320 | 4.03512e+06 | 49839.7 | 0.0512028 | 1.04764 | 5.89486 | 1.09881 | 0.000722617 | 0 | 0 | 5(Loss) | true |

----
### Marine IK Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 622.879 | 0.191441 | 9270.08ms | 1834197 | 80 | 2.31231e+09 | 2.80829e+06 | 0.0527324 | 5.84903 | 24.5838 | 4.90329 | 0.0265646 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 554.41 | 0.29804 | 5004.41ms | 1834197 | 40 | 3.53703e+09 | 3.15511e+06 | 0.145655 | 6.58617 | 26.0905 | 5.21946 | 0.0343957 | 0 | 0 | 2(Loss) | true |
| simdjson (reflection) | 524.712 | 0.205639 | 5270.54ms | 1834197 | 80 | 3.75969e+09 | 3.33369e+06 | 0.0243612 | 6.95044 | 30.0006 | 5.85836 | 0.0247076 | 0 | 0 | 3(Loss) | true |
| Glaze | 479.354 | 0.0976918 | 5734.17ms | 1834197 | 80 | 1.01668e+09 | 3.64913e+06 | 0.00243511 | 7.60051 | 32.8496 | 6.55124 | 0.0343081 | 0 | 0 | 4(Loss) | true |
| simdjson (ondemand) | 457.386 | 0.214588 | 6001.03ms | 1834197 | 80 | 5.38801e+09 | 3.8244e+06 | 0.0428325 | 7.93892 | 31.741 | 6.06476 | 0.0312689 | 0 | 0 | 5(Loss) | true |

----
### Marine IK Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 715.201 | 0.123999 | 9276.75ms | 1834197 | 40 | 3.67901e+08 | 2.44578e+06 | 0.0481904 | 5.11563 | 21.7304 | 4.22936 | 0.0254935 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 620.425 | 0.194657 | 5032.96ms | 1834197 | 40 | 1.2048e+09 | 2.8194e+06 | 0.0187962 | 5.86728 | 23.2382 | 4.54591 | 0.0331752 | 0 | 0 | 2(Loss) | true |
| simdjson (reflection) | 597.397 | 0.225687 | 5120.88ms | 1834197 | 40 | 1.74679e+09 | 2.92808e+06 | 0.0340849 | 6.11223 | 27.1243 | 5.17229 | 0.0199793 | 0 | 0 | 3(Loss) | true |
| Glaze | 524.835 | 0.158267 | 5755.93ms | 1834197 | 40 | 1.11298e+09 | 3.3329e+06 | 0.117307 | 6.94447 | 29.9947 | 5.87539 | 0.0331613 | 0 | 0 | 4(Loss) | true |
| simdjson (ondemand) | 517.816 | 0.2558 | 5906.86ms | 1834197 | 40 | 2.98677e+09 | 3.37808e+06 | 0.109385 | 7.03067 | 28.8749 | 5.38801 | 0.0268673 | 0 | 0 | 5(Loss) | true |

----
### Marine IK Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1461.87 | 0.108974 | 9001.25ms | 1922245 | 80 | 1.49394e+08 | 1.25401e+06 | 0.00982654 | 2.50183 | 7.97381 | 1.18838 | 0.0050033 | 0 | 0 | 1(Win) | true |
| simdjson (reflection) | 1047.35 | 0.0946264 | 5969.68ms | 1922245 | 80 | 2.19457e+08 | 1.75032e+06 | 0.034264 | 3.49071 | 13.4702 | 0.99754 | 0.0010865 | 0 | 0 | 2(Loss) | true |
| Glaze | 715.602 | 0.250031 | 8108.46ms | 1833577 | 160 | 5.97258e+09 | 2.44359e+06 | 0.312297 | 5.0951 | 16.2199 | 1.04283 | 0.00103838 | 0 | 0 | 3(Loss) | true |

----
### Marine IK Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1458.67 | 0.0575038 | 9011.56ms | 1922245 | 320 | 1.67127e+08 | 1.25676e+06 | 0.0252563 | 2.50243 | 7.97364 | 1.18835 | 0.00504172 | 0 | 0 | 1(Win) | true |
| simdjson (reflection) | 1044.04 | 0.0948257 | 5989.33ms | 1922245 | 160 | 4.43559e+08 | 1.75586e+06 | 0.0235773 | 3.49456 | 13.47 | 0.997501 | 0.00110342 | 0 | 0 | 2(Loss) | true |
| Glaze | 759.33 | 0.285422 | 7677.03ms | 1833577 | 160 | 6.91247e+09 | 2.30287e+06 | 0.0138572 | 4.82054 | 16.219 | 1.04265 | 0.00103474 | 0 | 0 | 3(Loss) | true |

----
### Marine IK Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1974.22 | 0.346561 | 5605.89ms | 7351818 | 30 | 4.54442e+09 | 3.55139e+06 | 0.255223 | 1.83471 | 7.25745 | 1.33792 | 0.00827684 | 0 | 0 | 1(Win) | true |
| Jsonifier | 1946.32 | 0.202263 | 5693.36ms | 7351818 | 40 | 2.12352e+09 | 3.60231e+06 | 0.0124764 | 1.87156 | 8.13436 | 1.72391 | 0.00748375 | 0 | 0 | 2(Loss) | true |
| simdjson (reflection) | 1857.23 | 0.210094 | 5940.25ms | 7351818 | 80 | 5.0324e+09 | 3.7751e+06 | 0.685796 | 1.95291 | 8.23 | 1.50568 | 0.00600677 | 0 | 0 | 3(Loss) | true |
| simdjson (ondemand) | 1696.84 | 0.405372 | 6492.71ms | 7351818 | 40 | 1.12221e+10 | 4.13194e+06 | 0.875549 | 2.15716 | 8.66321 | 1.55696 | 0.00765811 | 0 | 0 | 4(Loss) | true |
| Glaze | 1513.6 | 0.116428 | 7248.17ms | 7351818 | 30 | 8.72571e+08 | 4.63216e+06 | 0.202031 | 2.41062 | 11.3945 | 2.29288 | 0.00861797 | 0 | 0 | 5(Loss) | true |

----
### Marine IK Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2177.16 | 0.388223 | 5606.75ms | 7351818 | 40 | 6.25217e+09 | 3.22036e+06 | 0.085083 | 1.6624 | 6.54578 | 1.16984 | 0.00798758 | 0 | 0 | 1(Win) | true |
| Jsonifier | 2130.32 | 0.167118 | 5700.03ms | 7351818 | 30 | 9.07551e+08 | 3.29117e+06 | 0.290118 | 1.69724 | 7.42263 | 1.55579 | 0.0071873 | 0 | 0 | 2(Loss) | true |
| simdjson (reflection) | 2088.56 | 0.213183 | 5747.36ms | 7351818 | 40 | 2.04862e+09 | 3.35697e+06 | 0.222106 | 1.7285 | 7.51152 | 1.33435 | 0.00484534 | 0 | 0 | 3(Loss) | true |
| simdjson (ondemand) | 1884.15 | 0.390751 | 6326.8ms | 7351818 | 30 | 6.34281e+09 | 3.72117e+06 | 0.141932 | 1.92407 | 7.94782 | 1.38798 | 0.00656365 | 0 | 0 | 4(Loss) | true |
| Glaze | 1618.76 | 0.103822 | 7252.04ms | 7351818 | 40 | 8.08834e+08 | 4.33123e+06 | 0.110601 | 2.2484 | 10.682 | 2.12425 | 0.00828768 | 0 | 0 | 5(Loss) | true |

----
### Marine IK Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 4909.6 | 0.0985543 | 6584.62ms | 10018896 | 160 | 5.88599e+08 | 1.94614e+06 | 0.202142 | 0.738416 | 2.29512 | 0.421264 | 0.00107625 | 0 | 0 | 1(Win) | true |
| Glaze | 2187.62 | 0.171973 | 6757.26ms | 9930228 | 80 | 4.43387e+09 | 4.32899e+06 | 0.061481 | 1.65818 | 4.53789 | 0.517314 | 0.000808237 | 0 | 0 | 2(Loss) | true |
| simdjson (reflection) | 328.28 | 0.474151 | 8900.24ms | 10018896 | 30 | 5.71355e+11 | 2.91055e+07 | 1.23502 | 11.0863 | 35.6608 | 5.09571 | 0.00908345 | 0 | 0 | 3(Loss) | true |

----
### Marine IK Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 4989.25 | 0.117419 | 6489.08ms | 10018896 | 80 | 4.04514e+08 | 1.91507e+06 | 0.0155365 | 0.725911 | 2.26948 | 0.419206 | 0.00106378 | 0 | 0 | 1(Win) | true |
| Glaze | 3005.82 | 0.222516 | 10329.6ms | 9930228 | 160 | 7.86389e+09 | 3.15062e+06 | 0.372866 | 1.2102 | 4.53752 | 0.517231 | 0.000804705 | 0 | 0 | 2(Loss) | true |
| simdjson (reflection) DID NOT CONVERGE | 299.839 | 0.457668 | 9523.69ms | 10018896 | 30 | 6.38098e+11 | 3.18664e+07 | 2.74528 | 12.0862 | 35.6652 | 5.09525 | 0.00920419 | 0 | 0 | -(Loss) | false |

----
### Marine IK Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 20186.1 | 0.250042 | 6445.97ms | 1834197 | 320 | 1.50232e+07 | 86655.1 | 0.203037 | 0.180506 | 0.51807 | 0.063099 | 6.20162e-06 | 0 | 0 | 1(Win) | true |
| Glaze | 11785.2 | 0.248299 | 8025.33ms | 1834197 | 320 | 4.3463e+07 | 148426 | 0.0312964 | 0.310746 | 0.938844 | 0.110501 | 0.00111669 | 0 | 0 | 2(Loss) | true |
| simdjson (reflection) STATISTICAL TIE | 3818.91 | 0.126898 | 8000.84ms | 1834197 | 640 | 2.16223e+08 | 458044 | 0.0388118 | 0.953137 | 4.24384 | 0.775807 | 0.000172666 | 0 | 0 | 3(Tie) | true |
| simdjson (ondemand) STATISTICAL TIE | 3813.99 | 0.170915 | 8013.11ms | 1834197 | 640 | 3.93256e+08 | 458635 | 0.0850158 | 0.951737 | 4.24388 | 0.775839 | 0.000172174 | 0 | 0 | 3(Tie) | true |
| Jsonifier (two-stage) | 3649.24 | 0.353022 | 8263.11ms | 1834197 | 320 | 9.16309e+08 | 479341 | 0.205745 | 0.99426 | 3.22503 | 0.218912 | 0.000121968 | 0 | 0 | 5(Loss) | true |

----
### Marine IK Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 20286.1 | 0.179327 | 6453.29ms | 1834197 | 640 | 1.53026e+07 | 86227.8 | 0.136232 | 0.179671 | 0.517893 | 0.0630554 | 4.60437e-06 | 0 | 0 | 1(Win) | true |
| Glaze | 11655.4 | 0.196949 | 8046.73ms | 1834197 | 1280 | 1.11829e+08 | 150079 | 0.172675 | 0.31269 | 0.938642 | 0.110454 | 0.00112827 | 0 | 0 | 2(Loss) | true |
| simdjson (reflection) | 3834.03 | 0.1436 | 8006.72ms | 1834197 | 640 | 2.74706e+08 | 456237 | 0.264397 | 0.949332 | 4.24365 | 0.775762 | 0.000171811 | 0 | 0 | 3(Loss) | true |
| simdjson (ondemand) | 3786.72 | 0.214447 | 8003.21ms | 1834197 | 320 | 3.14019e+08 | 461937 | 0.254743 | 0.958881 | 4.24367 | 0.775792 | 0.00018687 | 0 | 0 | 4(Loss) | true |
| Jsonifier (two-stage) | 3699.92 | 0.617909 | 8240.46ms | 1834197 | 160 | 1.36545e+09 | 472774 | 0.13264 | 0.977852 | 3.22486 | 0.218869 | 0.000119409 | 0 | 0 | 5(Loss) | true |

----
### Marine IK Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 20538.8 | 0.191124 | 6541.34ms | 7351818 | 320 | 1.36214e+08 | 341366 | 0.075964 | 0.177102 | 0.532045 | 0.0626976 | 1.95955e-06 | 0 | 0 | 1(Win) | true |
| Glaze | 12461.3 | 0.152553 | 9338.83ms | 7351818 | 320 | 2.35751e+08 | 562641 | 0.152583 | 0.292664 | 0.926182 | 0.109677 | 0.000345185 | 0 | 0 | 2(Loss) | true |
| Jsonifier (two-stage) | 8959.92 | 0.0758163 | 6035.75ms | 7351818 | 320 | 1.12631e+08 | 782511 | 0.0385407 | 0.404292 | 1.43061 | 0.0750709 | 2.56059e-06 | 0 | 0 | 3(Loss) | true |
| simdjson (ondemand) STATISTICAL TIE | 8022.32 | 0.135221 | 6615.32ms | 7351818 | 80 | 1.11729e+08 | 873966 | 0.0120829 | 0.453215 | 1.80304 | 0.237472 | 3.18119e-06 | 0 | 0 | 4(Tie) | true |
| simdjson (reflection) STATISTICAL TIE | 8003.83 | 0.122613 | 6618.74ms | 7351818 | 160 | 1.84582e+08 | 875986 | 0.268635 | 0.452218 | 1.80303 | 0.237464 | 2.74847e-06 | 0 | 0 | 4(Tie) | true |

----
### Marine IK Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 20492.1 | 0.254669 | 6546.47ms | 7351818 | 160 | 1.21476e+08 | 342144 | 0.061002 | 0.17667 | 0.532 | 0.0626867 | 1.47498e-06 | 0 | 0 | 1(Win) | true |
| Glaze | 12412 | 0.125576 | 9386.83ms | 7351818 | 320 | 1.61017e+08 | 564876 | 0.0199622 | 0.292713 | 0.926133 | 0.109665 | 0.000344173 | 0 | 0 | 2(Loss) | true |
| Jsonifier (two-stage) | 8981.7 | 0.0752322 | 6014.06ms | 7351818 | 320 | 1.10365e+08 | 780614 | 0.0264898 | 0.403868 | 1.43057 | 0.07506 | 2.14785e-06 | 0 | 0 | 3(Loss) | true |
| simdjson (ondemand) | 8056.46 | 0.0948557 | 6599.08ms | 7351818 | 160 | 1.0903e+08 | 870263 | 0.0376131 | 0.452998 | 1.80299 | 0.23746 | 2.77992e-06 | 0 | 0 | 4(Loss) | true |
| simdjson (reflection) | 7950.7 | 0.333557 | 6650.28ms | 7351818 | 160 | 1.38433e+09 | 881839 | 0.0875024 | 0.455025 | 1.80298 | 0.237452 | 2.41352e-06 | 0 | 0 | 5(Loss) | true |

----
### Mesh Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1177.2 | 0.0824538 | 8845.52ms | 650573 | 640 | 1.20863e+08 | 527044 | 0.551488 | 3.08439 | 16.056 | 3.03638 | 0.00686727 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 983.699 | 0.107916 | 5072.37ms | 650573 | 320 | 1.48249e+08 | 630716 | 0.11058 | 3.69767 | 17.6565 | 3.27717 | 0.010069 | 0 | 0 | 2(Loss) | true |
| simdjson (ondemand) | 896.735 | 0.190127 | 5447.44ms | 650573 | 80 | 1.38433e+08 | 691882 | 0.0354992 | 4.04416 | 18.8544 | 3.02285 | 0.00985743 | 0 | 0 | 3(Loss) | true |
| Glaze | 892.436 | 0.0957431 | 5453.84ms | 650573 | 320 | 1.41776e+08 | 695215 | 0.0730839 | 4.0736 | 19.7564 | 3.57574 | 0.0110347 | 0 | 0 | 4(Loss) | true |
| simdjson (reflection) | 831.707 | 0.120027 | 5779.76ms | 650573 | 320 | 2.56541e+08 | 745977 | 0.220676 | 4.36475 | 21.0569 | 3.95847 | 0.0100494 | 0 | 0 | 5(Loss) | true |

----
### Mesh Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1261.72 | 0.0803824 | 8853.37ms | 650573 | 640 | 9.99926e+07 | 491737 | 0.030026 | 2.89267 | 15.0104 | 2.79605 | 0.00658695 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 1047.61 | 0.1828 | 5075.51ms | 650573 | 80 | 9.3764e+07 | 592238 | 0.107162 | 3.47238 | 16.6112 | 3.03687 | 0.00996041 | 0 | 0 | 2(Loss) | true |
| simdjson (ondemand) | 1016.23 | 0.277734 | 5140.04ms | 650573 | 80 | 2.30015e+08 | 610525 | 0.0359861 | 3.59548 | 17.7049 | 2.76028 | 0.00847003 | 0 | 0 | 3(Loss) | true |
| Glaze | 995.441 | 0.137098 | 5173.48ms | 650573 | 160 | 1.16828e+08 | 623277 | 0.0114027 | 3.66543 | 18.6469 | 3.32319 | 0.0103439 | 0 | 0 | 4(Loss) | true |
| simdjson (reflection) | 881.839 | 0.417298 | 5682.33ms | 650573 | 30 | 2.58599e+08 | 703569 | 0.112915 | 4.11475 | 19.9732 | 3.70813 | 0.00953549 | 0 | 0 | 5(Loss) | true |

----
### Mesh Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1334.64 | 0.125802 | 8047.13ms | 657773 | 320 | 1.11879e+08 | 470014 | 0.0996694 | 2.72444 | 11.4086 | 1.15345 | 0.00174629 | 0 | 0 | 1(Win) | true |
| simdjson (reflection) | 1310.47 | 0.144015 | 8154.65ms | 657773 | 640 | 3.04153e+08 | 478684 | 0.0510971 | 2.78114 | 10.0438 | 0.72711 | 0.000294514 | 0 | 0 | 2(Loss) | true |
| Glaze | 1091.46 | 0.0819056 | 9292.62ms | 642692 | 640 | 1.35392e+08 | 561556 | 0.225723 | 3.32488 | 11.4166 | 0.78229 | 0.000316931 | 0 | 0 | 3(Loss) | true |

----
### Mesh Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1338 | 0.289695 | 8034.22ms | 657773 | 80 | 1.47574e+08 | 468834 | 0.174096 | 2.71696 | 11.4079 | 1.15328 | 0.00173557 | 0 | 0 | 1(Win) | true |
| simdjson (reflection) | 1324.4 | 0.06667 | 8118.02ms | 657773 | 640 | 6.38195e+07 | 473649 | 0.105832 | 2.77049 | 10.0431 | 0.726934 | 0.000288428 | 0 | 0 | 2(Loss) | true |
| Glaze | 1178.67 | 0.0901165 | 8708.46ms | 642692 | 320 | 7.02722e+07 | 520011 | 0.156769 | 3.1003 | 11.4147 | 0.781853 | 0.000301165 | 0 | 0 | 3(Loss) | true |

----
### Mesh Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1535.9 | 0.156626 | 5239.1ms | 1066167 | 160 | 1.72017e+08 | 662007 | 0.0019581 | 2.35792 | 12.0474 | 2.18887 | 0.00442903 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 1524.62 | 0.0904865 | 5299.17ms | 1066167 | 320 | 1.16532e+08 | 666904 | 0.0998364 | 2.39823 | 11.1958 | 2.03256 | 0.00625908 | 0 | 0 | 2(Loss) | true |
| simdjson (ondemand) | 1428.18 | 0.157429 | 5580.36ms | 1066167 | 160 | 2.00991e+08 | 711939 | 0.128907 | 2.54765 | 11.8821 | 1.86584 | 0.00549739 | 0 | 0 | 3(Loss) | true |
| simdjson (reflection) | 1316.38 | 0.0907063 | 5945.19ms | 1066167 | 320 | 1.57077e+08 | 772404 | 0.00251089 | 2.7639 | 13.2266 | 2.43684 | 0.00612588 | 0 | 0 | 4(Loss) | true |
| Glaze | 1256.12 | 0.189619 | 6180.58ms | 1066167 | 80 | 1.8847e+08 | 809458 | 0.0425326 | 2.88706 | 14.8993 | 2.93101 | 0.00704349 | 0 | 0 | 5(Loss) | true |

----
### Mesh Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (ondemand) STATISTICAL TIE | 1625.45 | 0.183092 | 5228.91ms | 1066167 | 160 | 2.09875e+08 | 625534 | 0.048481 | 2.24428 | 11.1803 | 1.70551 | 0.00483323 | 0 | 0 | 1(Tie) | true |
| Jsonifier STATISTICAL TIE | 1622.2 | 0.218285 | 5233.58ms | 1066167 | 80 | 1.49754e+08 | 626788 | 0.228811 | 2.24014 | 11.4093 | 2.04233 | 0.00436868 | 0 | 0 | 1(Tie) | true |
| Jsonifier (two-stage) | 1605.85 | 0.378807 | 5332.82ms | 1066167 | 160 | 9.20444e+08 | 633171 | 0.0330903 | 2.27061 | 10.5577 | 1.88603 | 0.00612443 | 0 | 0 | 3(Loss) | true |
| simdjson (reflection) | 1407.67 | 0.152116 | 5836.84ms | 1066167 | 160 | 1.93161e+08 | 722312 | 0.14008 | 2.58594 | 12.5642 | 2.28383 | 0.00575235 | 0 | 0 | 4(Loss) | true |
| Glaze | 1391.62 | 0.267052 | 5923.84ms | 1066167 | 40 | 1.52287e+08 | 730643 | 0.0675284 | 2.62103 | 14.2233 | 2.77732 | 0.00670788 | 0 | 0 | 5(Loss) | true |

----
### Mesh Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2328 | 0.117927 | 8606.13ms | 1241040 | 640 | 2.30046e+08 | 508396 | 0.314796 | 1.57071 | 6.48643 | 0.731165 | 0.000944252 | 0 | 0 | 1(Win) | true |
| Glaze | 1750.73 | 0.176149 | 5307.05ms | 1225970 | 80 | 1.10707e+08 | 667823 | 0.0359131 | 2.0901 | 7.37376 | 0.710325 | 0.000113237 | 0 | 0 | 2(Loss) | true |
| simdjson (reflection) | 244.432 | 0.316314 | 7556.02ms | 1241040 | 30 | 7.03745e+09 | 4.84204e+06 | 0.325107 | 14.8908 | 54.1607 | 7.17786 | 0.00824035 | 0 | 0 | 3(Loss) | true |

----
### Mesh Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2351.4 | 0.172462 | 8542.14ms | 1241040 | 160 | 1.20566e+08 | 503337 | 0.11312 | 1.5629 | 6.45695 | 0.725259 | 0.000928229 | 0 | 0 | 1(Win) | true |
| Glaze | 1877.6 | 0.0948146 | 5002.72ms | 1225970 | 320 | 1.11546e+08 | 622698 | 0.0973926 | 1.95012 | 7.3721 | 0.709946 | 0.00010467 | 0 | 0 | 2(Loss) | true |
| simdjson (reflection) | 246.513 | 0.300024 | 7505.45ms | 1241040 | 30 | 6.22482e+09 | 4.80116e+06 | 0.108401 | 14.7936 | 54.1611 | 7.17794 | 0.0081779 | 0 | 0 | 3(Loss) | true |

----
### Mesh Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2847.2 | 0.0770281 | 9706.39ms | 650573 | 1280 | 3.60632e+07 | 217910 | 0.124351 | 1.28917 | 7.12913 | 1.25332 | 0.00159192 | 0 | 0 | 1(Win) | true |
| Glaze | 2068.23 | 0.357015 | 5913.6ms | 650573 | 40 | 4.58806e+07 | 299984 | 0.0678663 | 1.77532 | 8.03145 | 1.39289 | 0.00317512 | 0 | 0 | 2(Loss) | true |
| Jsonifier (two-stage) | 2038.86 | 0.167602 | 6005.54ms | 650573 | 320 | 8.32393e+07 | 304305 | 0.200388 | 1.79599 | 8.94063 | 1.45072 | 0.0023853 | 0 | 0 | 3(Loss) | true |
| simdjson (ondemand) | 1854.64 | 0.145981 | 6405.31ms | 650573 | 640 | 1.52632e+08 | 334530 | 0.238513 | 1.96778 | 9.89905 | 1.38173 | 0.00228668 | 0 | 0 | 4(Loss) | true |
| simdjson (reflection) | 1741.97 | 0.256637 | 6669.76ms | 650573 | 160 | 1.3368e+08 | 356168 | 0.00778135 | 2.09436 | 10.2814 | 1.68438 | 0.00280957 | 0 | 0 | 5(Loss) | true |

----
### Mesh Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2845.88 | 0.0714741 | 9715.05ms | 650573 | 1280 | 3.10788e+07 | 218011 | 0.187147 | 1.28949 | 7.12788 | 1.25304 | 0.00159685 | 0 | 0 | 1(Win) | true |
| Glaze | 2207.96 | 0.0820331 | 5601.85ms | 650573 | 640 | 3.40071e+07 | 280999 | 0.070683 | 1.66506 | 8.00943 | 1.38843 | 0.00297358 | 0 | 0 | 2(Loss) | true |
| Jsonifier (two-stage) | 2044.65 | 0.166972 | 5993.95ms | 650573 | 320 | 8.21465e+07 | 303443 | 0.0267029 | 1.78649 | 8.93938 | 1.45043 | 0.00234549 | 0 | 0 | 3(Loss) | true |
| simdjson (ondemand) | 2008.53 | 0.111384 | 6040.9ms | 650573 | 640 | 7.57643e+07 | 308900 | 0.104803 | 1.82099 | 9.87591 | 1.37724 | 0.00219887 | 0 | 0 | 4(Loss) | true |
| simdjson (reflection) | 1728.16 | 0.140307 | 6694.9ms | 650573 | 640 | 1.62392e+08 | 359016 | 0.269772 | 2.10095 | 10.2801 | 1.68409 | 0.002777 | 0 | 0 | 5(Loss) | true |

----
### Mesh Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3392.11 | 0.183391 | 5929.5ms | 1066167 | 640 | 1.93396e+08 | 299747 | 0.376965 | 1.07739 | 5.41134 | 0.936322 | 0.000967914 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 3031.99 | 0.27857 | 6454.7ms | 1066167 | 160 | 1.39632e+08 | 335349 | 0.277084 | 1.19938 | 5.80868 | 0.894202 | 0.00144106 | 0 | 0 | 2(Loss) | true |
| Glaze STATISTICAL TIE | 2779.89 | 0.233029 | 6787.09ms | 1066167 | 640 | 4.64936e+08 | 365761 | 0.00707052 | 1.30947 | 6.55161 | 1.28592 | 0.00215467 | 0 | 0 | 3(Tie) | true |
| simdjson (ondemand) STATISTICAL TIE | 2774.77 | 0.147954 | 6832.58ms | 1066167 | 320 | 9.4059e+07 | 366437 | 0.0994892 | 1.30727 | 6.41711 | 0.864297 | 0.00134289 | 0 | 0 | 3(Tie) | true |
| simdjson (reflection) | 2627.18 | 0.199434 | 7130.77ms | 1066167 | 160 | 9.53211e+07 | 387022 | 0.192254 | 1.3816 | 6.65041 | 1.04897 | 0.00167666 | 0 | 0 | 5(Loss) | true |

----
### Mesh Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3366.99 | 0.275286 | 5935.46ms | 1066167 | 320 | 2.21149e+08 | 301984 | 0.190594 | 1.07939 | 5.41058 | 0.936147 | 0.000973303 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 3034.91 | 0.163671 | 6447.43ms | 1066167 | 320 | 9.62175e+07 | 335027 | 0.341715 | 1.19564 | 5.80793 | 0.894029 | 0.00143679 | 0 | 0 | 2(Loss) | true |
| simdjson (ondemand) | 2994.85 | 0.146722 | 6470.58ms | 1066167 | 320 | 7.94031e+07 | 339508 | 0.194437 | 1.21877 | 6.40299 | 0.861559 | 0.00131122 | 0 | 0 | 3(Loss) | true |
| Glaze | 2946.29 | 0.229849 | 6445.99ms | 1066167 | 160 | 1.00671e+08 | 345104 | 0.290824 | 1.23677 | 6.53789 | 1.2832 | 0.00210585 | 0 | 0 | 4(Loss) | true |
| simdjson (reflection) | 2621.57 | 0.144517 | 7107.69ms | 1066167 | 320 | 1.00535e+08 | 387850 | 0.0859452 | 1.38433 | 6.64964 | 1.0488 | 0.00167157 | 0 | 0 | 5(Loss) | true |

----
### Semantic Scholar Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1231.53 | 0.265453 | 10221.7ms | 8588350 | 30 | 9.35028e+09 | 6.65066e+06 | 0.289674 | 2.93229 | 9.17372 | 1.82324 | 0.0192869 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 1166.92 | 0.160131 | 5053.25ms | 8588350 | 30 | 3.78971e+09 | 7.01887e+06 | 0.225352 | 3.09922 | 10.5902 | 2.03042 | 0.0215789 | 0 | 0 | 2(Loss) | true |
| simdjson (reflection) | 1109.34 | 0.125114 | 5315.97ms | 8588350 | 40 | 3.41321e+09 | 7.38324e+06 | 0.153838 | 3.25477 | 10.9199 | 2.08326 | 0.0201231 | 0 | 0 | 3(Loss) | true |
| simdjson (ondemand) | 1036.98 | 0.109426 | 5684.01ms | 8588350 | 30 | 2.24098e+09 | 7.8984e+06 | 0.175148 | 3.51496 | 10.7397 | 2.21264 | 0.0251945 | 0 | 0 | 4(Loss) | true |
| Glaze | 990.216 | 0.259769 | 5928.78ms | 8588350 | 30 | 1.38501e+10 | 8.27142e+06 | 0.19748 | 3.65553 | 13.4493 | 2.66483 | 0.0272917 | 0 | 0 | 5(Loss) | true |

----
### Semantic Scholar Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1817.25 | 0.121235 | 9640.43ms | 8588350 | 30 | 8.95715e+08 | 4.50708e+06 | 0.21927 | 1.9984 | 6.49994 | 1.19725 | 0.0120297 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 1655.1 | 0.210565 | 10293.3ms | 8588350 | 30 | 3.25738e+09 | 4.94865e+06 | 0.132825 | 2.18677 | 7.91684 | 1.40454 | 0.0143015 | 0 | 0 | 2(Loss) | true |
| simdjson (ondemand) | 1464.78 | 0.104916 | 5318.05ms | 8588350 | 40 | 1.37664e+09 | 5.59161e+06 | 0.466428 | 2.4751 | 7.94526 | 1.56149 | 0.0156216 | 0 | 0 | 3(Loss) | true |
| simdjson (reflection) | 1441.63 | 0.131267 | 5209.67ms | 8588350 | 40 | 2.22475e+09 | 5.6814e+06 | 0.13008 | 2.52068 | 8.60225 | 1.53484 | 0.0154042 | 0 | 0 | 4(Loss) | true |
| Glaze | 1346.05 | 0.151288 | 5621.52ms | 8588350 | 40 | 3.38977e+09 | 6.08484e+06 | 0.256651 | 2.69323 | 10.6546 | 2.01269 | 0.018377 | 0 | 0 | 5(Loss) | true |

----
### Semantic Scholar Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 7943.45 | 0.0567899 | 7622.21ms | 8588566 | 320 | 1.09728e+08 | 1.03113e+06 | 0.0496465 | 0.454927 | 0.928254 | 0.143568 | 0.00623734 | 0 | 0 | 1(Win) | true |
| Glaze | 3050.08 | 0.1296 | 8895.83ms | 8588562 | 80 | 9.68984e+08 | 2.6854e+06 | 0.101585 | 1.18691 | 2.57065 | 0.358752 | 0.0113374 | 0 | 0 | 2(Loss) | true |
| simdjson (reflection) | 2387.18 | 0.11153 | 5445.94ms | 8588566 | 40 | 5.85747e+08 | 3.43111e+06 | 0.643114 | 0.85099 | 1.31781 | 0.195694 | 0.010235 | 0 | 0 | 3(Loss) | true |

----
### Semantic Scholar Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 7948.69 | 0.188761 | 7604.57ms | 8588566 | 30 | 1.135e+08 | 1.03045e+06 | 0.0331979 | 0.455448 | 0.928188 | 0.143554 | 0.00628292 | 0 | 0 | 1(Win) | true |
| simdjson (reflection) | 5514.95 | 0.141683 | 5167.52ms | 8588566 | 80 | 3.54228e+08 | 1.48518e+06 | 0.0365613 | 0.655959 | 1.31752 | 0.195439 | 0.0101805 | 0 | 0 | 2(Loss) | true |
| Glaze | 4562.39 | 0.21018 | 6161.63ms | 8588562 | 80 | 1.13902e+09 | 1.79527e+06 | 0.647069 | 0.791402 | 2.5694 | 0.358471 | 0.0113272 | 0 | 0 | 3(Loss) | true |

----
### Semantic Scholar Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (reflection) STATISTICAL TIE | 1336.66 | 0.171233 | 5325.59ms | 10377903 | 40 | 6.42999e+09 | 7.40438e+06 | 0.0401652 | 2.70067 | 9.20603 | 1.73375 | 0.0156903 | 0 | 0 | 1(Tie) | true |
| Jsonifier STATISTICAL TIE | 1327.9 | 0.290866 | 5343.17ms | 10377903 | 30 | 1.40993e+10 | 7.45324e+06 | 0.318361 | 2.71729 | 8.45779 | 1.6556 | 0.0158665 | 0 | 0 | 1(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 1242.74 | 0.182127 | 5769.39ms | 10377903 | 40 | 8.41521e+09 | 7.96396e+06 | 1.87363 | 2.9136 | 9.26931 | 1.72812 | 0.0168303 | 0 | 0 | 1(Tie) | true |
| simdjson (ondemand) STATISTICAL TIE | 1238.51 | 0.290422 | 5747.15ms | 10377903 | 40 | 2.15447e+10 | 7.99118e+06 | 0.0609113 | 2.93433 | 9.05765 | 1.8409 | 0.0199093 | 0 | 0 | 1(Tie) | true |
| Glaze | 1054.38 | 0.240073 | 6808.17ms | 10377903 | 30 | 1.52347e+10 | 9.38668e+06 | 1.48531 | 3.42995 | 12.6332 | 2.48973 | 0.0241089 | 0 | 0 | 5(Loss) | true |

----
### Semantic Scholar Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | 1880.75 | 0.16297 | 5043.91ms | 10377903 | 40 | 2.94195e+09 | 5.26235e+06 | 3.00297 | 1.92795 | 6.24521 | 1.13756 | 0.00987742 | 0 | 0 | -(Win) | false |
| Jsonifier (two-stage) STATISTICAL TIE | 1757.38 | 0.144025 | 5324.56ms | 10377903 | 30 | 1.97371e+09 | 5.63176e+06 | 0.112293 | 2.06346 | 7.0569 | 1.21015 | 0.0108096 | 0 | 0 | 2(Tie) | true |
| simdjson (ondemand) STATISTICAL TIE | 1750.72 | 0.216985 | 5362.53ms | 10377903 | 40 | 6.0187e+09 | 5.65318e+06 | 0.387429 | 2.07657 | 6.74443 | 1.30184 | 0.0119511 | 0 | 0 | 2(Tie) | true |
| simdjson (reflection) | 1712.25 | 0.185514 | 5259.53ms | 10377903 | 30 | 3.44951e+09 | 5.78019e+06 | 0.60183 | 2.11141 | 7.28849 | 1.2799 | 0.0118512 | 0 | 0 | 4(Loss) | true |
| Glaze | 1339.98 | 0.367868 | 6595.62ms | 10377903 | 30 | 2.21476e+10 | 7.38603e+06 | 1.40834 | 2.69865 | 10.3206 | 1.95036 | 0.0167058 | 0 | 0 | 5(Loss) | true |

----
### Semantic Scholar Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3284.57 | 0.126949 | 5095.5ms | 11078530 | 30 | 5.00252e+08 | 3.21665e+06 | 0.0352365 | 1.10466 | 2.4906 | 0.343437 | 0.0156393 | 0 | 0 | 1(Win) | true |
| Glaze | 2904.97 | 0.184808 | 5726.99ms | 11078526 | 30 | 1.35532e+09 | 3.63698e+06 | 0.030059 | 1.24658 | 3.07556 | 0.465049 | 0.00888808 | 0 | 0 | 2(Loss) | true |
| simdjson (reflection) DID NOT CONVERGE | 311.257 | 0.519476 | 10322.3ms | 11078530 | 30 | 9.3278e+11 | 3.3944e+07 | 6.3895 | 10.6246 | 27.3436 | 6.58175 | 0.0519207 | 0 | 0 | -(Loss) | false |

----
### Semantic Scholar Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 6674.01 | 0.150271 | 5509.02ms | 11078530 | 40 | 2.2636e+08 | 1.58305e+06 | 0.0890328 | 0.545632 | 1.09783 | 0.179486 | 0.00631011 | 0 | 0 | 1(Win) | true |
| Glaze | 4128.86 | 0.187641 | 8519.99ms | 11078526 | 30 | 6.9164e+08 | 2.55889e+06 | 0.00417386 | 0.883225 | 3.0746 | 0.464835 | 0.00887766 | 0 | 0 | 2(Loss) | true |
| simdjson (reflection) | 275.667 | 1.39515 | 11532.9ms | 11078530 | 30 | 8.57745e+12 | 3.83263e+07 | 0.581049 | 11.1374 | 27.3451 | 6.58226 | 0.0520776 | 0 | 0 | 3(Loss) | true |

----
### Semantic Scholar Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 5050.92 | 0.104845 | 5583.03ms | 8588350 | 160 | 4.6248e+08 | 1.62159e+06 | 0.0463685 | 0.71966 | 2.35559 | 0.349172 | 0.00489921 | 0 | 0 | 1(Win) | true |
| simdjson (ondemand) | 4186.24 | 0.163417 | 6628.75ms | 8588350 | 30 | 3.06681e+08 | 1.95653e+06 | 0.0937739 | 0.866771 | 2.5191 | 0.375508 | 0.00663451 | 0 | 0 | 2(Loss) | true |
| simdjson (reflection) | 4104.04 | 0.0922146 | 6741.15ms | 8588350 | 160 | 5.41896e+08 | 1.99571e+06 | 0.272155 | 0.885036 | 2.64237 | 0.399996 | 0.00648194 | 0 | 0 | 3(Loss) | true |
| Jsonifier | 3695.36 | 0.0836656 | 7416.62ms | 8588350 | 80 | 2.751e+08 | 2.21643e+06 | 0.0327995 | 0.985455 | 1.96997 | 0.431568 | 0.00389291 | 0 | 0 | 4(Loss) | true |
| Glaze | 2894.43 | 0.112845 | 9329.09ms | 8588350 | 160 | 1.63147e+09 | 2.82974e+06 | 0.120176 | 1.26013 | 4.9423 | 0.785825 | 0.00772164 | 0 | 0 | 5(Loss) | true |

----
### Semantic Scholar Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 5605.09 | 0.0872304 | 5461.29ms | 8588350 | 160 | 2.59962e+08 | 1.46126e+06 | 0.0703086 | 0.648156 | 2.11748 | 0.296479 | 0.00464638 | 0 | 0 | 1(Win) | true |
| simdjson (ondemand) | 4705.12 | 0.166674 | 6289.88ms | 8588350 | 40 | 3.36726e+08 | 1.74076e+06 | 0.0989291 | 0.770782 | 2.2656 | 0.319282 | 0.0060105 | 0 | 0 | 2(Loss) | true |
| simdjson (reflection) | 4533.47 | 0.121431 | 6488.25ms | 8588350 | 80 | 3.85045e+08 | 1.80667e+06 | 0.0929365 | 0.802169 | 2.42146 | 0.347578 | 0.00592761 | 0 | 0 | 3(Loss) | true |
| Jsonifier | 3959.95 | 0.137446 | 7331.07ms | 8588350 | 80 | 6.46543e+08 | 2.06833e+06 | 0.115983 | 0.920413 | 1.73128 | 0.37877 | 0.00369451 | 0 | 0 | 4(Loss) | true |
| Glaze | 3017.89 | 0.31909 | 9359.79ms | 8588350 | 160 | 1.19994e+10 | 2.71398e+06 | 0.578822 | 1.20821 | 4.69718 | 0.732167 | 0.00747405 | 0 | 0 | 5(Loss) | true |

----
### Semantic Scholar Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 5504.77 | 0.14401 | 6126.26ms | 10377903 | 40 | 2.68157e+08 | 1.79792e+06 | 0.0395935 | 0.660217 | 2.16708 | 0.296791 | 0.00311489 | 0 | 0 | 1(Win) | true |
| simdjson (ondemand) | 4815.06 | 0.0599274 | 6963.49ms | 10377903 | 160 | 2.42766e+08 | 2.05546e+06 | 0.0822522 | 0.756444 | 2.25471 | 0.32059 | 0.0045341 | 0 | 0 | 2(Loss) | true |
| simdjson (reflection) | 4720.89 | 0.0858379 | 7081.36ms | 10377903 | 160 | 5.18143e+08 | 2.09646e+06 | 0.213721 | 0.772097 | 2.35668 | 0.340866 | 0.0044435 | 0 | 0 | 3(Loss) | true |
| Jsonifier | 4226.53 | 0.0617502 | 7844.61ms | 10377903 | 160 | 3.34541e+08 | 2.34167e+06 | 0.0542536 | 0.860981 | 1.99238 | 0.431651 | 0.0031614 | 0 | 0 | 4(Loss) | true |
| Glaze | 3011.45 | 0.271073 | 5216.48ms | 10377903 | 40 | 3.17467e+09 | 3.2865e+06 | 0.311203 | 1.2043 | 4.83377 | 0.81201 | 0.00701861 | 0 | 0 | 5(Loss) | true |

----
### Semantic Scholar Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 6045.57 | 0.113604 | 6042.53ms | 10377903 | 80 | 2.76711e+08 | 1.63709e+06 | 0.00444253 | 0.602225 | 1.96975 | 0.253154 | 0.00292421 | 0 | 0 | 1(Win) | true |
| simdjson (ondemand) | 5382.85 | 0.172904 | 6615.78ms | 10377903 | 40 | 4.04264e+08 | 1.83864e+06 | 0.107186 | 0.674895 | 2.04493 | 0.274099 | 0.00404803 | 0 | 0 | 2(Loss) | true |
| simdjson (reflection) | 5192.72 | 0.081777 | 6792.57ms | 10377903 | 80 | 1.94349e+08 | 1.90596e+06 | 0.0125898 | 0.701548 | 2.17404 | 0.297552 | 0.00398673 | 0 | 0 | 3(Loss) | true |
| Jsonifier | 4518.54 | 0.077157 | 7763.7ms | 10377903 | 160 | 4.56978e+08 | 2.19034e+06 | 0.0574104 | 0.804078 | 1.79514 | 0.388008 | 0.00298141 | 0 | 0 | 4(Loss) | true |
| Glaze | 3115.33 | 0.479602 | 5245.24ms | 10377903 | 40 | 9.28611e+09 | 3.17692e+06 | 0.21037 | 1.16546 | 4.63021 | 0.76751 | 0.00674606 | 0 | 0 | 5(Loss) | true |

----
### Twitter Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1610.07 | 0.156594 | 5631.32ms | 466906 | 320 | 6.00162e+07 | 276556 | 0.226294 | 2.27818 | 6.65842 | 1.26124 | 0.00941834 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 1423.41 | 0.1702 | 6115.46ms | 466906 | 320 | 9.0713e+07 | 312824 | 0.0650799 | 2.57277 | 7.9177 | 1.42567 | 0.00945014 | 0 | 0 | 2(Loss) | true |
| Glaze | 1325.75 | 0.184304 | 6345.71ms | 466906 | 320 | 1.22619e+08 | 335868 | 0.0614846 | 2.7499 | 10.1619 | 1.87716 | 0.0126724 | 0 | 0 | 3(Loss) | true |
| simdjson (reflection) | 1270.78 | 0.120357 | 6568.87ms | 466906 | 640 | 1.13826e+08 | 350397 | 0.221418 | 2.87487 | 8.80696 | 1.45212 | 0.0105791 | 0 | 0 | 4(Loss) | true |
| simdjson (ondemand) | 1197.61 | 0.177563 | 6898.54ms | 466906 | 320 | 1.39471e+08 | 371805 | 0.169181 | 3.05431 | 9.046 | 1.89738 | 0.0101264 | 0 | 0 | 5(Loss) | true |

----
### Twitter Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2108.4 | 0.118331 | 5198.07ms | 466906 | 640 | 3.99696e+07 | 211191 | 0.0913507 | 1.74275 | 5.25575 | 0.936815 | 0.00708351 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 1934.25 | 0.222273 | 5521.44ms | 466906 | 160 | 4.18916e+07 | 230206 | 0.0803227 | 1.90055 | 6.5144 | 1.10104 | 0.00454035 | 0 | 0 | 2(Loss) | true |
| Glaze | 1668.33 | 0.221456 | 5943.93ms | 466906 | 160 | 5.58969e+07 | 266899 | 0.239088 | 2.19877 | 8.75317 | 1.55049 | 0.010035 | 0 | 0 | 3(Loss) | true |
| simdjson (ondemand) | 1527.21 | 0.182319 | 6333.65ms | 466906 | 160 | 4.5211e+07 | 291562 | 0.504261 | 2.40721 | 7.63423 | 1.56952 | 0.00685372 | 0 | 0 | 4(Loss) | true |
| simdjson (reflection) | 1496.22 | 0.124589 | 6430.79ms | 466906 | 640 | 8.79836e+07 | 297600 | 0.079742 | 2.44834 | 7.80462 | 1.21296 | 0.007605 | 0 | 0 | 5(Loss) | true |

----
### Twitter Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 13730.3 | 0.178252 | 9879.82ms | 475954 | 1280 | 4.44478e+06 | 33058.6 | 0.196891 | 0.267994 | 0.980786 | 0.141121 | 0.000282805 | 0 | 0 | 1(Win) | true |
| simdjson (reflection) | 10935.6 | 0.302639 | 5201.24ms | 475954 | 320 | 5.04946e+06 | 41507.1 | 0.0701721 | 0.33629 | 1.14273 | 0.171727 | 0.00029305 | 0 | 0 | 2(Loss) | true |
| Glaze | 5178.2 | 0.370014 | 6439.69ms | 475954 | 320 | 3.36634e+07 | 87656.9 | 0.417325 | 0.709604 | 2.29206 | 0.355446 | 0.000301506 | 0 | 0 | 3(Loss) | true |

----
### Twitter Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 14007 | 0.52873 | 9822.3ms | 475954 | 80 | 2.34852e+06 | 32405.5 | 0.26144 | 0.265296 | 0.979588 | 0.140841 | 0.000275893 | 0 | 0 | 1(Win) | true |
| simdjson (reflection) | 11123.8 | 0.294525 | 5160.45ms | 475954 | 320 | 4.62188e+06 | 40804.9 | 0.00864557 | 0.330986 | 1.14153 | 0.171445 | 0.000288296 | 0 | 0 | 2(Loss) | true |
| Glaze | 6641.13 | 0.491044 | 5840.69ms | 475954 | 320 | 3.60444e+07 | 68347.6 | 0.00212604 | 0.553421 | 2.27666 | 0.352272 | 0.000297442 | 0 | 0 | 3(Loss) | true |

----
### Twitter Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1907.79 | 0.170966 | 6136.71ms | 631514 | 640 | 1.86427e+08 | 315684 | 0.0547755 | 1.91815 | 5.68601 | 1.04013 | 0.0072749 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 1692.05 | 0.154406 | 6682.11ms | 631514 | 640 | 1.93306e+08 | 355934 | 0.017281 | 2.15962 | 6.30924 | 1.08756 | 0.00704684 | 0 | 0 | 2(Loss) | true |
| simdjson (reflection) | 1626.19 | 0.237767 | 6832.7ms | 631514 | 320 | 2.48128e+08 | 370350 | 0.363236 | 2.24211 | 6.76762 | 1.08802 | 0.00782849 | 0 | 0 | 3(Loss) | true |
| simdjson (ondemand) | 1516.97 | 0.150398 | 7226.93ms | 631514 | 320 | 1.1409e+08 | 397014 | 0.0421163 | 2.40321 | 6.95068 | 1.4189 | 0.00764956 | 0 | 0 | 4(Loss) | true |
| Glaze | 1467.96 | 0.142089 | 7334.1ms | 631514 | 320 | 1.08745e+08 | 410268 | 0.158914 | 2.48956 | 9.16542 | 1.69884 | 0.0107096 | 0 | 0 | 5(Loss) | true |

----
### Twitter Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2455.5 | 0.21724 | 5727.38ms | 631514 | 160 | 4.54241e+07 | 245269 | 0.0419974 | 1.49309 | 4.65279 | 0.801318 | 0.0055582 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 2129.54 | 0.125433 | 6249.97ms | 631514 | 640 | 8.05375e+07 | 282812 | 0.158295 | 1.71346 | 5.27659 | 0.848903 | 0.00538772 | 0 | 0 | 2(Loss) | true |
| simdjson (ondemand) STATISTICAL TIE | 1924.21 | 0.111123 | 6599.07ms | 631514 | 640 | 7.74196e+07 | 312990 | 0.042372 | 1.8976 | 5.90244 | 1.17529 | 0.00520261 | 0 | 0 | 3(Tie) | true |
| simdjson (reflection) STATISTICAL TIE | 1922.02 | 0.161905 | 6642.19ms | 631514 | 320 | 8.23615e+07 | 313347 | 0.0740292 | 1.90072 | 6.02883 | 0.912133 | 0.00541748 | 0 | 0 | 3(Tie) | true |
| Glaze | 1780.77 | 0.199453 | 6903.6ms | 631514 | 160 | 7.2803e+07 | 338201 | 0.0871503 | 2.05946 | 8.12503 | 1.45824 | 0.0085632 | 0 | 0 | 5(Loss) | true |

----
### Twitter Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 6696.63 | 0.112404 | 6819.38ms | 716365 | 1280 | 1.68316e+07 | 102018 | 0.21627 | 0.547055 | 2.03508 | 0.292714 | 0.00118053 | 0 | 0 | 1(Win) | true |
| Glaze | 2986.54 | 0.426138 | 5058.27ms | 716365 | 320 | 3.04076e+08 | 228752 | 0.0155712 | 1.22599 | 2.94397 | 0.491145 | 0.000450373 | 0 | 0 | 2(Loss) | true |
| simdjson (reflection) | 372.839 | 0.383103 | 6220.34ms | 716365 | 80 | 3.9423e+09 | 1.83237e+06 | 0.317129 | 9.69333 | 29.0795 | 6.78701 | 0.0686155 | 0 | 0 | 3(Loss) | true |

----
### Twitter Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 6734 | 0.13076 | 6796.62ms | 716365 | 1280 | 2.25259e+07 | 101452 | 0.198357 | 0.543469 | 2.03428 | 0.292524 | 0.00115095 | 0 | 0 | 1(Win) | true |
| Glaze | 3991.51 | 0.403829 | 8491.19ms | 716365 | 640 | 3.05751e+08 | 171158 | 0.110614 | 0.918556 | 2.93285 | 0.488688 | 0.000432322 | 0 | 0 | 2(Loss) | true |
| simdjson (reflection) | 373.447 | 0.233903 | 6230.55ms | 716365 | 160 | 2.92956e+09 | 1.82938e+06 | 0.0536928 | 9.7046 | 29.085 | 6.78853 | 0.0685756 | 0 | 0 | 3(Loss) | true |

----
### Twitter Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 8292.41 | 0.111095 | 5446.75ms | 466906 | 1280 | 4.55511e+06 | 53696.9 | 0.0397542 | 0.443791 | 1.93353 | 0.187976 | 0.000577488 | 0 | 0 | 1(Win) | true |
| simdjson (reflection) STATISTICAL TIE | 6605.82 | 0.202002 | 5765.95ms | 466906 | 320 | 5.93289e+06 | 67406.6 | 0.096744 | 0.557818 | 2.36348 | 0.340585 | 0.00106272 | 0 | 0 | 2(Tie) | true |
| simdjson (ondemand) STATISTICAL TIE | 6578.15 | 0.125728 | 5783.95ms | 466906 | 1280 | 9.27104e+06 | 67690.2 | 0.00965357 | 0.558957 | 2.3832 | 0.342176 | 0.00116198 | 0 | 0 | 2(Tie) | true |
| Jsonifier | 4998.8 | 0.172794 | 6349.69ms | 466906 | 320 | 7.58117e+06 | 89076.7 | 0.0748265 | 0.733848 | 1.8893 | 0.497726 | 0.000543378 | 0 | 0 | 4(Loss) | true |
| Glaze | 2361.43 | 0.0896115 | 8893.73ms | 466906 | 640 | 1.82733e+07 | 188562 | 0.220298 | 1.56008 | 6.89053 | 1.08789 | 0.00214326 | 0 | 0 | 5(Loss) | true |

----
### Twitter Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 8475.81 | 0.237185 | 5427.36ms | 466906 | 320 | 4.96847e+06 | 52535 | 0.147025 | 0.435108 | 1.90176 | 0.180383 | 0.00055914 | 0 | 0 | 1(Win) | true |
| simdjson (ondemand) | 6735.22 | 0.137675 | 5768.58ms | 466906 | 640 | 5.30208e+06 | 66111.6 | 0.014244 | 0.546353 | 2.34902 | 0.334339 | 0.00113184 | 0 | 0 | 2(Loss) | true |
| simdjson (reflection) | 6651.02 | 0.199559 | 5777.44ms | 466906 | 320 | 5.71186e+06 | 66948.6 | 0.0140573 | 0.548955 | 2.34784 | 0.336706 | 0.00107266 | 0 | 0 | 3(Loss) | true |
| Jsonifier | 5044.94 | 0.125172 | 6379.39ms | 466906 | 640 | 7.81159e+06 | 88261.9 | 0.19202 | 0.725697 | 1.85747 | 0.490118 | 0.000531451 | 0 | 0 | 4(Loss) | true |
| Glaze | 2357.86 | 0.0731165 | 8912.43ms | 466906 | 1280 | 2.44041e+07 | 188847 | 0.080464 | 1.55063 | 6.84711 | 1.07777 | 0.0020955 | 0 | 0 | 5(Loss) | true |

----
### Twitter Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 8581 | 0.102393 | 5852.34ms | 631514 | 1280 | 6.61061e+06 | 70185.1 | 0.00817637 | 0.42871 | 1.71196 | 0.147257 | 0.000449714 | 0 | 0 | 1(Win) | true |
| simdjson (reflection) STATISTICAL TIE | 7433.01 | 0.18794 | 6131.72ms | 631514 | 320 | 7.42036e+06 | 81024.8 | 0.00676059 | 0.49555 | 2.00641 | 0.267126 | 0.000926632 | 0 | 0 | 2(Tie) | true |
| simdjson (ondemand) STATISTICAL TIE | 7403.87 | 0.275995 | 6170.11ms | 631514 | 160 | 8.06439e+06 | 81343.8 | 0.0468987 | 0.496244 | 2.02099 | 0.268303 | 0.00101013 | 0 | 0 | 2(Tie) | true |
| Jsonifier | 5944.41 | 0.0833881 | 6628.94ms | 631514 | 1280 | 9.13623e+06 | 101315 | 0.00620627 | 0.619048 | 1.75265 | 0.451156 | 0.000613617 | 0 | 0 | 4(Loss) | true |
| Glaze | 2773.01 | 0.0923342 | 9626.1ms | 631514 | 640 | 2.57376e+07 | 217186 | 0.211912 | 1.32229 | 6.22514 | 1.02574 | 0.00154235 | 0 | 0 | 5(Loss) | true |

----
### Twitter Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 8693.76 | 0.232044 | 5848.64ms | 631514 | 320 | 8.26875e+06 | 69274.8 | 0.00922589 | 0.423198 | 1.68847 | 0.141644 | 0.000437 | 0 | 0 | 1(Win) | true |
| simdjson (ondemand) | 7565.85 | 0.0963455 | 6118.01ms | 631514 | 1280 | 7.52876e+06 | 79602.2 | 0.170768 | 0.486076 | 1.99572 | 0.262509 | 0.000969941 | 0 | 0 | 2(Loss) | true |
| simdjson (reflection) | 7540.73 | 0.103532 | 6138.98ms | 631514 | 1280 | 8.75178e+06 | 79867.4 | 0.175514 | 0.488113 | 1.99485 | 0.264259 | 0.000914084 | 0 | 0 | 3(Loss) | true |
| Jsonifier | 6001.89 | 0.140418 | 6625.85ms | 631514 | 640 | 1.27062e+07 | 100345 | 0.0623382 | 0.612229 | 1.72916 | 0.445542 | 0.000591871 | 0 | 0 | 4(Loss) | true |
| Glaze | 2789.51 | 0.0884233 | 9605.51ms | 631514 | 640 | 2.33251e+07 | 215901 | 0.0649167 | 1.31647 | 6.19295 | 1.01825 | 0.00152221 | 0 | 0 | 5(Loss) | true |

----
### Update Center Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 889.967 | 0.331426 | 9425.92ms | 532959 | 40 | 1.43309e+08 | 571110 | 0.0262913 | 4.10637 | 11.0019 | 2.17387 | 0.0371149 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 756.635 | 0.147262 | 5305.18ms | 532959 | 320 | 3.13146e+08 | 671750 | 0.122117 | 4.82654 | 13.5517 | 2.6176 | 0.0421734 | 0 | 0 | 2(Loss) | true |
| simdjson (reflection) | 745.37 | 0.146161 | 5365.46ms | 532959 | 320 | 3.17877e+08 | 681902 | 0.0158942 | 4.89539 | 13.6405 | 2.59291 | 0.0386445 | 0 | 0 | 3(Loss) | true |
| Glaze | 716.083 | 0.118518 | 5537.84ms | 532959 | 320 | 2.26452e+08 | 709791 | 0.0134913 | 5.10339 | 15.7025 | 3.12373 | 0.0527998 | 0 | 0 | 4(Loss) | true |
| simdjson (ondemand) | 675.888 | 0.162382 | 5807.44ms | 532959 | 320 | 4.7716e+08 | 752002 | 0.0605663 | 5.39102 | 13.588 | 2.92915 | 0.0443755 | 0 | 0 | 5(Loss) | true |

----
### Update Center Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1309.93 | 0.134014 | 9207.4ms | 532959 | 320 | 8.65262e+07 | 388014 | 0.0204964 | 2.79581 | 8.13519 | 1.49353 | 0.025008 | 0 | 0 | 1(Win) | true |
| simdjson (reflection) | 1115.36 | 0.144367 | 9786.79ms | 532959 | 640 | 2.76997e+08 | 455700 | 0.263424 | 3.27965 | 10.5665 | 1.8573 | 0.0199449 | 0 | 0 | 2(Loss) | true |
| Jsonifier (two-stage) | 1067.34 | 0.16091 | 5196.05ms | 532959 | 320 | 1.87888e+08 | 476203 | 0.111154 | 3.42569 | 10.6843 | 1.937 | 0.0297519 | 0 | 0 | 3(Loss) | true |
| simdjson (ondemand) | 1006.31 | 0.12902 | 5265.46ms | 532959 | 320 | 1.35889e+08 | 505080 | 0.0766282 | 3.63749 | 10.5483 | 2.19963 | 0.0251574 | 0 | 0 | 4(Loss) | true |
| Glaze | 952.046 | 0.23845 | 5483.44ms | 532959 | 80 | 1.29645e+08 | 533871 | 0.0799451 | 3.81879 | 12.828 | 2.44253 | 0.0407685 | 0 | 0 | 5(Loss) | true |

----
### Update Center Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 8992.93 | 0.236404 | 5770.6ms | 565748 | 640 | 1.28746e+07 | 59996 | 0.0813481 | 0.408214 | 1.22305 | 0.182067 | 5.99262e-05 | 0 | 0 | 1(Win) | true |
| simdjson (reflection) | 6024.77 | 0.138 | 6520.16ms | 565748 | 1280 | 1.95493e+07 | 89553.5 | 0.245067 | 0.607563 | 1.57982 | 0.248066 | 0.00654633 | 0 | 0 | 2(Loss) | true |
| Glaze | 2258.81 | 0.294183 | 5225.46ms | 565748 | 160 | 7.90028e+07 | 238860 | 0.0428336 | 1.61818 | 3.89537 | 0.64837 | 0.0149421 | 0 | 0 | 3(Loss) | true |

----
### Update Center Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 9134.49 | 0.215522 | 5749.19ms | 565748 | 640 | 1.03715e+07 | 59066.2 | 0.0736422 | 0.402832 | 1.22205 | 0.181835 | 3.72985e-05 | 0 | 0 | 1(Win) | true |
| simdjson (reflection) | 6040.95 | 0.371673 | 6488.12ms | 565748 | 160 | 1.7631e+07 | 89313.6 | 0.288524 | 0.607908 | 1.57881 | 0.247833 | 0.00674448 | 0 | 0 | 2(Loss) | true |
| Glaze | 3056.41 | 0.339957 | 8707.47ms | 565748 | 160 | 5.76222e+07 | 176527 | 0.639792 | 1.19514 | 3.88065 | 0.645045 | 0.0146448 | 0 | 0 | 3(Loss) | true |

----
### Update Center Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1057.29 | 0.190609 | 5097.35ms | 704785 | 80 | 1.17464e+08 | 635716 | 0.0986888 | 3.46171 | 9.4131 | 1.85522 | 0.0283133 | 0 | 0 | 1(Win) | true |
| simdjson (reflection) | 947.719 | 0.233016 | 5591.25ms | 704785 | 160 | 4.36965e+08 | 709213 | 0.0265788 | 3.85455 | 10.5621 | 1.97616 | 0.029263 | 0 | 0 | 2(Loss) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 869.018 | 0.282416 | 5942.75ms | 704785 | 160 | 7.63404e+08 | 773443 | 0.0766133 | 4.19788 | 10.9921 | 2.06282 | 0.0324091 | 0 | 0 | 3(Tie) | true |
| simdjson (ondemand) STATISTICAL TIE | 865.47 | 0.136762 | 5986.31ms | 704785 | 160 | 1.80493e+08 | 776613 | 0.0137233 | 4.19999 | 10.5238 | 2.2308 | 0.0333384 | 0 | 0 | 3(Tie) | true |
| Glaze | 822.819 | 0.101422 | 6233.79ms | 704785 | 320 | 2.19645e+08 | 816869 | 0.239969 | 4.43399 | 13.8499 | 2.6944 | 0.0414692 | 0 | 0 | 5(Loss) | true |

----
### Update Center Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1496.58 | 0.246609 | 5010.68ms | 704785 | 80 | 9.81351e+07 | 449115 | 0.0972412 | 2.44596 | 7.24102 | 1.33969 | 0.0191069 | 0 | 0 | 1(Win) | true |
| simdjson (reflection) | 1433.29 | 0.298645 | 10030.3ms | 704785 | 80 | 1.56908e+08 | 468946 | 0.0734046 | 2.5458 | 8.23544 | 1.41936 | 0.0149844 | 0 | 0 | 2(Loss) | true |
| simdjson (ondemand) | 1284.42 | 0.123555 | 5428.84ms | 704785 | 320 | 1.33774e+08 | 523298 | 0.174517 | 2.84426 | 8.22641 | 1.6795 | 0.019103 | 0 | 0 | 3(Loss) | true |
| Jsonifier (two-stage) | 1192.97 | 0.322139 | 5825.05ms | 704785 | 40 | 1.31766e+08 | 563415 | 0.0653024 | 3.05463 | 8.82101 | 1.54755 | 0.023103 | 0 | 0 | 4(Loss) | true |
| Glaze | 1064.56 | 0.0870139 | 6096.76ms | 704785 | 320 | 9.65838e+07 | 631376 | 0.312458 | 3.43839 | 11.6792 | 2.18031 | 0.0321129 | 0 | 0 | 5(Loss) | true |
