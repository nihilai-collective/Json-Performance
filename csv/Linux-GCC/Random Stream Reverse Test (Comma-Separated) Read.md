
----
### Random Stream Reverse Test (Comma-Separated) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Stream%20Reverse%20Test%20%28Comma-Separated%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Stream%20Reverse%20Test%20%28Comma-Separated%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Stream%20Reverse%20Test%20%28Comma-Separated%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 896.404 | 0.132058 | 7997.78ms | 4506446 | 30 | 1.20257e+09 | 4.79436e+06 | 0.424423 | 5.66745 | 26.1473 | 5.18964 | 0.0156999 | 0.0809365 | 0.00614367 | 1(Win) | true |
| simdjson (ondemand) | 462.05 | 0.108155 | 6904.26ms | 4506446 | 30 | 3.03604e+09 | 9.30134e+06 | 0.182063 | 11.0175 | 44.1969 | 9.18858 | 0.0367463 | 0.0881835 | 0.0095844 | 2(Loss) | true |
