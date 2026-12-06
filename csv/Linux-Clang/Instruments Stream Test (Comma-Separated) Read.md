
----
### Instruments Stream Test (Comma-Separated) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Stream%20Test%20%28Comma-Separated%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Stream%20Test%20%28Comma-Separated%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Stream%20Test%20%28Comma-Separated%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1512.24 | 0.0993954 | 8495.6ms | 4197495 | 160 | 1.10762e+09 | 2.6471e+06 | 0.156493 | 3.33856 | 17.6875 | 3.34818 | 0.000670523 | 0.0839208 | 0.000425453 | 1(Win) | true |
| simdjson (ondemand) | 1089.98 | 0.0956527 | 5677.5ms | 4197495 | 40 | 4.93627e+08 | 3.67259e+06 | 0.352866 | 4.6459 | 23.1961 | 3.70446 | 0.00716477 | 0.102408 | 0.000721704 | 2(Loss) | true |
