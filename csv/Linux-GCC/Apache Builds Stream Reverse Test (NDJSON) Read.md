
----
### Apache Builds Stream Reverse Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Stream%20Reverse%20Test%20%28NDJSON%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Stream%20Reverse%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Stream%20Reverse%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1509.28 | 0.0566473 | 10098ms | 4212000 | 160 | 3.63676e+08 | 2.66145e+06 | 0.0824827 | 3.34736 | 15.2555 | 2.86393 | 0.0131515 | 0.0670557 | 0.0031535 | 1(Win) | true |
| simdjson (ondemand) | 1353.85 | 0.111479 | 5344.85ms | 4212000 | 40 | 4.376e+08 | 2.967e+06 | 0.0618817 | 3.74384 | 15.702 | 2.93189 | 0.0118226 | 0.0668824 | 0.00291082 | 2(Loss) | true |
