
----
### Instruments Stream Reverse Test (Comma-Separated) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Stream%20Reverse%20Test%20%28Comma-Separated%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Stream%20Reverse%20Test%20%28Comma-Separated%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Stream%20Reverse%20Test%20%28Comma-Separated%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1007.89 | 0.114414 | 6139.25ms | 4197495 | 40 | 8.25987e+08 | 3.97172e+06 | 0.0636892 | 5.04849 | 26.7737 | 5.39819 | 0.000989149 | 0.0832776 | 0.00103468 | 1(Win) | true |
| simdjson (ondemand) | 665.369 | 0.0652283 | 9220.06ms | 4197495 | 80 | 1.23202e+09 | 6.01628e+06 | 0.118125 | 7.59721 | 35.8865 | 7.08549 | 0.00891626 | 0.101307 | 0.00434786 | 2(Loss) | true |
