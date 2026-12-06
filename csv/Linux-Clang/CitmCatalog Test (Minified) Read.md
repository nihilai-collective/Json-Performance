
----
### CitmCatalog Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2088.85 | 0.100437 | 5829.15ms | 500299 | 1280 | 6.73666e+07 | 228414 | 0.760987 | 1.18503 | 1(Win) | true |
| Jsonifier (two-stage) | 1797.45 | 0.121249 | 6802.92ms | 500299 | 1280 | 1.32589e+08 | 265443 | 0.0417404 | 1.37718 | 2(Loss) | true |
| Glaze | 1422.2 | 0.0958112 | 8562.78ms | 500299 | 640 | 6.61229e+07 | 335483 | 0.197542 | 1.74062 | 3(Loss) | true |
| simdjson (ondemand) | 1044.1 | 0.131619 | 5842.98ms | 500299 | 320 | 1.15761e+08 | 456969 | 0.280091 | 2.37105 | 4(Loss) | true |
