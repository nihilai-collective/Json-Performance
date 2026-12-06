
----
### Apache Builds Stream Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Stream%20Test%20%28NDJSON%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Stream%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Stream%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1801.44 | 0.062636 | 8764.85ms | 4212000 | 160 | 3.12107e+08 | 2.22981e+06 | 0.13768 | 2.80594 | 11.8704 | 2.08532 | 0.0133461 | 0.0669619 | 0.00216809 | 1(Win) | true |
| simdjson (ondemand) | 1487.98 | 0.0907082 | 10188.7ms | 4212000 | 40 | 2.39846e+08 | 2.69954e+06 | 0.0699466 | 3.39674 | 13.5862 | 2.37245 | 0.0133576 | 0.0662509 | 0.00226385 | 2(Loss) | true |
