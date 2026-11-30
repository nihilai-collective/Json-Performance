
----
### Discord Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 4134.55 | 0.0712657 | 3051ms | 83958 | 4890 | 931403 | 19365.7 | 0.0511872 | 1.20214 | 6.11246 | 1.20395 | 0.00130491 | 1.32163e-05 | 6.33533e-06 | 1(Win) | true |
| Jsonifier (two-stage) | 3204.12 | 0.0936182 | 3610.96ms | 83958 | 2560 | 1.40109e+06 | 24989.3 | 0.315482 | 1.55133 | 7.86066 | 1.2615 | 0.00187939 | 2.98419e-05 | 1.9997e-05 | 2(Loss) | true |
| Glaze | 2814.02 | 0.306715 | 3958.87ms | 83958 | 320 | 2.43719e+06 | 28453.4 | 0.0678982 | 1.77851 | 8.98289 | 1.80091 | 0.00493375 | 2.30398e-05 | 1.31018e-05 | 3(Loss) | true |
| simdjson (ondemand) | 1594.17 | 0.187996 | 6198.04ms | 83958 | 320 | 2.85299e+06 | 50225.9 | 0.00929465 | 3.13218 | 13.8838 | 2.0848 | 0.00636278 | 2.11415e-05 | 9.30525e-06 | 4(Loss) | true |
