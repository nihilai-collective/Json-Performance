
----
### Random Stream Test (Comma-Separated) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Stream%20Test%20%28Comma-Separated%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Stream%20Test%20%28Comma-Separated%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Stream%20Test%20%28Comma-Separated%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1238.18 | 0.119898 | 5968.38ms | 4506446 | 80 | 1.38553e+09 | 3.47097e+06 | 0.0413327 | 4.06056 | 17.7829 | 3.30413 | 0.0155257 | 0.0814384 | 0.00360309 | 1(Win) | true |
| simdjson (ondemand) | 943.448 | 0.159846 | 7572.6ms | 4506446 | 30 | 1.59059e+09 | 4.55529e+06 | 0.540399 | 5.3623 | 21.6263 | 3.81539 | 0.0141421 | 0.0891447 | 0.00688128 | 2(Loss) | true |
