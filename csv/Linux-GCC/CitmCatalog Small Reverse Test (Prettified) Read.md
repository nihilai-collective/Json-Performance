
----
### CitmCatalog Small Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1177.42 | 0.0529914 | 1193.37ms | 5839 | 160 | 1004.95 | 4729.41 | 0.475196 | 4.33298 | 17.1213 | 3.39699 | 0.00265349 | 2.46189e-05 | 4.28156e-06 | 1(Win) | true |
| simdjson (ondemand) | 769.962 | 0.102246 | 1439.34ms | 5839 | 320 | 17497.5 | 7232.18 | 0.0320513 | 6.59804 | 28.927 | 5.78884 | 0.00775229 | 1.9267e-05 | 0 | 2(Loss) | true |
