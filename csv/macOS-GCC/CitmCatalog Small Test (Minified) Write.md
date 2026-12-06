
----
### CitmCatalog Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 9486.7 | 2.86601 | 35.23ms | 3223 | 2560 | 220742 | 324 | 0.247525 | 1(Win) | true |
| simdjson (reflection) | 8505.33 | 1.91023 | 38.1801ms | 3223 | 4890 | 233033 | 361.384 | 0.362821 | 2(Loss) | true |
| Glaze | 1979.71 | 0.937775 | 158.423ms | 3223 | 1280 | 271348 | 1552.6 | 0.525372 | 3(Loss) | true |
