
----
### CitmCatalog Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 5501.26 | 0.0240145 | 9440.85ms | 500299 | 2560 | 1.11051e+06 | 86729.7 | 0.0189003 | 0.929859 | 4.9471 | 0.762058 | 0.000937623 | 7.94681e-06 | 6.88416e-06 | 1(Win) | true |
| simdjson (ondemand) | 5111.99 | 0.0743734 | 5218.9ms | 500299 | 40 | 192742 | 93334 | 0.048271 | 1.00728 | 5.61405 | 0.720751 | 0.0010826 | 7.29564e-06 | 6.09635e-06 | 2(Loss) | true |
