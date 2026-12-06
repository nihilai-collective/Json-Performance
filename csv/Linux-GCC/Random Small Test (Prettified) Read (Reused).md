
----
### Random Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2353.82 | 0.117569 | 1104.82ms | 8051 | 160 | 2353.21 | 3261.95 | 0.146599 | 2.19294 | 9.72314 | 1.59409 | 0.00211154 | 3.1052e-05 | 9.31561e-06 | 1(Win) | true |
| simdjson (ondemand) | 1953.78 | 0.155485 | 1162.75ms | 8051 | 30 | 1120.07 | 3929.83 | 0.0713006 | 2.61615 | 10.1077 | 1.66041 | 0.00301412 | 3.72625e-05 | 2.48416e-05 | 2(Loss) | true |
