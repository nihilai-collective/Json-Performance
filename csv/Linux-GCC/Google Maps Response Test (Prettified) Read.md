
----
### Google Maps Response Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 4038.8 | 0.0661961 | 1337.43ms | 25388 | 80 | 1259.82 | 5994.82 | 0.0129295 | 1.26065 | 6.16549 | 1.07515 | 0.00251891 | 1.13242e-05 | 3.44651e-06 | 1(Win) | true |
| Jsonifier (two-stage) | 3193.69 | 0.062978 | 1495.47ms | 25388 | 640 | 14589.2 | 7581.17 | 0.0719605 | 1.57622 | 7.61803 | 1.17351 | 0.00319171 | 9.60099e-06 | 1.16935e-06 | 2(Loss) | true |
| simdjson (reflection) | 3084.49 | 0.0252866 | 1519.97ms | 25388 | 4890 | 19265.5 | 7849.57 | 0.0827904 | 1.62869 | 6.66494 | 0.978671 | 0.00199195 | 3.27272e-05 | 1.86069e-05 | 3(Loss) | true |
| simdjson (ondemand) | 2416.87 | 0.0339207 | 1744.65ms | 25388 | 1280 | 14780.5 | 10017.9 | 0.0422114 | 2.0994 | 8.73523 | 1.46606 | 0.00306983 | 5.72367e-05 | 3.67115e-05 | 4(Loss) | true |
| Glaze | 2389.37 | 0.0280062 | 1756.94ms | 25388 | 2560 | 20617.6 | 10133.2 | 0.0536124 | 2.11345 | 9.43542 | 1.8142 | 0.00599571 | 2.09868e-05 | 8.09314e-06 | 5(Loss) | true |
