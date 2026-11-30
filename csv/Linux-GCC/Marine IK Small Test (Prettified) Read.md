
----
### Marine IK Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 2528.74 | 0.0435032 | 1415.13ms | 18245 | 2560 | 22938.3 | 6880.81 | 0.0466073 | 2.03901 | 8.11855 | 1.47668 | 0.00147951 | 2.141e-05 | 9.80577e-06 | 1(Win) | true |
| simdjson (reflection) | 2386 | 0.0464182 | 1459.09ms | 18245 | 2560 | 29333.5 | 7292.46 | 0.106124 | 2.15773 | 8.06879 | 1.38964 | 0.00140381 | 2.43003e-05 | 1.18183e-05 | 2(Loss) | true |
| Jsonifier | 2298.05 | 0.0577747 | 1485.84ms | 18245 | 640 | 12246.8 | 7571.54 | 0.180668 | 2.25192 | 8.20647 | 1.81146 | 0.00205347 | 1.29316e-05 | 5.82351e-06 | 3(Loss) | true |
| simdjson (ondemand) | 1940.78 | 0.0690325 | 1633.63ms | 18245 | 640 | 24514.5 | 8965.37 | 0.214724 | 2.66356 | 9.88731 | 1.81574 | 0.00201888 | 2.57776e-05 | 1.34455e-05 | 4(Loss) | true |
| Glaze | 1860.95 | 0.0447213 | 1670.24ms | 18245 | 2560 | 44759.9 | 9349.96 | 0.168704 | 2.77706 | 11.7867 | 2.31263 | 0.00371611 | 4.68664e-05 | 2.40434e-05 | 5(Loss) | true |
