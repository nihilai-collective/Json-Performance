
----
### Marine IK Small Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1430.27 | 0.292788 | 1953.95ms | 18245 | 30 | 38060.9 | 12165.4 | 0.0046578 | 3.60637 | 15.7398 | 3.25213 | 0.00371243 | 2.55778e-05 | 9.13492e-06 | 1(Win) | true |
| simdjson (ondemand) | 935.352 | 0.104535 | 2599.82ms | 18245 | 320 | 121008 | 18602.4 | 0.0431078 | 5.48122 | 26.9522 | 5.46654 | 0.00535438 | 1.96972e-05 | 4.96711e-06 | 2(Loss) | true |
