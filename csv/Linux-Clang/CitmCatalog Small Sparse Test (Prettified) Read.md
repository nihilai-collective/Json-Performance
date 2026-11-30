
----
### CitmCatalog Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 7530.88 | 0.0944132 | 835.749ms | 9739 | 80 | 108.466 | 1233.3 | 0.146163 | 0.706446 | 3.0192 | 0.40538 | 0.000899733 | 5.134e-06 | 0 | 1(Win) | true |
| simdjson (ondemand) | 7260.2 | 0.106098 | 844.389ms | 9739 | 160 | 294.757 | 1279.28 | 0.0707904 | 0.731072 | 3.35332 | 0.375398 | 0.000419704 | 8.34275e-06 | 0 | 2(Loss) | true |
