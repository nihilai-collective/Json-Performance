
----
### Double Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Double%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Double%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 1174.98 | 0.140274 | 876.613ms | 1811 | 30 | 127.541 | 1469.9 | 0.129094 | 4.42133 | 21.4064 | 4.18388 | 0.000552181 | 0.000110436 | 0 | 1(Win) | true |
| Glaze | 827.157 | 0.163569 | 941.268ms | 1811 | 30 | 349.931 | 2088 | 0.151891 | 6.23262 | 30.1342 | 4.70734 | 0.00110436 | 0.000349715 | 0 | 2(Loss) | true |
| simdjson (ondemand) | 417.043 | 0.0701354 | 1144.3ms | 1811 | 4890 | 41253.3 | 4141.31 | 0.0389646 | 12.2274 | 59.3617 | 11.466 | 0.000637662 | 0.000157185 | 4.77654e-05 | 3(Loss) | true |
