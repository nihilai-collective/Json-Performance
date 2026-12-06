
----
### CitmCatalog Stream Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Stream%20Test%20%28NDJSON%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Stream%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Stream%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1706.88 | 0.126369 | 8540.73ms | 4525120 | 40 | 4.08311e+08 | 2.52829e+06 | 0.0708188 | 2.96431 | 14.8586 | 2.63918 | 0.00983227 | 0.0770089 | 0.00102381 | 1(Win) | true |
| simdjson (ondemand) | 1375.03 | 0.105411 | 5045.48ms | 4525120 | 40 | 4.37794e+08 | 3.13847e+06 | 0.0705458 | 3.68119 | 16.3213 | 2.7236 | 0.0133643 | 0.0766187 | 0.00191062 | 2(Loss) | true |
