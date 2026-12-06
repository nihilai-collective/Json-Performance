
----
### String Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/String%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/String%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 2902.15 | 0.0995856 | 858.377ms | 4215 | 320 | 608.835 | 1385.09 | 0.520036 | 1.80281 | 8.94472 | 1.0726 | 0.00219528 | 3.11388e-05 | 4.4484e-06 | 1(Win) | true |
| simdjson (stage-1) | 2696.73 | 0.0567556 | 856.348ms | 4215 | 4890 | 3499.81 | 1490.59 | 0.0069016 | 1.96238 | 9.88422 | 0.932622 | 0.00131816 | 4.09968e-05 | 6.40424e-06 | 2(Loss) | true |
