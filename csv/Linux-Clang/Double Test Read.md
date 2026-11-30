
----
### Double Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Double%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Double%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 604.707 | 0.0493896 | 1006.14ms | 1811 | 4890 | 9730.29 | 2856.1 | 0.0433113 | 8.52544 | 37.0083 | 7.68526 | 0.00120034 | 0.000145667 | 4.60716e-05 | 1(Win) | true |
| simdjson (ondemand) | 432.256 | 0.102607 | 1116.16ms | 1811 | 320 | 5378.52 | 3995.56 | 0.250591 | 11.8192 | 59.291 | 11.4395 | 0.000842076 | 7.41993e-05 | 1.72557e-06 | 2(Loss) | true |
