
----
### Random Stream Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Stream%20Test%20%28NDJSON%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Stream%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Stream%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1589.93 | 0.170008 | 10020.2ms | 4506447 | 40 | 8.44718e+08 | 2.70306e+06 | 0.113122 | 3.17313 | 14.5978 | 2.72767 | 0.0126758 | 0.0803939 | 0.0029393 | 1(Win) | true |
| simdjson (ondemand) | 1247.88 | 0.118063 | 5948.4ms | 4506447 | 40 | 6.61326e+08 | 3.44399e+06 | 0.18287 | 4.04428 | 17.105 | 3.13444 | 0.0114219 | 0.0781704 | 0.00461728 | 2(Loss) | true |
