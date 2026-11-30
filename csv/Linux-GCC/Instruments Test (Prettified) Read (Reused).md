
----
### Instruments Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 4097.26 | 0.0463407 | 5215.66ms | 183677 | 640 | 251204 | 42752.5 | 0.113687 | 1.22485 | 5.74405 | 1.09633 | 0.0015564 | 5.33375e-06 | 2.98588e-06 | 1(Win) | true |
| Jsonifier (two-stage) | 3418.42 | 0.0229382 | 6038.69ms | 183677 | 2560 | 353685 | 51242.4 | 0.144396 | 1.47523 | 6.90672 | 1.11204 | 0.00163791 | 1.49443e-05 | 8.34303e-06 | 2(Loss) | true |
| simdjson (reflection) | 2810.32 | 0.0244019 | 7166.36ms | 183677 | 2560 | 592221 | 62330.2 | 0.0573642 | 1.78014 | 7.95254 | 1.07578 | 0.00111344 | 2.46505e-05 | 1.88234e-05 | 3(Loss) | true |
| Glaze | 2763.68 | 0.0213142 | 7248.21ms | 183677 | 4890 | 892450 | 63382.2 | 0.169648 | 1.80663 | 8.34955 | 1.61983 | 0.00292601 | 8.70092e-06 | 4.55699e-06 | 4(Loss) | true |
| simdjson (ondemand) | 2505.99 | 0.116093 | 7919.89ms | 183677 | 640 | 4.21449e+06 | 69899.8 | 0.0520876 | 1.97582 | 8.86576 | 1.41137 | 0.00162445 | 1.68775e-05 | 1.15862e-05 | 5(Loss) | true |
