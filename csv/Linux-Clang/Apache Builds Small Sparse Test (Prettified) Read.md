
----
### Apache Builds Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 3757.67 | 0.136323 | 801.268ms | 3370 | 1280 | 1740.09 | 855.285 | 0.00191826 | 1.43231 | 5.67211 | 0.950149 | 0.000409171 | 4.77559e-05 | 2.66599e-05 | 1(Win) | true |
| simdjson (ondemand) | 3118.25 | 0.0749067 | 821.473ms | 3370 | 4890 | 2914.67 | 1030.67 | 0.17812 | 1.70545 | 6.51217 | 1.03145 | 0.00237571 | 3.04625e-05 | 1.1651e-05 | 2(Loss) | true |
