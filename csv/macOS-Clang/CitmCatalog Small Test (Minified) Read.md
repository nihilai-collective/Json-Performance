
----
### CitmCatalog Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1256.97 | 0.0773978 | 258.508ms | 3223 | 160 | 573.126 | 2445.32 | 0.0214649 | 1(Win) | true |
| Jsonifier (two-stage) | 916.37 | 0.354229 | 349.043ms | 3223 | 4890 | 690330 | 3354.2 | 0.17629 | 2(Loss) | true |
| Glaze | 874.298 | 0.184289 | 357.858ms | 3223 | 80 | 3358.09 | 3515.61 | 0.265605 | 3(Loss) | true |
| simdjson (ondemand) | 699.315 | 0.137132 | 447.614ms | 3223 | 80 | 2906.31 | 4395.29 | 0.0116616 | 4(Loss) | true |
