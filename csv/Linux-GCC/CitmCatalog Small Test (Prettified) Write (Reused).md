
----
### CitmCatalog Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 16223.1 | 0.26622 | 43.1711ms | 6938 | 40 | 47.1564 | 407.85 | 0.102057 | 0.142851 | 1(Win) | true |
| Glaze | 4474.64 | 0.148601 | 150.03ms | 6960 | 80 | 388.718 | 1483.38 | 0.0219047 | 0.543195 | 2(Loss) | true |
| simdjson (reflection) | 548.786 | 0.151156 | 1212.65ms | 6938 | 1280 | 425131 | 12056.8 | 0.198205 | 4.50148 | 3(Loss) | true |
