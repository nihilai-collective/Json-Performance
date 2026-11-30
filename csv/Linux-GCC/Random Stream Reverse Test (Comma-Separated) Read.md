
----
### Random Stream Reverse Test (Comma-Separated) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Stream%20Reverse%20Test%20%28Comma-Separated%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Stream%20Reverse%20Test%20%28Comma-Separated%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Stream%20Reverse%20Test%20%28Comma-Separated%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 910.056 | 0.0741003 | 7927.38ms | 4506446 | 80 | 9.79629e+08 | 4.72243e+06 | 0.0107438 | 5.55269 | 25.7061 | 5.16587 | 0.0178395 | 0.0810954 | 0.0073493 | 1(Win) | true |
| simdjson (ondemand) | 465.182 | 0.0520576 | 6844.92ms | 4506446 | 40 | 9.25231e+08 | 9.2387e+06 | 0.321712 | 10.87 | 44.1168 | 9.14792 | 0.0337717 | 0.0880041 | 0.0108243 | 2(Loss) | true |
