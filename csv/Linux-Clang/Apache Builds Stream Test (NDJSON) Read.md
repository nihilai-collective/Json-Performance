
----
### Apache Builds Stream Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Stream%20Test%20%28NDJSON%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Stream%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Stream%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1809.45 | 0.0680207 | 8745.22ms | 4212000 | 160 | 3.64826e+08 | 2.21994e+06 | 0.0057211 | 2.78526 | 11.4608 | 2.05295 | 0.0144108 | 0.0665926 | 0.00311915 | 1(Win) | true |
| simdjson (ondemand) | 1565.88 | 0.0539715 | 9803.34ms | 4212000 | 80 | 1.53349e+08 | 2.56525e+06 | 0.0317124 | 3.22534 | 13.5325 | 2.36644 | 0.0114672 | 0.0664367 | 0.00277853 | 2(Loss) | true |
