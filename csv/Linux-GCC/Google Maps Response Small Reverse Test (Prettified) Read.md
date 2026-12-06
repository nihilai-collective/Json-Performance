
----
### Google Maps Response Small Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1588.18 | 0.0435113 | 1282.89ms | 9378 | 2560 | 15369.8 | 5631.34 | 0.0425535 | 3.25311 | 14.5128 | 2.78514 | 0.00536287 | 2.8116e-05 | 5.99808e-06 | 1(Win) | true |
| simdjson (ondemand) | 1448.92 | 0.0366204 | 1335.52ms | 9378 | 2560 | 13080.4 | 6172.59 | 0.200225 | 3.56665 | 15.2511 | 2.86447 | 0.00466617 | 2.94906e-05 | 7.53925e-06 | 2(Loss) | true |
