
----
### Twitter Stream Reverse Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Stream%20Reverse%20Test%20%28NDJSON%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Stream%20Reverse%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Stream%20Reverse%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 766.993 | 0.102404 | 8256ms | 4219120 | 40 | 1.15439e+09 | 5.24603e+06 | 0.208613 | 6.58584 | 25.5934 | 4.70478 | 0.0222432 | 0.0543716 | 0.010544 | 1(Win) | true |
| simdjson (ondemand) | 296.114 | 0.0759716 | 9722.26ms | 4219120 | 40 | 4.26275e+09 | 1.35883e+07 | 0.205008 | 16.9915 | 70.1247 | 12.1575 | 0.0819006 | 0.054531 | 0.00411602 | 2(Loss) | true |
