
----
### CitmCatalog Stream Test (Comma-Separated) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Stream%20Test%20%28Comma-Separated%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Stream%20Test%20%28Comma-Separated%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Stream%20Test%20%28Comma-Separated%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1314.64 | 0.105543 | 5234.78ms | 4525119 | 30 | 3.60104e+08 | 3.28265e+06 | 0.367255 | 3.85099 | 18.7643 | 3.39167 | 0.0111244 | 0.0774261 | 0.000948925 | 1(Win) | true |
| simdjson (ondemand) | 1031.92 | 0.130948 | 6600.03ms | 4525119 | 30 | 8.99667e+08 | 4.18199e+06 | 0.222892 | 4.91286 | 21.7214 | 3.55197 | 0.0132114 | 0.0922549 | 0.0024662 | 2(Loss) | true |
