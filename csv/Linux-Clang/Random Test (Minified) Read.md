
----
### Random Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 1275.29 | 0.233086 | 9015.72ms | 461466 | 30 | 1.94096e+07 | 345089 | 0.126339 | 3.95812 | 14.7716 | 2.95412 | 0.0200601 | 0.0360279 | 0.000281133 | 1(Win) | true |
| Glaze | 1179.33 | 0.138735 | 9703.42ms | 461466 | 320 | 8.57683e+07 | 373167 | 0.0424287 | 4.21532 | 19.1613 | 3.78988 | 0.0137152 | 0.0282472 | 7.43216e-05 | 2(Loss) | true |
| Jsonifier (two-stage) | 1128.1 | 0.182607 | 5059.62ms | 461466 | 80 | 4.05985e+07 | 390116 | 0.0410703 | 4.43668 | 19.7936 | 3.48866 | 0.0174478 | 0.0759147 | 8.71137e-05 | 3(Loss) | true |
| simdjson (ondemand) | 807.556 | 0.137733 | 7104.55ms | 461466 | 320 | 1.80284e+08 | 544963 | 0.104655 | 6.17318 | 25.5566 | 4.45156 | 0.0112439 | 0.0827659 | 0.000213233 | 4(Loss) | true |
