
----
### CitmCatalog Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1779.1 | 0.421863 | 245.092ms | 3223 | 640 | 33997.3 | 1727.67 | 0.792167 | 1(Win) | true |
| Jsonifier (two-stage) | 1314.37 | 0.738034 | 301.512ms | 3223 | 80 | 23830.1 | 2338.53 | 1.26115 | 2(Loss) | true |
| Glaze | 1166.79 | 0.100169 | 312.322ms | 3223 | 4890 | 34049.5 | 2634.31 | 0.283731 | 3(Loss) | true |
| simdjson (ondemand) | 886.518 | 0.149024 | 402.051ms | 3223 | 80 | 2135.75 | 3467.15 | 0.0136981 | 4(Loss) | true |
