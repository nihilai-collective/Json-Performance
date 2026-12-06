
----
### Twitter Stream Test (Comma-Separated) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Stream%20Test%20%28Comma-Separated%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Stream%20Test%20%28Comma-Separated%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Stream%20Test%20%28Comma-Separated%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1832.64 | 0.0696395 | 7596.45ms | 4219119 | 160 | 3.74042e+08 | 2.19556e+06 | 0.104971 | 2.76928 | 10.0914 | 1.76924 | 0.0172733 | 0.0531095 | 0.000500801 | 1(Win) | true |
| simdjson (ondemand) | 1434.26 | 0.0707359 | 9492.18ms | 4219119 | 160 | 6.30072e+08 | 2.8054e+06 | 0.109341 | 3.51159 | 11.839 | 2.30699 | 0.0167341 | 0.0549038 | 0.00114643 | 2(Loss) | true |
