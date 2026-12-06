
----
### Apache Builds Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 2415.96 | 0.0557706 | 5070.35ms | 94653 | 4890 | 2.12329e+06 | 37363.3 | 0.193568 | 1.02405 | 1(Win) | true |
| Jsonifier | 2263.76 | 0.256605 | 5325.73ms | 94653 | 160 | 1.67517e+06 | 39875.3 | 0.106225 | 1.09292 | 2(Loss) | true |
| Glaze | 1885.26 | 0.404568 | 6213.54ms | 94653 | 40 | 1.50096e+06 | 47880.9 | 0.114945 | 1.31253 | 3(Loss) | true |
| simdjson (ondemand) | 1391.39 | 0.117145 | 7956.81ms | 94653 | 640 | 3.69659e+06 | 64876.4 | 0.011104 | 1.77861 | 4(Loss) | true |
