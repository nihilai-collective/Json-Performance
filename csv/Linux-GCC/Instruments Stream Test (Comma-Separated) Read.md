
----
### Instruments Stream Test (Comma-Separated) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Stream%20Test%20%28Comma-Separated%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Stream%20Test%20%28Comma-Separated%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Stream%20Test%20%28Comma-Separated%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1639.59 | 0.330483 | 7907.34ms | 4197495 | 30 | 1.95314e+09 | 2.4415e+06 | 0.17958 | 3.08472 | 16.3034 | 3.22366 | 0.000708137 | 0.0831513 | 0.000872084 | 1(Win) | true |
| simdjson (ondemand) | 1038.28 | 0.121792 | 5927.21ms | 4197495 | 40 | 8.81958e+08 | 3.85544e+06 | 0.484633 | 4.86047 | 22.1554 | 4.43161 | 0.00670104 | 0.100977 | 0.0022425 | 2(Loss) | true |
