
----
### Google Maps Response Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 3787.8 | 0.161853 | 958.412ms | 9378 | 40 | 584.182 | 2361.15 | 0.164198 | 1.38309 | 6.47025 | 1.14257 | 0.0017781 | 3.73214e-05 | 3.19898e-05 | 1(Win) | true |
| simdjson (reflection) | 3018.39 | 0.102008 | 1016.89ms | 9378 | 2560 | 23387.2 | 2963.03 | 0.139364 | 1.72109 | 6.89402 | 1.02368 | 0.000879677 | 1.32458e-05 | 2.4992e-06 | 2(Loss) | true |
| Jsonifier (two-stage) | 2983.34 | 0.0639901 | 1021.61ms | 9378 | 2560 | 9420.63 | 2997.83 | 0.292155 | 1.73209 | 7.93026 | 1.23747 | 0.00203123 | 3.54886e-05 | 1.52868e-05 | 3(Loss) | true |
| Glaze | 2428.88 | 0.124006 | 1092.96ms | 9378 | 640 | 13343.7 | 3682.18 | 0.0687385 | 2.13931 | 9.47121 | 1.81009 | 0.00349771 | 3.7488e-05 | 1.84941e-05 | 4(Loss) | true |
| simdjson (ondemand) | 2374.73 | 0.0584089 | 1099.92ms | 9378 | 160 | 774.228 | 3766.13 | 0.0416715 | 2.19293 | 8.80753 | 1.46556 | 0.00111431 | 2.1993e-05 | 2.66581e-06 | 5(Loss) | true |
