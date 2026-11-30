
----
### CitmCatalog Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 6317.55 | 0.401122 | 783.927ms | 3223 | 2560 | 9750.25 | 486.532 | 0.218226 | 0.867125 | 2.69749 | 0.330127 | 0.000315603 | 5.26004e-05 | 1.38167e-05 | 1(Win) | true |
| Glaze | 2769.95 | 0.243884 | 848.255ms | 3223 | 2560 | 18749.3 | 1109.66 | 0.387099 | 1.88427 | 5.19392 | 0.774124 | 0.000361416 | 8.7627e-05 | 2.89666e-05 | 2(Loss) | true |
