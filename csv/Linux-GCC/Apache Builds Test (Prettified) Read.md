
----
### Apache Builds Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2116.85 | 0.0397219 | 6357.08ms | 124597 | 1280 | 636364 | 56133 | 0.11888 | 2.35951 | 10.5897 | 2.04422 | 0.00721692 | 7.57442e-06 | 4.0004e-06 | 1(Win) | true |
| simdjson (reflection) | 1796.7 | 0.0335261 | 7349.76ms | 124597 | 1280 | 629276 | 66135.1 | 0.312573 | 2.77562 | 11.1262 | 2.00048 | 0.00582754 | 1.04838e-05 | 6.10719e-06 | 2(Loss) | true |
| simdjson (ondemand) | 1760.15 | 0.048185 | 7473.1ms | 124597 | 640 | 677207 | 67508.5 | 0.0218909 | 2.83432 | 11.3319 | 2.21555 | 0.00849568 | 9.96964e-06 | 5.8313e-06 | 3(Loss) | true |
| Jsonifier (two-stage) | 1721.07 | 0.0338311 | 7696.72ms | 124597 | 1280 | 698332 | 69041.4 | 0.443435 | 2.92378 | 13.1265 | 2.31133 | 0.0115158 | 5.14973e-05 | 4.47004e-05 | 4(Loss) | true |
| Glaze | 1633.06 | 0.0809139 | 8134.54ms | 124597 | 320 | 1.1092e+06 | 72762.2 | 0.0267467 | 3.06841 | 13.7705 | 2.73946 | 0.0124064 | 2.94449e-05 | 1.9864e-05 | 5(Loss) | true |
