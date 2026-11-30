
----
### CitmCatalog Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| simdjson (reflection) | 8846.95 | 0.0714156 | 39.0317ms | 3223 | 640 | 39.4004 | 347.43 | 0.11814 | 0.25821 | 1(Win) | true |
| Jsonifier | 7364.01 | 0.191634 | 45.0687ms | 3223 | 160 | 102.366 | 417.394 | 0.24348 | 0.314666 | 2(Loss) | true |
| Glaze | 2577.3 | 0.129411 | 121.784ms | 3223 | 160 | 381.109 | 1192.6 | 0.238404 | 0.938074 | 3(Loss) | true |
