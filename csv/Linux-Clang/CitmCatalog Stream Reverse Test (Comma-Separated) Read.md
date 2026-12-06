
----
### CitmCatalog Stream Reverse Test (Comma-Separated) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Stream%20Reverse%20Test%20%28Comma-Separated%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Stream%20Reverse%20Test%20%28Comma-Separated%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Stream%20Reverse%20Test%20%28Comma-Separated%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 799.748 | 0.0556294 | 8501.85ms | 4525119 | 30 | 2.70324e+08 | 5.39606e+06 | 0.206102 | 6.3142 | 30.4137 | 6.2818 | 0.0158467 | 0.0778747 | 0.00416399 | 1(Win) | true |
| simdjson (ondemand) | 536.686 | 0.0840845 | 5812.45ms | 4525119 | 40 | 1.82857e+09 | 8.041e+06 | 0.082605 | 9.42772 | 47.4533 | 9.0164 | 0.0236538 | 0.0923989 | 0.00932251 | 2(Loss) | true |
