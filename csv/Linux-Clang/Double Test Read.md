
----
### Double Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Double%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Double%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 722.102 | 0.0526881 | 964.944ms | 1811 | 320 | 508.177 | 2391.77 | 0.0549761 | 7.25947 | 36.7035 | 7.78465 | 0.00119064 | 5.52181e-05 | 1.72557e-06 | 1(Win) | true |
| simdjson (ondemand) | 424.847 | 0.127254 | 1123.38ms | 1811 | 320 | 8563.7 | 4065.23 | 0.0185294 | 12.2307 | 59.291 | 11.4395 | 0.00389288 | 8.28272e-05 | 1.72557e-06 | 2(Loss) | true |
