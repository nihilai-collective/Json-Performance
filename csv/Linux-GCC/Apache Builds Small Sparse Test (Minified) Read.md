
----
### Apache Builds Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 3355.39 | 0.100223 | 787.86ms | 2632 | 2560 | 1439 | 748.07 | 0.00866738 | 1.6135 | 6.76064 | 1.09878 | 0.000381423 | 3.22058e-05 | 8.31117e-06 | 1(Win) | true |
| simdjson (ondemand) | 2436.18 | 0.0529101 | 813.126ms | 2632 | 640 | 190.2 | 1030.33 | 0.0321602 | 2.20007 | 8.10828 | 1.39894 | 0.000996153 | 2.67145e-05 | 1.60287e-05 | 2(Loss) | true |
