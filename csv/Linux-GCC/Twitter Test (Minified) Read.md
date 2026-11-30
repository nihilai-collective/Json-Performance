
----
### Twitter Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1866.14 | 0.106046 | 6101.64ms | 466906 | 640 | 4.09769e+07 | 238608 | 0.237657 | 1.32648 | 1(Win) | true |
| simdjson (reflection) | 1658.13 | 0.174358 | 6877.85ms | 466906 | 160 | 3.50774e+07 | 268542 | 1.34054 | 1.4929 | 2(Loss) | true |
| Glaze | 1536.58 | 0.173698 | 7327.62ms | 466906 | 160 | 4.05378e+07 | 289784 | 0.253133 | 1.61103 | 3(Loss) | true |
| Jsonifier (two-stage) | 1498.92 | 0.0841642 | 7546.67ms | 466906 | 1280 | 8.0014e+07 | 297064 | 0.0668038 | 1.65148 | 4(Loss) | true |
| simdjson (ondemand) | 1029.98 | 0.130608 | 5668.26ms | 466906 | 320 | 1.0202e+08 | 432314 | 0.180681 | 2.40351 | 5(Loss) | true |
