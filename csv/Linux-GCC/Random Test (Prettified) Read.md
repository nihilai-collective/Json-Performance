
----
### Random Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1851.99 | 0.0444646 | 9779.58ms | 728486 | 640 | 1.78063e+07 | 375131 | 0.00146239 | 2.72605 | 13.1856 | 2.36689 | 0.00594073 | 0.0394243 | 6.90859e-06 | 1(Win) | true |
| simdjson (ondemand) | 1553.87 | 0.0692331 | 5782ms | 728486 | 640 | 6.13227e+07 | 447102 | 0.0396539 | 3.2412 | 13.8185 | 2.48495 | 0.00754212 | 0.0513938 | 6.73057e-06 | 2(Loss) | true |
