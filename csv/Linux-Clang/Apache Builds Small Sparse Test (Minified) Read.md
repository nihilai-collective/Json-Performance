
----
### Apache Builds Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 3191.26 | 0.11364 | 788.668ms | 2632 | 1280 | 1022.63 | 786.546 | 0.0148019 | 1.69689 | 6.92515 | 1.18997 | 0.000561004 | 3.2651e-05 | 8.90483e-07 | 1(Win) | true |
| simdjson (ondemand) | 2392.63 | 0.0711441 | 814.744ms | 2632 | 640 | 356.514 | 1049.08 | 0.09419 | 2.24252 | 8.27394 | 1.35866 | 0.00281808 | 3.91812e-05 | 2.37462e-06 | 2(Loss) | true |
