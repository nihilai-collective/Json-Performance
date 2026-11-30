
----
### Random Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2697.71 | 0.0499387 | 1005.67ms | 8051 | 4890 | 9878.5 | 2846.13 | 0.209169 | 1.91132 | 8.52341 | 1.55409 | 0.00196734 | 5.09533e-05 | 2.97693e-05 | 1(Win) | true |
| Jsonifier (two-stage) | 2135.05 | 0.0735509 | 1080.47ms | 8051 | 1280 | 8955.05 | 3596.18 | 0.185523 | 2.39222 | 10.9299 | 1.74289 | 0.00156541 | 4.00765e-05 | 1.99898e-05 | 2(Loss) | true |
| simdjson (reflection) | 1964.2 | 0.0962339 | 1118.22ms | 8051 | 1280 | 18113.1 | 3908.98 | 0.000939335 | 2.62537 | 10.5417 | 1.6475 | 0.00190873 | 3.66802e-05 | 1.42645e-05 | 3(Loss) | true |
| Glaze | 1639.33 | 0.0985869 | 1194.09ms | 8051 | 320 | 6822.73 | 4683.65 | 0.0302339 | 3.16709 | 13.5701 | 2.60688 | 0.00363387 | 3.6098e-05 | 8.53931e-06 | 4(Loss) | true |
| simdjson (ondemand) | 1594.03 | 0.058006 | 1212.89ms | 8051 | 2560 | 19984.6 | 4816.75 | 0.0472492 | 3.18888 | 11.4982 | 1.85579 | 0.00298667 | 6.322e-05 | 3.31869e-05 | 5(Loss) | true |
