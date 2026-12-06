
----
### Apache Builds Stream Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Stream%20Test%20%28NDJSON%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Stream%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Stream%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1912.3 | 0.0999505 | 8422.19ms | 4212000 | 80 | 3.52636e+08 | 2.10055e+06 | 0.119261 | 2.64521 | 11.761 | 2.02258 | 0.0130748 | 0.0665538 | 0.00694024 | 1(Win) | true |
| simdjson (ondemand) | 1559.5 | 0.0549524 | 9833.98ms | 4212000 | 160 | 3.20552e+08 | 2.57574e+06 | 0.0283003 | 3.23976 | 12.6317 | 2.35987 | 0.0110278 | 0.0666429 | 0.00285698 | 2(Loss) | true |
