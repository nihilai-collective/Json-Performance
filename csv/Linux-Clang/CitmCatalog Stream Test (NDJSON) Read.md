
----
### CitmCatalog Stream Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Stream%20Test%20%28NDJSON%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Stream%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Stream%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1479.14 | 0.0661897 | 9716.46ms | 4525120 | 80 | 2.98339e+08 | 2.91756e+06 | 0.0479325 | 3.41568 | 16.5433 | 2.8373 | 0.0101909 | 0.0772636 | 0.00169593 | 1(Win) | true |
| simdjson (ondemand) | 1356.24 | 0.155221 | 5075.98ms | 4525120 | 30 | 7.31831e+08 | 3.18196e+06 | 0.051756 | 3.72469 | 17.18 | 2.61054 | 0.0107319 | 0.0772628 | 0.000753564 | 2(Loss) | true |
