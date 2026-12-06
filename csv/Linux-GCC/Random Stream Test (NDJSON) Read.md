
----
### Random Stream Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Stream%20Test%20%28NDJSON%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Stream%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Stream%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1570.05 | 0.0819218 | 10027.9ms | 4506447 | 160 | 8.04561e+08 | 2.73728e+06 | 0.207531 | 3.22194 | 15.5845 | 2.74589 | 0.0126671 | 0.0801956 | 0.00159467 | 1(Win) | true |
| simdjson (ondemand) | 1186.09 | 0.112145 | 6200.56ms | 4506447 | 40 | 6.60475e+08 | 3.62341e+06 | 0.188399 | 4.26345 | 17.1785 | 3.17067 | 0.0131239 | 0.0787742 | 0.00295377 | 2(Loss) | true |
