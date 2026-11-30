
----
### CitmCatalog Stream Reverse Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Stream%20Reverse%20Test%20%28NDJSON%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Stream%20Reverse%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Stream%20Reverse%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 789.277 | 0.0442064 | 8553.13ms | 4525120 | 80 | 4.67372e+08 | 5.46765e+06 | 0.103079 | 6.40586 | 31.3109 | 6.3197 | 0.0159761 | 0.0782544 | 0.00238369 | 1(Win) | true |
| simdjson (ondemand) | 602.705 | 0.0965131 | 5200.23ms | 4525120 | 40 | 1.91022e+09 | 7.1602e+06 | 0.351564 | 8.40282 | 42.9479 | 8.09531 | 0.0240871 | 0.0783559 | 0.00301104 | 2(Loss) | true |
