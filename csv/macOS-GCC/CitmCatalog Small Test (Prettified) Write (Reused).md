
----
### CitmCatalog Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 17348.2 | 3.57794 | 41.313ms | 6938 | 1280 | 238362 | 381.4 | 0.262881 | 1(Win) | true |
| Glaze | 2838.03 | 0.595544 | 235.859ms | 6960 | 1280 | 248327 | 2338.8 | 0.879917 | 2(Loss) | true |
| simdjson (reflection) | 347.463 | 0.112767 | 1931.2ms | 6938 | 1280 | 590240 | 19042.6 | 0.131457 | 3(Loss) | true |
