
----
### Twitter Stream Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Stream%20Test%20%28NDJSON%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Stream%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Stream%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1930.61 | 0.0370599 | 7167.25ms | 4219120 | 160 | 9.54513e+07 | 2.08414e+06 | 0.121947 | 2.61512 | 9.24941 | 1.56256 | 0.015991 | 0.0533545 | 0.000652937 | 1(Win) | true |
| simdjson (ondemand) | 1780.82 | 0.0598913 | 7732.08ms | 4219120 | 160 | 2.9299e+08 | 2.25945e+06 | 0.0397177 | 2.82248 | 9.91402 | 1.52503 | 0.0150965 | 0.0544263 | 0.000706587 | 2(Loss) | true |
