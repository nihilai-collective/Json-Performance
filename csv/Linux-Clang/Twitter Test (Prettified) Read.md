
----
### Twitter Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2263.33 | 0.204075 | 6794.82ms | 631514 | 320 | 9.43621e+07 | 266094 | 0.361253 | 1.09366 | 1(Win) | true |
| Jsonifier (two-stage) | 1995.4 | 0.162578 | 7694.2ms | 631514 | 320 | 7.70506e+07 | 301823 | 0.0147708 | 1.24054 | 2(Loss) | true |
| Glaze | 1783.61 | 0.161905 | 8661.96ms | 631514 | 160 | 4.78201e+07 | 337664 | 0.135068 | 1.38788 | 3(Loss) | true |
| simdjson (ondemand) | 1139.58 | 0.303145 | 6798.94ms | 631514 | 40 | 1.02668e+08 | 528491 | 0.0171686 | 2.17235 | 4(Loss) | true |
