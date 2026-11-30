
----
### CitmCatalog Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1490.61 | 0.123486 | 1084.11ms | 5092 | 80 | 1294.72 | 3257.8 | 0.00230211 | 3.50185 | 14.584 | 2.67968 | 0.00147535 | 3.19128e-05 | 4.90966e-06 | 1(Win) | true |
| simdjson (ondemand) | 1266.27 | 0.0427972 | 1146.87ms | 5092 | 2560 | 6895.94 | 3834.96 | 0.0199989 | 4.10983 | 16.2473 | 2.76213 | 0.00331387 | 7.43354e-05 | 3.52115e-05 | 2(Loss) | true |
