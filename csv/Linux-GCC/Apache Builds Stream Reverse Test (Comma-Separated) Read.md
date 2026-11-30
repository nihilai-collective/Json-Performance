
----
### Apache Builds Stream Reverse Test (Comma-Separated) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Stream%20Reverse%20Test%20%28Comma-Separated%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Stream%20Reverse%20Test%20%28Comma-Separated%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Stream%20Reverse%20Test%20%28Comma-Separated%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1575.04 | 0.0537612 | 9774.33ms | 4211999 | 160 | 3.00782e+08 | 2.55033e+06 | 0.152495 | 3.20343 | 14.9766 | 2.84316 | 0.0149274 | 0.0680949 | 0.00564078 | 1(Win) | true |
| simdjson (ondemand) | 1133.23 | 0.0879405 | 6216.32ms | 4211999 | 40 | 3.88667e+08 | 3.54462e+06 | 0.152516 | 4.45863 | 18.1386 | 3.67992 | 0.011742 | 0.0678672 | 0.00879108 | 2(Loss) | true |
