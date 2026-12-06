
----
### Twitter Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1989.54 | 0.164776 | 5744.08ms | 466906 | 160 | 2.17599e+07 | 223808 | 0.0828152 | 1.24419 | 1(Win) | true |
| Jsonifier (two-stage) | 1744.73 | 0.401382 | 6719.99ms | 466906 | 80 | 8.39479e+07 | 255212 | 0.553356 | 1.4188 | 2(Loss) | true |
| Glaze | 1660.73 | 0.308222 | 6690.29ms | 466906 | 40 | 2.73181e+07 | 268121 | 0.263909 | 1.4906 | 3(Loss) | true |
| simdjson (ondemand) | 881.022 | 0.0901817 | 6437.26ms | 466906 | 320 | 6.64772e+07 | 505409 | 0.115152 | 2.81 | 4(Loss) | true |
