
----
### Twitter Stream Reverse Test (Comma-Separated) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Stream%20Reverse%20Test%20%28Comma-Separated%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Stream%20Reverse%20Test%20%28Comma-Separated%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Stream%20Reverse%20Test%20%28Comma-Separated%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 756.29 | 0.139869 | 8334.42ms | 4219119 | 40 | 2.21498e+09 | 5.32027e+06 | 0.127815 | 6.6853 | 26.0968 | 4.78272 | 0.0237253 | 0.0542424 | 0.000723634 | 1(Win) | true |
| simdjson (ondemand) | 304.185 | 0.187373 | 9443.78ms | 4219119 | 40 | 2.45722e+10 | 1.32277e+07 | 0.198167 | 16.6167 | 64.3444 | 13.2986 | 0.0906106 | 0.0562363 | 0.00831774 | 2(Loss) | true |
