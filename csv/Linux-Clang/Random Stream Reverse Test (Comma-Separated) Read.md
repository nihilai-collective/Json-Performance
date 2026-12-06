
----
### Random Stream Reverse Test (Comma-Separated) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Stream%20Reverse%20Test%20%28Comma-Separated%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Stream%20Reverse%20Test%20%28Comma-Separated%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Stream%20Reverse%20Test%20%28Comma-Separated%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 851.628 | 0.045204 | 8342.55ms | 4506446 | 80 | 4.16305e+08 | 5.04643e+06 | 0.451769 | 5.93212 | 26.2396 | 5.36147 | 0.0182479 | 0.081261 | 0.00448914 | 1(Win) | true |
| simdjson (ondemand) | 493.5 | 0.140338 | 6476.11ms | 4506446 | 30 | 4.48088e+09 | 8.70857e+06 | 0.101205 | 10.2312 | 47.0446 | 8.46014 | 0.0230278 | 0.0877528 | 0.00654988 | 2(Loss) | true |
