
----
### CitmCatalog Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 4938.36 | 0.085002 | 811.841ms | 5092 | 4890 | 3416.47 | 983.344 | 0.0370777 | 1.08111 | 4.64513 | 0.716025 | 0.00128021 | 1.73495e-05 | 1.64659e-06 | 1(Win) | true |
| simdjson (ondemand) | 4489.69 | 0.135051 | 820.925ms | 5092 | 160 | 341.396 | 1081.61 | 0.148146 | 1.18905 | 5.29595 | 0.663786 | 0.00140048 | 3.80499e-05 | 2.82306e-05 | 2(Loss) | true |
