
----
### Random Stream Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Stream%20Test%20%28NDJSON%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Stream%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Stream%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1404.19 | 0.166248 | 5367.94ms | 4506447 | 30 | 7.76689e+08 | 3.06061e+06 | 0.18239 | 3.61539 | 16.1111 | 2.88887 | 0.0128795 | 0.0805839 | 0.00272373 | 1(Win) | true |
| simdjson (ondemand) | 1120.22 | 0.147344 | 6551.62ms | 4506447 | 80 | 2.55632e+09 | 3.83646e+06 | 0.168111 | 4.52221 | 18.2433 | 3.11091 | 0.0141035 | 0.0796431 | 0.00401223 | 2(Loss) | true |
