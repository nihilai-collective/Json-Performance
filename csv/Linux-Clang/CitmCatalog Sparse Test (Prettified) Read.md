
----
### CitmCatalog Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 8820.99 | 0.0256961 | 6755.18ms | 1151920 | 2560 | 2.62171e+06 | 124539 | 0.147488 | 0.577226 | 2.81967 | 0.375346 | 0.000614401 | 0.00875573 | 3.26934e-06 | 1(Win) | true |
| simdjson (ondemand) | 8236.5 | 0.0170881 | 7213.15ms | 1151920 | 2560 | 1.3298e+06 | 133377 | 0.0496245 | 0.61455 | 3.07855 | 0.347202 | 0.00109365 | 0.0100745 | 1.64942e-06 | 2(Loss) | true |
