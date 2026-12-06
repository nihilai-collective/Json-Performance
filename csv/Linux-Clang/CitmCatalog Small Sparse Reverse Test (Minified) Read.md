
----
### CitmCatalog Small Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Sparse%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 3059.7 | 0.0981465 | 815.392ms | 3223 | 2560 | 2488.58 | 1004.57 | 0.0650895 | 1.74265 | 7.51629 | 1.35061 | 0.0024847 | 3.36934e-05 | 5.21157e-06 | 1(Win) | true |
| simdjson (ondemand) | 2960.37 | 0.083207 | 815.108ms | 3223 | 2560 | 1910.69 | 1038.28 | 0.0110597 | 1.80693 | 8.18554 | 1.24542 | 0.00174733 | 3.47842e-05 | 6.90835e-06 | 2(Loss) | true |
