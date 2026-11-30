
----
### Twitter Partial Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Partial%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Partial%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 9626.86 | 0.0767769 | 4560.32ms | 466906 | 4890 | 6.1668e+06 | 46253.5 | 0.404602 | 0.257014 | 1(Win) | true |
| Jsonifier | 9572.72 | 0.22017 | 4611.19ms | 466906 | 640 | 6.7125e+06 | 46515.1 | 0.342942 | 0.258462 | 2(Loss) | true |
| simdjson (ondemand) | 7619.65 | 0.137583 | 5899.88ms | 466906 | 1280 | 8.27421e+06 | 58437.9 | 0.121374 | 0.324748 | 3(Loss) | true |
| Glaze | 3388.58 | 0.0901177 | 6893.35ms | 466906 | 640 | 8.97477e+06 | 131405 | 0.179913 | 0.730483 | 4(Loss) | true |
