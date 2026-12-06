
----
### Apache Builds Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 1885.34 | 0.187134 | 6387.03ms | 124597 | 2560 | 3.56107e+07 | 63025.6 | 0.00850793 | 1.31262 | 1(Win) | true |
| Jsonifier | 1747.64 | 0.261126 | 6712.81ms | 124597 | 320 | 1.00869e+07 | 67991.5 | 0.0249864 | 1.41607 | 2(Loss) | true |
| Glaze | 1526.67 | 0.0881961 | 7660.9ms | 124597 | 1280 | 6.03159e+06 | 77832.5 | 0.0577203 | 1.62113 | 3(Loss) | true |
| simdjson (ondemand) | 1387.05 | 0.198042 | 8902.8ms | 124597 | 80 | 2.30269e+06 | 85667.1 | 0.118298 | 1.78441 | 4(Loss) | true |
