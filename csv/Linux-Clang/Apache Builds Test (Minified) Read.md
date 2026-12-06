
----
### Apache Builds Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 1614.06 | 0.049707 | 5683.81ms | 94653 | 4890 | 3.77898e+06 | 55926.2 | 0.698726 | 1.53316 | 1(Win) | true |
| Jsonifier | 1546.1 | 0.0664471 | 5923.51ms | 94653 | 2560 | 3.85288e+06 | 58384.4 | 0.0470408 | 1.60058 | 2(Loss) | true |
| Glaze | 1356.48 | 0.0532975 | 6764.67ms | 94653 | 4890 | 6.15124e+06 | 66545.8 | 0.243777 | 1.82439 | 3(Loss) | true |
| simdjson (ondemand) | 1069.11 | 0.0487499 | 8532.74ms | 94653 | 2560 | 4.3372e+06 | 84432.8 | 0.0461526 | 2.31508 | 4(Loss) | true |
