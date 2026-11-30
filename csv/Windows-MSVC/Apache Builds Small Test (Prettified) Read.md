
----
### Apache Builds Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1271.88 | 0.143488 | 263.955ms | 3370 | 160 | 2103.38 | 2526.88 | 0.123824 | 1.92251 | 1(Win) | true |
| Jsonifier (two-stage) | 1224.34 | 0.185591 | 268.104ms | 3370 | 80 | 1898.73 | 2625 | 0.0951475 | 1.99407 | 2(Loss) | true |
| Glaze | 1016.98 | 0.219333 | 334.953ms | 3370 | 4890 | 234938 | 3160.22 | 0.169352 | 2.4115 | 3(Loss) | true |
| simdjson (ondemand) | 906.186 | 0.356917 | 359.869ms | 3370 | 2560 | 410203 | 3546.6 | 0.245012 | 2.7074 | 4(Loss) | true |
