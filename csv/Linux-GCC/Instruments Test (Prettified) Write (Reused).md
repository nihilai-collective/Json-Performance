
----
### Instruments Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 25544.3 | 0.0916224 | 1538.53ms | 213963 | 320 | 17141.3 | 7988.14 | 0.0294882 | 0.197601 | 0.629319 | 0.0753635 | 3.09633e-05 | 3.2862e-06 | 1.76724e-06 | 1(Win) | true |
| Glaze | 6291.51 | 0.059929 | 4004.97ms | 213963 | 4890 | 1.84736e+06 | 32432.8 | 0.254414 | 0.800378 | 3.56743 | 0.569169 | 0.000527166 | 5.61036e-06 | 3.21138e-06 | 2(Loss) | true |
| simdjson (reflection) | 454.978 | 0.236531 | 5792.49ms | 213963 | 640 | 7.20199e+08 | 448486 | 0.287647 | 10.998 | 41.5579 | 8.42301 | 0.0411715 | 0.212105 | 0.00084513 | 3(Loss) | true |
