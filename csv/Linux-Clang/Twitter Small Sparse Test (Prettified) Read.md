
----
### Twitter Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 7246.09 | 0.0992168 | 763.726ms | 3808 | 2560 | 632.99 | 501.179 | 0.27306 | 0.774352 | 3.08036 | 0.392857 | 0.0002783 | 2.64657e-05 | 1.00528e-05 | 1(Win) | true |
| simdjson (ondemand) | 6762.27 | 0.129677 | 764.08ms | 3808 | 2560 | 1241.57 | 537.038 | 0.0286666 | 0.822243 | 3.24108 | 0.345327 | 0.000677952 | 3.3954e-05 | 3.48772e-06 | 2(Loss) | true |
