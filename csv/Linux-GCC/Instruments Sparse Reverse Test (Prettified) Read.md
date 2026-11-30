
----
### Instruments Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Sparse%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 5374.13 | 0.0298267 | 3989.24ms | 183677 | 1280 | 120980 | 32594.7 | 0.0344095 | 0.942432 | 5.20827 | 0.879049 | 0.000563149 | 4.7638e-06 | 3.12624e-06 | 1(Win) | true |
| simdjson (ondemand) | 4143.21 | 0.0747906 | 4963.31ms | 183677 | 80 | 79987.1 | 42278.3 | 0.0227606 | 1.22068 | 6.40264 | 0.974319 | 0.00203543 | 3.19855e-06 | 1.76941e-06 | 2(Loss) | true |
