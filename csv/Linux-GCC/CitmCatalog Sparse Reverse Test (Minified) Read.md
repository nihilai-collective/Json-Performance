
----
### CitmCatalog Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Sparse%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 3051.76 | 0.0405547 | 8436.76ms | 500299 | 1280 | 5.1458e+06 | 156344 | 0.0242166 | 1.65763 | 9.39666 | 1.80775 | 0.00188652 | 1.69898e-05 | 1.35544e-05 | 1(Win) | true |
| simdjson (ondemand) | 2825.39 | 0.0319175 | 9043.5ms | 500299 | 1280 | 3.71851e+06 | 168869 | 0.0703178 | 1.79074 | 10.1906 | 1.73308 | 0.00241654 | 3.35877e-05 | 2.08407e-05 | 2(Loss) | true |
