
----
### Random Stream Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Stream%20Test%20%28NDJSON%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Stream%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Stream%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1422.45 | 0.154338 | 5311.2ms | 4506447 | 30 | 6.52321e+08 | 3.02133e+06 | 0.147084 | 3.53628 | 15.8387 | 2.89739 | 0.0126195 | 0.0803562 | 0.00662629 | 1(Win) | true |
| simdjson (ondemand) | 1176.56 | 0.0799001 | 6261.46ms | 4506447 | 80 | 6.81433e+08 | 3.65274e+06 | 0.0173448 | 4.28667 | 18.2451 | 3.11811 | 0.013248 | 0.0789469 | 0.00527641 | 2(Loss) | true |
