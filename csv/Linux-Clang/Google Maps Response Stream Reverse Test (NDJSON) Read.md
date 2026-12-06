
----
### Google Maps Response Stream Reverse Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Stream%20Reverse%20Test%20%28NDJSON%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Stream%20Reverse%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Stream%20Reverse%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 789.084 | 0.0481312 | 7981.25ms | 4203059 | 80 | 4.7822e+08 | 5.07975e+06 | 0.128992 | 6.41116 | 27.5347 | 5.5198 | 0.0250215 | 0.0885141 | 0.0049352 | 1(Win) | true |
| simdjson (ondemand) | 744.603 | 0.133324 | 8425.52ms | 4203059 | 30 | 1.54533e+09 | 5.3832e+06 | 0.204377 | 6.79405 | 28.4143 | 5.0642 | 0.0305532 | 0.0871058 | 0.00914892 | 2(Loss) | true |
