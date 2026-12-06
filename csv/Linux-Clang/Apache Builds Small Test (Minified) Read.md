
----
### Apache Builds Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2760.44 | 0.132469 | 95.8414ms | 2632 | 30 | 43.5276 | 909.3 | 0.00366569 | 0.870289 | 1(Win) | true |
| Jsonifier (two-stage) | 2431.59 | 0.214886 | 112.75ms | 2632 | 40 | 196.82 | 1032.28 | 0.0718994 | 0.991033 | 2(Loss) | true |
| Glaze | 1963.68 | 0.0490556 | 129.733ms | 2632 | 80 | 31.4557 | 1278.25 | 0.0880885 | 1.23295 | 3(Loss) | true |
| simdjson (ondemand) | 1454.11 | 0.107795 | 174.654ms | 2632 | 80 | 276.99 | 1726.19 | 0.0964034 | 1.67647 | 4(Loss) | true |
