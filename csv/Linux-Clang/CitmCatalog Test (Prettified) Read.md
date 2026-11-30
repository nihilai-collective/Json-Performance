
----
### CitmCatalog Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 3846.96 | 0.104705 | 7533.6ms | 1151920 | 320 | 2.86083e+07 | 285565 | 0.0321046 | 1.30528 | 6.21544 | 1.31454 | 0.00441865 | 0.0176118 | 6.74445e-05 | 1(Win) | true |
| Jsonifier (two-stage) | 3467.47 | 0.0981529 | 8301.23ms | 1151920 | 1280 | 1.23776e+08 | 316818 | 0.284176 | 1.44081 | 6.47037 | 1.05816 | 0.00641375 | 0.0572691 | 0.000122998 | 2(Loss) | true |
| Glaze | 2560.45 | 0.111669 | 5580.72ms | 1151920 | 160 | 3.67279e+07 | 429048 | 0.252629 | 1.96249 | 8.62196 | 1.67765 | 0.00739327 | 0.0134494 | 6.0155e-05 | 3(Loss) | true |
| simdjson (ondemand) | 2310.2 | 0.125856 | 6153.95ms | 1151920 | 320 | 1.14617e+08 | 475525 | 0.208946 | 2.1557 | 9.01581 | 1.27134 | 0.0075507 | 0.0493266 | 0.000205288 | 4(Loss) | true |
