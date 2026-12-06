
----
### CitmCatalog Stream Reverse Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Stream%20Reverse%20Test%20%28NDJSON%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Stream%20Reverse%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Stream%20Reverse%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 810.191 | 0.110917 | 8356.19ms | 4525120 | 30 | 1.04714e+09 | 5.32651e+06 | 0.0667959 | 6.24436 | 30.6823 | 6.28075 | 0.0156573 | 0.077802 | 0.00199044 | 1(Win) | true |
| simdjson (ondemand) | 614.239 | 0.085669 | 5094.7ms | 4525120 | 40 | 1.44908e+09 | 7.02575e+06 | 0.0848769 | 8.23269 | 42.912 | 8.07496 | 0.0211054 | 0.0772587 | 0.0098986 | 2(Loss) | true |
