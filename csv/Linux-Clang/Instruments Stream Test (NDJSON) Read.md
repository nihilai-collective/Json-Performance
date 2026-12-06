
----
### Instruments Stream Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Stream%20Test%20%28NDJSON%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Stream%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Stream%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1722.42 | 0.0610984 | 7504.05ms | 4197496 | 40 | 8.06532e+07 | 2.32408e+06 | 0.0297454 | 2.9331 | 15.4002 | 2.81059 | 0.000524348 | 0.0812318 | 0.000850817 | 1(Win) | true |
| simdjson (ondemand) | 1420.29 | 0.0620819 | 9048.45ms | 4197496 | 40 | 1.22467e+08 | 2.81848e+06 | 0.0394721 | 3.55978 | 18.4613 | 2.71942 | 0.00685576 | 0.0813176 | 0.000955165 | 2(Loss) | true |
