
----
### Random Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 3030.87 | 0.146436 | 975.686ms | 8051 | 80 | 1100.91 | 2533.28 | 0.0266525 | 1.72707 | 7.15178 | 1.19339 | 0.00170165 | 6.21041e-06 | 1.5526e-06 | 1(Win) | true |
| simdjson (ondemand) | 2836.16 | 0.0412352 | 988.956ms | 8051 | 4890 | 6093.73 | 2707.2 | 0.108375 | 1.84053 | 7.42218 | 1.07862 | 0.00199835 | 2.91851e-05 | 7.01052e-06 | 2(Loss) | true |
