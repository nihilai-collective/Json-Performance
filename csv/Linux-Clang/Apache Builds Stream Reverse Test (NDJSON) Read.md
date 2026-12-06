
----
### Apache Builds Stream Reverse Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Stream%20Reverse%20Test%20%28NDJSON%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Stream%20Reverse%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Stream%20Reverse%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1516.6 | 0.0765983 | 10025.2ms | 4212000 | 160 | 6.58555e+08 | 2.6486e+06 | 0.0716624 | 3.33716 | 15.3885 | 2.95587 | 0.013387 | 0.0670594 | 0.0021497 | 1(Win) | true |
| simdjson (ondemand) | 1273.84 | 0.11923 | 5596.17ms | 4212000 | 80 | 1.13086e+09 | 3.15335e+06 | 0.154135 | 3.97494 | 16.7345 | 2.91239 | 0.0140137 | 0.0663015 | 0.0027047 | 2(Loss) | true |
