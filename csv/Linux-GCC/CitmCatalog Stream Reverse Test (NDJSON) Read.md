
----
### CitmCatalog Stream Reverse Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Stream%20Reverse%20Test%20%28NDJSON%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Stream%20Reverse%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Stream%20Reverse%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 838.111 | 0.105044 | 8096.13ms | 4525120 | 30 | 8.77642e+08 | 5.14907e+06 | 0.0716727 | 6.04201 | 30.1805 | 6.04106 | 0.0147521 | 0.077283 | 0.0022084 | 1(Win) | true |
| simdjson (ondemand) | 616.853 | 0.0785009 | 5096.65ms | 4525120 | 30 | 9.04831e+08 | 6.99598e+06 | 0.24897 | 8.22756 | 41.2895 | 8.15761 | 0.0243488 | 0.0769999 | 0.00558911 | 2(Loss) | true |
