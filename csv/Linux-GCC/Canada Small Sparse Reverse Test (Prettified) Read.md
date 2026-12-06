
----
### Canada Small Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 10282.2 | 0.171451 | 819.108ms | 11579 | 1280 | 4339.69 | 1073.95 | 0.106613 | 0.518357 | 2.71042 | 0.358753 | 0.000259832 | 5.66759e-06 | 6.07242e-07 | 1(Win) | true |
| simdjson (ondemand) | 8974.32 | 0.0767552 | 835.594ms | 11579 | 2560 | 2283.47 | 1230.47 | 0.035187 | 0.592208 | 3.03964 | 0.363071 | 0.000285505 | 5.19529e-06 | 1.01207e-07 | 2(Loss) | true |
