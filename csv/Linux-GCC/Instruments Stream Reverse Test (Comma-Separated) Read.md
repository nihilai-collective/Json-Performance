
----
### Instruments Stream Reverse Test (Comma-Separated) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Stream%20Reverse%20Test%20%28Comma-Separated%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Stream%20Reverse%20Test%20%28Comma-Separated%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Stream%20Reverse%20Test%20%28Comma-Separated%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1003.16 | 0.058477 | 6151.61ms | 4197495 | 80 | 4.35616e+08 | 3.99045e+06 | 0.205549 | 5.03396 | 26.5403 | 5.3973 | 0.00106181 | 0.084384 | 0.000678223 | 1(Win) | true |
| simdjson (ondemand) | 660.956 | 0.0432634 | 9267.97ms | 4197495 | 80 | 5.49246e+08 | 6.05644e+06 | 0.00532999 | 7.63984 | 35.8921 | 7.08573 | 0.0114867 | 0.102298 | 0.00241336 | 2(Loss) | true |
