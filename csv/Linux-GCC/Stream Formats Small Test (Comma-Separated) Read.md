
----
### Stream Formats Small Test (Comma-Separated) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Stream%20Formats%20Small%20Test%20%28Comma-Separated%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Stream%20Formats%20Small%20Test%20%28Comma-Separated%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Stream%20Formats%20Small%20Test%20%28Comma-Separated%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 3808.63 | 0.128345 | 6027.28ms | 16002591 | 40 | 1.05794e+09 | 4.00702e+06 | 0.0148451 | 1.3287 | 7.3547 | 1.25497 | 0.000832321 | 0.0359315 | 0.00375319 | 1(Win) | true |
| simdjson (ondemand) | 1684.81 | 0.0927638 | 6333.33ms | 16002591 | 40 | 2.8242e+09 | 9.05815e+06 | 0.117407 | 3.00845 | 12.8716 | 2.68218 | 0.000759343 | 0.0523694 | 0.00818713 | 2(Loss) | true |
