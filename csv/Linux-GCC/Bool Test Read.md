
----
### Bool Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Bool%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Bool%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2373.56 | 0.08401 | 753.154ms | 905 | 2560 | 238.891 | 363.621 | 1.00981 | 2.36968 | 11.2674 | 2.28619 | 0.00110497 | 0.000126036 | 4.14365e-05 | 1(Win) | true |
| Glaze | 1789.17 | 0.201783 | 774.741ms | 905 | 1280 | 1212.76 | 482.387 | 0.113497 | 3.09169 | 14.032 | 1.94917 | 0.00112224 | 9.66851e-05 | 4.74793e-05 | 2(Loss) | true |
| simdjson (reflection) | 1130.96 | 0.0821639 | 795.62ms | 905 | 4890 | 1922.55 | 763.138 | 0.430605 | 4.69388 | 23.274 | 5.49061 | 0.00248675 | 0.000122699 | 3.23131e-05 | 3(Loss) | true |
| simdjson (ondemand) | 468.663 | 0.0501904 | 905.783ms | 905 | 4890 | 4177.6 | 1841.57 | 0.100307 | 11.0139 | 50.8133 | 9.59227 | 0.0654365 | 0.000137387 | 4.65489e-05 | 4(Loss) | true |
