
----
### CitmCatalog Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier STATISTICAL TIE | 8065.99 | 2.41956 | 41.26ms | 3223 | 4890 | 415707 | 381.068 | 0.81172 | 1(Tie) | true |
| simdjson (reflection) STATISTICAL TIE | 7835.62 | 1.80958 | 42.2062ms | 3223 | 4890 | 246399 | 392.272 | 0.413411 | 1(Tie) | true |
| Glaze | 1668.76 | 0.837696 | 180.887ms | 3223 | 2560 | 609460 | 1841.9 | 1.86373 | 3(Loss) | true |
