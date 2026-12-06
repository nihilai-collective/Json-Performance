
----
### Random Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1879.4 | 0.0317414 | 1127.31ms | 8051 | 4890 | 8222.87 | 4085.37 | 0.00788894 | 2.75992 | 11.8297 | 2.05242 | 0.00208007 | 4.00565e-05 | 1.63579e-05 | 1(Win) | true |
| simdjson (ondemand) | 1642.41 | 0.0500211 | 1193.37ms | 8051 | 2560 | 13998.6 | 4674.86 | 0.096302 | 3.15937 | 12.0669 | 2.09055 | 0.00314829 | 0.000110768 | 6.25408e-05 | 2(Loss) | true |
