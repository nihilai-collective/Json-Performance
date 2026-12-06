
----
### Canada Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 793.313 | 0.0485943 | 1277.94ms | 4630 | 2560 | 18727.7 | 5565.92 | 0.346224 | 6.51067 | 28.1303 | 5.57647 | 0.00327948 | 0.000103435 | 3.79657e-05 | 1(Win) | true |
| simdjson (ondemand) | 786.55 | 0.0414857 | 1283.86ms | 4630 | 2560 | 13885 | 5613.77 | 0.150582 | 6.57101 | 31.3659 | 5.68704 | 0.00238948 | 8.12466e-05 | 2.13452e-05 | 2(Loss) | true |
