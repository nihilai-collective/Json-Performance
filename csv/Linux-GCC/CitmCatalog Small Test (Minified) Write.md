
----
### CitmCatalog Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 8251.9 | 0.0675018 | 39.8856ms | 3223 | 640 | 40.4598 | 372.483 | 0.0197196 | 0.27937 | 1(Win) | true |
| simdjson (reflection) | 8006.23 | 0.154469 | 41.7736ms | 3223 | 160 | 56.269 | 383.913 | 0.0227968 | 0.288208 | 2(Loss) | true |
| Glaze | 2549.62 | 0.178747 | 125.722ms | 3223 | 40 | 185.741 | 1205.55 | 0.120422 | 0.950434 | 3(Loss) | true |
