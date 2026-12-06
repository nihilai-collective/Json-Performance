
----
### CitmCatalog Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 4638.8 | 0.0499259 | 778.603ms | 3223 | 2560 | 280.157 | 662.605 | 0.139678 | 1.17905 | 4.74899 | 0.728514 | 0.00164067 | 5.02977e-05 | 2.21795e-05 | 1(Win) | true |
| simdjson (ondemand) | 4169.63 | 0.172328 | 788.341ms | 3223 | 80 | 129.1 | 737.163 | 0.0661757 | 1.30611 | 5.44307 | 0.676699 | 0.0018655 | 2.32702e-05 | 0 | 2(Loss) | true |
