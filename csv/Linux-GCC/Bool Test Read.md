
----
### Bool Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Bool%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Bool%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 2192.06 | 0.0690238 | 744.315ms | 905 | 1280 | 94.5362 | 393.727 | 0.0105154 | 2.59282 | 11.589 | 2.71492 | 0.00110756 | 9.75483e-05 | 8.6326e-07 | 1(Win) | true |
| simdjson (stage-1) | 1074.73 | 0.130973 | 786.179ms | 905 | 320 | 354.006 | 803.059 | 0.0229643 | 5.02565 | 28.1934 | 6.00552 | 0.00110497 | 6.90608e-05 | 6.90608e-06 | 2(Loss) | true |
