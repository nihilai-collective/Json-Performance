
----
### CitmCatalog Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1754.2 | 0.265614 | 178.456ms | 3223 | 4890 | 105919 | 1752.19 | 0.258578 | 1.38857 | 1(Win) | true |
| Jsonifier (two-stage) | 1480.38 | 0.191762 | 211.6ms | 3223 | 80 | 1268.21 | 2076.29 | 0.357074 | 1.649 | 2(Loss) | true |
| Glaze | 1271.93 | 0.414389 | 245.307ms | 3223 | 1280 | 128356 | 2416.55 | 0.154837 | 1.92346 | 3(Loss) | true |
| simdjson (ondemand) | 980.887 | 0.376033 | 314.577ms | 3223 | 1280 | 177723 | 3133.59 | 0.294333 | 2.50092 | 4(Loss) | true |
