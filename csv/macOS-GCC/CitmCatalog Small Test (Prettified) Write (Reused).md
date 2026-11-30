
----
### CitmCatalog Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 16143.5 | 1.80152 | 43.5379ms | 6938 | 4890 | 266602 | 409.862 | 2.15896 | 1(Win) | true |
| Glaze | 2610.34 | 0.71556 | 255.135ms | 6960 | 1280 | 423766 | 2542.8 | 0.378967 | 2(Loss) | true |
| simdjson (reflection) | 300.885 | 0.307971 | 2203.23ms | 6938 | 2560 | 1.17416e+07 | 21990.4 | 1.48288 | 3(Loss) | true |
