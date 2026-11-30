
----
### Marine IK Small Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1416.45 | 0.0494471 | 1960.39ms | 18245 | 640 | 23612.7 | 12284.1 | 0.0976557 | 3.64665 | 16.1537 | 3.36481 | 0.00383573 | 1.10475e-05 | 1.79844e-06 | 1(Win) | true |
| simdjson (ondemand) | 906.364 | 0.0710757 | 2690.45ms | 18245 | 160 | 29788.2 | 19197.3 | 0.0276482 | 5.69284 | 27.7012 | 5.62532 | 0.0053292 | 9.14634e-05 | 6.85119e-05 | 2(Loss) | true |
