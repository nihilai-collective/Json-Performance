# Json-Performance: Stage-1 Parsing, stage-1-opt vs simdjson-opt (AVX512, Intel)
Just a bit of performance profiling of some JSON libraries (compiled and run on Linux 7.0.0-1021-aws using the GCC 16.2.0 compiler).  

Latest results: (Jan 02, 2027)
#### Here are the commits we used:
----
| Jsonifier: [801b468](https://github.com/nihilai-collective/Jsonifier/commit/801b468)  
| simdjson: [94398f45](https://github.com/nihilai-collective/simdjson/commit/94398f45)  

#### How We Benchmarked & What We Tested

| Library | Active Implementation |
| :--- | :--- |
| **Jsonifier (stage-1)** | `AVX512` |
| **simdjson (stage-1)** | `icelake` |

> Each library picks its own instruction-set implementation at build or run time, and these are the ones that produced the results below.

> **Sampling (Intel(R) Xeon(R) 6975P-C-AVX512):**  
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
*Generated with BenchmarkSuite commit: [55f39cf](https://github.com/nihilai-collective/benchmarksuite/commit/55f39cf)*

----
### Bool Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Bool%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Bool%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 876.204 | 519961 | 0.103285 | 0.052745 | 1.84585e+08 | 4.12793 | 12.8617 | 2.62808 | 0.0520844 | 640 | 8032.99ms | 477723 |
| simdjson (stage-1) | 2(Loss) | true | 539.412 | 844609 | 0.099464 | 0.0654852 | 2.25836e+08 | 6.67445 | 29.0274 | 5.74517 | 0.0500287 | 320 | 6044.88ms | 477723 |

----
### Double Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Double%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Double%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 1041.32 | 1.30697e+06 | 0.143492 | 0.0621171 | 5.62744e+08 | 3.45734 | 8.96224 | 2.21025 | 0.0703361 | 160 | 8937.24ms | 1427089 |
| simdjson (stage-1) | 2(Loss) | true | 576.971 | 2.35883e+06 | 0.421761 | 0.0808516 | 7.91804e+09 | 6.28413 | 19.0962 | 4.19549 | 0.0956999 | 80 | 7673.59ms | 1427089 |

----
### Int64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Int64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Int64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 682.889 | 700566 | 0.125302 | 0.223893 | 2.46584e+08 | 5.25963 | 12.5822 | 2.59813 | 0.109191 | 320 | 5136.49ms | 501648 |
| simdjson (stage-1) | 2(Loss) | true | 372.03 | 1.28594e+06 | 0.277835 | 0.104521 | 5.10596e+08 | 9.68945 | 37.6931 | 7.18222 | 0.114502 | 40 | 8878.98ms | 501648 |

----
### String Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/String%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/String%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 5045.37 | 1.15814e+06 | 0.127489 | 0.0299108 | 1.74406e+08 | 0.712235 | 2.46337 | 0.232616 | 0.00301314 | 80 | 7982.59ms | 6127099 |
| simdjson (stage-1) | 2(Loss) | true | 4515.29 | 1.29411e+06 | 0.196363 | 0.0346432 | 2.58296e+08 | 0.804217 | 3.18324 | 0.334715 | 0.0034412 | 40 | 8864.47ms | 6127099 |

----
### Uint64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Uint64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Uint64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 675.729 | 708448 | 0.104472 | 0.0281033 | 1.75294e+08 | 5.32122 | 12.5786 | 2.59774 | 0.109027 | 320 | 5205.87ms | 501973 |
| simdjson (stage-1) | 2(Loss) | true | 374.752 | 1.27743e+06 | 0.289628 | 0.0366339 | 4.10654e+08 | 9.65087 | 37.6756 | 7.17938 | 0.114368 | 30 | 8761.15ms | 501973 |

----
### Apache Builds Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 20534.5 | 4395.92 | 0.307144 | 0.0259737 | 891444 | 0.18374 | 0.747383 | 0.0318427 | 6.36703e-05 | 4890 | 9112.1ms | 94653 |
| simdjson (stage-1) | 2(Loss) | true | 15607 | 5783.82 | 0.327813 | 0.169616 | 920282 | 0.24105 | 0.980867 | 0.0552968 | 0.000137657 | 2560 | 9184.07ms | 94653 |

----
### Apache Builds Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 17847.2 | 6657.91 | 0.205011 | 0.401434 | 911046 | 0.209364 | 0.824257 | 0.0316862 | 4.8495e-05 | 4890 | 9339.47ms | 124597 |
| simdjson (stage-1) | 2(Loss) | true | 14455.6 | 8219.97 | 0.232235 | 0.23041 | 932905 | 0.257534 | 0.979558 | 0.0551137 | 0.000120445 | 2560 | 9498.06ms | 124597 |

----
### Canada Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 17100.8 | 125535 | 0.206344 | 0.102174 | 4.29433e+07 | 0.213386 | 0.74236 | 0.0312751 | 3.75662e-06 | 640 | 5990.64ms | 2251027 |
| simdjson (stage-1) | 2(Loss) | true | 13832 | 155202 | 0.159953 | 0.0974096 | 7.88835e+07 | 0.263066 | 0.976792 | 0.0547213 | 3.88469e-06 | 1280 | 6735.94ms | 2251027 |

----
### Canada Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 17155.4 | 298698 | 0.205839 | 0.0671592 | 1.20968e+08 | 0.210275 | 0.820383 | 0.0312603 | 1.52144e-06 | 320 | 5197.57ms | 5373214 |
| simdjson (stage-1) | 2(Loss) | true | 13853.7 | 369887 | 0.173612 | 0.250099 | 1.31962e+08 | 0.259611 | 0.976657 | 0.0547016 | 1.82619e-06 | 320 | 6075.18ms | 5373214 |

----
### CitmCatalog Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 18589.1 | 25666.8 | 0.103242 | 0.243594 | 1.79762e+06 | 0.199327 | 0.83227 | 0.0415672 | 3.08847e-05 | 2560 | 5722.52ms | 500299 |
| simdjson (stage-1) | 2(Loss) | true | 13101.5 | 36417.4 | 0.173318 | 0.131341 | 1.01988e+07 | 0.28016 | 1.03871 | 0.0650352 | 0.000289818 | 2560 | 6326.25ms | 500299 |

----
### CitmCatalog Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 18429.2 | 59609.6 | 0.110627 | 0.189962 | 1.11326e+07 | 0.198971 | 0.820666 | 0.0312974 | 6.34742e-06 | 2560 | 7860.43ms | 1151920 |
| simdjson (stage-1) | 2(Loss) | true | 14906.7 | 73695.4 | 0.138164 | 0.0386027 | 1.32704e+07 | 0.24625 | 0.976985 | 0.0547521 | 7.21011e-06 | 1280 | 8609.88ms | 1151920 |

----
### Discord Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 19125.6 | 2810.78 | 0.126912 | 0.158273 | 508.999 | 0.203591 | 0.801877 | 0.0367046 | 8.87012e-05 | 40 | 8934.58ms | 56369 |
| simdjson (stage-1) | 2(Loss) | true | 13816.8 | 3890.73 | 0.0762844 | 0.0769667 | 2818.93 | 0.277361 | 1.01863 | 0.0597137 | 0.000161769 | 320 | 9024.62ms | 56369 |

----
### Discord Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 19130 | 4185.5 | 0.163312 | 0.0429871 | 3737.85 | 0.200223 | 0.83437 | 0.0319326 | 8.4715e-05 | 80 | 9014.47ms | 83958 |
| simdjson (stage-1) | 2(Loss) | true | 15928.3 | 5026.82 | 0.101253 | 0.113429 | 1036.25 | 0.239499 | 0.985493 | 0.0550871 | 0.000143822 | 40 | 9170.87ms | 83958 |

----
### Github Events Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 19064.5 | 2667.81 | 0.363218 | 0.901918 | 459148 | 0.202405 | 0.766084 | 0.0327204 | 9.99545e-05 | 4890 | 8898.1ms | 53331 |
| simdjson (stage-1) | 2(Loss) | true | 14196.8 | 3582.53 | 0.335012 | 0.0254051 | 704387 | 0.267724 | 0.964149 | 0.0524649 | 0.000209714 | 4890 | 9004.98ms | 53331 |

----
### Github Events Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 18448.9 | 3365.36 | 0.496696 | 0.212247 | 715294 | 0.207183 | 0.837749 | 0.0321491 | 0.000138614 | 2560 | 8967.28ms | 65103 |
| simdjson (stage-1) | 2(Loss) | true | 15699.2 | 3954.8 | 0.151461 | 0.315377 | 1435.19 | 0.244433 | 0.964472 | 0.0525475 | 0.000286085 | 40 | 9059.33ms | 65103 |

----
### Google Maps Response Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 15844.5 | 710.96 | 1.02705 | 0.0212126 | 68246.8 | 0.276282 | 0.856248 | 0.0453776 | 0.000424555 | 1280 | 8665.3ms | 11812 |
| simdjson (stage-1) | 2(Loss) | true | 12503.4 | 900.942 | 0.705405 | 0.600814 | 103398 | 0.338235 | 1.07518 | 0.0704369 | 0.000594139 | 2560 | 8714.16ms | 11812 |

----
### Google Maps Response Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 17160.3 | 1410.92 | 0.105463 | 0.0620545 | 177.134 | 0.236708 | 0.834725 | 0.0334016 | 0.000236332 | 80 | 8738.23ms | 25388 |
| simdjson (stage-1) | 2(Loss) | true | 13932.1 | 1737.85 | 0.172117 | 0.295295 | 357.874 | 0.28633 | 0.995904 | 0.0576256 | 0.00031511 | 40 | 8765.14ms | 25388 |

----
### Instruments Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 20034.9 | 5155.77 | 0.102685 | 0.0396153 | 1121.15 | 0.190489 | 0.803218 | 0.0383426 | 4.63933e-05 | 40 | 9150.4ms | 108313 |
| simdjson (stage-1) | 2(Loss) | true | 14873.2 | 6945.06 | 0.217714 | 0.122295 | 1.11798e+06 | 0.251358 | 1.02071 | 0.0619594 | 0.000136734 | 4890 | 9311.57ms | 108313 |

----
### Instruments Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 18639.7 | 9397.6 | 0.184252 | 0.0127759 | 767539 | 0.200912 | 0.822379 | 0.0315609 | 3.29212e-05 | 2560 | 9553.81ms | 183677 |
| simdjson (stage-1) | 2(Loss) | true | 14894.6 | 11760.5 | 0.166189 | 0.17193 | 977903 | 0.24994 | 0.978876 | 0.055075 | 4.39333e-05 | 2560 | 5007.65ms | 183677 |

----
### Marine IK Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) STATISTICAL TIE | 1(Tie) | true | 11389.8 | 153578 | 0.118753 | 0.0588724 | 4.25754e+07 | 0.319487 | 0.845701 | 0.0433111 | 0.00011595 | 1280 | 6725.11ms | 1834197 |
| simdjson (stage-1) STATISTICAL TIE | 1(Tie) | true | 11368.5 | 153866 | 0.15584 | 0.0567185 | 7.35964e+07 | 0.319932 | 1.04899 | 0.0667486 | 0.000163791 | 1280 | 6687.27ms | 1834197 |

----
### Marine IK Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 16983.5 | 412826 | 0.108486 | 0.085062 | 1.2837e+08 | 0.214024 | 0.820366 | 0.0312576 | 1.31111e-06 | 640 | 6651.92ms | 7351818 |
| simdjson (stage-1) | 2(Loss) | true | 13932.8 | 503218 | 0.137514 | 0.106298 | 1.53234e+08 | 0.260678 | 0.976634 | 0.054698 | 1.41249e-06 | 320 | 7816.3ms | 7351818 |

----
### Mesh Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 19068.7 | 32536.9 | 0.287422 | 0.442013 | 2.7986e+06 | 0.193778 | 0.786719 | 0.0365986 | 1.90121e-05 | 320 | 6155.28ms | 650573 |
| simdjson (stage-1) | 2(Loss) | true | 14244 | 43557.7 | 0.240396 | 0.0820077 | 3.5086e+06 | 0.258985 | 1.00884 | 0.0600533 | 2.04916e-05 | 320 | 6710.37ms | 650573 |

----
### Mesh Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 18515.9 | 54913.8 | 0.113326 | 0.156771 | 9.91421e+06 | 0.19797 | 0.820796 | 0.0313132 | 7.71602e-06 | 2560 | 7613.8ms | 1066167 |
| simdjson (stage-1) | 2(Loss) | true | 14901.9 | 68231.4 | 0.15382 | 0.0329823 | 1.40995e+07 | 0.244393 | 0.977086 | 0.0547692 | 8.89064e-06 | 1280 | 8322.72ms | 1066167 |

----
### Semantic Scholar Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 15750.7 | 520006 | 0.185445 | 0.0214551 | 1.48787e+08 | 0.228878 | 0.756322 | 0.0324651 | 0.00106875 | 160 | 7969.6ms | 8588350 |
| simdjson (stage-1) | 2(Loss) | true | 11832 | 692232 | 0.123233 | 0.00504598 | 2.32868e+08 | 0.304404 | 0.933436 | 0.0499326 | 0.00230519 | 320 | 5092.11ms | 8588350 |

----
### Semantic Scholar Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 16680.2 | 593346 | 0.242889 | 0.013255 | 1.66158e+08 | 0.215216 | 0.823314 | 0.0312634 | 9.5725e-05 | 80 | 8949.46ms | 10377903 |
| simdjson (stage-1) | 2(Loss) | true | 13264 | 746165 | 0.187894 | 0.0498781 | 1.57247e+08 | 0.27363 | 0.934839 | 0.0497603 | 0.00102837 | 80 | 5434.87ms | 10377903 |

----
### Twitter Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 19740.4 | 22556.5 | 0.124834 | 0.141977 | 2.0298e+06 | 0.186891 | 0.768228 | 0.032694 | 1.36679e-05 | 2560 | 5563.41ms | 466906 |
| simdjson (stage-1) | 2(Loss) | true | 15053.5 | 29579.5 | 0.216064 | 0.0485689 | 2.61413e+06 | 0.245001 | 0.968156 | 0.0527794 | 0.000127492 | 640 | 5987.34ms | 466906 |

----
### Twitter Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 18347.8 | 32824.5 | 0.0909107 | 0.0544219 | 2.27964e+06 | 0.201102 | 0.831424 | 0.0313422 | 1.61906e-05 | 2560 | 6101.27ms | 631514 |
| simdjson (stage-1) | 2(Loss) | true | 14867.6 | 40508.2 | 0.0803467 | 0.0158095 | 2.71182e+06 | 0.248353 | 0.964208 | 0.0522871 | 0.000247886 | 2560 | 6509.85ms | 631514 |

----
### Update Center Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 20200.8 | 25160.9 | 0.116008 | 0.183539 | 2.18106e+06 | 0.182828 | 0.745245 | 0.0315428 | 6.90741e-05 | 2560 | 5678.48ms | 532959 |
| simdjson (stage-1) | 2(Loss) | true | 14976.9 | 33936.8 | 0.128886 | 0.0939367 | 2.44886e+06 | 0.246179 | 0.963979 | 0.0533138 | 0.000187706 | 1280 | 6148.62ms | 532959 |

----
### Update Center Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (stage-1) | 1(Win) | true | 18482.7 | 36365.7 | 0.105232 | 0.165983 | 3.74902e+06 | 0.199679 | 0.821368 | 0.0313288 | 4.27851e-05 | 2560 | 6280.7ms | 704785 |
| simdjson (stage-1) | 2(Loss) | true | 14695 | 45739.2 | 0.116546 | 0.252401 | 3.63733e+06 | 0.25053 | 0.965729 | 0.053466 | 0.000280511 | 1280 | 6743.32ms | 704785 |
