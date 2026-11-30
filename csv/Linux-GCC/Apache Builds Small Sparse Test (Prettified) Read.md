
----
### Apache Builds Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 4027.73 | 0.072607 | 801.481ms | 3370 | 640 | 214.821 | 797.939 | 0.121064 | 1.33346 | 5.43056 | 0.877745 | 0.000298127 | 2.50371e-05 | 2.31825e-06 | 1(Win) | true |
| simdjson (ondemand) | 3137.62 | 0.0930087 | 815.503ms | 3370 | 160 | 145.22 | 1024.31 | 0.0274651 | 1.70733 | 6.44688 | 1.05638 | 0.0003023 | 6.30564e-05 | 2.59644e-05 | 2(Loss) | true |
