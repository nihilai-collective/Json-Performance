
----
### Instruments Stream Reverse Test (Comma-Separated) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Stream%20Reverse%20Test%20%28Comma-Separated%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Stream%20Reverse%20Test%20%28Comma-Separated%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Stream%20Reverse%20Test%20%28Comma-Separated%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 999.908 | 0.0855706 | 6173.29ms | 4197495 | 80 | 9.38859e+08 | 4.00341e+06 | 0.349696 | 5.0422 | 26.6074 | 5.60549 | 0.00099431 | 0.0839598 | 0.00325531 | 1(Win) | true |
| simdjson (ondemand) | 654 | 0.11716 | 9377.75ms | 4197495 | 40 | 2.05704e+09 | 6.12086e+06 | 0.0035172 | 7.72989 | 39.1848 | 6.34169 | 0.0126399 | 0.102595 | 0.00639201 | 2(Loss) | true |
