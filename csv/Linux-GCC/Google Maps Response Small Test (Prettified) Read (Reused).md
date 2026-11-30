
----
### Google Maps Response Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 4233.04 | 0.0879435 | 958.549ms | 9378 | 160 | 552.387 | 2112.8 | 0.0153801 | 1.2406 | 5.92355 | 1.01557 | 0.00158949 | 2.59917e-05 | 1.4662e-05 | 1(Win) | true |
| simdjson (reflection) | 3321.71 | 0.0471342 | 1008.86ms | 9378 | 4890 | 7875.5 | 2692.45 | 0.0107885 | 1.56971 | 6.4228 | 0.912029 | 0.000780184 | 2.27657e-05 | 9.791e-06 | 2(Loss) | true |
| Jsonifier (two-stage) | 3281.32 | 0.0621346 | 1019.38ms | 9378 | 2560 | 7342.29 | 2725.6 | 0.0266067 | 1.58989 | 7.38249 | 1.11015 | 0.00205934 | 2.51586e-05 | 8.70555e-06 | 3(Loss) | true |
| Glaze | 2620.49 | 0.059151 | 1084.3ms | 9378 | 2560 | 10433.3 | 3412.93 | 0.190942 | 1.96908 | 8.81926 | 1.66112 | 0.00370119 | 1.68696e-05 | 5.78981e-06 | 4(Loss) | true |
| simdjson (ondemand) | 2601.98 | 0.123937 | 1087.87ms | 9378 | 320 | 5807.16 | 3437.21 | 0.0765195 | 2.00154 | 8.15494 | 1.3216 | 0.00140722 | 2.29926e-05 | 9.33035e-06 | 5(Loss) | true |
