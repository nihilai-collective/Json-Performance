
----
### Random Stream Test (Comma-Separated) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Stream%20Test%20%28Comma-Separated%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Stream%20Test%20%28Comma-Separated%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Stream%20Test%20%28Comma-Separated%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1283.11 | 0.282379 | 5832.14ms | 4506446 | 30 | 2.68365e+09 | 3.34943e+06 | 0.00979375 | 3.94016 | 17.5079 | 3.31261 | 0.0155001 | 0.0811282 | 0.00629872 | 1(Win) | true |
| simdjson (ondemand) | 966.396 | 0.0764917 | 7458.38ms | 4506446 | 80 | 9.25714e+08 | 4.44712e+06 | 0.00392488 | 5.23446 | 21.6289 | 3.82281 | 0.0134965 | 0.0863527 | 0.0100891 | 2(Loss) | true |
