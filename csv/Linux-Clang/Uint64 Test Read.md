
----
### Uint64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Uint64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Uint64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 621.53 | 0.154789 | 906.229ms | 1213 | 1280 | 10623.9 | 1861.22 | 0.0713245 | 8.3256 | 37.3166 | 6.95713 | 0.00362286 | 0.000443116 | 0.000200304 | 1(Win) | true |
| simdjson (ondemand) | 350.028 | 0.0678224 | 1051.3ms | 1213 | 2560 | 12861.8 | 3304.9 | 0.104784 | 14.7713 | 59.277 | 12.0322 | 0.0122656 | 0.000488523 | 0.000301744 | 2(Loss) | true |
