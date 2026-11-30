
----
### Marine IK Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 10775.3 | 0.0590095 | 875.059ms | 18245 | 1280 | 1162.22 | 1614.79 | 0.0310992 | 0.489878 | 2.40893 | 0.281009 | 0.00011146 | 8.26425e-06 | 1.15614e-06 | 1(Win) | true |
| simdjson (ondemand) | 9382.17 | 0.0295612 | 907.787ms | 18245 | 320 | 96.1783 | 1854.56 | 0.0227428 | 0.550897 | 2.80389 | 0.28479 | 0.000157235 | 1.04481e-05 | 1.7128e-07 | 2(Loss) | true |
