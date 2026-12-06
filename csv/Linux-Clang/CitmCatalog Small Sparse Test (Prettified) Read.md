
----
### CitmCatalog Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 6546.03 | 0.0719801 | 799.882ms | 5839 | 1280 | 479.906 | 850.669 | 0.092476 | 0.81717 | 3.22864 | 0.440829 | 0.0010455 | 1.76614e-05 | 8.02792e-07 | 1(Win) | true |
| simdjson (ondemand) | 6369.89 | 0.153996 | 801.106ms | 5839 | 1280 | 2319.76 | 874.191 | 0.0372527 | 0.832046 | 3.5292 | 0.398014 | 0.00068157 | 1.71262e-05 | 1.33799e-07 | 2(Loss) | true |
