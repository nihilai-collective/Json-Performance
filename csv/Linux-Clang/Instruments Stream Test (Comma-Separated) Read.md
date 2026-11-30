
----
### Instruments Stream Test (Comma-Separated) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Stream%20Test%20%28Comma-Separated%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Stream%20Test%20%28Comma-Separated%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Stream%20Test%20%28Comma-Separated%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1510.9 | 0.170157 | 8534.35ms | 4197495 | 40 | 8.12951e+08 | 2.64944e+06 | 0.0611904 | 3.33412 | 17.7393 | 3.38975 | 0.000710465 | 0.0841983 | 0.000948006 | 1(Win) | true |
| simdjson (ondemand) | 1104.17 | 0.0358383 | 5599.22ms | 4197495 | 80 | 1.3505e+08 | 3.62539e+06 | 0.0305205 | 4.57443 | 23.1259 | 3.68362 | 0.00499754 | 0.102887 | 0.00228905 | 2(Loss) | true |
