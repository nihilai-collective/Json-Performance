
----
### CitmCatalog Small Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Sparse%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 3120.68 | 0.0683224 | 872.649ms | 5092 | 2560 | 2893.64 | 1556.1 | 0.172779 | 1.68881 | 7.92164 | 1.41457 | 0.00211975 | 2.33209e-05 | 2.8384e-06 | 1(Win) | true |
| simdjson (ondemand) | 3024.7 | 0.0583678 | 872.136ms | 5092 | 2560 | 2248.02 | 1605.49 | 0.0743854 | 1.74134 | 8.33425 | 1.30656 | 0.00260335 | 1.57263e-05 | 1.1507e-06 | 2(Loss) | true |
