
----
### Apache Builds Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1174.24 | 0.485083 | 8751.56ms | 94653 | 160 | 2.22488e+07 | 76873.6 | 0.60304 | 1(Win) | true |
| Glaze | 1060.96 | 1.12984 | 8270.64ms | 94653 | 160 | 1.47852e+08 | 85081.6 | 1.46754 | 2(Loss) | true |
| Jsonifier (two-stage) | 944.82 | 0.410222 | 9564.89ms | 94653 | 640 | 9.83077e+07 | 95540 | 0.804857 | 3(Loss) | true |
| simdjson (reflection) | 834.053 | 1.47315 | 5560.77ms | 94653 | 30 | 7.62599e+07 | 108228 | 1.04549 | 4(Loss) | true |
| simdjson (ondemand) | 785.716 | 0.689761 | 5986.88ms | 94653 | 80 | 5.0237e+07 | 114886 | 0.189046 | 5(Loss) | true |
