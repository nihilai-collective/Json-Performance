
----
### Github Events Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2835.87 | 0.0533751 | 3494.57ms | 65103 | 4890 | 667755 | 21893.5 | 0.098933 | 1.7772 | 5.81102 | 1.05452 | 0.00537017 | 4.24936e-05 | 2.78935e-05 | 1(Win) | true |
| Jsonifier (two-stage) | 2459.36 | 0.0302818 | 3726.04ms | 65103 | 2560 | 149611 | 25245.2 | 0.0800296 | 2.04369 | 7.7853 | 1.21279 | 0.000823869 | 2.27044e-05 | 1.26122e-05 | 2(Loss) | true |
| simdjson (reflection) | 2292.7 | 0.0319418 | 4036.85ms | 65103 | 4890 | 365877 | 27080.3 | 0.12078 | 2.20929 | 7.58298 | 1.20348 | 0.00684522 | 3.15404e-05 | 1.58e-05 | 3(Loss) | true |
| Glaze | 2033.52 | 0.137396 | 4381.07ms | 65103 | 1280 | 2.25249e+06 | 30531.8 | 0.120913 | 2.48233 | 8.99651 | 1.71669 | 0.0114189 | 1.54443e-05 | 6.76812e-06 | 4(Loss) | true |
| simdjson (ondemand) | 1992.24 | 0.060573 | 4405.59ms | 65103 | 640 | 228064 | 31164.5 | 0.158873 | 2.54881 | 7.77189 | 1.33699 | 0.00724755 | 2.64245e-05 | 1.32722e-05 | 5(Loss) | true |
