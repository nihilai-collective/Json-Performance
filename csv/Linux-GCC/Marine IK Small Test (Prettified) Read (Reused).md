
----
### Marine IK Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 3034.87 | 0.0631205 | 1385.33ms | 18245 | 320 | 4190.81 | 5733.29 | 0.0355799 | 1.7096 | 7.19594 | 1.28326 | 0.00159838 | 1.72993e-05 | 5.99479e-06 | 1(Win) | true |
| simdjson (ondemand) | 2243.94 | 0.052149 | 1599.31ms | 18245 | 160 | 2616.24 | 7754.12 | 0.0619409 | 2.2675 | 9.24676 | 1.57286 | 0.00267471 | 8.22143e-06 | 0 | 2(Loss) | true |
