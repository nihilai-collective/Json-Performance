
----
### String Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/String%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/String%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| simdjson (ondemand) | 940.818 | 0.07875 | 1148.74ms | 4215 | 1280 | 14490.9 | 4272.6 | 0.101402 | 5.51382 | 24.2064 | 4.36845 | 0.00393461 | 4.28158e-05 | 9.2675e-06 | 1(Win) | true |
| Jsonifier (generic) | 746.921 | 0.16372 | 1253.62ms | 4215 | 320 | 24842.8 | 5381.75 | 0.147677 | 6.93637 | 27.6904 | 5.24911 | 0.00440762 | 3.85528e-05 | 7.414e-07 | 2(Loss) | true |
