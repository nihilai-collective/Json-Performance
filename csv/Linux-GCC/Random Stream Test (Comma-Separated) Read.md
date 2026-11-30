
----
### Random Stream Test (Comma-Separated) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Stream%20Test%20%28Comma-Separated%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Stream%20Test%20%28Comma-Separated%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Stream%20Test%20%28Comma-Separated%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1407.32 | 0.119922 | 5299.85ms | 4506446 | 40 | 5.36471e+08 | 3.05382e+06 | 0.915099 | 3.58486 | 16.2306 | 3.13798 | 0.0152642 | 0.0808932 | 0.00777659 | 1(Win) | true |
| simdjson (ondemand) | 969.13 | 0.0758333 | 7414.02ms | 4506446 | 80 | 9.04719e+08 | 4.43458e+06 | 0.0417218 | 5.20876 | 21.1684 | 4.39454 | 0.0114967 | 0.0862557 | 0.00618282 | 2(Loss) | true |
