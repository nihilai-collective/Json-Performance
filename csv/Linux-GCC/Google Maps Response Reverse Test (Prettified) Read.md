
----
### Google Maps Response Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1657.58 | 0.0900601 | 2196.7ms | 25388 | 320 | 55375.9 | 14606.7 | 0.0152732 | 3.05727 | 14.2327 | 2.77056 | 0.00681991 | 2.32639e-05 | 1.14473e-05 | 1(Win) | true |
| simdjson (ondemand) | 1518.01 | 0.0931138 | 2346.31ms | 25388 | 160 | 35290.2 | 15949.7 | 0.143704 | 3.39607 | 15.1662 | 2.85639 | 0.00656142 | 7.63156e-06 | 7.38538e-07 | 2(Loss) | true |
