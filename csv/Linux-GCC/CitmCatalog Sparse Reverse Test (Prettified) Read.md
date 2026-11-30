
----
### CitmCatalog Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Sparse%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 5782.26 | 0.0473771 | 5048.15ms | 1151920 | 1280 | 1.03704e+07 | 189987 | 0.105231 | 0.87537 | 4.79755 | 0.812958 | 0.0012342 | 0.00540796 | 1.4115e-05 | 1(Win) | true |
| simdjson (ondemand) | 5371.13 | 0.0574569 | 5415.81ms | 1151920 | 640 | 8.83849e+06 | 204530 | 0.111377 | 0.940871 | 5.18928 | 0.785741 | 0.00163234 | 0.00784251 | 1.18606e-05 | 2(Loss) | true |
