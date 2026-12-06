
----
### Google Maps Response Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2159.23 | 0.0749358 | 204.216ms | 4390 | 160 | 337.777 | 1938.94 | 0.0570868 | 1.13118 | 1(Win) | true |
| Jsonifier (two-stage) | 1858.87 | 0.152037 | 226.216ms | 4390 | 80 | 938.038 | 2252.25 | 0.0833194 | 1.31591 | 2(Loss) | true |
| Glaze | 1641.69 | 0.0633638 | 259.21ms | 4390 | 160 | 417.784 | 2550.2 | 0.0426255 | 1.49242 | 3(Loss) | true |
| simdjson (ondemand) | 1058.74 | 0.173177 | 402.805ms | 4390 | 40 | 1875.82 | 3954.35 | 0.231696 | 2.32368 | 4(Loss) | true |
