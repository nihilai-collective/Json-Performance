
----
### Twitter Stream Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Stream%20Test%20%28NDJSON%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Stream%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Stream%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1875.41 | 0.190173 | 7355.21ms | 4219120 | 30 | 4.99421e+08 | 2.14548e+06 | 0.0620603 | 2.66138 | 9.31935 | 1.56756 | 0.0158997 | 0.0534289 | 0.000628054 | 1(Win) | true |
| simdjson (ondemand) | 1748.49 | 0.0961203 | 7829.78ms | 4219120 | 160 | 7.82829e+08 | 2.30122e+06 | 0.00386821 | 2.87429 | 9.94127 | 1.52734 | 0.0150466 | 0.0549194 | 0.000491755 | 2(Loss) | true |
