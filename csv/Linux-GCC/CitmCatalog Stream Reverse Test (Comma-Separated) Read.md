
----
### CitmCatalog Stream Reverse Test (Comma-Separated) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Stream%20Reverse%20Test%20%28Comma-Separated%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Stream%20Reverse%20Test%20%28Comma-Separated%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Stream%20Reverse%20Test%20%28Comma-Separated%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 832.8 | 0.0770105 | 8146.06ms | 4525119 | 40 | 6.36999e+08 | 5.1819e+06 | 0.119295 | 6.07708 | 29.9049 | 6.0408 | 0.014548 | 0.0773548 | 0.00234118 | 1(Win) | true |
| simdjson (ondemand) | 525.378 | 0.193803 | 5945.17ms | 4525119 | 30 | 7.60251e+09 | 8.21406e+06 | 0.0486655 | 9.61202 | 46.4997 | 9.70195 | 0.0271867 | 0.0950022 | 0.00441638 | 2(Loss) | true |
