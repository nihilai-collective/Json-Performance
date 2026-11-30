
----
### Apache Builds Stream Reverse Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Stream%20Reverse%20Test%20%28NDJSON%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Stream%20Reverse%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Stream%20Reverse%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1461.75 | 0.0821055 | 5004.79ms | 4212000 | 80 | 4.07256e+08 | 2.748e+06 | 0.0181458 | 3.45155 | 15.1251 | 2.90362 | 0.0152839 | 0.0666758 | 0.00386955 | 1(Win) | true |
| simdjson (ondemand) | 1288.43 | 0.105822 | 5609.52ms | 4212000 | 30 | 3.26531e+08 | 3.11765e+06 | 0.0962897 | 3.91161 | 16.6682 | 2.90105 | 0.0115051 | 0.066602 | 0.00375542 | 2(Loss) | true |
