# Json-Performance: Stage-1 Parsing
Just a bit of performance profiling of some JSON libraries (compiled and run on Linux 7.0.0-44-generic using the Clang 24.0.0 compiler).  

Latest results: (Nov 30, 2026)
#### Here are the commits we used:
----
| Jsonifier: [e7d0d31](https://github.com/nihilai-collective/Jsonifier/commit/e7d0d31)  
| simdjson: [6584ccc9c](https://github.com/simdjson/simdjson/commit/6584ccc9c)  

#### How We Benchmarked & What We Tested

| Library | Active Implementation |
| :--- | :--- |
| **Jsonifier (stage-1)** | `AVX2` |
| **simdjson (stage-1)** | `haswell` |

> Each library picks its own instruction-set implementation at build or run time, and these are the ones that produced the results below.

> **Sampling (Intel(R) Core(TM) i9-14900KF-AVX2):**  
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
*Generated with BenchmarkSuite commit: [23af44c](https://github.com/nihilai-collective/benchmarksuite/commit/23af44c)*

----
### Bool Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Bool%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Bool%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 1503.37 | 0.0494458 | 763.988ms | 905 | 640 | 51.5705 | 574.092 | 0.0622878 | 3.66201 | 12.926 | 2.93923 | 0.0013674 | 5.17956e-05 | 0 | 1(Win) | true |
| simdjson (stage-1) | 1084.58 | 0.0719244 | 805.869ms | 905 | 2560 | 838.62 | 795.768 | 0.559225 | 4.98227 | 23.9227 | 5.47182 | 0.0102974 | 0.000131215 | 5.95649e-05 | 2(Loss) | true |

----
### Double Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Double%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Double%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 2810.42 | 0.0670748 | 770.193ms | 1811 | 4890 | 830.85 | 614.537 | 0.161211 | 1.94983 | 9.46107 | 2.46935 | 0.000607286 | 6.19933e-05 | 1.49055e-05 | 1(Win) | true |
| simdjson (stage-1) | 1300.67 | 0.0933985 | 840.494ms | 1811 | 2560 | 3937.53 | 1327.86 | 0.0186837 | 4.07107 | 19.6405 | 4.73385 | 0.0007256 | 3.94723e-05 | 6.47087e-06 | 2(Loss) | true |

----
### Int64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Int64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Int64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 1903.33 | 0.0298657 | 773.696ms | 1313 | 2560 | 98.8297 | 657.887 | 0.108181 | 2.85747 | 10.7738 | 2.64737 | 0.00111089 | 6.57488e-05 | 4.76009e-06 | 1(Win) | true |
| simdjson (stage-1) | 1046.02 | 0.0454143 | 828.667ms | 1313 | 2560 | 756.618 | 1197.09 | 0.0257201 | 5.07741 | 23.1013 | 5.15918 | 0.00161159 | 4.61134e-05 | 7.43764e-06 | 2(Loss) | true |

----
### String Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/String%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/String%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 3716.71 | 0.143255 | 824.124ms | 4215 | 160 | 384.074 | 1081.53 | 0.327574 | 1.43585 | 7.30819 | 1.00261 | 0.00152728 | 2.81732e-05 | 1.4828e-06 | 1(Win) | true |
| simdjson (stage-1) | 3198.31 | 0.0965906 | 839.324ms | 4215 | 30 | 44.2126 | 1256.83 | 0.0397667 | 1.63098 | 8.30558 | 0.879004 | 0.0013444 | 1.58165e-05 | 0 | 2(Loss) | true |

----
### Uint64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Uint64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Uint64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 1829.88 | 0.0783544 | 770.098ms | 1213 | 320 | 78.5147 | 632.175 | 0.0711322 | 2.99286 | 11.1674 | 2.70074 | 0.00147104 | 5.92539e-05 | 2.57626e-06 | 1(Win) | true |
| simdjson (stage-1) | 971.908 | 0.056837 | 825.649ms | 1213 | 320 | 146.448 | 1190.24 | 0.0409748 | 5.47441 | 24.676 | 5.50206 | 0.00142982 | 9.27453e-05 | 2.57626e-06 | 2(Loss) | true |

----
### Apache Builds Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 16730.2 | 0.0408738 | 1258.72ms | 94653 | 80 | 389.088 | 5395.52 | 0.0700144 | 0.31017 | 1.75871 | 0.117756 | 2.12619e-05 | 2.3771e-06 | 5.28245e-07 | 1(Win) | true |
| simdjson (stage-1) | 13550.6 | 0.0556568 | 1382.49ms | 94653 | 30 | 412.392 | 6661.57 | 0.0115075 | 0.382674 | 1.81521 | 0.0772083 | 4.47248e-05 | 1.65517e-05 | 1.09171e-05 | 2(Loss) | true |

----
### Apache Builds Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 16272 | 0.037656 | 1449.88ms | 124597 | 4890 | 36975.1 | 7302.41 | 0.0366744 | 0.316839 | 1.74552 | 0.103694 | 2.32373e-05 | 1.1965e-06 | 1.19814e-07 | 1(Win) | true |
| simdjson (stage-1) | 14725.6 | 0.0129838 | 1526.33ms | 124597 | 160 | 175.628 | 8069.29 | 0.020762 | 0.351633 | 1.64961 | 0.0692794 | 2.41779e-05 | 1.20388e-06 | 0 | 2(Loss) | true |

----
### Canada Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 13690.2 | 0.0424623 | 8431.73ms | 2251027 | 320 | 1.41874e+06 | 156809 | 0.0509077 | 0.369318 | 1.74254 | 0.110614 | 0.00193974 | 0.024804 | 2.47942e-06 | 1(Win) | true |
| simdjson (stage-1) | 11953.9 | 0.0719699 | 9571.09ms | 2251027 | 160 | 2.67277e+06 | 179585 | 0.00906175 | 0.42825 | 1.89627 | 0.0806455 | 0.00107882 | 0.0243467 | 1.09117e-06 | 2(Loss) | true |

----
### Canada Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 17844.1 | 0.0353287 | 7567.3ms | 5373214 | 1280 | 1.31748e+07 | 287170 | 0.24018 | 0.282562 | 1.42439 | 0.0692394 | 0.000943151 | 0.0195675 | 4.23396e-06 | 1(Win) | true |
| simdjson (stage-1) | 15264.6 | 0.0297098 | 8761.35ms | 5373214 | 640 | 6.36615e+06 | 335698 | 0.0750829 | 0.331739 | 1.41698 | 0.0578111 | 0.00094219 | 0.0196058 | 5.67078e-06 | 2(Loss) | true |

----
### CitmCatalog Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 10738.9 | 0.0178837 | 5181.76ms | 500299 | 4890 | 308721 | 44429.5 | 0.146165 | 0.473639 | 2.5935 | 0.189557 | 2.42783e-05 | 4.39451e-06 | 3.6048e-06 | 1(Win) | true |
| simdjson (stage-1) | 9386.08 | 0.035462 | 5808.49ms | 500299 | 1280 | 415938 | 50833 | 0.0533864 | 0.540702 | 2.57783 | 0.112559 | 1.88856e-05 | 1.15087e-05 | 3.65406e-07 | 2(Loss) | true |

----
### CitmCatalog Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 15195.2 | 0.0254887 | 7988.27ms | 1151920 | 1280 | 434647 | 72296.2 | 0.0410265 | 0.33289 | 1.86187 | 0.113597 | 0.000246586 | 0.00352841 | 3.72137e-06 | 1(Win) | true |
| simdjson (stage-1) | 13835.3 | 0.0192682 | 8756.34ms | 1151920 | 2560 | 599230 | 79402.6 | 0.0146432 | 0.367126 | 1.738 | 0.0731284 | 0.000109455 | 0.00558837 | 1.63993e-06 | 2(Loss) | true |

----
### Discord Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 11505.2 | 0.0437483 | 1187.63ms | 56369 | 4890 | 20432.5 | 4672.46 | 0.0693423 | 0.448656 | 2.37219 | 0.170856 | 3.60283e-05 | 3.27959e-06 | 1.09924e-06 | 1(Win) | true |
| simdjson (stage-1) | 10348.5 | 0.0361325 | 1235.16ms | 56369 | 40 | 140.922 | 5194.73 | 0.00529355 | 0.501684 | 2.3721 | 0.103674 | 9.66843e-05 | 2.21753e-06 | 4.43506e-07 | 2(Loss) | true |

----
### Discord Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 13656.1 | 0.0554076 | 1303.42ms | 83958 | 2560 | 27017.9 | 5863.23 | 0.41243 | 0.376801 | 2.09171 | 0.133853 | 2.4724e-05 | 1.93549e-06 | 3.67557e-07 | 1(Win) | true |
| simdjson (stage-1) | 12565.9 | 0.0271715 | 1354.75ms | 83958 | 4890 | 14658 | 6371.9 | 0.250447 | 0.410385 | 1.9729 | 0.084852 | 2.39798e-05 | 1.61976e-06 | 7.79433e-08 | 2(Loss) | true |

----
### Github Events Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 17644.8 | 0.0620674 | 1008.83ms | 53331 | 640 | 2048.48 | 2882.45 | 0.0190304 | 0.295991 | 1.538 | 0.0984231 | 3.8029e-05 | 2.02157e-06 | 1.46491e-07 | 1(Win) | true |
| simdjson (stage-1) | 15349.2 | 0.0339221 | 1058.41ms | 53331 | 4890 | 6178.21 | 3313.56 | 0.0289301 | 0.337893 | 1.56376 | 0.066303 | 3.35943e-05 | 2.7877e-06 | 4.4097e-07 | 2(Loss) | true |

----
### Github Events Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 17559.6 | 0.023299 | 1071.58ms | 65103 | 320 | 217.17 | 3535.8 | 0.073303 | 0.296713 | 1.60275 | 0.0909328 | 3.15366e-05 | 2.44804e-06 | 1.44003e-07 | 1(Win) | true |
| simdjson (stage-1) | 16104.4 | 0.0198947 | 1101.26ms | 65103 | 80 | 47.0627 | 3855.28 | 0.00778094 | 0.323293 | 1.50234 | 0.0631154 | 4.64648e-05 | 2.49604e-06 | 0 | 2(Loss) | true |

----
### Google Maps Response Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 10384.7 | 0.0672309 | 820.313ms | 11812 | 640 | 340.389 | 1084.75 | 0.138808 | 0.513992 | 2.58813 | 0.1915 | 0.000125005 | 9.25965e-06 | 2.7779e-06 | 1(Win) | true |
| simdjson (stage-1) | 9508.15 | 0.0168156 | 828.934ms | 11812 | 640 | 25.4014 | 1184.75 | 0.0135822 | 0.560365 | 2.59042 | 0.11683 | 8.46597e-05 | 3.83614e-06 | 2.64561e-07 | 2(Loss) | true |

----
### Google Maps Response Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 15023.5 | 0.0240661 | 875.511ms | 25388 | 1280 | 192.549 | 1611.61 | 0.0482109 | 0.351436 | 1.90941 | 0.118914 | 4.74818e-05 | 4.67741e-06 | 5.23131e-07 | 1(Win) | true |
| simdjson (stage-1) | 13762.9 | 0.0183387 | 888.938ms | 25388 | 320 | 33.3062 | 1759.22 | 0.00106583 | 0.38297 | 1.77726 | 0.0767686 | 7.87774e-05 | 6.76993e-06 | 1.2309e-07 | 2(Loss) | true |

----
### Instruments Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 11235.9 | 0.0808244 | 1649.49ms | 108313 | 640 | 35335.5 | 9193.34 | 0.0355343 | 0.459359 | 2.47339 | 0.179369 | 2.00518e-05 | 4.09692e-06 | 2.69762e-06 | 1(Win) | true |
| simdjson (stage-1) | 9918.31 | 0.0263436 | 1758.29ms | 108313 | 2560 | 19269.7 | 10414.6 | 0.273157 | 0.515303 | 2.45756 | 0.108907 | 3.15672e-05 | 1.58323e-06 | 2.01961e-07 | 2(Loss) | true |

----
### Instruments Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 14147.1 | 0.0493792 | 1963.51ms | 183677 | 1280 | 47849.1 | 12381.9 | 0.119859 | 0.362882 | 2.0355 | 0.128737 | 4.10835e-05 | 1.67158e-06 | 8.50678e-07 | 1(Win) | true |
| simdjson (stage-1) | 12767.8 | 0.022941 | 2089.38ms | 183677 | 4890 | 48440.8 | 13719.5 | 0.068784 | 0.400136 | 1.9277 | 0.0823512 | 2.80044e-05 | 1.25253e-06 | 4.46458e-07 | 2(Loss) | true |

----
### Marine IK Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 7434.53 | 0.0604952 | 6250.98ms | 1834197 | 1280 | 2.5932e+07 | 235284 | 0.0482811 | 0.686499 | 3.00091 | 0.221873 | 0.00644135 | 0.037716 | 2.92959e-06 | 1(Win) | true |
| simdjson (stage-1) | 6934.69 | 0.0312739 | 6662.82ms | 1834197 | 1280 | 7.96546e+06 | 252243 | 0.0445252 | 0.734169 | 3.08886 | 0.152979 | 0.00438799 | 0.0376566 | 2.13522e-06 | 2(Loss) | true |

----
### Marine IK Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 13700.5 | 0.112359 | 6634.62ms | 7351818 | 160 | 5.28997e+07 | 511751 | 0.0402567 | 0.368861 | 1.60714 | 0.0869614 | 0.00231959 | 0.0211681 | 0.000145966 | 1(Win) | true |
| simdjson (stage-1) | 13385.9 | 0.209872 | 6731.54ms | 7351818 | 40 | 4.83355e+07 | 523780 | 0.0147019 | 0.380677 | 1.58986 | 0.0660413 | 0.00128375 | 0.0211917 | 0.000121586 | 2(Loss) | true |

----
### Random Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 13079.5 | 0.0586686 | 4051.41ms | 461466 | 30 | 11690.5 | 33647.3 | 0.0665287 | 0.387144 | 2.10669 | 0.147573 | 0.000160503 | 3.0916e-05 | 2.98325e-05 | 1(Win) | true |
| simdjson (stage-1) | 11437.9 | 0.0306838 | 4557.15ms | 461466 | 1280 | 178409 | 38476.3 | 0.0457085 | 0.443554 | 2.14087 | 0.0920285 | 2.35273e-05 | 2.27417e-05 | 3.13708e-06 | 2(Loss) | true |

----
### Random Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 15413.1 | 0.0362215 | 5238.93ms | 728486 | 640 | 170598 | 45074.5 | 0.0157785 | 0.328726 | 1.87508 | 0.114693 | 4.12242e-05 | 8.32205e-07 | 1.82313e-07 | 1(Win) | true |
| simdjson (stage-1) | 13609.6 | 0.05742 | 5797.5ms | 728486 | 320 | 274932 | 51047.5 | 0.0167335 | 0.372973 | 1.7744 | 0.0748855 | 6.91846e-05 | 7.80729e-06 | 4.85596e-06 | 2(Loss) | true |

----
### Twitter Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 15756.5 | 0.0347574 | 3560.08ms | 466906 | 4890 | 471783 | 28259.9 | 0.0284246 | 0.320254 | 1.71062 | 0.11295 | 1.3829e-05 | 1.01263e-06 | 6.21942e-07 | 1(Win) | true |
| simdjson (stage-1) | 13949.4 | 0.0870423 | 3950.14ms | 466906 | 40 | 30879.2 | 31920.7 | 0.0202365 | 0.369487 | 1.74384 | 0.0739314 | 2.46302e-05 | 5.88984e-07 | 3.21264e-07 | 2(Loss) | true |

----
### Twitter Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 16854.3 | 0.0470094 | 4312.25ms | 631514 | 320 | 90295.1 | 35733.3 | 0.0153632 | 0.30011 | 1.69236 | 0.0983938 | 2.61227e-05 | 3.21648e-07 | 6.9278e-08 | 1(Win) | true |
| simdjson (stage-1) | 15165.5 | 0.0330303 | 4708.5ms | 631514 | 2560 | 440468 | 39712.3 | 0.00500303 | 0.336698 | 1.59421 | 0.0666637 | 2.43964e-05 | 3.17998e-06 | 6.7113e-07 | 2(Loss) | true |
