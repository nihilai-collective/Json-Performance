
----
### Marine IK Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2660.15 | 0.0196592 | 1380.74ms | 18245 | 4890 | 8085.65 | 6540.91 | 0.125965 | 1.94514 | 8.1863 | 1.50819 | 0.00167743 | 1.99511e-05 | 7.44244e-06 | 1(Win) | true |
| simdjson (ondemand) | 2005.85 | 0.022979 | 1595.32ms | 18245 | 2560 | 10171.7 | 8674.52 | 0.204477 | 2.53358 | 10.247 | 1.79973 | 0.00293745 | 1.36382e-05 | 3.4256e-06 | 2(Loss) | true |
