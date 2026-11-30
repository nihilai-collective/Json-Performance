
----
### Twitter Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1815.58 | 0.126531 | 6292.29ms | 466906 | 640 | 6.16318e+07 | 245253 | 0.0743131 | 1.36335 | 1(Win) | true |
| Glaze | 1642.24 | 0.352993 | 7084.65ms | 466906 | 40 | 3.66421e+07 | 271140 | 0.039472 | 1.50729 | 2(Loss) | true |
| Jsonifier (two-stage) | 1541.74 | 0.114756 | 7351.59ms | 466906 | 320 | 3.51508e+07 | 288814 | 0.167639 | 1.60555 | 3(Loss) | true |
| simdjson (ondemand) | 872.351 | 0.294711 | 6504.91ms | 466906 | 30 | 6.78875e+07 | 510432 | 0.00835309 | 2.83778 | 4(Loss) | true |
