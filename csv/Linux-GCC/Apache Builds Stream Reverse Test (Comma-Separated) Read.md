
----
### Apache Builds Stream Reverse Test (Comma-Separated) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Stream%20Reverse%20Test%20%28Comma-Separated%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Stream%20Reverse%20Test%20%28Comma-Separated%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Stream%20Reverse%20Test%20%28Comma-Separated%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1514.26 | 0.0515902 | 10086.1ms | 4211999 | 160 | 2.9966e+08 | 2.65269e+06 | 0.0486115 | 3.34315 | 15.3713 | 2.89305 | 0.0140391 | 0.0683603 | 0.00267066 | 1(Win) | true |
| simdjson (ondemand) | 1149.04 | 0.0923565 | 6155.92ms | 4211999 | 30 | 3.12727e+08 | 3.49587e+06 | 0.352436 | 4.39752 | 18.1754 | 3.69921 | 0.0120041 | 0.070414 | 0.00367836 | 2(Loss) | true |
