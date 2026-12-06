
----
### Twitter Stream Reverse Test (Comma-Separated) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Stream%20Reverse%20Test%20%28Comma-Separated%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Stream%20Reverse%20Test%20%28Comma-Separated%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Stream%20Reverse%20Test%20%28Comma-Separated%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 762.805 | 0.0841675 | 8251.16ms | 4219119 | 30 | 5.91325e+08 | 5.27483e+06 | 0.0935312 | 6.63833 | 25.4995 | 4.7157 | 0.0216941 | 0.0550661 | 0.00033349 | 1(Win) | true |
| simdjson (ondemand) | 287.257 | 0.0930823 | 9983.36ms | 4219119 | 30 | 5.09985e+09 | 1.40072e+07 | 0.0707217 | 17.5658 | 72.189 | 12.5832 | 0.081096 | 0.0565403 | 0.00684244 | 2(Loss) | true |
