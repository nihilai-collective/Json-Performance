
----
### CitmCatalog Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Sparse%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 3128.02 | 0.0301185 | 8227.22ms | 500299 | 160 | 337681 | 152532 | 0.0124006 | 1.6457 | 9.40457 | 1.8073 | 0.00207196 | 7.15822e-06 | 5.87149e-06 | 1(Win) | true |
| simdjson (ondemand) | 2849.48 | 0.0964093 | 8903.64ms | 500299 | 30 | 781788 | 167442 | 0.00179163 | 1.77296 | 10.1908 | 1.73342 | 0.0023999 | 1.97215e-05 | 3.7311e-06 | 2(Loss) | true |
