
----
### Instruments Stream Reverse Test (Comma-Separated) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Stream%20Reverse%20Test%20%28Comma-Separated%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Stream%20Reverse%20Test%20%28Comma-Separated%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Stream%20Reverse%20Test%20%28Comma-Separated%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1008.33 | 0.0692834 | 6115.5ms | 4197495 | 40 | 3.02616e+08 | 3.96997e+06 | 0.100186 | 5.00816 | 27.1786 | 5.60625 | 0.00107059 | 0.0842838 | 0.000506362 | 1(Win) | true |
| simdjson (ondemand) | 663.403 | 0.0583215 | 9269.33ms | 4197495 | 30 | 3.7154e+08 | 6.03411e+06 | 0.0106643 | 7.61203 | 39.0755 | 6.30362 | 0.00667464 | 0.103563 | 0.00510177 | 2(Loss) | true |
