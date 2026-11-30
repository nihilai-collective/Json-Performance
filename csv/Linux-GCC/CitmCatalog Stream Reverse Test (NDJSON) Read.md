
----
### CitmCatalog Stream Reverse Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Stream%20Reverse%20Test%20%28NDJSON%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Stream%20Reverse%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Stream%20Reverse%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 845.225 | 0.101598 | 8091.38ms | 4525120 | 40 | 1.07634e+09 | 5.10573e+06 | 0.521656 | 5.99777 | 30.1086 | 6.04116 | 0.0150756 | 0.0778879 | 0.00269327 | 1(Win) | true |
| simdjson (ondemand) | 611.201 | 0.0441989 | 5116.29ms | 4525120 | 40 | 3.89561e+08 | 7.06067e+06 | 0.125806 | 8.27438 | 41.2255 | 8.13556 | 0.026033 | 0.077669 | 0.00182792 | 2(Loss) | true |
