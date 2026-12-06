
----
### Instruments Stream Reverse Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Stream%20Reverse%20Test%20%28NDJSON%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Stream%20Reverse%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Stream%20Reverse%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1007.52 | 0.0938622 | 6127.99ms | 4197496 | 40 | 5.56308e+08 | 3.97317e+06 | 0.177516 | 5.03055 | 26.1014 | 5.51321 | 0.00078492 | 0.0813679 | 0.000995123 | 1(Win) | true |
| simdjson (ondemand) | 759.044 | 0.111645 | 8094.33ms | 4197496 | 40 | 1.38671e+09 | 5.2738e+06 | 0.106015 | 6.66038 | 34.45 | 5.35665 | 0.0123861 | 0.0814221 | 0.00360093 | 2(Loss) | true |
