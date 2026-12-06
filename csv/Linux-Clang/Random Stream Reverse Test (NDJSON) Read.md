
----
### Random Stream Reverse Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Stream%20Reverse%20Test%20%28NDJSON%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Stream%20Reverse%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Stream%20Reverse%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 855.373 | 0.0682873 | 8326.46ms | 4506447 | 80 | 9.41733e+08 | 5.02434e+06 | 0.323205 | 5.92189 | 26.3784 | 5.34888 | 0.0175906 | 0.0809765 | 0.00649747 | 1(Win) | true |
| simdjson (ondemand) | 538.474 | 0.125687 | 5956.69ms | 4506447 | 30 | 3.01887e+09 | 7.98122e+06 | 0.125339 | 9.41659 | 43.6615 | 7.75564 | 0.0230911 | 0.0793542 | 0.01247 | 2(Loss) | true |
