
----
### CitmCatalog Small Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1307.4 | 0.0894609 | 1437.54ms | 9739 | 80 | 3231.26 | 7104.07 | 0.00774263 | 3.96373 | 16.8167 | 3.3601 | 0.00326009 | 3.20875e-05 | 6.4175e-06 | 1(Win) | true |
| simdjson (ondemand) | 847.027 | 0.0285828 | 1827.22ms | 9739 | 2560 | 25146.9 | 10965.2 | 0.205356 | 6.07524 | 28.6688 | 5.74659 | 0.00847334 | 0.000105127 | 6.82661e-05 | 2(Loss) | true |
