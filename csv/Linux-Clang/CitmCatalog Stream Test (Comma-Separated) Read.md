
----
### CitmCatalog Stream Test (Comma-Separated) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Stream%20Test%20%28Comma-Separated%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Stream%20Test%20%28Comma-Separated%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Stream%20Test%20%28Comma-Separated%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1315.18 | 0.0743971 | 5233.31ms | 4525119 | 30 | 1.78782e+08 | 3.28129e+06 | 0.00117229 | 3.83943 | 18.8096 | 3.39545 | 0.0111174 | 0.0782537 | 0.000993042 | 1(Win) | true |
| simdjson (ondemand) | 995.045 | 0.0703255 | 6842.61ms | 4525119 | 30 | 2.79076e+08 | 4.33698e+06 | 0.0677716 | 5.07467 | 21.7581 | 3.5724 | 0.0153344 | 0.0948364 | 0.0018379 | 2(Loss) | true |
