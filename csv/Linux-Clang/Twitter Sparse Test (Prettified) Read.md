
----
### Twitter Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 9113.2 | 0.0440894 | 7339.25ms | 631514 | 2560 | 2.17336e+06 | 66086.4 | 0.0585774 | 0.553955 | 2.60817 | 0.326365 | 0.00055432 | 2.33813e-06 | 1.02309e-06 | 1(Win) | true |
| simdjson (ondemand) | 8154.05 | 0.0363953 | 8132.23ms | 631514 | 320 | 231238 | 73860.1 | 0.0460499 | 0.619851 | 2.92819 | 0.294706 | 0.000726152 | 4.02307e-06 | 1.24205e-06 | 2(Loss) | true |
