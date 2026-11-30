
----
### CitmCatalog Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 9140.04 | 0.0388792 | 6566.74ms | 1151920 | 2560 | 5.59015e+06 | 120192 | 0.148552 | 0.557928 | 2.86127 | 0.358353 | 0.000750668 | 0.00521814 | 1.3234e-05 | 1(Win) | true |
| simdjson (ondemand) | 8284.44 | 0.130126 | 7231.02ms | 1151920 | 320 | 9.52784e+06 | 132605 | 0.107316 | 0.608374 | 3.21264 | 0.348664 | 0.0010276 | 0.00755945 | 7.68554e-06 | 2(Loss) | true |
