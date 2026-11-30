
----
### Stream Formats Small Test (Comma-Separated) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Stream%20Formats%20Small%20Test%20%28Comma-Separated%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Stream%20Formats%20Small%20Test%20%28Comma-Separated%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Stream%20Formats%20Small%20Test%20%28Comma-Separated%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 3620.9 | 0.105725 | 6341.67ms | 16002591 | 40 | 7.94266e+08 | 4.21476e+06 | 0.0680214 | 1.3964 | 7.36923 | 1.25497 | 0.000788315 | 0.0367423 | 0.00438812 | 1(Win) | true |
| simdjson (ondemand) | 1688.05 | 0.0822824 | 6328ms | 16002591 | 40 | 2.21353e+09 | 9.04078e+06 | 0.187931 | 2.98666 | 12.8706 | 2.68195 | 0.000744572 | 0.0550108 | 0.00934033 | 2(Loss) | true |
