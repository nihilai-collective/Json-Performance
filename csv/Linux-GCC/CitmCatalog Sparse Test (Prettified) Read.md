
----
### CitmCatalog Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 9346.5 | 0.0693077 | 6415.1ms | 1151920 | 640 | 4.24707e+06 | 117537 | 0.1934 | 0.548021 | 2.86804 | 0.358357 | 0.000575721 | 0.00814496 | 2.60299e-06 | 1(Win) | true |
| simdjson (ondemand) | 8279.64 | 0.0176792 | 7172.64ms | 1151920 | 2560 | 1.4086e+06 | 132682 | 0.0264002 | 0.611218 | 3.21304 | 0.348901 | 0.00105469 | 0.01109 | 1.4385e-06 | 2(Loss) | true |
