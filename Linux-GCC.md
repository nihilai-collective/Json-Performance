# Json-Performance: Stage-1 Parsing (AVX512)
Just a bit of performance profiling of some JSON libraries (compiled and run on Linux 7.0.0-1024-azure using the GCC 16.0.1 compiler).  

Latest results: (Dec 19, 2026)
#### Here are the commits we used:
----
| Jsonifier: [fd08b65](https://github.com/nihilai-collective/Jsonifier/commit/fd08b65)  
| simdjson: [25783549e](https://github.com/simdjson/simdjson/commit/25783549e)  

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
*Generated with BenchmarkSuite commit: [e9bab72](https://github.com/nihilai-collective/benchmarksuite/commit/e9bab72)*

----
### Bool Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/9286496f65efe7fd9347e0672ea3b59f9287cc3c/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Bool%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Bool%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1811.85 | 0.117271 | 50.6981ms | 905 | 80 | 24.9646 | 476.35 | 0.0839014 | 1.28699 | 1(Win) | true |
| simdjson (stage-1) | 897.043 | 0.327073 | 99.9336ms | 905 | 30 | 297.085 | 962.133 | 0.376212 | 2.6832 | 2(Loss) | true |

----
### Double Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/9286496f65efe7fd9347e0672ea3b59f9287cc3c/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Double%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Double%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 2877.39 | 0.320782 | 65.9328ms | 1811 | 30 | 111.22 | 600.233 | 2.28457 | 0.824001 | 1(Win) | true |
| simdjson (stage-1) | 1240.16 | 0.0517127 | 146.62ms | 1811 | 40 | 20.7462 | 1392.65 | 0.18344 | 1.95888 | 2(Loss) | true |

----
### Int64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/9286496f65efe7fd9347e0672ea3b59f9287cc3c/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Int64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Int64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 2373.64 | 0.0361529 | 55.3156ms | 1313 | 640 | 23.279 | 527.533 | 0.038816 | 0.991209 | 1(Win) | true |
| simdjson (stage-1) | 1043.1 | 0.0292633 | 124.629ms | 1313 | 160 | 19.7445 | 1200.44 | 0.176706 | 2.32228 | 2(Loss) | true |

----
### String Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/9286496f65efe7fd9347e0672ea3b59f9287cc3c/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/String%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/String%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 2370.73 | 0.0655698 | 172.463ms | 4215 | 30 | 37.0816 | 1695.57 | 0.694829 | 1.02764 | 1(Win) | true |
| simdjson (stage-1) | 2314.02 | 0.271956 | 176.335ms | 4215 | 4890 | 109136 | 1737.12 | 0.078937 | 1.05405 | 2(Loss) | true |

----
### Uint64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/9286496f65efe7fd9347e0672ea3b59f9287cc3c/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Uint64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Uint64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 2181.99 | 0.118178 | 56.1246ms | 1213 | 80 | 31.4036 | 530.163 | 0.0165071 | 1.07805 | 1(Win) | true |
| simdjson (stage-1) | 885.763 | 0.0696568 | 133.598ms | 1213 | 30 | 24.8276 | 1306 | 0.101989 | 2.73779 | 2(Loss) | true |

----
### Apache Builds Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/9286496f65efe7fd9347e0672ea3b59f9287cc3c/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 25482.9 | 0.0490027 | 362.816ms | 94653 | 40 | 120.523 | 3542.3 | 0.0949516 | 0.0964016 | 1(Win) | true |
| simdjson (stage-1) | 18987.2 | 0.0453503 | 487.093ms | 94653 | 30 | 139.454 | 4754.17 | 0 | 0.129652 | 2(Loss) | true |

----
### Apache Builds Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/9286496f65efe7fd9347e0672ea3b59f9287cc3c/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 24787.9 | 0.169439 | 482.042ms | 124597 | 4890 | 322604 | 4793.67 | 0.0613299 | 0.0993326 | 1(Win) | true |
| simdjson (stage-1) | 19291.2 | 0.0208061 | 653.184ms | 124597 | 80 | 131.391 | 6159.54 | 0.121817 | 0.127788 | 2(Loss) | true |

----
### Canada Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/9286496f65efe7fd9347e0672ea3b59f9287cc3c/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 33730.9 | 0.229348 | 6433.13ms | 2251027 | 160 | 3.40891e+06 | 63643.4 | 0.0363288 | 0.0733656 | 1(Win) | true |
| simdjson (stage-1) | 19807.9 | 0.0952682 | 5566.06ms | 2251027 | 1280 | 1.36456e+07 | 108378 | 0.264391 | 0.124958 | 2(Loss) | true |

----
### Canada Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/9286496f65efe7fd9347e0672ea3b59f9287cc3c/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 29012.9 | 0.102024 | 9128.55ms | 5373214 | 640 | 2.07814e+07 | 176621 | 0.0943952 | 0.085321 | 1(Win) | true |
| simdjson (stage-1) | 19980.9 | 0.0551002 | 6570.48ms | 5373214 | 1280 | 2.55597e+07 | 256460 | 0.015463 | 0.123894 | 2(Loss) | true |

----
### CitmCatalog Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/9286496f65efe7fd9347e0672ea3b59f9287cc3c/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 23497.8 | 0.166799 | 2071.14ms | 500299 | 1280 | 1.46825e+06 | 20304.9 | 0.0107452 | 0.105225 | 1(Win) | true |
| simdjson (stage-1) | 18251.3 | 0.222504 | 2688.6ms | 500299 | 640 | 2.16534e+06 | 26141.8 | 0.00607228 | 0.135515 | 2(Loss) | true |

----
### CitmCatalog Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/9286496f65efe7fd9347e0672ea3b59f9287cc3c/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 24701.5 | 0.248008 | 4529.06ms | 1151920 | 320 | 3.89296e+06 | 44473.3 | 0.0161166 | 0.100167 | 1(Win) | true |
| simdjson (stage-1) | 19944.5 | 0.190308 | 5572.15ms | 1151920 | 320 | 3.51609e+06 | 55080.6 | 0.0737703 | 0.124071 | 2(Loss) | true |

----
### Discord Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/9286496f65efe7fd9347e0672ea3b59f9287cc3c/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 25394.9 | 0.0576893 | 220.699ms | 56369 | 30 | 44.7402 | 2116.87 | 0.0141739 | 0.0963816 | 1(Win) | true |
| simdjson (stage-1) | 18832.6 | 0.0495433 | 293.288ms | 56369 | 40 | 80 | 2854.5 | 0.0630186 | 0.130265 | 2(Loss) | true |

----
### Discord Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/9286496f65efe7fd9347e0672ea3b59f9287cc3c/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 23670.9 | 0.0294472 | 341.231ms | 83958 | 40 | 39.6865 | 3382.57 | 0.0745916 | 0.103719 | 1(Win) | true |
| simdjson (stage-1) | 19373.9 | 0.33926 | 418.827ms | 83958 | 1280 | 251631 | 4132.8 | 0.0676481 | 0.126879 | 2(Loss) | true |

----
### Github Events Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/9286496f65efe7fd9347e0672ea3b59f9287cc3c/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 27244 | 0.0527548 | 190.315ms | 53331 | 40 | 38.7974 | 1866.85 | 0.0544886 | 0.0894967 | 1(Win) | true |
| simdjson (stage-1) | 19803.7 | 0.0340181 | 255.941ms | 53331 | 80 | 61.0627 | 2568.22 | 0.0623387 | 0.123719 | 2(Loss) | true |

----
### Github Events Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/9286496f65efe7fd9347e0672ea3b59f9287cc3c/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 25732.9 | 0.0336462 | 247.584ms | 65103 | 80 | 52.7215 | 2412.75 | 0.0383233 | 0.0951581 | 1(Win) | true |
| simdjson (stage-1) | 20417.1 | 0.0404426 | 309.191ms | 65103 | 30 | 45.3747 | 3040.93 | 0.0876155 | 0.120233 | 2(Loss) | true |

----
### Google Maps Response Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/9286496f65efe7fd9347e0672ea3b59f9287cc3c/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 22722.2 | 0.142731 | 52.7814ms | 11812 | 80 | 40.0568 | 495.762 | 0.0478831 | 0.103176 | 1(Win) | true |
| simdjson (stage-1) | 17917.7 | 0.0294706 | 66.1014ms | 11812 | 640 | 21.9706 | 628.697 | 0.00596436 | 0.132467 | 2(Loss) | true |

----
### Google Maps Response Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/9286496f65efe7fd9347e0672ea3b59f9287cc3c/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 24712.9 | 0.0718947 | 101.416ms | 25388 | 40 | 19.8455 | 979.725 | 0.0263749 | 0.0976908 | 1(Win) | true |
| simdjson (stage-1) | 18998.1 | 0.116575 | 130.99ms | 25388 | 80 | 176.578 | 1274.44 | 0.0775453 | 0.127726 | 2(Loss) | true |

----
### Instruments Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/9286496f65efe7fd9347e0672ea3b59f9287cc3c/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 24947.4 | 0.0390198 | 448.584ms | 108313 | 40 | 104.41 | 4140.52 | 0.0098609 | 0.0986394 | 1(Win) | true |
| simdjson (stage-1) | 18051.3 | 0.0316663 | 550.785ms | 108313 | 30 | 98.5057 | 5722.33 | 0.0809038 | 0.136458 | 2(Loss) | true |

----
### Instruments Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/9286496f65efe7fd9347e0672ea3b59f9287cc3c/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 25269 | 0.306395 | 735.326ms | 183677 | 640 | 288719 | 6932.12 | 0.0204396 | 0.0976011 | 1(Win) | true |
| simdjson (stage-1) | 20034.5 | 0.200821 | 899.508ms | 183677 | 1280 | 394620 | 8743.32 | 0.0711137 | 0.123218 | 2(Loss) | true |

----
### Marine IK Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/9286496f65efe7fd9347e0672ea3b59f9287cc3c/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 23290 | 0.280038 | 7321.92ms | 1834197 | 640 | 2.83119e+07 | 75106.5 | 0.441857 | 0.106263 | 1(Win) | true |
| simdjson (stage-1) | 17662.3 | 0.267248 | 5089.84ms | 1834197 | 1280 | 8.96678e+07 | 99037.3 | 0.014329 | 0.140136 | 2(Loss) | true |

----
### Marine IK Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/9286496f65efe7fd9347e0672ea3b59f9287cc3c/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 25733.3 | 0.0755148 | 6866.69ms | 7351818 | 640 | 2.70921e+07 | 272458 | 0.0955816 | 0.0961998 | 1(Win) | true |
| simdjson (stage-1) | 19207 | 0.120722 | 9222.62ms | 7351818 | 320 | 6.21431e+07 | 365035 | 1.87931 | 0.12889 | 2(Loss) | true |

----
### Mesh Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/9286496f65efe7fd9347e0672ea3b59f9287cc3c/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 31594 | 0.153109 | 1977.97ms | 650573 | 2560 | 2.31435e+06 | 19637.8 | 0.191352 | 0.0782585 | 1(Win) | true |
| simdjson (stage-1) | 19021.4 | 0.0760442 | 3291.88ms | 650573 | 4890 | 3.00848e+06 | 32617.6 | 0.0356705 | 0.130048 | 2(Loss) | true |

----
### Mesh Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/9286496f65efe7fd9347e0672ea3b59f9287cc3c/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 28454.4 | 0.367988 | 3541.86ms | 1066167 | 320 | 5.5331e+06 | 35733.5 | 0.770891 | 0.086941 | 1(Win) | true |
| simdjson (stage-1) | 19735.2 | 0.0689213 | 5232.99ms | 1066167 | 2560 | 3.22784e+06 | 51520.8 | 0.202632 | 0.125381 | 2(Loss) | true |

----
### Semantic Scholar Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/9286496f65efe7fd9347e0672ea3b59f9287cc3c/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 17933.6 | 0.581412 | 5669.11ms | 8588350 | 160 | 1.12817e+09 | 456713 | 0.169055 | 0.138045 | 1(Win) | true |
| simdjson (stage-1) | 14704.6 | 0.22963 | 6863.85ms | 8588350 | 40 | 6.54379e+07 | 557000 | 0.446893 | 0.168356 | 2(Loss) | true |

----
### Semantic Scholar Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/9286496f65efe7fd9347e0672ea3b59f9287cc3c/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 23291.3 | 0.119503 | 5493.92ms | 10377903 | 320 | 8.25167e+07 | 424928 | 0.742915 | 0.106289 | 1(Win) | true |
| simdjson (stage-1) | 17649.8 | 0.186816 | 7069ms | 10377903 | 40 | 4.38962e+07 | 560750 | 0.217476 | 0.140267 | 2(Loss) | true |

----
### Twitter Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/9286496f65efe7fd9347e0672ea3b59f9287cc3c/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 26257.8 | 0.210564 | 1710.36ms | 466906 | 640 | 815995 | 16957.8 | 0.0300375 | 0.0941344 | 1(Win) | true |
| simdjson (stage-1) | 19153.3 | 0.0897061 | 2336.62ms | 466906 | 4890 | 2.12678e+06 | 23248 | 0.13148 | 0.129109 | 2(Loss) | true |

----
### Twitter Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/9286496f65efe7fd9347e0672ea3b59f9287cc3c/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 24225.9 | 0.112878 | 2493.15ms | 631514 | 2560 | 2.01586e+06 | 24860.1 | 0.45175 | 0.102079 | 1(Win) | true |
| simdjson (stage-1) | 19111.7 | 0.325655 | 3192.21ms | 631514 | 160 | 1.685e+06 | 31512.5 | 0.52005 | 0.129433 | 2(Loss) | true |

----
### Update Center Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/9286496f65efe7fd9347e0672ea3b59f9287cc3c/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 27355 | 0.538306 | 1892.76ms | 532959 | 160 | 1.60064e+06 | 18580.5 | 0.0816036 | 0.0903853 | 1(Win) | true |
| simdjson (stage-1) | 19589.1 | 0.189617 | 2577.9ms | 532959 | 640 | 1.54915e+06 | 25946.5 | 0.112893 | 0.126255 | 2(Loss) | true |

----
### Update Center Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/9286496f65efe7fd9347e0672ea3b59f9287cc3c/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 25424.7 | 0.245368 | 2772ms | 704785 | 640 | 2.69287e+06 | 26436.3 | 0.384949 | 0.0972808 | 1(Win) | true |
| simdjson (stage-1) | 18910.6 | 0.37768 | 3530.58ms | 704785 | 4890 | 8.81172e+07 | 35542.8 | 0.440597 | 0.130818 | 2(Loss) | true |
