
----
### Twitter Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 3179.59 | 0.66169 | 850.181ms | 3808 | 1280 | 73109 | 1142.16 | 0.0593371 | 1.64907 | 5.36502 | 0.957458 | 0.00053157 | 3.46721e-05 | 5.94965e-06 | 1(Win) | true |
| Jsonifier (two-stage) | 2732.68 | 0.133848 | 876.048ms | 3808 | 40 | 126.562 | 1328.95 | 0.184697 | 1.9067 | 6.86607 | 1.00289 | 0.000715599 | 1.96954e-05 | 0 | 2(Loss) | true |
| Glaze | 2559 | 0.240445 | 878.27ms | 3808 | 2560 | 29807.4 | 1419.14 | 0.156203 | 2.03309 | 8.34244 | 1.47794 | 0.000274402 | 3.13895e-05 | 5.129e-06 | 3(Loss) | true |
| simdjson (ondemand) | 1336.96 | 0.195443 | 1012.53ms | 3808 | 40 | 1127.34 | 2716.3 | 0.0171832 | 3.83984 | 13.5113 | 2.18671 | 0.000603992 | 0.000137868 | 7.22164e-05 | 4(Loss) | true |
